import { pct, fmt, fmt2 } from './utils.js';
import { presentRegions, regionTag } from './regions.js';

/**
 * Renders a progress bar in the region colours: matched, then non-matching in its own colour, the rest empty.
 * @param {object} region - Entry from REGIONS.
 * @param {number} matched - Matched count.
 * @param {number} nonMatching - Non-matching count (0 for bars without that state).
 * @param {number} total - Total count.
 * @param {string} cls - Bar container class, e.g. 'progress-bar' or 'seg-bar'.
 * @returns {string} HTML fragment.
 */
export function regionBar(region, matched, nonMatching, total, cls) {
  return `
    <div class="${cls} region-bar ${region.cssClass}">
      <div class="bar-matched" style="width:${pct(matched, total)}%"></div>
      <div class="bar-nonmatch" style="width:${pct(nonMatching, total)}%"></div>
    </div>`;
}

/**
 * Renders one hero card with a figure per present region.
 * @param {string} cls - Card modifier class.
 * @param {string} label - Card title.
 * @param {Array<{region: object, data: object}>} present - Present regions.
 * @param {function(object): string} value - Main figure from `overall`.
 * @param {function(object): string} sub - Small caption from `overall`.
 * @returns {string} HTML fragment.
 */
function heroCard(cls, label, present, value, sub) {
  const figures = present.map(({ region, data }) => `
    <div class="stat-figure">
      ${regionTag(region)}
      <div class="value">${value(data.overall)}</div>
      <div class="sub">${sub(data.overall)}</div>
    </div>`).join('');
  return `
    <div class="stat-card ${cls}">
      <div class="label">${label}</div>
      <div class="stat-figures">${figures}</div>
    </div>`;
}

/**
 * Renders the headline figures (matched, decompiled, non-matching, ASM) for both regions.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {string} HTML fragment.
 */
export function renderHero(byRegion) {
  const present = presentRegions(byRegion);
  return `
    <div class="hero">
      ${heroCard('matched', 'Matched', present, (o) => fmt2(o.matched_pct),
        (o) => `${o.matched.toLocaleString()} / ${o.total_functions.toLocaleString()} functions`)}
      ${heroCard('decomp', 'Decompiled', present, (o) => fmt2(o.decompiled_pct),
        (o) => `${(o.matched + o.non_matching).toLocaleString()} functions have C source`)}
      ${heroCard('nonmatch', 'Non-Matching', present, (o) => o.non_matching.toLocaleString(),
        () => 'Decompiled but not byte-perfect')}
      ${heroCard('asm', 'ASM Stubs', present, (o) => o.asm_stubs.toLocaleString(), () => 'Still in assembly')}
    </div>`;
}

/**
 * Renders the key explaining the region colours and the matched / non-matching / empty parts of every bar.
 * @param {Object<string, object|null>} byRegion - Data per region key; only present regions are listed.
 * @returns {string} HTML fragment.
 */
export function renderBarKey(byRegion) {
  return `
    <div class="legend bar-key">
      ${presentRegions(byRegion).map(({ region }) => regionTag(region)).join('')}
      <span>Bars: matched in the build's colour, then non-matching (NTSC orange, PAL green), empty = ASM</span>
    </div>`;
}

/**
 * Renders the overall progress section with one bar per present region.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {string} HTML fragment.
 */
export function renderOverallBar(byRegion) {
  const rows = presentRegions(byRegion).map(({ region, data }) => {
    const o = data.overall;
    return `
      <div class="region-row">
        <div class="seg-header">
          ${regionTag(region)}
          <span class="seg-pct">Matched ${fmt2(o.matched_pct)} &middot;
            Non-Matching ${fmt2(pct(o.non_matching, o.total_functions))} &middot;
            ASM ${fmt2(pct(o.asm_stubs, o.total_functions))}</span>
        </div>
        ${regionBar(region, o.matched, o.non_matching, o.total_functions, 'progress-bar')}
      </div>`;
  }).join('');
  return `
    <div class="progress-section">
      <h2>Overall Progress</h2>
      ${rows}
      ${renderBarKey(byRegion)}
    </div>`;
}

/**
 * Renders the segment bars: one entry per segment found in either build, one bar per region.
 * A segment absent from a build shows a hyphen for that region.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {string} HTML fragment.
 */
export function renderSegments(byRegion) {
  const present = presentRegions(byRegion);
  const keys = [...new Set(present.flatMap(({ data }) => Object.keys(data.segments)))];
  const rows = keys.map((key) => {
    const name = present.map(({ data }) => data.segments[key]).find(Boolean).display_name;
    const lines = present.map(({ region, data }) => {
      const seg = data.segments[key];
      if (!seg) {
        return `
          <div class="seg-region">
            ${regionTag(region)}<span class="seg-absent">-</span><span class="seg-pct">not in this build</span>
          </div>`;
      }
      return `
        <div class="seg-region">
          ${regionTag(region)}
          ${regionBar(region, seg.matched, seg.non_matching, seg.total, 'seg-bar')}
          <span class="seg-pct">${fmt(seg.matched_pct)} &middot; ${seg.matched}/${seg.total}</span>
        </div>`;
    }).join('');
    return `
      <div class="seg-row">
        <div class="seg-header"><span class="seg-name">${name}</span></div>
        ${lines}
      </div>`;
  }).join('');
  return `<div class="panel"><h2>By Segment</h2>${rows}</div>`;
}

/**
 * Renders the history chart panel; the chart itself is drawn by charts.js.
 * @returns {string} HTML fragment.
 */
export function renderChartPanel() {
  return `
    <div class="panel">
      <h2>Progress Over Time</h2>
      <div class="chart-wrap"><canvas id="historyChart"></canvas></div>
    </div>`;
}

/**
 * Escapes text for use inside HTML element content.
 * @param {string} text - Raw text.
 * @returns {string} Escaped text.
 */
function escapeHtml(text) {
  return String(text).replace(/[&<>"']/g, (ch) => ({
    '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;',
  }[ch]));
}

const CONTRIBUTOR_COUNTS = ['files', 'matched', 'non_matching', 'asm_stubs'];

/**
 * Merges the contributor lists of every present build into one list: one entry per name with the
 * counts added up across builds, sorted by matched functions (most first), then by name.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {Array<object>} Merged contributor entries.
 */
export function mergeContributors(byRegion) {
  const byName = new Map();
  for (const { data } of presentRegions(byRegion)) {
    for (const c of data.contributors || []) {
      const entry = byName.get(c.name) || { name: c.name, files: 0, matched: 0, non_matching: 0, asm_stubs: 0 };
      for (const key of CONTRIBUTOR_COUNTS) entry[key] += Number(c[key]) || 0;
      byName.set(c.name, entry);
    }
  }
  return [...byName.values()].sort((a, b) => b.matched - a.matched || a.name.localeCompare(b.name));
}

/**
 * Renders the contributors panel: one card per person, counts combined across both builds.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {string} HTML fragment, empty when there are no contributors.
 */
export function renderContributors(byRegion) {
  const contributors = mergeContributors(byRegion);
  if (!contributors.length) return '';
  return `
    <h2 class="section-title">Contributors (NTSC and PAL combined)</h2>
    <div class="contrib-grid">
      ${contributors.map(c => `
        <div class="contrib-card">
          <div class="contrib-name">${escapeHtml(c.name)}</div>
          <div class="contrib-stat">Files touched: <span>${c.files}</span></div>
          <div class="contrib-stat">Matched functions: <span>${c.matched}</span></div>
          <div class="contrib-stat">Non-matching: <span>${c.non_matching}</span></div>
          <div class="contrib-stat">ASM remaining: <span>${c.asm_stubs}</span></div>
        </div>`).join('')}
    </div>`;
}
