/**
 * The two builds shown on the page, in display order. Every renderer iterates this list so the
 * labels, colours and data files stay in one place.
 * `cssVar` names the matched colour custom property in style.css and `nonMatchCssVar` the non-matching one;
 * `cssClass` tags elements with the region colours.
 */
export const REGIONS = [
  {
    key: 'us',
    label: 'NTSC (US)',
    cssVar: '--region-us',
    nonMatchCssVar: '--region-us-nonmatch',
    cssClass: 'region-us',
    progressFile: 'progress.json',
    namingFile: 'naming.json',
    dataFile: 'data.json',
  },
  {
    key: 'eu',
    label: 'PAL (EU)',
    cssVar: '--region-eu',
    nonMatchCssVar: '--region-eu-nonmatch',
    cssClass: 'region-eu',
    progressFile: 'progress.eu.json',
    namingFile: 'naming.eu.json',
    dataFile: 'data.eu.json',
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
 * @param {boolean} [nonMatching=false] - The non-matching colour instead of the matched one.
 * @returns {string} CSS colour value, e.g. '#e0443a'.
 */
export function regionColor(region, nonMatching = false) {
  const cssVar = nonMatching ? region.nonMatchCssVar : region.cssVar;
  return getComputedStyle(document.documentElement).getPropertyValue(cssVar).trim();
}
