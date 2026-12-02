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
  var DEMO = /\/demos\/[^/]+(?:\/index\.html|\/)?$/;
  var siteRoot = document.currentScript && document.currentScript.src
    ? new URL('.', document.currentScript.src) : null;
  var modal, frame, heading, tabLink, stage, notice, closeButton;
  var current = null, serial = 0, scrollLocked = false;

  function safeUrl(value) {
    try {
      var u = new URL(value, location.href);
      return /^https?:$/.test(u.protocol) && !u.username && !u.password ? u : null;
    } catch (e) { return null; }
  }

  function demoUrl(a) {
    if (!a || !a.href || a.closest('.demo-modal')) return null;
    var u = safeUrl(a.href);
    if (!u || !DEMO.test(u.pathname)) return null;
    if (u.origin !== location.origin && u.origin !== 'https://chromealex.github.io') return null;
    // Official demo links are stored as absolute Pages URLs. Resolve them against
    // this deployed site's asset root, including local previews and localized pages.
    if (siteRoot && u.origin === 'https://chromealex.github.io' && u.pathname.indexOf('/AIVERSE/demos/') === 0) {
      var local = new URL(u.pathname.slice('/AIVERSE/'.length), siteRoot);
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
    actions.append(tabLink, reload, full, closeButton);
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
    if (frame) { frame.remove(); frame = null; }
  }

  function loadFrame(url) {
    removeFrame();
    var generation = serial;
    notice.textContent = L[3]; notice.hidden = false;
    var f = document.createElement('iframe');
    f.title = heading.textContent;
    f.setAttribute('allow', 'fullscreen; autoplay; gamepad; xr-spatial-tracking');
    f.setAttribute('allowfullscreen', '');
    f.loading = 'eager';
    f.addEventListener('load', function () {
      if (frame === f && generation === serial && notice.textContent !== L[4]) notice.hidden = true;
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
    current = { url: url, opener: opener, options: options || {} };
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
