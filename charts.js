import { presentRegions, regionColor } from './regions.js';

function firstDefined(obj, keys) {
  for (const k of keys) {
    if (obj[k] !== undefined && obj[k] !== null) return obj[k];
  }
  return undefined;
}

function toNumber(value) {
  const n = Number(value);
  return Number.isFinite(n) ? n : null;
}

function normalizeHistory(history) {
  if (!history) return [];

  const rows = Array.isArray(history)
    ? history
    : (typeof history === 'object' ? Object.values(history) : []);

  return rows
    .map((row) => {
      const date = firstDefined(row, ['date', 'week_start', 'week', 'commit_date']);
      const matched = toNumber(firstDefined(row, ['matched', 'matched_functions', 'matched_count']));
      const nonMatching = toNumber(firstDefined(row, ['non_matching', 'nonmatch', 'nonMatching', 'non_matching_count']));

      if (!date || matched === null || nonMatching === null) return null;
      return { date: String(date), matched, non_matching: nonMatching };
    })
    .filter(Boolean)
    .sort((a, b) => a.date.localeCompare(b.date));
}

function showHistoryEmptyState(message) {
  const canvas = document.getElementById('historyChart');
  if (!canvas) return;

  const wrap = canvas.parentElement;
  if (!wrap) return;

  wrap.innerHTML = `<div class="empty-history">${message}</div>`;
}

/**
 * Draws the history chart: per region, matched functions as a solid line and non-matching functions
 * as a dashed line, both in the region colour. Dates are the union of both histories; a region has no
 * point before its first entry, so the PAL lines start where its history starts. Call it while the
 * canvas is visible (Chart.js sizes a canvas inside a hidden panel to zero).
 * @param {Object<string, object|null>} byRegion - Progress data per region key.
 */
export function initHistoryChart(byRegion) {
  const series = presentRegions(byRegion)
    .map(({ region, data }) => ({ region, history: normalizeHistory(data.history) }))
    .filter(({ history }) => history.length);
  if (!series.length) {
    showHistoryEmptyState('No history data available yet.');
    return;
  }

  if (typeof Chart === 'undefined') {
    showHistoryEmptyState('Chart library failed to load.');
    return;
  }

  const canvas = document.getElementById('historyChart');
  if (!canvas) return;
  const ctx = canvas.getContext('2d');

  const labels = [...new Set(series.flatMap(({ history }) => history.map(h => h.date)))].sort();
  const datasets = series.flatMap(({ region, history }) => {
    const byDate = new Map(history.map(h => [h.date, h]));
    const line = (field, label, dashed) => {
      const color = regionColor(region, dashed);
      return {
        label: `${region.label} ${label}`,
        data: labels.map(d => (byDate.has(d) ? byDate.get(d)[field] : null)),
        borderColor: color,
        backgroundColor: color,
        borderDash: dashed ? [5, 4] : [],
        fill: false,
        tension: 0.3,
        pointRadius: dashed ? 2 : 3,
        pointBackgroundColor: color,
        spanGaps: true,
      };
    };
    return [line('matched', 'matched (solid)', false), line('non_matching', 'non-matching (dashed)', true)];
  });

  new Chart(ctx, {
    type: 'line',
    data: { labels, datasets },
    options: {
      responsive: true,
      maintainAspectRatio: false,
      interaction: { mode: 'index', intersect: false },
      plugins: {
        // Line-style swatches so the legend shows the solid and dashed strokes themselves.
        legend: {
          labels: { color: '#a6c3df', boxWidth: 24, boxHeight: 0, useBorderRadius: false, font: { size: 15 } },
        },
        tooltip: {
          backgroundColor: '#0a0e1a',
          borderColor: '#1a2a4a',
          borderWidth: 1,
          titleColor: '#d8e8f8',
          bodyColor: '#4a6a8a',
          padding: 10,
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
          ticks: { color: '#4a6a8a', font: { size: 15 } },
          grid: { color: 'rgba(26,42,74,0.4)' },
          border: { color: '#1a2a4a' },
        },
      },
    },
  });
}
