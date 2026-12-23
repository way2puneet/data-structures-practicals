(function(){
 var s=document.createElement('script');s.src='assets/search-index.js';s.onload=init;document.head.appendChild(s);
 function init(){
  var q=document.getElementById('q'),box=document.getElementById('hits'),sel=-1;
  function norm(x){return x.toLowerCase();}
  function render(){
   var v=norm(q.value.trim());sel=-1;
   if(!v){box.hidden=true;box.innerHTML='';return;}
   var words=v.split(/\s+/);
   var hits=window.SEARCH.filter(function(it){var h=norm(it.n+' '+it.t+' '+it.c+' '+it.k);return words.every(function(w){return h.indexOf(w)>=0;});}).slice(0,40);
   box.innerHTML=hits.length?hits.map(function(it){return '<a href="'+it.u+'"><b>'+it.n+'</b>'+esc(it.t)+'<small>'+it.c+'</small></a>';}).join(''):'<a>No program found</a>';
   box.hidden=false;
  }
  function esc(t){return t.replace(/[&<>]/g,function(c){return {'&':'&amp;','<':'&lt;','>':'&gt;'}[c];});}
  q.addEventListener('input',render);
  q.addEventListener('keydown',function(e){
   var a=box.querySelectorAll('a[href]');if(!a.length)return;
   if(e.key==='ArrowDown'){sel=Math.min(sel+1,a.length-1);e.preventDefault();}
   else if(e.key==='ArrowUp'){sel=Math.max(sel-1,0);e.preventDefault();}
   else if(e.key==='Enter'){location.href=a[Math.max(sel,0)].getAttribute('href');return;}
   else return;
   a.forEach(function(x,i){x.classList.toggle('sel',i===sel);});a[sel].scrollIntoView({block:'nearest'});
  });
  document.addEventListener('click',function(e){if(!e.target.closest('.search'))box.hidden=true;});
 }
})();
