import { pct, fmt } from './utils.js';

// Display order is explicit so absent kinds are skipped and the table never reorders with JSON key order.
const KIND_ORDER = ['functions', 'globals', 'types', 'fields', 'enum_members'];
const KIND_LABELS = {
  functions: 'Functions',
  globals: 'Globals',
  types: 'Types',
  fields: 'Fields',
  enum_members: 'Enum members',
};
const SOURCE_ORDER = ['EXE', 'TRACE', 'GUESS', 'untagged'];
const TIER_ORDER = ['high', 'medium', 'low', 'none'];

/**
 * Fetches a naming coverage JSON file (tools/naming_report.py output).
 * Resolves to null when the file is missing or malformed, so the caller hides the Naming section.
 * Never rejects: a naming failure must not affect the progress page.
 * @param {string} url - Path relative to the page, e.g. 'naming.json'.
 * @returns {Promise<object|null>} Parsed naming data, or null.
 */
export async function loadNaming(url) {
  try {
    const r = await fetch(url + '?t=' + Date.now());
    if (!r.ok) return null;
    const data = await r.json();
    return data && data.kinds && typeof data.kinds === 'object' ? data : null;
  } catch (e) {
    return null;
  }
}

/**
 * Formats a count map as "KEY n · KEY n" in the given key order; missing keys show 0.
 * @param {Object<string, number>|undefined} counts - Count map from the JSON.
 * @param {string[]} order - Keys to show, in display order.
 * @returns {string} HTML fragment.
 */
function countSplit(counts, order) {
  return order
    .map((key) => `${key} <span class="naming-count">${(counts && counts[key]) ?? 0}</span>`)
    .join(' &middot; ');
}

/**
 * Renders one kind row: named / total and the segment-address count, a bar with the named slice followed by a
 * hatched segment-address slice, the game-only figure, and the source and confidence split.
 * @param {string} kind - Kind key, e.g. 'functions'.
 * @param {object} k - Kind block from the JSON.
 * @returns {string} HTML fragment.
 */
function renderKindRow(kind, k) {
  const label = KIND_LABELS[kind] || kind;
  const segmentAddress = k.segment_address ?? 0;
  const namedPct = pct(k.named, k.total);
  const segmentPct = pct(segmentAddress, k.total);
  const game = k.excluding_libultra;
  const gameSplit = game
    ? `<span>Game only ${fmt(pct(game.named, game.total))} ` +
      `<span class="naming-count">${game.named}/${game.total}</span></span>`
    : '';
  return `
    <div class="seg-row">
      <div class="seg-header">
        <span class="seg-name">${label}</span>
        <span class="seg-pct">
          ${fmt(namedPct)} named &middot; ${k.named}/${k.total} &middot; segment address ${segmentAddress}
        </span>
      </div>
      <div class="seg-bar">
        <div class="bar-matched" style="width:${namedPct}%"></div>
        <div class="bar-segment-address" style="width:${segmentPct}%"></div>
      </div>
      <div class="naming-split">
        ${gameSplit}
        <span>Source: ${countSplit(k.by_source, SOURCE_ORDER)}</span>
        <span>Confidence: ${countSplit(k.by_tier, TIER_ORDER)}</span>
      </div>
    </div>`;
}

/**
 * Renders the Naming panel from a naming coverage JSON object. Pure: returns HTML, touches no DOM.
 * @param {object} n - Parsed naming JSON with a `kinds` object.
 * @returns {string} HTML fragment for the whole panel.
 */
export function renderNaming(n) {
  const rows = KIND_ORDER
    .filter((kind) => n.kinds[kind])
    .map((kind) => renderKindRow(kind, n.kinds[kind]))
    .join('');
  const version = (n.version || 'us').toUpperCase();
  const updated = n.generated ? new Date(n.generated).toLocaleString() : 'unknown';
  return `
    <div class="panel naming-section">
      <h2>Naming</h2>
      <div class="naming-meta">
        ${version} build &middot; Commit ${n.commit || 'unknown'} &middot; Updated ${updated}
      </div>
      ${rows}
    </div>`;
}
