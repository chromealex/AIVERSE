// One popup for playable Web demos and package 3D previews.
// Modified/middle clicks retain ordinary link navigation.
(function () {
  'use strict';
  var language = document.documentElement.lang || 'en';
  var strings = {
    en: ['Close', 'Full screen', 'Open in new tab', 'Loading…', 'Could not load. Try opening in a new tab.', 'Reload'],
    ru: ['Закрыть', 'На весь экран', 'В новой вкладке', 'Загрузка…', 'Не удалось загрузить. Попробуйте открыть в новой вкладке.', 'Перезагрузить'],
    'zh-CN': ['关闭', '全屏', '在新标签页打开', '加载中…', '无法加载。请尝试在新标签页打开。', '重新加载'],
    ja: ['閉じる', '全画面', '新しいタブで開く', '読み込み中…', '読み込めません。新しいタブで開いてください。', '再読み込み'],
    ko: ['닫기', '전체 화면', '새 탭에서 열기', '로딩 중…', '로드하지 못했습니다. 새 탭에서 열어 보세요.', '다시 로드'],
    es: ['Cerrar', 'Pantalla completa', 'Abrir en otra pestaña', 'Cargando…', 'No se pudo cargar. Prueba en otra pestaña.', 'Recargar'],
    'pt-BR': ['Fechar', 'Tela cheia', 'Abrir em nova aba', 'Carregando…', 'Não foi possível carregar. Abra em uma nova aba.', 'Recarregar'],
    de: ['Schließen', 'Vollbild', 'In neuem Tab öffnen', 'Wird geladen…', 'Laden fehlgeschlagen. In neuem Tab versuchen.', 'Neu laden'],
    fr: ['Fermer', 'Plein écran', 'Ouvrir dans un nouvel onglet', 'Chargement…', 'Impossible de charger. Essayez dans un nouvel onglet.', 'Recharger']
  };
  var L = strings[language] || strings.en;
  var recoveryStrings = {
    "en": [
      "Reduced GPU resolution",
      "Retrying with reduced GPU resolution…",
      "WebGL startup failed. Reload, or open in a new tab."
    ],
    "ru": [
      "Пониженное разрешение GPU",
      "Повторный запуск в облегчённом GPU-режиме…",
      "Не удалось запустить WebGL. Перезагрузите или откройте в новой вкладке."
    ],
    "zh-CN": [
      "降低 GPU 分辨率",
      "正在降低分辨率并重试…",
      "WebGL 启动失败。请重新加载或在新标签页打开。"
    ],
    "ja": [
      "GPU 解像度を下げる",
      "解像度を下げて再試行中…",
      "WebGL の起動に失敗しました。再読み込みするか新しいタブで開いてください。"
    ],
    "ko": [
      "GPU 해상도 낮추기",
      "낮은 해상도로 다시 시도 중…",
      "WebGL 시작 실패. 다시 로드하거나 새 탭에서 여세요."
    ],
    "es": [
      "Reducir resolución de GPU",
      "Reintentando con resolución reducida…",
      "No se pudo iniciar WebGL. Recarga o abre en otra pestaña."
    ],
    "pt-BR": [
      "Reduzir resolução da GPU",
      "Tentando novamente com resolução reduzida…",
      "Falha ao iniciar o WebGL. Recarregue ou abra em nova aba."
    ],
    "de": [
      "GPU-Auflösung reduzieren",
      "Erneuter Start mit reduzierter Auflösung…",
      "WebGL-Start fehlgeschlagen. Neu laden oder in neuem Tab öffnen."
    ],
    "fr": [
      "Réduire la résolution GPU",
      "Nouvel essai à résolution réduite…",
      "Échec du démarrage WebGL. Rechargez ou ouvrez dans un nouvel onglet."
    ]
  };
  var R = recoveryStrings[language] || recoveryStrings.en;
  var DEMO = /\/demos\/[^/]+(?:\/index\.html|\/)?$/;
  var siteRoot = document.currentScript && document.currentScript.src
    ? new URL('.', document.currentScript.src) : null;
  var modal, frame, heading, tabLink, stage, notice, closeButton, compatibilityButton;
  var stopStartupWatch = null;
  var current = null, serial = 0, scrollLocked = false;

  function safeUrl(value) {
    try {
      var u = new URL(value, location.href);
      return /^https?:$/.test(u.protocol) && !u.username && !u.password ? u : null;
    } catch (e) { return null; }
  }

  function demoUrl(a) {
    if (!a || !a.href || a.hasAttribute('data-standalone') || a.closest('.demo-modal')) return null;
    var u = safeUrl(a.href);
    if (!u || !DEMO.test(u.pathname)) return null;
    var oldSite = u.origin === 'https://chromealex.github.io';
    if (u.origin !== location.origin && u.origin !== 'https://nemi.software' && !oldSite) return null;
    // Official demo links are stored as absolute site URLs, older ones with the former
    // chromealex.github.io/AIVERSE/ address. Resolve them against this deployed site's
    // asset root, including local previews and localized pages.
    var base = oldSite ? '/AIVERSE/' : u.origin === 'https://nemi.software' ? '/' : null;
    if (siteRoot && base && u.pathname.indexOf(base + 'demos/') === 0) {
      var local = new URL(u.pathname.slice(base.length), siteRoot);
      local.search = u.search; local.hash = u.hash; u = local;
    }
    // Keep launch arguments; explicit index.html also works on local static servers.
    if (!/\/(?:index\.html)?$/.test(u.pathname)) u.pathname += '/';
    return u;
  }

  function mark() {
    document.querySelectorAll('a[href]').forEach(function (a) {
      if (!a.classList.contains('demo-link') && demoUrl(a)) a.classList.add('demo-link');
    });
  }

  function button(cls, label, content) {
    var b = document.createElement('button');
    b.type = 'button'; b.className = 'demo-btn ' + cls;
    b.setAttribute('aria-label', label); b.title = label;
    b.textContent = content || label;
    return b;
  }

  function build() {
    modal = document.createElement('dialog');
    modal.className = 'demo-modal';
    modal.setAttribute('aria-labelledby', 'aiv-media-title');
    modal.innerHTML = '<div class="demo-shell"><div class="demo-bar"><span class="demo-title" id="aiv-media-title"></span><div class="demo-actions"></div></div><div class="demo-stage"><div class="demo-load" role="status" hidden></div></div></div>';
    heading = modal.querySelector('.demo-title');
    stage = modal.querySelector('.demo-stage');
    notice = modal.querySelector('.demo-load');
    var actions = modal.querySelector('.demo-actions');
    tabLink = document.createElement('a');
    tabLink.className = 'demo-btn demo-tab'; tabLink.target = '_blank'; tabLink.rel = 'noopener';
    tabLink.textContent = L[2];
    var full = button('demo-full', L[1], '⛶');
    var reload = button('demo-reload', L[5], '↻');
    closeButton = button('demo-close', L[0], '✕');
    compatibilityButton = button('demo-compat', R[0], 'GPU');
    compatibilityButton.setAttribute('aria-pressed', 'false');
    actions.append(tabLink, reload, compatibilityButton, full, closeButton);
    compatibilityButton.addEventListener('click', function () {
      if (!current) return;
      current.reduced = !current.reduced;
      current.retried = true; // manual choice must not create another automatic restart
      loadFrame(current.url, current.reduced);
    });
    full.addEventListener('click', function () {
      var shell = modal.querySelector('.demo-shell');
      var req = shell.requestFullscreen || shell.webkitRequestFullscreen;
      if (req) { try { Promise.resolve(req.call(shell)).catch(function () {}); } catch (e) {} }
    });
    reload.addEventListener('click', function () { if (current) loadFrame(current.url); });
    closeButton.addEventListener('click', hide);
    modal.addEventListener('click', function (e) { if (e.target === modal) hide(); });
    modal.addEventListener('cancel', function (e) { e.preventDefault(); hide(); });
    modal.addEventListener('close', function () { if (!modal.open) cleanup(); });
    document.body.appendChild(modal);
  }

  function removeFrame() {
    serial++;
    if (stopStartupWatch) { stopStartupWatch(); stopStartupWatch = null; }
    if (!frame) return;
    var old = frame;
    frame = null;
    // Do not call getContext on a canvas that may not have initialized yet.
    // Emscripten records the actual existing GL context in Module.ctx.
    // The package viewer is on another origin (chromealex.github.io): removal
    // still works there, but its resources are never accessed.
    try {
      var gl = old.contentWindow.Module && old.contentWindow.Module.ctx;
      if (gl && gl.canvas && gl.canvas.ownerDocument === old.contentDocument &&
          !gl.isContextLost()) {
        var ext = gl.getExtension('WEBGL_lose_context');
        if (ext) ext.loseContext();
      }
    } catch (e) {}
    old.remove();
  }

  function watchStartup(f, generation) {
    var child, doc;
    try { child = f.contentWindow; doc = f.contentDocument; if (!doc) return; }
    catch (e) { return; }
    if (stopStartupWatch) stopStartupWatch();
    var start = Date.now(), active = true, timer = null;
    var shaderError = /WebGLShader|shaderSource|WebGLProgram|WebGL.*context.*lost/i;
    function stop() {
      if (!active) return;
      active = false;
      clearInterval(timer);
      try {
        child.removeEventListener('error', onError, true);
        doc.removeEventListener('pointerdown', stop, true);
        doc.removeEventListener('keydown', stop, true);
      } catch (e) {}
    }
    function failure(message) {
      if (!active || frame !== f || generation !== serial || !current) return;
      stop();
      console.warn('AIVERSE WebGL startup:', message);
      if (!current.reduced && !current.retried) {
        current.retried = true;
        current.reduced = true;
        loadFrame(current.url, true);
      } else {
        notice.textContent = R[2]; notice.hidden = false;
      }
    }
    function onError(e) {
      var message = String(e.message || e.error || '');
      if (shaderError.test(message)) failure(message);
    }
    function inspect() {
      if (frame !== f || generation !== serial || Date.now() - start > 30000) { stop(); return; }
      try {
        var status = doc.getElementById('status'), error = doc.getElementById('error');
        var message = (status ? status.textContent : '') + ' ' + (error && !error.hidden ? error.textContent : '');
        var gl = child.Module && child.Module.ctx;
        if (shaderError.test(message)) failure(message.trim());
        else if (gl && gl.isContextLost()) failure('WebGL context lost during startup');
      } catch (e) { stop(); }
    }
    child.addEventListener('error', onError, true);
    // Once a visitor starts interacting, never automatically reset their game.
    doc.addEventListener('pointerdown', stop, true);
    doc.addEventListener('keydown', stop, true);
    stopStartupWatch = stop;
    timer = setInterval(inspect, 250);
    inspect();
  }

  function loadFrame(url, retrying) {
    removeFrame();
    var generation = serial;
    compatibilityButton.setAttribute('aria-pressed', String(!!(current && current.reduced)));
    notice.textContent = retrying ? R[1] : L[3]; notice.hidden = false;
    var f = document.createElement('iframe');
    f.title = heading.textContent;
    f.setAttribute('allow', 'fullscreen; autoplay; gamepad; xr-spatial-tracking');
    f.setAttribute('allowfullscreen', '');
    f.loading = 'eager';
    if (current && current.reduced) f.classList.add('demo-frame-reduced');
    f.addEventListener('load', function () {
      if (frame !== f || generation !== serial) return;
      if (notice.textContent !== L[4]) notice.hidden = true;
      watchStartup(f, generation);
    });
    f.addEventListener('error', function () {
      if (frame === f && generation === serial) { notice.textContent = L[4]; notice.hidden = false; }
    });
    frame = f;
    f.src = url.href;
    stage.insertBefore(f, notice);
    // A frame load event alone does not distinguish an HTTP error page.
    // Probe same-origin entry documents without blocking a working iframe.
    if (url.origin === location.origin && window.fetch) {
      fetch(url.href, { method: 'HEAD', cache: 'no-store' }).then(function (response) {
        if (generation === serial && (response.status === 404 || response.status === 410)) {
          notice.textContent = L[4]; notice.hidden = false;
        }
      }).catch(function () {});
    }
  }

  function cleanup() {
    if (!current) return;
    var previous = current;
    current = null;
    removeFrame();
    notice.hidden = true;
    modal.classList.remove('is-open');
    if (scrollLocked) { document.documentElement.classList.remove('demo-open'); scrollLocked = false; }
    if (previous.options.onClose) previous.options.onClose();
    if (previous.opener && previous.opener.isConnected) previous.opener.focus({ preventScroll: true });
  }

  function hide() {
    if (!current) return;
    if (document.fullscreenElement && document.exitFullscreen) {
      try { Promise.resolve(document.exitFullscreen()).catch(function () {}); } catch (e) {}
    }
    if (modal.open) modal.close();
    cleanup();
  }

  function open(value, title, opener, options) {
    var url = safeUrl(value);
    if (!url || typeof HTMLDialogElement === 'undefined' || !HTMLDialogElement.prototype.showModal) return false;
    if (!modal) build();
    if (current) hide();
    current = { url: url, opener: opener, options: options || {}, reduced: false, retried: false };
    heading.textContent = title || url.pathname;
    tabLink.href = url.href;
    modal.classList.add('is-open');
    try { modal.showModal(); } catch (e) { cleanup(); return false; }
    document.documentElement.classList.add('demo-open');
    scrollLocked = true;
    loadFrame(url);
    closeButton.focus({ preventScroll: true });
    if (current.options.onOpen) current.options.onOpen();
    return true;
  }

  window.AiverseMediaPlayer = { open: open };
  window.addEventListener('message', function (e) {
    if (!current || !frame || e.source !== frame.contentWindow || e.origin !== current.url.origin) return;
    if (current.options.onMessage) current.options.onMessage(e.data);
  });

  function titleFor(a) {
    var card = a.closest('article, .blog-card, li');
    var h = card && card.querySelector('h2, h3');
    return (h && h.textContent.trim()) || a.textContent.trim();
  }

  document.addEventListener('click', function (e) {
    if (e.defaultPrevented || e.button !== 0 || e.metaKey || e.ctrlKey || e.shiftKey || e.altKey) return;
    var a = e.target.closest && e.target.closest('a[href]');
    var url = demoUrl(a);
    if (url && open(url, titleFor(a), a)) e.preventDefault();
  });

  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', mark);
  else mark();
  var pending = false;
  if (window.MutationObserver) new MutationObserver(function () {
    if (pending) return;
    pending = true;
    requestAnimationFrame(function () { pending = false; mark(); });
  }).observe(document.documentElement, { childList: true, subtree: true });
})();
