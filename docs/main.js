import { renderHero, renderOverallBar, renderSegments, renderChartPanel, renderContributors } from './render.js';
import { initHistoryChart } from './charts.js';
import { loadNaming, renderNaming } from './naming.js';
import { loadData, renderData, initDataHistoryChart } from './data.js';
import { REGIONS, presentRegions } from './regions.js';
import { initTabs } from './tabs.js';

/**
 * Fetches a progress JSON file. Never rejects: a missing or malformed file resolves to null so only
 * the parts of the page that depend on it are left out.
 * @param {string} url - Path relative to the page, e.g. 'progress.json'.
 * @returns {Promise<object|null>} Parsed progress data, or null.
 */
async function loadProgress(url) {
  try {
    const r = await fetch(url + '?t=' + Date.now());
    if (!r.ok) return null;
    const data = await r.json();
    return data && data.overall && data.segments && Array.isArray(data.files) ? data : null;
  } catch (e) {
    return null;
  }
}

/**
 * Lists the files of the given kind that could not be loaded, for a short notice in a panel.
 * @param {Object<string, object|null>} byRegion - Data per region key.
 * @param {string} fileKey - 'progressFile' or 'namingFile'.
 * @returns {string} HTML fragment, empty when every file loaded.
 */
function missingNotice(byRegion, fileKey) {
  const missing = REGIONS.filter((r) => !byRegion[r.key]);
  if (!missing.length) return '';
  const list = missing.map((r) => `${r.label} (${r[fileKey]})`).join(', ');
  return `<div class="load-warning">Data not available: ${list}.</div>`;
}

/**
 * Renders the Overview tab: headline figures, overall bars, history chart, segments and the
 * contributors of both builds combined.
 * @param {Object<string, object|null>} progress - Progress data per region key.
 * @returns {string} HTML fragment.
 */
function renderOverview(progress) {
  return missingNotice(progress, 'progressFile') +
    renderHero(progress) +
    renderOverallBar(progress) +
    `<div class="grid-2">${renderChartPanel()}${renderSegments(progress)}</div>` +
    renderContributors(progress);
}

/**
 * Writes the footer: update time, commit and function total of each loaded build.
 * @param {Object<string, object|null>} progress - Progress data per region key.
 */
function renderFooter(progress) {
  const parts = presentRegions(progress).map(({ region, data }) => {
    const updated = data.generated ? new Date(data.generated).toLocaleString() : 'unknown';
    return `${region.label}: Updated ${updated} · Commit ${data.commit || 'unknown'} · ` +
      `${data.overall.total_functions.toLocaleString()} functions tracked`;
  });
  document.getElementById('footer').textContent = parts.join('  |  ');
}

async function load() {
  // Every file loads in parallel; every loader resolves to null on failure instead of rejecting.
  const results = await Promise.all(REGIONS.flatMap((r) => [
    loadProgress(r.progressFile), loadNaming(r.namingFile), loadData(r.dataFile),
  ]));
  const progress = {};
  const naming = {};
  const dataCoverage = {};
  REGIONS.forEach((r, i) => {
    progress[r.key] = results[i * 3];
    naming[r.key] = results[i * 3 + 1];
    dataCoverage[r.key] = results[i * 3 + 2];
  });

  const hasProgress = presentRegions(progress).length > 0;
  const hasNaming = presentRegions(naming).length > 0;
  const hasData = presentRegions(dataCoverage).length > 0;
  const progressError = '<div class="error">Failed to load ' +
    REGIONS.map((r) => r.progressFile).join(' and ') + '.</div>';

  document.getElementById('panel-overview').innerHTML = hasProgress ? renderOverview(progress) : progressError;
  if (hasProgress) renderFooter(progress);

  if (hasNaming) document.getElementById('panel-naming').innerHTML = renderNaming(naming);
  else document.getElementById('tab-naming').hidden = true;

  if (hasData) document.getElementById('panel-data').innerHTML = renderData(dataCoverage);
  else document.getElementById('tab-data').hidden = true;

  document.getElementById('loading').remove();

  // Each chart is drawn the first time its tab is visible: Chart.js sizes a hidden canvas to zero.
  let chartDrawn = !hasProgress;
  let dataChartDrawn = !hasData;
  initTabs(document.querySelector('[role="tablist"]'), (name) => {
    if (name === 'overview' && !chartDrawn) {
      chartDrawn = true;
      initHistoryChart(progress);
    }
    if (name === 'data' && !dataChartDrawn) {
      dataChartDrawn = true;
      initDataHistoryChart(dataCoverage);
    }
  });
}

load();
