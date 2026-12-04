/**
 * The two builds shown on the page, in display order. Every renderer iterates this list so the
 * labels, colours and data files stay in one place.
 * `cssVar` names the colour custom property in style.css; `cssClass` tags elements with the region colour.
 */
export const REGIONS = [
  {
    key: 'us',
    label: 'NTSC (US)',
    cssVar: '--region-us',
    cssClass: 'region-us',
    progressFile: 'progress.json',
    namingFile: 'naming.json',
  },
  {
    key: 'eu',
    label: 'PAL (EU)',
    cssVar: '--region-eu',
    cssClass: 'region-eu',
    progressFile: 'progress.eu.json',
    namingFile: 'naming.eu.json',
  },
];

/**
 * Returns the regions whose data is present in a `{us, eu}` map.
 * @param {Object<string, object|null>} byRegion - Data per region key; a missing file is null.
 * @returns {Array<{region: object, data: object}>} Present regions in display order.
 */
export function presentRegions(byRegion) {
  return REGIONS.filter((r) => byRegion[r.key]).map((r) => ({ region: r, data: byRegion[r.key] }));
}

/**
 * Renders the coloured region tag used next to every per-region figure, bar and table header.
 * @param {object} region - Entry from REGIONS.
 * @returns {string} HTML fragment.
 */
export function regionTag(region) {
  return `<span class="region-tag ${region.cssClass}">${region.label}</span>`;
}

/**
 * Reads a region colour from the stylesheet so scripts and CSS share one definition.
 * @param {object} region - Entry from REGIONS.
 * @returns {string} CSS colour value, e.g. '#a6c3df'.
 */
export function regionColor(region) {
  return getComputedStyle(document.documentElement).getPropertyValue(region.cssVar).trim();
}
