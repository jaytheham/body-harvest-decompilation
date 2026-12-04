import {
  renderNotes, fillNotes, renderHero, renderOverallBar, renderSegments, renderChartPanel, renderContributors,
} from './render.js';
import { renderFilesTable, initFilesTable } from './table.js';
import { initHistoryChart } from './charts.js';
import { loadNaming, renderNaming } from './naming.js';
import { REGIONS, presentRegions, regionTag } from './regions.js';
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
 * Renders the Overview tab: notes, headline figures, overall bars, history chart and segments.
 * @param {Object<string, object|null>} progress - Progress data per region key.
 * @returns {string} HTML fragment.
 */
function renderOverview(progress) {
  return missingNotice(progress, 'progressFile') +
    renderNotes(progress) +
    renderHero(progress) +
    renderOverallBar(progress) +
    `<div class="grid-2">${renderChartPanel()}${renderSegments(progress)}</div>`;
}

/**
 * Renders the Files tab: the joined files table and the contributor cards of each build.
 * @param {Object<string, object|null>} progress - Progress data per region key.
 * @returns {string} HTML fragment.
 */
function renderFiles(progress) {
  const contributors = presentRegions(progress)
    .filter(({ data }) => data.contributors && data.contributors.length)
    .map(({ region, data }) => `
      <h2 class="section-title">Contributors ${regionTag(region)}</h2>
      ${renderContributors(data.contributors)}`)
    .join('');
  return missingNotice(progress, 'progressFile') + renderFilesTable(progress) + contributors;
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
  // All four files load in parallel; every loader resolves to null on failure instead of rejecting.
  const results = await Promise.all(REGIONS.flatMap((r) => [loadProgress(r.progressFile), loadNaming(r.namingFile)]));
  const progress = {};
  const naming = {};
  REGIONS.forEach((r, i) => {
    progress[r.key] = results[i * 2];
    naming[r.key] = results[i * 2 + 1];
  });

  const hasProgress = presentRegions(progress).length > 0;
  const hasNaming = presentRegions(naming).length > 0;
  const progressError = '<div class="error">Failed to load ' +
    REGIONS.map((r) => r.progressFile).join(' and ') + '.</div>';

  const overview = document.getElementById('panel-overview');
  const files = document.getElementById('panel-files');
  overview.innerHTML = hasProgress ? renderOverview(progress) : progressError;
  files.innerHTML = hasProgress ? renderFiles(progress) : progressError;
  if (hasProgress) {
    fillNotes(overview, progress);
    initFilesTable(progress);
    renderFooter(progress);
  }

  if (hasNaming) document.getElementById('panel-naming').innerHTML = renderNaming(naming);
  else document.getElementById('tab-naming').hidden = true;

  document.getElementById('loading').remove();

  // The chart is drawn the first time Overview is visible: Chart.js sizes a hidden canvas to zero.
  let chartDrawn = !hasProgress;
  initTabs(document.querySelector('[role="tablist"]'), (name) => {
    if (name === 'overview' && !chartDrawn) {
      chartDrawn = true;
      initHistoryChart(progress);
    }
  });
}

load();
