import { pct, fmt } from './utils.js';
import { presentRegions, regionTag } from './regions.js';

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
 * Resolves to null when the file is missing or malformed, so the caller leaves that region out.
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
 * Renders one region line of a kind: named / total and the segment-address count, a bar in the
 * region colour with the named slice followed by a hatched segment-address slice, the game-only
 * figure, and the source and confidence split. A kind absent from that build shows a hyphen.
 * @param {object} region - Entry from REGIONS.
 * @param {object|undefined} k - Kind block from that region's JSON.
 * @returns {string} HTML fragment.
 */
function renderKindRegion(region, k) {
  if (!k) {
    return `
      <div class="seg-region">
        ${regionTag(region)}<span class="seg-absent">-</span><span class="seg-pct">not in this build</span>
      </div>`;
  }
  const segmentAddress = k.segment_address ?? 0;
  const namedPct = pct(k.named, k.total);
  const segmentPct = pct(segmentAddress, k.total);
  const game = k.excluding_libultra;
  const gameSplit = game
    ? `<span>Game only ${fmt(pct(game.named, game.total))} ` +
      `<span class="naming-count">${game.named}/${game.total}</span></span>`
    : '';
  return `
    <div class="seg-region">
      ${regionTag(region)}
      <div class="seg-bar region-bar ${region.cssClass}">
        <div class="bar-matched" style="width:${namedPct}%"></div>
        <div class="bar-segment-address" style="width:${segmentPct}%"></div>
      </div>
      <span class="seg-pct">
        ${fmt(namedPct)} named &middot; ${k.named}/${k.total} &middot; segment address ${segmentAddress}
      </span>
    </div>
    <div class="naming-split">
      ${gameSplit}
      <span>Source: ${countSplit(k.by_source, SOURCE_ORDER)}</span>
      <span>Confidence: ${countSplit(k.by_tier, TIER_ORDER)}</span>
    </div>`;
}

/**
 * Renders the Naming panel with both builds side by side for every kind. Pure: returns HTML,
 * touches no DOM. A region whose naming file is missing is left out.
 * @param {Object<string, object|null>} byRegion - Parsed naming JSON per region key.
 * @returns {string} HTML fragment for the whole panel.
 */
export function renderNaming(byRegion) {
  const present = presentRegions(byRegion);
  const rows = KIND_ORDER
    .filter((kind) => present.some(({ data }) => data.kinds[kind]))
    .map((kind) => `
      <div class="seg-row">
        <div class="seg-header"><span class="seg-name">${KIND_LABELS[kind] || kind}</span></div>
        ${present.map(({ region, data }) => renderKindRegion(region, data.kinds[kind])).join('')}
      </div>`)
    .join('');
  const meta = present.map(({ region, data }) => {
    const updated = data.generated ? new Date(data.generated).toLocaleString() : 'unknown';
    return `<div>${regionTag(region)} Commit ${data.commit || 'unknown'} &middot; Updated ${updated}</div>`;
  }).join('');
  return `
    <div class="panel naming-section">
      <h2>Naming</h2>
      <div class="naming-meta">${meta}</div>
      ${rows}
      <div class="legend bar-key">
        <span>Bars: solid = named, hatched = segment-address placeholder (D_xxxxxx), empty = unnamed</span>
      </div>
    </div>`;
}
