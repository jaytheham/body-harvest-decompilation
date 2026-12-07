import { pct, fmt2 } from './utils.js';
import { presentRegions, regionTag, regionColor } from './regions.js';

// The two figures of tools/data_report.py, in display order.
const FIGURES = [
  { key: 'code_reachable', label: 'Code-reachable data', note: 'data outside the segments tagged as pure assets' },
  { key: 'whole_rom', label: 'Whole ROM data', note: 'every byte of the ROM that is not code' },
];

/**
 * Fetches a data coverage JSON file (tools/data_report.py output).
 * Resolves to null when the file is missing or malformed, so the caller leaves that region out.
 * Never rejects: a data failure must not affect the rest of the page.
 * @param {string} url - Path relative to the page, e.g. 'data.json'.
 * @returns {Promise<object|null>} Parsed data coverage, or null.
 */
export async function loadData(url) {
  try {
    const r = await fetch(url + '?t=' + Date.now());
    if (!r.ok) return null;
    const data = await r.json();
    return data && data.segments && data.segments.code_reachable && data.segments.whole_rom ? data : null;
  } catch (e) {
    return null;
  }
}

/**
 * Formats a byte count with a binary unit, e.g. 1.31 MiB.
 * @param {number} n - Bytes.
 * @returns {string} Formatted size.
 */
export function fmtBytes(n) {
  if (n >= 1024 * 1024) return (n / (1024 * 1024)).toFixed(2) + ' MiB';
  if (n >= 1024) return (n / 1024).toFixed(1) + ' KiB';
  return n + ' B';
}

/**
 * Renders a data bar in the region colours: defined in C solid, extracted assets hatched, data in assembly faded,
 * raw bytes empty. Widths are shares of the data bytes (code is not data and is left out).
 * @param {object} region - Entry from REGIONS.
 * @param {object} bytes - Bytes per class (c_data, asset, asm_data, raw, other).
 * @param {number} data - Data bytes, the bar's whole width.
 * @returns {string} HTML fragment.
 */
function dataBar(region, bytes, data) {
  return `
    <div class="seg-bar region-bar ${region.cssClass}">
      <div class="bar-matched" style="width:${pct(bytes.c_data, data)}%"></div>
      <div class="bar-segment-address" style="width:${pct(bytes.asset, data)}%"></div>
      <div class="bar-asm-data" style="width:${pct(bytes.asm_data, data)}%"></div>
    </div>`;
}

/**
 * Renders one region line of a figure or a segment: the bar and the defined share of its data bytes.
 * @param {object} region - Entry from REGIONS.
 * @param {object|undefined} f - Object with bytes, data and defined; undefined when absent from that build.
 * @returns {string} HTML fragment.
 */
function regionLine(region, f) {
  if (!f || !f.data) {
    return `
      <div class="seg-region">
        ${regionTag(region)}<span class="seg-absent">-</span><span class="seg-pct">no data in this build</span>
      </div>`;
  }
  const share = `${fmt2(pct(f.defined, f.data))} defined &middot; ${fmtBytes(f.defined)} / ${fmtBytes(f.data)}`;
  return `
    <div class="seg-region">
      ${regionTag(region)}
      ${dataBar(region, f.bytes, f.data)}
      <span class="seg-pct">${share}</span>
    </div>`;
}

/**
 * Renders the two headline figures, one line per build.
 * @param {Array<{region: object, data: object}>} present - Present regions.
 * @returns {string} HTML fragment.
 */
function renderFigures(present) {
  return FIGURES.map(({ key, label, note }) => `
    <div class="seg-row">
      <div class="seg-header"><span class="seg-name">${label}</span><span class="seg-pct">${note}</span></div>
      ${present.map(({ region, data }) => regionLine(region, data.segments[key])).join('')}
    </div>`).join('');
}

/**
 * Renders one row per top-level segment that holds data, in ROM order of the first build, with a line per build.
 * Pure assets are marked as such.
 * @param {Array<{region: object, data: object}>} present - Present regions.
 * @returns {string} HTML fragment.
 */
function renderSegmentRows(present) {
  const names = [];
  const byName = present.map(({ data }) => new Map(data.segments.segments.map((s) => [s.name, s])));
  present.forEach(({ data }) => data.segments.segments.forEach((s) => {
    if (s.data && !names.includes(s.name)) names.push(s.name);
  }));
  return names.map((name) => {
    const asset = byName.some((m) => m.get(name) && m.get(name).asset);
    return `
      <div class="seg-row">
        <div class="seg-header">
          <span class="seg-name">${name}</span>${asset ? '<span class="seg-pct">asset</span>' : ''}
        </div>
        ${present.map(({ region }, i) => regionLine(region, byName[i].get(name))).join('')}
      </div>`;
  }).join('');
}

// The variable groups of tools/data_coverage/variables.py, in display order.
const VARIABLE_GROUPS = [
  { key: 'all', label: 'All variables' },
  { key: 'defined_in_c', label: 'Defined in C' },
  { key: 'extern_only', label: 'Declared only (defined in a bin, assembly or the linker)' },
  { key: 'symbol_only', label: 'Only in the symbol files (no C declaration)' },
];

/**
 * Renders one region line of a variable group: a bar by bytes (typed solid, scalar faded, raw arrays empty) and the
 * counts, with the unsized variables and where the sizes came from.
 * @param {object} region - Entry from REGIONS.
 * @param {object|undefined} v - Group block from that region's JSON.
 * @returns {string} HTML fragment.
 */
function variableLine(region, v) {
  if (!v || !v.total) {
    return `
      <div class="seg-region">
        ${regionTag(region)}<span class="seg-absent">-</span><span class="seg-pct">none in this build</span>
      </div>`;
  }
  // Declarations cannot size a struct, so without the build's sizes a byte share would hide most typed variables:
  // the bar and the share then go by count instead.
  const byBytes = v.sizes_from === 'build';
  const part = (cls) => (v[cls] ? (byBytes ? v[cls].bytes : v[cls].count) : 0);
  const whole = part('typed') + part('scalar') + part('raw') + part('undeclared');
  const share = byBytes
    ? `${fmt2(pct(v.typed.bytes, whole))} typed by bytes &middot; ${fmtBytes(whole)} sized`
    : `${fmt2(pct(v.typed.count, whole))} typed by count &middot; byte figures need the build's sizes`;
  return `
    <div class="seg-region">
      ${regionTag(region)}
      <div class="seg-bar region-bar ${region.cssClass}">
        <div class="bar-matched" style="width:${pct(part('typed'), whole)}%"></div>
        <div class="bar-asm-data" style="width:${pct(part('scalar'), whole)}%"></div>
      </div>
      <span class="seg-pct">${share}</span>
    </div>
    <div class="naming-split">
      <span>Typed <span class="naming-count">${v.typed.count}</span></span>
      <span>Integer scalars <span class="naming-count">${v.scalar.count}</span></span>
      <span>Integer arrays <span class="naming-count">${v.raw.count}</span></span>
      <span>No C declaration <span class="naming-count">${v.undeclared ? v.undeclared.count : 0}</span></span>
      ${byBytes ? `<span>Unsized <span class="naming-count">${v.unsized}</span></span>` : ''}
    </div>`;
}

/**
 * Renders the variable typing groups, one line per build.
 * @param {Array<{region: object, data: object}>} present - Present regions.
 * @returns {string} HTML fragment, empty when no build has variable figures.
 */
function renderVariables(present) {
  const withVariables = present.filter(({ data }) => data.variables);
  if (!withVariables.length) return '';
  const rows = VARIABLE_GROUPS.map(({ key, label }) => `
    <div class="seg-row">
      <div class="seg-header"><span class="seg-name">${label}</span></div>
      ${withVariables.map(({ region, data }) => variableLine(region, data.variables[key])).join('')}
    </div>`).join('');
  return `
    <div class="panel">
      <h2>Variables</h2>
      ${rows}
      <div class="legend bar-key">
        <span>Bars by bytes (by count when the build's sizes are missing): solid = typed (a struct, typedef, float or
          pointer), faded = a single integer, empty = an array of bare integers (u8, s16, u32, ...) or a name with no C
          declaration. The same globals as the Naming tab. Unsized variables are counted but not in the byte bars.</span>
      </div>
    </div>`;
}

/**
 * Renders the Data panel. Pure: returns HTML, touches no DOM. A region whose data file is missing is left out.
 * @param {Object<string, object|null>} byRegion - Parsed data coverage JSON per region key.
 * @returns {string} HTML fragment for the whole tab.
 */
export function renderData(byRegion) {
  const present = presentRegions(byRegion);
  const meta = present.map(({ region, data }) => {
    const updated = data.generated ? new Date(data.generated).toLocaleString() : 'unknown';
    return `<div>${regionTag(region)} Commit ${data.commit || 'unknown'} &middot; Updated ${updated}</div>`;
  }).join('');
  return `
    <div class="panel naming-section">
      <h2>Data</h2>
      <div class="naming-meta">${meta}</div>
      ${renderFigures(present)}
      <div class="legend bar-key">
        <span>Bars: solid = defined in C, hatched = extracted asset (images, palettes, decoded banks),
          faded = data in assembly, empty = raw bytes. Code is not counted.</span>
      </div>
    </div>
    ${renderVariables(present)}
    <div class="panel">
      <h2>Defined Data Over Time</h2>
      <div class="chart-wrap"><canvas id="dataHistoryChart"></canvas></div>
    </div>
    <div class="panel">
      <h2>By Segment</h2>
      ${renderSegmentRows(present)}
    </div>`;
}

/**
 * Draws the defined-data history: per build, code-reachable as a solid line and the whole ROM as a dashed one,
 * in percent. Call once the Data tab is visible (Chart.js sizes a hidden canvas to zero).
 * @param {Object<string, object|null>} byRegion - Parsed data coverage JSON per region key.
 */
export function initDataHistoryChart(byRegion) {
  const canvas = document.getElementById('dataHistoryChart');
  if (!canvas || typeof Chart === 'undefined') return;
  const present = presentRegions(byRegion).filter(({ data }) => Array.isArray(data.history) && data.history.length);
  const labels = [...new Set(present.flatMap(({ data }) => data.history.map((h) => h.date)))].sort();
  const datasets = present.flatMap(({ region, data }) => {
    const byDate = new Map(data.history.map((h) => [h.date, h]));
    const color = regionColor(region);
    return FIGURES.map(({ key, label }, i) => ({
      label: `${region.label} ${label.toLowerCase()} (${i ? 'dashed' : 'solid'})`,
      data: labels.map((d) => (byDate.has(d) ? byDate.get(d)[key].defined_pct : null)),
      borderColor: color,
      backgroundColor: color,
      borderDash: i ? [5, 4] : [],
      fill: false,
      tension: 0.3,
      pointRadius: i ? 2 : 3,
      pointBackgroundColor: color,
      spanGaps: true,
    }));
  });
  new Chart(canvas.getContext('2d'), {
    type: 'line',
    data: { labels, datasets },
    options: {
      responsive: true,
      maintainAspectRatio: false,
      interaction: { mode: 'index', intersect: false },
      plugins: {
        legend: {
          labels: { color: '#a6c3df', boxWidth: 24, boxHeight: 0, useBorderRadius: false, font: { size: 15 } },
        },
        tooltip: {
          backgroundColor: '#0a0e1a', borderColor: '#1a2a4a', borderWidth: 1,
          titleColor: '#d8e8f8', bodyColor: '#4a6a8a', padding: 10,
          callbacks: { label: (c) => `${c.dataset.label}: ${c.parsed.y.toFixed(2)}%` },
        },
      },
      scales: {
        x: {
          ticks: { color: '#4a6a8a', maxTicksLimit: 8, font: { size: 15 } },
          grid: { color: 'rgba(26,42,74,0.4)' },
          border: { color: '#1a2a4a' },
        },
        y: {
          min: 0,
          max: 100,
          ticks: { color: '#4a6a8a', font: { size: 15 }, callback: (v) => v + '%' },
          grid: { color: 'rgba(26,42,74,0.4)' },
          border: { color: '#1a2a4a' },
        },
      },
    },
  });
}
