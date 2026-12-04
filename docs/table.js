import { pct, fmt } from './utils.js';
import { presentRegions, regionTag } from './regions.js';

// Interpolate red(0%) -> orange(50%) -> green(100%) for matched % badge
function pctColor(p) {
  const t = Math.max(0, Math.min(100, p)) / 100;
  let r, g, b;
  if (t < 0.5) {
    // red #cc1500 -> orange #d06010
    const s = t * 2;
    r = Math.round(0xcc + (0xd0 - 0xcc) * s);
    g = Math.round(0x15 + (0x60 - 0x15) * s);
    b = Math.round(0x00 + (0x10 - 0x00) * s);
  } else {
    // orange #d06010 -> green #28a828
    const s = (t - 0.5) * 2;
    r = Math.round(0xd0 + (0x28 - 0xd0) * s);
    g = Math.round(0x60 + (0xa8 - 0x60) * s);
    b = Math.round(0x10 + (0x28 - 0x10) * s);
  }
  const hex = `#${r.toString(16).padStart(2,'0')}${g.toString(16).padStart(2,'0')}${b.toString(16).padStart(2,'0')}`;
  return `color:${hex};background:${hex}22;border:1px solid ${hex}55`;
}

// Per-region figures offered as sort keys; each becomes one option per present region.
const REGION_SORT_KEYS = [
  ['matched_pct', 'matched %'],
  ['matched', 'matched count'],
  ['non_matching', 'not matched count'],
  ['asm_stubs', 'ASM remaining'],
  ['total', 'total functions'],
];

/**
 * Normalises a file path so the same source file matches across builds:
 * the US file lists `src\core\x.c`, the EU file lists `core/x.c`.
 * @param {string} path - Path as written in a progress file.
 * @returns {string} Path with forward slashes and no leading `src/`.
 */
function normalizePath(path) {
  return path.replace(/\\/g, '/').replace(/^src\//, '');
}

/**
 * Joins the files of every present region into one row per source file.
 * A file listed in a build only with zero functions still counts as present in that build.
 * @param {Array<{region: object, data: object}>} present - Present regions.
 * @returns {Array<{path: string, segment: string, contributor: string, byRegion: Object<string, object>}>} Rows.
 */
function joinFiles(present) {
  const rows = new Map();
  for (const { region, data } of present) {
    for (const f of data.files) {
      const path = normalizePath(f.path);
      if (!rows.has(path)) rows.set(path, { path, segment: f.segment, contributor: '', byRegion: {} });
      const row = rows.get(path);
      row.byRegion[region.key] = f;
      if (!row.contributor && f.contributor) row.contributor = f.contributor;
    }
  }
  return [...rows.values()];
}

/**
 * Renders the Files section shell (controls and an empty table body) for every present region.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 * @returns {string} HTML fragment.
 */
export function renderFilesTable(byRegion) {
  const present = presentRegions(byRegion);
  const segments = [...new Set(present.flatMap(({ data }) => data.files.map(f => f.segment)))].sort();
  const segmentOptions = segments.map(s => `<option value="${s}">${s}</option>`).join('');
  const sortOptions = present.map(({ region }) => `
    <optgroup label="${region.label}">
      ${REGION_SORT_KEYS.map(([key, text]) =>
        `<option value="${region.key}:${key}">Sort: ${region.label} ${text}</option>`).join('')}
    </optgroup>`).join('');
  const groupHeads = present.map(({ region }) => `<th colspan="2" class="group-head">${regionTag(region)}</th>`).join('');
  const subHeads = present.map(() => '<th>Matched</th><th>Total</th>').join('');
  return `
    <div class="table-section">
      <h2>Files</h2>
      <div class="table-controls">
        <input type="text" id="fileSearch" placeholder="Search files..." style="width:200px" aria-label="Search files">
        <select id="segFilter" aria-label="Segment"><option value="">All segments</option>${segmentOptions}</select>
        <select id="sortCol" aria-label="Sort order">
          <option value="path" selected>Sort: Name</option>
          ${sortOptions}
        </select>
      </div>
      <div class="table-wrap">
        <table id="filesTable">
          <thead>
            <tr><th rowspan="2">File</th><th rowspan="2">Segment</th>${groupHeads}<th rowspan="2">Contributor</th></tr>
            <tr>${subHeads}</tr>
          </thead>
          <tbody id="filesBody"></tbody>
        </table>
      </div>
    </div>`;
}

/**
 * Renders the two cells of one region for a row, or hyphens when the file is not in that build.
 * @param {object} region - Entry from REGIONS.
 * @param {object|undefined} f - File entry of that region.
 * @returns {string} HTML fragment.
 */
function regionCells(region, f) {
  if (!f) return '<td class="absent">-</td><td class="absent">-</td>';
  return `
    <td class="num">${f.matched} <span class="badge" style="${pctColor(f.matched_pct)}">${fmt(f.matched_pct)}</span>
      <div class="mini-bar region-bar ${region.cssClass}">
        <div class="bar-matched" style="width:${pct(f.matched, f.total)}%"></div>
        <div class="bar-nonmatch" style="width:${pct(f.non_matching, f.total)}%"></div>
      </div>
    </td>
    <td class="num">${f.total}</td>`;
}

/**
 * Wires the search, segment filter and sort controls and renders the rows.
 * Rows where every build lists zero functions are hidden; files absent from the sorted build sort last.
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 */
export function initFilesTable(byRegion) {
  const present = presentRegions(byRegion);
  const files = joinFiles(present);

  function renderRows() {
    const search = document.getElementById('fileSearch').value.toLowerCase();
    const segF = document.getElementById('segFilter').value;
    const sortValue = document.getElementById('sortCol').value;
    const [sortRegion, sortKey] = sortValue.includes(':') ? sortValue.split(':') : [null, sortValue];

    const rows = files
      .filter(f =>
        (!search || f.path.toLowerCase().includes(search) || f.contributor.toLowerCase().includes(search)) &&
        (!segF || f.segment === segF) &&
        Object.values(f.byRegion).some(rf => rf.total > 0)
      )
      .sort((a, b) => {
        if (!sortRegion) return a.path.localeCompare(b.path);
        const ar = a.byRegion[sortRegion], br = b.byRegion[sortRegion];
        if (!ar || !br) return (ar ? 0 : 1) - (br ? 0 : 1) || a.path.localeCompare(b.path);
        return (br[sortKey] ?? 0) - (ar[sortKey] ?? 0) || a.path.localeCompare(b.path);
      });

    document.getElementById('filesBody').innerHTML = rows.map(f => `<tr>
        <td><code>${f.path}</code></td>
        <td><span style="color:var(--text-muted)">${f.segment}</span></td>
        ${present.map(({ region }) => regionCells(region, f.byRegion[region.key])).join('')}
        <td>${f.contributor || '<span style="color:var(--text-muted)">-</span>'}</td>
      </tr>`).join('');
  }

  renderRows();
  document.getElementById('fileSearch').addEventListener('input', renderRows);
  document.getElementById('segFilter').addEventListener('change', renderRows);
  document.getElementById('sortCol').addEventListener('change', renderRows);
}
