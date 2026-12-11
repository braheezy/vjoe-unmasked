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
  return functions.filter(f => (!unit || f.unit === unit) && (!inventory || f.in_inventory || status === 'retained_asm')
    && (status === 'all' || (status === 'stubborn' ? f.needs_deeper_work : f.status === status && (status !== 'blocked' || !f.needs_deeper_work)))
    && (!needle || `${f.name} ${f.unit} 0x${f.address.toString(16)}`.toLowerCase().includes(needle)))
    .sort((a, b) => (descending ? b.size - a.size : a.size - b.size) || a.address - b.address);
}

export function filterUnits(units, {search = '', status = 'all', functions = null} = {}) {
  const blockedUnits = functions && new Set(functions.filter(f => f.status === 'blocked' && !f.needs_deeper_work).map(f => f.unit));
  const words = search.toLowerCase().trim().split(/\s+/).filter(Boolean);
  return units.filter(u => words.every(word => u.name.toLowerCase().includes(word))
    && (status === 'all' || status === 'retained_asm' && u.retained_asm_functions > 0 || status === 'stubborn' && u.needs_deeper_work > 0 || status === 'blocked' && (blockedUnits ? blockedUnits.has(u.name) : u.blocked > 0)
      || status === 'ready' && u.ready > 0 || status === 'inventory' && u.inventory_functions > 0
      || status === 'unprepared' && !u.inventory_functions))
    .slice().sort((a,b) => a.name.localeCompare(b.name));
}
