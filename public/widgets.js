// Drafting Table: small scripts for every page. No libraries.
// theme toggle, progress (localStorage 'dt-done'), world map and progress bars, copy buttons,
// quizzes, click-to-load YouTube videos, and the little Blueprint in the home page hero.
(function () {
  'use strict';
  var $ = function (s, r) { return (r || document).querySelector(s); };
  var $$ = function (s, r) { return Array.prototype.slice.call((r || document).querySelectorAll(s)); };
  var store = {
    get: function (k, d) { try { var v = localStorage.getItem(k); return v === null ? d : v; } catch (e) { return d; } },
    set: function (k, v) { try { localStorage.setItem(k, v); } catch (e) {} }
  };

  // theme
  var tg = $('#theme');
  function setLabel() {
    var dark = document.documentElement.dataset.theme === 'dark';
    if (tg) tg.setAttribute('aria-label', dark ? 'Switch to light mode' : 'Switch to dark mode');
  }
  setLabel();
  if (tg) tg.addEventListener('click', function () {
    var t = document.documentElement.dataset.theme === 'dark' ? 'light' : 'dark';
    document.documentElement.dataset.theme = t;
    store.set('dt-theme', t);
    var m = $('meta[name=theme-color]'); if (m) m.content = t === 'dark' ? '#0e3b69' : '#f3efe3';
    setLabel();
  });

  // progress
  function done() { try { return JSON.parse(store.get('dt-done', '[]')) || []; } catch (e) { return []; } }
  function saveDone(a) { store.set('dt-done', JSON.stringify(a)); }
  function paint() {
    var d = done();
    var tot = $('#tot');
    if (tot) tot.textContent = d.length + ' / ' + tot.dataset.total + ' done';
    $$('.mod').forEach(function (el) { el.classList.toggle('done', d.indexOf(el.id.slice(2)) >= 0); });
    $$('.map .mn').forEach(function (el) { el.classList.toggle('done', d.indexOf(el.dataset.m) >= 0); });
    $$('.world').forEach(function (w) {
      var mods = $$('.mod', w), n = mods.filter(function (m) { return m.classList.contains('done'); }).length;
      var bar = $('.prog .bar i', w), cnt = $('.prog .cnt', w);
      if (bar) bar.style.width = (mods.length ? 100 * n / mods.length : 0) + '%';
      if (cnt) cnt.textContent = n + ' of ' + mods.length + ' complete';
    });
    $$('.done[data-m]').forEach(function (b) {
      var on = d.indexOf(b.dataset.m) >= 0;
      b.setAttribute('aria-pressed', on ? 'true' : 'false');
      b.textContent = on ? 'Drawing complete ✓' : 'Mark drawing complete';
    });
  }
  $$('.done[data-m]').forEach(function (b) {
    b.addEventListener('click', function () {
      var d = done(), i = d.indexOf(b.dataset.m);
      if (i >= 0) d.splice(i, 1); else d.push(b.dataset.m);
      saveDone(d); paint();
    });
  });
  paint();
  // repaint when progress changes in another tab or arrives from the learner's account
  window.addEventListener('storage', function (e) { if (e.key === 'dt-done') paint(); });

  // search: every word typed must appear in a module's title, topics, intro, headings or script names
  var find = $('#find'), out = $('#findResults'), fc = $('#findCount');
  if (find && out) {
    var mods = $$('.mod[data-find]');
    var run = function () {
      var words = find.value.toLowerCase().split(/\s+/).filter(Boolean);
      out.innerHTML = '';
      if (!words.length) { out.hidden = true; fc.textContent = ''; return; }
      var hits = mods.filter(function (m) {
        var h = m.dataset.find;
        return words.every(function (w) { return h.indexOf(w) >= 0; });
      });
      // lessons whose title has the words come first
      var inTitle = function (m) { var t = m.dataset.title.toLowerCase(); return words.every(function (w) { return t.indexOf(w) >= 0; }) ? 0 : 1; };
      hits.sort(function (a, b) { return inTitle(a) - inTitle(b); });
      hits.slice(0, 12).forEach(function (m) {
        var li = document.createElement('li'), a = document.createElement('a');
        a.href = m.dataset.href;
        a.textContent = m.dataset.title;
        var p = $('.topics', m);
        if (p) { var s = document.createElement('span'); s.textContent = p.textContent; a.appendChild(s); }
        li.appendChild(a); out.appendChild(li);
      });
      out.hidden = hits.length === 0;
      fc.textContent = hits.length === 0 ? 'No lessons match' : hits.length === 1 ? '1 lesson' : (hits.length > 12 ? 'Showing 12 of ' : '') + hits.length + ' lessons';
    };
    find.addEventListener('input', run);
    find.addEventListener('keydown', function (e) {
      if (e.key === 'Enter') { var a = $('a', out); if (a) { e.preventDefault(); location.href = a.href; } }
      if (e.key === 'Escape') { find.value = ''; run(); }
    });
  }

  // copy buttons on code blocks
  $$('pre.astro-code').forEach(function (pre) {
    var b = document.createElement('button');
    b.type = 'button'; b.className = 'cpy'; b.textContent = 'Copy';
    b.addEventListener('click', function () {
      var text = pre.querySelector('code') ? pre.querySelector('code').innerText : pre.innerText;
      var ok = function () { b.textContent = 'Copied'; setTimeout(function () { b.textContent = 'Copy'; }, 1400); };
      if (navigator.clipboard) navigator.clipboard.writeText(text).then(ok, function () { b.textContent = 'Select and copy'; });
      else b.textContent = 'Select and copy';
    });
    pre.appendChild(b);
  });

  // quizzes: <div class="quiz" data-json='[{"q":..,"o":[..],"a":1,"w":".."}]'>
  $$('.quiz').forEach(function (el) {
    var qs; try { qs = JSON.parse(el.dataset.json || '[]'); } catch (e) { return; }
    var right = 0, answered = 0;
    var score = document.createElement('p'); score.className = 'qscore';
    function upd() { score.textContent = answered < qs.length ? answered + ' of ' + qs.length + ' answered' : 'Score: ' + right + ' of ' + qs.length; }
    qs.forEach(function (q, qi) {
      var box = document.createElement('div'); box.className = 'qq';
      var p = document.createElement('p'); p.textContent = (qi + 1) + '. ' + q.q; box.appendChild(p);
      var opts = document.createElement('div'); opts.className = 'qo'; box.appendChild(opts);
      var why = document.createElement('p'); why.className = 'qw'; why.hidden = true;
      q.o.forEach(function (o, oi) {
        var b = document.createElement('button'); b.type = 'button'; b.textContent = o;
        b.addEventListener('click', function () {
          $$('button', opts).forEach(function (x, xi) { x.disabled = true; if (xi === q.a) x.classList.add('right'); });
          if (oi !== q.a) b.classList.add('wrong'); else right++;
          answered++;
          why.textContent = (oi === q.a ? 'Right. ' : 'Not quite. ') + q.w; why.hidden = false; upd();
        });
        opts.appendChild(b);
      });
      box.appendChild(why); el.appendChild(box);
    });
    upd(); el.appendChild(score);
  });

  // YouTube: load the player only when asked
  $$('.video[data-yt]').forEach(function (v) {
    var btn = $('.yt-face', v); if (!btn) return;
    btn.addEventListener('click', function () {
      var f = document.createElement('iframe');
      f.src = 'https://www.youtube.com/embed/' + encodeURIComponent(v.dataset.yt) + '?autoplay=1&rel=0';
      f.referrerPolicy = 'strict-origin-when-cross-origin';
      f.title = btn.getAttribute('aria-label').replace(/^Play the video: /, '');
      f.allow = 'accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture';
      f.allowFullscreen = true;
      btn.replaceWith(f);
    });
  });

  // the little Blueprint in the hero: Simulate sends a pulse down the exec wires and spawns crates
  var graph = $('#bpGraph');
  if (graph) {
    var NS = 'http://www.w3.org/2000/svg';
    var floor = $('#vpFloor'), crates = $('#vpCrates'), log = $('#bpLog'), btn = $('#bpPlay');
    var HOR = 34, CX = 150, F = 260, CAMY = 2.2, CAMZ = -3.5;
    function proj(x, y, z) { var dz = z - CAMZ; return [CX + F * x / dz, HOR + F * (CAMY - y) / dz, F / dz]; }
    for (var i = -4; i <= 4; i++) {
      var a = proj(i, 0, -0.5), b = proj(i, 0, 9), l = document.createElementNS(NS, 'line');
      l.setAttribute('x1', a[0]); l.setAttribute('y1', a[1]); l.setAttribute('x2', b[0]); l.setAttribute('y2', b[1]); l.setAttribute('class', 'vp-floor'); floor.appendChild(l);
    }
    for (var j = 0; j <= 9; j++) {
      var c = proj(-4, 0, j), d = proj(4, 0, j), m = document.createElementNS(NS, 'line');
      m.setAttribute('x1', c[0]); m.setAttribute('y1', c[1]); m.setAttribute('x2', d[0]); m.setAttribute('y2', d[1]); m.setAttribute('class', 'vp-floor'); floor.appendChild(m);
    }
    var running = false, timer = 0, n = 0, list = [], last = 0, pulses = [];
    var paths = ['p1', 'p2', 'p3'].map(function (id) { var p = $('#' + id); return { el: p, len: p.getTotalLength() }; });
    function pulse(k, delay) { pulses.push({ k: k, t: -delay }); }
    function say(t) {
      var p = document.createElement('p'); p.innerHTML = t; log.insertBefore(p, log.firstChild);
      while (log.children.length > 7) log.removeChild(log.lastChild);
    }
    function spawn() {
      n++;
      var box = { x: (Math.random() * 2 - 1) * 2.6, z: 1 + Math.random() * 6, y: 3.2, vy: 0, s: 0.55 + Math.random() * 0.25, el: document.createElementNS(NS, 'polygon') };
      box.el.setAttribute('class', 'vp-box'); crates.appendChild(box.el); list.push(box);
      if (list.length > 14) { var old = list.shift(); crates.removeChild(old.el); }
      pulse(1, 0); pulse(2, 0.18);
      say('<b>LogBlueprintUserMessages:</b> [BP_CrateSpawner] Crates: ' + n);
    }
    function drawBox(b) {
      var s = b.s / 2, pts = [proj(b.x - s, b.y, b.z - s), proj(b.x + s, b.y, b.z - s), proj(b.x + s, b.y + b.s, b.z - s), proj(b.x - s, b.y + b.s, b.z - s)];
      b.el.setAttribute('points', pts.map(function (p) { return p[0].toFixed(1) + ',' + p[1].toFixed(1); }).join(' '));
    }
    function frame(now) {
      if (!running) return;
      var dt = Math.min(0.05, (now - (last || now)) / 1000); last = now;
      timer -= dt; if (timer <= 0) { timer = 0.8; spawn(); }
      list.forEach(function (b) { if (b.y > 0) { b.vy -= 9.8 * dt; b.y = Math.max(0, b.y + b.vy * dt); } });
      list.slice().sort(function (p, q) { return q.z - p.z; }).forEach(function (b) { crates.appendChild(b.el); drawBox(b); });
      paths.forEach(function (p) { p.el.style.opacity = 0; });
      pulses = pulses.filter(function (p) {
        p.t += dt; if (p.t < 0) return true; if (p.t > 0.35) return false;
        var path = paths[p.k]; path.el.style.opacity = 1; path.el.style.strokeDashoffset = (-path.len * (p.t / 0.35) + 14).toFixed(1);
        return true;
      });
      requestAnimationFrame(frame);
    }
    btn.addEventListener('click', function () {
      running = !running; last = 0;
      btn.setAttribute('aria-pressed', running ? 'true' : 'false');
      $('span', btn).textContent = running ? 'Stop' : 'Simulate';
      if (running) { say('<b>LogPlayLevel:</b> PIE: Play in editor start'); pulse(0, 0); timer = 0.5; requestAnimationFrame(frame); }
      else {
        list.forEach(function (b) { crates.removeChild(b.el); }); list = []; n = 0; pulses = [];
        paths.forEach(function (p) { p.el.style.opacity = 0; });
        say('<b>LogPlayLevel:</b> PIE: stopped. Spawned actors are gone; the level is as you left it.');
      }
    });
  }
})();
