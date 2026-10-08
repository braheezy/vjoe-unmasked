// A deterministic, byte-weighted binary treemap. No charting runtime required.
export function treemap(items, x = 0, y = 0, width = 1100, height = 350) {
  const sorted = items.filter(item => Number.isFinite(item.value) && item.value > 0)
    .slice().sort((a, b) => b.value - a.value || String(a.id).localeCompare(String(b.id)));
  const rectangles = [];
  function split(group, left, top, w, h) {
    if (!group.length) return;
    if (group.length === 1) { rectangles.push({...group[0], x: left, y: top, width: w, height: h}); return; }
    const total = group.reduce((sum, item) => sum + item.value, 0);
    let pivot = 1, first = group[0].value;
    while (pivot < group.length - 1 && Math.abs(total / 2 - first - group[pivot].value) < Math.abs(total / 2 - first)) first += group[pivot++].value;
    const fraction = first / total;
    if (w >= h) {
      split(group.slice(0, pivot), left, top, w * fraction, h);
      split(group.slice(pivot), left + w * fraction, top, w * (1 - fraction), h);
    } else {
      split(group.slice(0, pivot), left, top, w, h * fraction);
      split(group.slice(pivot), left, top + h * fraction, w, h * (1 - fraction));
    }
  }
  split(sorted, x, y, width, height);
  return rectangles;
}

export function formatBytes(value) {
  if (value < 1024) return `${value.toLocaleString()} B`;
  return `${(value / 1024).toLocaleString(undefined, {maximumFractionDigits: 1})} KiB`;
}

export function filterFunctions(functions, {unit = '', search = '', status = 'all', inventory = true, descending = true}) {
  const needle = search.toLowerCase().trim();
  return functions.filter(f => (!unit || f.unit === unit) && (!inventory || f.in_inventory)
    && (status === 'all' || f.status === status)
    && (!needle || `${f.name} ${f.unit} 0x${f.address.toString(16)}`.toLowerCase().includes(needle)))
    .sort((a, b) => (descending ? b.size - a.size : a.size - b.size) || a.address - b.address);
}
