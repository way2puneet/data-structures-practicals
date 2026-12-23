/* Runs a C compiler (tyfkda/xcc "wcc", MIT licence) and the compiled program inside a Web Worker.
   cc.bin holds the compiler, its headers and its C library. Nothing is sent to a server. */
'use strict';
var enc = new TextEncoder(), dec = new TextDecoder();
var files = Object.create(null), ccModule = null, ready = null;
var OUT_LIMIT = 200000;

function Exit(code) { this.code = code; }

function load() {
  if (!ready) {
    ready = fetch('cc.bin').then(function (r) {
      if (!r.ok) throw new Error('network');
      return r.arrayBuffer();
    }).then(function (buf) {
      var n = new DataView(buf).getUint32(0, true);
      JSON.parse(dec.decode(new Uint8Array(buf, 4, n))).forEach(function (e) {
        files[e[0]] = { d: new Uint8Array(buf, 4 + n + e[1], e[2]) };
      });
      files['/usr/include/conio.h'] = { d: enc.encode(
        '#pragma once\n#include <stdio.h>\nstatic inline void clrscr(void){}\n' +
        'static inline int getch(void){return getchar();}\nstatic inline int getche(void){return getchar();}\n') };
      return WebAssembly.compile(files['/usr/bin/cc'].d);
    }).then(function (m) { ccModule = m; });
    ready.catch(function () { ready = null; });
  }
  return ready;
}

/* a file is an object { d: bytes }, so an open file stays readable after it is deleted */
/* a very small WASI: enough for the compiler and for programs that print and read */
function wasi(args, stdin, write) {
  var mem, fds = { 0: { data: stdin, pos: 0 }, 1: { w: 1 }, 2: { w: 2 }, 3: { dir: '/' } }, next = 4;
  function dv() { return new DataView(mem.buffer); }
  function str(p, l) { return dec.decode(new Uint8Array(mem.buffer, p, l).slice()); }
  function norm(p) {
    var out = [];
    ('/' + p).split('/').forEach(function (s) { if (s === '..') out.pop(); else if (s && s !== '.') out.push(s); });
    return '/' + out.join('/');
  }
  function stat(p, type, size) {
    var v = dv(); for (var i = 0; i < 64; i++) v.setUint8(p + i, 0);
    v.setUint8(p + 16, type); v.setBigUint64(p + 24, 1n, true); v.setBigUint64(p + 32, BigInt(size), true);
  }
  function isDir(p) { p = p === '/' ? p : p + '/'; return Object.keys(files).some(function (k) { return k.indexOf(p) === 0; }) || p === '/tmp/'; }
  var argb = args.map(function (a) { return enc.encode(a + '\0'); });
  var api = {
    args_sizes_get: function (c, s) { dv().setUint32(c, args.length, true); dv().setUint32(s, argb.reduce(function (a, b) { return a + b.length; }, 0), true); return 0; },
    args_get: function (pv, pb) {
      argb.forEach(function (b, i) { dv().setUint32(pv + 4 * i, pb, true); new Uint8Array(mem.buffer).set(b, pb); pb += b.length; }); return 0;
    },
    environ_sizes_get: function (c, s) { dv().setUint32(c, 0, true); dv().setUint32(s, 0, true); return 0; },
    environ_get: function () { return 0; },
    fd_prestat_get: function (fd, p) { if (fd !== 3) return 8; dv().setUint32(p, 0, true); dv().setUint32(p + 4, 1, true); return 0; },
    fd_prestat_dir_name: function (fd, p) { if (fd !== 3) return 8; new Uint8Array(mem.buffer)[p] = 47; return 0; },
    fd_close: function (fd) { if (fd > 3) delete fds[fd]; return 0; },
    fd_fdstat_get: function (fd, p) { var v = dv(); for (var i = 0; i < 24; i++) v.setUint8(p + i, 0); v.setUint8(p, fd < 3 ? 2 : fds[fd] && fds[fd].dir ? 3 : 4); v.setBigUint64(p + 8, 0x1fffffffn, true); return fds[fd] ? 0 : 8; },
    fd_filestat_get: function (fd, p) { var f = fds[fd]; if (!f) return 8; stat(p, fd < 3 ? 2 : f.dir ? 3 : 4, f.node ? f.node.d.length : 0); return 0; },
    path_filestat_get: function (fd, fl, pp, pl, p) {
      var n = norm(str(pp, pl)); if (files[n]) { stat(p, 4, files[n].d.length); return 0; }
      if (isDir(n)) { stat(p, 3, 0); return 0; } return 44;
    },
    path_open: function (fd, dfl, pp, pl, ofl, rb, ri, ffl, out) {
      var n = norm(str(pp, pl)), ex = !!files[n];
      if (!ex && isDir(n)) { fds[next] = { dir: n }; dv().setUint32(out, next++, true); return 0; }
      if (!ex && !(ofl & 1)) return 44;
      if (ex && (ofl & 4)) return 20;
      if (!ex || (ofl & 8)) files[n] = { d: new Uint8Array(0) };
      fds[next] = { node: files[n], pos: (ffl & 1) ? files[n].d.length : 0 }; dv().setUint32(out, next++, true); return 0;
    },
    path_unlink_file: function (fd, pp, pl) { var n = norm(str(pp, pl)); if (!files[n]) return 44; delete files[n]; return 0; },
    path_create_directory: function () { return 0; },
    path_remove_directory: function () { return 0; },
    path_rename: function (a, p, l, b, q, m) { var x = norm(str(p, l)), y = norm(str(q, m)); if (!files[x]) return 44; files[y] = files[x]; delete files[x]; return 0; },
    fd_seek: function (fd, off, wh, out) {
      var f = fds[fd]; if (!f || !f.node) return 70;
      f.pos = Number(off) + (wh === 0 ? 0 : wh === 1 ? f.pos : f.node.d.length);
      dv().setBigUint64(out, BigInt(f.pos), true); return 0;
    },
    fd_read: function (fd, iov, n, out) {
      var f = fds[fd]; if (!f || f.w || f.dir) return 8;
      var src = f.node ? f.node.d : f.data, tot = 0, v = dv();
      for (var i = 0; i < n; i++) {
        var p = v.getUint32(iov + 8 * i, true), l = v.getUint32(iov + 8 * i + 4, true), b = src.subarray(f.pos, f.pos + l);
        new Uint8Array(mem.buffer).set(b, p); f.pos += b.length; tot += b.length; if (b.length < l) break;
      }
      v.setUint32(out, tot, true); return 0;
    },
    fd_write: function (fd, iov, n, out) {
      var f = fds[fd]; if (!f || f.dir) return 8;
      var tot = 0, v = dv();
      for (var i = 0; i < n; i++) {
        var p = v.getUint32(iov + 8 * i, true), l = v.getUint32(iov + 8 * i + 4, true), b = new Uint8Array(mem.buffer, p, l);
        if (f.w) write(f.w, b.slice());
        else {
          var cur = f.node.d;
          if (f.pos + l > cur.length) { var g = new Uint8Array(f.pos + l); g.set(cur); f.node.d = cur = g; }
          cur.set(b, f.pos); f.pos += l;
        }
        tot += l;
      }
      v.setUint32(out, tot, true); return 0;
    },
    random_get: function (p, l) { crypto.getRandomValues(new Uint8Array(mem.buffer, p, l)); return 0; },
    clock_time_get: function (id, pr, out) { dv().setBigUint64(out, BigInt(Math.round((id === 0 ? Date.now() : performance.now()) * 1000)) * 1000n, true); return 0; },
    clock_res_get: function (id, out) { dv().setBigUint64(out, 1000n, true); return 0; },
    sched_yield: function () { return 0; },
    proc_exit: function (c) { throw new Exit(c); }
  };
  return {
    start: async function (mod) {
      var imp = {};
      WebAssembly.Module.imports(mod).forEach(function (i) {
        (imp[i.module] = imp[i.module] || {})[i.name] = api[i.name] || function () { return 52; };
      });
      var inst = await WebAssembly.instantiate(mod, imp);
      mem = inst.exports.memory;
      try { inst.exports._start(); return 0; } catch (e) { if (e instanceof Exit) return e.code; throw e; }
    }
  };
}

function collector() {
  var parts = [];
  return { w: function (fd, b) { parts.push(b); }, text: function () { var n = 0; parts.forEach(function (p) { n += p.length; }); var a = new Uint8Array(n), o = 0; parts.forEach(function (p) { a.set(p, o); o += p.length; }); return dec.decode(a); } };
}

async function build(source) {
  files['/program.c'] = { d: enc.encode(source) };
  delete files['/program.wasm'];
  var c = collector(), code;
  try {
    code = await wasi(['cc', '-o', '/program.wasm', '--stack-size=1048576', '/program.c'], new Uint8Array(0), c.w).start(ccModule);
  } catch (e) { code = 1; if (!c.text()) c.w(2, enc.encode('The compiler could not read this program.\n')); }
  return { ok: code === 0 && !!files['/program.wasm'], log: c.text().replace(/\/program\.c/g, 'program.c') };
}

onmessage = async function (ev) {
  var m = ev.data;
  try {
    await load();
    if (m.type === 'load') { postMessage({ type: 'loaded' }); return; }
    postMessage({ type: 'phase', text: 'Compiling…' });
    var r = await build(m.code);
    if (!r.ok) { postMessage({ type: 'cerror', text: r.log }); return; }
    if (r.log) postMessage({ type: 'warn', text: r.log });
    postMessage({ type: 'phase', text: 'Running…', running: true });
    var mod = await WebAssembly.compile(files['/program.wasm'].d);
    var buf = [], size = 0, total = 0, d = new TextDecoder(), t0 = performance.now(), last = t0;
    var flush = function () {
      if (!size) return;
      var a = new Uint8Array(size), o = 0; buf.forEach(function (b) { a.set(b, o); o += b.length; });
      buf = []; size = 0; last = performance.now();
      postMessage({ type: 'out', text: d.decode(a, { stream: true }) });
    };
    var code;
    try {
      code = await wasi(['program'], enc.encode(m.stdin || ''), function (fd, b) {
        buf.push(b); size += b.length; total += b.length;
        if (total > OUT_LIMIT) { flush(); throw new Error('too much output'); }
        if (size > 4096 || performance.now() - last > 100) flush();
      }).start(mod);
      flush();
      postMessage({ type: 'done', code: code, ms: performance.now() - t0 });
    } catch (e) {
      flush();
      postMessage({ type: 'crash', text: String(e && e.message || e) });
    }
  } catch (e) {
    postMessage({ type: 'fail', text: String(e && e.message || e) });
  }
};
