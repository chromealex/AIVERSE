// Use the same public index as the packages tab. Keep the built-in card if
// the catalog is offline, stale or fails validation.
(async function () {
  const list = document.querySelector('[data-plugin-index]');
  if (!list) return;
  const cfg = JSON.parse(list.dataset.pluginIndex);
  const text = (translations) => translations?.[cfg.lang] || translations?.en || '';
  function node(tag, css, label) {
    const n = document.createElement(tag);
    if (css) n.className = css;
    if (label) n.textContent = label;
    return n;
  }
  function anchor(css, label, url) {
    const link = node('a', css, label);
    link.href = url;
    return link;
  }
  function card(plugin, names) {
    const repo = plugin.repository;
    if (!/^https:\/\/github\.com\/[\w-]+\/[\w-][\w.-]*$/.test(repo) ||
        !/^[a-z0-9-]+$/.test(plugin.id) || !plugin.title || !text(plugin.summary) ||
        !Array.isArray(plugin.builds) || !Array.isArray(plugin.requires) ||
        plugin.status !== (plugin.builds.length ? 'released' : 'development')) {
      throw Error('Invalid plugin listing');
    }
    const item = node('article', 'cat-card plugin-card');
    item.id = plugin.id;
    if (plugin.preview && /^https:\/\/raw\.githubusercontent\.com\/[\w-]+\/[\w.-]+\/main\/plugins\/[a-z0-9-]+\/preview\.(png|jpe?g|webp)$/.test(plugin.preview)) {
      const preview = anchor('plugin-preview', '', plugin.preview);
      const image = node('img');
      image.alt = plugin.title;
      image.src = plugin.preview;
      preview.append(image);
      item.append(preview);
    } else {
      item.classList.add('plugin-text');
    }
    const body = node('div', 'cat-body');
    const title = node('h2', '', plugin.title);
    // Optional plugin symbol from the plugin's own repository (catalog field `logo`,
    // `logo-dark` for dark backgrounds). Without a valid logo the card stays as before.
    const raw = repo.replace(/^https:\/\/github\.com\//i, 'https://raw.githubusercontent.com/').toLowerCase() + '/';
    const logoOk = (url) => typeof url === 'string' && url.toLowerCase().startsWith(raw) &&
      /^https:\/\/raw\.githubusercontent\.com\/[\w-]+\/[\w.-]+\/[\w.-]+\/(?:[\w-][\w.-]*\/)*[\w-][\w.-]*\.(svg|png)$/.test(url) &&
      !/\/\.{1,2}\//.test(url);
    if (logoOk(plugin.logo)) {
      const head = node('div', 'plugin-title');
      const logo = (url, css) => {
        const image = node('img', 'plugin-logo ' + css);
        image.alt = plugin.title;
        image.width = image.height = 86;
        image.loading = 'lazy';
        image.decoding = 'async';
        image.src = url;
        return image;
      };
      head.append(logo(plugin.logo, 'plugin-logo-light'));
      if (logoOk(plugin['logo-dark'])) {
        head.classList.add('plugin-title-themed');
        head.append(logo(plugin['logo-dark'], 'plugin-logo-dark'));
      }
      head.append(title);
      body.append(head);
    } else {
      body.append(title);
    }
    body.append(node('p', 'cat-summary', text(plugin.summary)));
    if (plugin.requires.length) {
      const deps = node('div', 'cat-meta', cfg.labels.requires);
      for (const id of plugin.requires) {
        if (!names.has(id)) throw Error('Unknown plugin dependency');
        deps.append(anchor('chip', names.get(id), '#' + id));
      }
      body.append(deps);
    }
    if (!plugin.builds.length) body.append(node('span', 'cat-ver', cfg.labels.development));
    for (const b of plugin.builds) {
      const tag = 'v' + b.version;
      if (!/^\d+\.\d+\.\d+$/.test(b.version) || !/^[\w-][\w.-]*\.zip$/.test(b.archive) ||
          !/^[a-f0-9]{64}$/.test(b.sha256) || !Number.isSafeInteger(b.size) || b.size <= 0 ||
          b.url !== repo + '/releases/download/' + tag + '/' + b.archive ||
          b.release !== repo + '/releases/tag/' + tag) throw Error('Invalid plugin release');
      const meta = node('div', 'cat-meta');
      meta.append(node('strong', '', b.platform), node('span', 'cat-ver', tag + ' · ' + (b.size / 1048576).toFixed(1) + ' MB'));
      const actions = node('div', 'cat-actions');
      actions.append(anchor('btn btn-ink', cfg.download + ' ZIP ↓', b.url),
                     anchor('btn btn-line', cfg.labels.release + ' ↗', b.release));
      const details = node('details', 'cat-more');
      details.append(node('summary', '', 'SHA-256'), node('code', '', b.sha256));
      body.append(meta, actions, details);
    }
    if (text(plugin.note)) body.append(node('p', 'cat-summary', text(plugin.note)));
    if (plugin.credit) body.append(node('small', 'cat-ver', plugin.credit));
    body.append(anchor('cat-ver', 'GitHub ↗', repo));
    item.append(body);
    return item;
  }
  try {
    const response = await fetch(cfg.index, {cache: 'no-cache'});
    if (!response.ok) throw Error('Unavailable index');
    const index = await response.json();
    if (index.schema !== 2 || !Array.isArray(index.plugins)) throw Error('Missing plugin index');
    const names = new Map(index.plugins.map(p => [p.id, p.title]));
    if (names.size !== index.plugins.length) throw Error('Duplicate plugin');
    const cards = index.plugins.map(p => card(p, names));
    list.replaceChildren(...(cards.length ? cards : [node('p', 'cat-status', cfg.empty)]));
    list.dataset.source = 'live';
  } catch {
    list.dataset.source = 'fallback';
    list.prepend(node('p', 'cat-status', cfg.labels.offline));
  }
})();
