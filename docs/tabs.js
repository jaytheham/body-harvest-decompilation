/**
 * Dependency-free accessible tabs (WAI-ARIA tabs pattern) with the active tab kept in the URL hash.
 *
 * Markup: a `[role=tablist]` of `<button role="tab" data-tab="name" aria-controls="panel-id">` and
 * one `[role=tabpanel]` per tab. The hash is the tab name (`#overview`); an unknown or hidden
 * tab falls back to the first visible one. Left/Right move between tabs and activate them, Home/End
 * jump to the first/last tab; Enter and Space work through the native button click.
 *
 * @param {HTMLElement} tablist - The `[role=tablist]` element.
 * @param {function(string): void} onActivate - Called with the tab name every time a tab is shown.
 */
export function initTabs(tablist, onActivate) {
  const visibleTabs = () => [...tablist.querySelectorAll('[role="tab"]')].filter((t) => !t.hidden);
  const panelOf = (tab) => document.getElementById(tab.getAttribute('aria-controls'));

  function show(tab, focus) {
    for (const t of tablist.querySelectorAll('[role="tab"]')) {
      const selected = t === tab;
      t.setAttribute('aria-selected', String(selected));
      t.tabIndex = selected ? 0 : -1;
      panelOf(t).hidden = !selected;
    }
    if (focus) tab.focus();
    onActivate(tab.dataset.tab);
  }

  function showFromHash() {
    const name = decodeURIComponent(location.hash.slice(1));
    const tabs = visibleTabs();
    const tab = tabs.find((t) => t.dataset.tab === name) || tabs[0];
    if (`#${tab.dataset.tab}` !== location.hash) {
      history.replaceState(null, '', `#${tab.dataset.tab}`);
    }
    show(tab, false);
  }

  function select(tab) {
    // Setting the hash adds a history entry; the hashchange listener then shows the tab.
    if (`#${tab.dataset.tab}` === location.hash) show(tab, false);
    else location.hash = tab.dataset.tab;
  }

  tablist.addEventListener('click', (e) => {
    const tab = e.target.closest('[role="tab"]');
    if (tab) select(tab);
  });

  tablist.addEventListener('keydown', (e) => {
    const tabs = visibleTabs();
    const i = tabs.indexOf(document.activeElement);
    if (i < 0) return;
    const next = {
      ArrowRight: tabs[(i + 1) % tabs.length],
      ArrowLeft: tabs[(i - 1 + tabs.length) % tabs.length],
      Home: tabs[0],
      End: tabs[tabs.length - 1],
    }[e.key];
    if (!next) return;
    e.preventDefault();
    next.focus();
    select(next);
  });

  window.addEventListener('hashchange', showFromHash);
  showFromHash();
}
