(() => {
  const scene = document.querySelector('.atrium');
  const header = document.querySelector('.top');
  if (header) {
    const measure = () => scene.style.setProperty('--nav-height', header.offsetHeight + 'px');
    measure();
    if ('ResizeObserver' in window) new ResizeObserver(measure).observe(header);
  }
  const video = scene.querySelector('video');
  const toggle = scene.querySelector('button');
  const reduced = matchMedia('(prefers-reduced-motion: reduce)');
  let requested = !reduced.matches && !navigator.connection?.saveData;
  let visible = true;
  function sync() {
    if (!requested || !visible || document.hidden) return video.pause();
    if (!video.src) video.src = video.dataset.src;
    video.play().catch(render);
  }
  function render() {
    toggle.textContent = video.paused ? '▶' : 'Ⅱ';
    toggle.setAttribute('aria-label', video.paused ? toggle.dataset.play : toggle.dataset.pause);
  }
  toggle.onclick = () => { requested = video.paused; sync(); };
  video.onplay = video.onpause = render;
  video.onerror = () => { toggle.hidden = true; };
  document.addEventListener('visibilitychange', sync);
  reduced.addEventListener('change', () => { requested = !reduced.matches; sync(); });
  new IntersectionObserver(([entry]) => { visible = entry.isIntersecting; sync(); }).observe(scene);
})();
