/* Practical Companion: chapter menu, copy button and the in-browser C runner. */
(function () {
  'use strict';
  var $ = function (s, r) { return (r || document).querySelector(s); };

  /* ---------- chapter menu ---------- */
  var cb = $('.chbtn'), mega = $('#mega');
  function menu(open) { mega.hidden = !open; cb.setAttribute('aria-expanded', open); }
  if (cb) {
    cb.addEventListener('click', function (e) { e.stopPropagation(); menu(mega.hidden); });
    document.addEventListener('click', function (e) { if (!mega.contains(e.target)) menu(false); });
    document.addEventListener('keydown', function (e) { if (e.key === 'Escape' && !mega.hidden) { menu(false); cb.focus(); } });
  }
  var on = $('.side li a.on'), side = $('#side');
  if (on && side) side.scrollTop = Math.max(0, on.offsetTop - 160);

  var ed = $('#editor');
  if (!ed) return;

  /* ---------- copy ---------- */
  var original = ed.value;
  function copyText(text, btn) {
    function done(ok) { var old = 'Copy Code'; btn.textContent = ok ? 'Copied' : 'Press Ctrl + C'; setTimeout(function () { btn.textContent = old; }, 1600); }
    function fallback() {
      var t = document.createElement('textarea'); t.value = text; t.style.position = 'fixed'; t.style.opacity = '0';
      document.body.appendChild(t); t.select(); var ok = false; try { ok = document.execCommand('copy'); } catch (e) {}
      document.body.removeChild(t); done(ok);
    }
    if (navigator.clipboard && window.isSecureContext) navigator.clipboard.writeText(text).then(function () { done(true); }, fallback); else fallback();
  }

  /* ---------- editor ---------- */
  var gut = $('.gut'), lines = 0;
  function sync() {
    var n = ed.value.split('\n').length;
    if (n !== lines) { lines = n; var a = []; for (var i = 1; i <= n + 2; i++) a.push(i <= n ? i : ''); gut.textContent = a.join('\n'); }
    gut.scrollTop = ed.scrollTop;
    if (/\b(scanf|getchar|gets|fgets|getch|getche)\s*\(/.test(ed.value)) stdinBox.open = true;
  }
  var stdinBox = $('.stdin');
  ed.addEventListener('input', sync); ed.addEventListener('scroll', function () { gut.scrollTop = ed.scrollTop; });
  ed.addEventListener('keydown', function (e) {
    if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); run(); return; }
    if (e.key === 'Enter') {
      var s = ed.selectionStart, line = ed.value.slice(ed.value.lastIndexOf('\n', s - 1) + 1, s);
      var ind = line.match(/^ */)[0] + (/\{\s*$/.test(line) ? '    ' : '');
      if (ind) { e.preventDefault(); insert('\n' + ind); }
    }
  });
  function insert(t) { var s = ed.selectionStart; ed.setRangeText(t, s, ed.selectionEnd, 'end'); sync(); }

  /* ---------- running ---------- */
  var out = $('#out'), st = $('.status'), verdict = $('#verdict'), stopBtn = $('[data-act=stop]'), runBtn = $('[data-act=exec]');
  var worker = null, busy = false, timer = null, text = '', want = null, expected = $('#expected').textContent;
  var LIMIT = 10, ran = false;
  function status(t) { st.textContent = t; }
  function write(t, cls) {
    var last = out.lastChild;
    if (last && last.nodeName === 'SPAN' && last.className === (cls || '')) last.textContent += t;
    else { var s = document.createElement('span'); if (cls) s.className = cls; s.textContent = t; out.appendChild(s); }
  }
  function say(t, ok) { verdict.hidden = false; verdict.textContent = t; verdict.className = 'verdict' + (ok ? ' ok' : ''); }
  function finish(t) { clearTimeout(timer); busy = false; runBtn.disabled = false; stopBtn.hidden = true; status(t); }
  function show() { (verdict.hidden ? (out.hidden ? st : out) : verdict).scrollIntoView({ block: 'nearest' }); }
  function kill() { if (worker) { worker.terminate(); worker = null; } }
  function explain(m) {
    if (/divide by zero/i.test(m)) return 'The program divided an integer by zero.';
    if (/call stack|stack size/i.test(m)) return 'Stack overflow: the function calls never ended. Check the base case of the recursion.';
    if (/out of bounds/i.test(m)) return 'The program used a wrong memory address. Check the pointers and the indexes of the arrays.';
    if (/too much output/i.test(m)) return 'The program was stopped because it printed too much. Check the condition of the loop.';
    return 'The program stopped with an error: ' + m;
  }
  function onmsg(ev) {
    var m = ev.data;
    if (m.type === 'phase') {
      status(m.text);
      if (m.running) { stopBtn.hidden = false; timer = setTimeout(function () { kill(); write('\nStopped after ' + LIMIT + ' seconds.\n', 'e'); finish('The program did not end. Check for an endless loop.'); }, LIMIT * 1000); }
    } else if (m.type === 'out') { text += m.text; write(m.text); }
    else if (m.type === 'warn') write(m.text, 'e');
    else if (m.type === 'cerror') { write(m.text, 'e'); finish('The program could not be compiled. The number in brackets is the line of the error.' + (/;' expected/.test(m.text) ? ' A missing semicolon is usually at the end of the line before it.' : '')); }
    else if (m.type === 'crash') { write((text && !/\n$/.test(text) ? '\n' : '') + explain(m.text) + '\n', 'e'); finish('Stopped with an error.'); }
    else if (m.type === 'fail') { kill(); out.hidden = true; finish('The compiler could not be loaded. Check the internet connection and press Run again.'); }
    else if (m.type === 'done') {
      if (!text) write('(The program ended without printing anything.)\n', 'e');
      finish('Finished' + (m.code ? ' with exit code ' + m.code : '') + '.');
      if (want !== null) { if (text.split('\n').indexOf(want) >= 0) say('The expected line is in the output: ' + want.trim(), true); }
      else if (ed.value === original) say(text === expected ? 'Your output is the same as the output in the textbook.' : 'Your output differs from the output in the textbook.', text === expected);
    }
    if (ran && !busy) { ran = false; show(); }
  }
  function run() {
    if (busy) return;
    ran = true;
    if (!worker) {
      try { worker = new Worker('assets/cc-worker.js'); } catch (e) { status('The Run button works only when this page is opened from a website, not from a file on the computer.'); return; }
      worker.onmessage = onmsg;
      worker.onerror = function () { kill(); finish('The compiler could not be started. Reload the page and try again.'); };
      status('Loading the compiler (first time only)…');
    }
    busy = true; runBtn.disabled = true; text = ''; out.textContent = ''; out.hidden = false; verdict.hidden = true;
    worker.postMessage({ type: 'run', code: ed.value, stdin: $('#stdin').value });
  }

  document.addEventListener('click', function (e) {
    var t = e.target.closest('[data-try]');
    if (t) {
      var d = JSON.parse($('#tries').textContent)[+t.getAttribute('data-try')], v = original, first = 1e9;
      d.p.forEach(function (x) { first = Math.min(first, v.indexOf(x[0])); v = v.split(x[0]).join(x[1]); });
      if (busy) { kill(); finish(''); }
      ed.value = v; want = d.x; sync();
      ed.scrollTop = Math.max(0, (v.slice(0, first).split('\n').length - 6) * 21.7);
      $('#run').scrollIntoView({ block: 'start' }); run(); return;
    }
    var b = e.target.closest('[data-act]'); if (!b) return;
    var a = b.getAttribute('data-act');
    if (a === 'copy') copyText(original, b);
    else if (a === 'goto-run') { $('#run').scrollIntoView({ block: 'start' }); run(); }
    else if (a === 'exec') { if (want !== null && ed.value !== lastTry()) want = null; run(); }
    else if (a === 'stop') { kill(); write('\nStopped.\n', 'e'); finish('Stopped.'); }
    else if (a === 'reset') { ed.value = original; want = null; sync(); ed.scrollTop = 0; verdict.hidden = true; status('The original program is back.'); }
  });
  function lastTry() { // the code of the change whose expected line is being checked
    var L = JSON.parse($('#tries').textContent), r = null;
    L.forEach(function (d) { if (d.x === want) { r = original; d.p.forEach(function (x) { r = r.split(x[0]).join(x[1]); }); } });
    return r;
  }
  ed.parentNode.style.height = Math.min(Math.max(240, original.split('\n').length * 21.7 + 24), Math.max(300, window.innerHeight * 0.6)) + 'px';
  sync();
  if (window.innerWidth < 560) $('details.txt').open = true; // the screenshot is small on a phone
})();
