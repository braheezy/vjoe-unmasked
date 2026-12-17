import {renderHistory} from './history.js';
import {treemap, filterFunctions, formatBytes} from './layout.js';
import {createObservatory} from './observatory.js';

const $ = id => document.getElementById(id);
const count = n => n.toLocaleString('en-US');
const percent = n => (100 * n).toFixed(2) + '%';
const escape = s => s.replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;');

function dashboard(rows, history) {
  const groups = new Map();
  for (const f of rows) {
    if (!groups.has(f.unit)) groups.set(f.unit, {
      name:f.unit, code_bytes:0, registered_bytes:0, named:0, functions:[],
    });
    const unit = groups.get(f.unit);
    unit.functions.push(f);
    unit.code_bytes += f.size;
    if (f.status === 'integrated') unit.registered_bytes += f.size;
    if (f.named) unit.named++;
  }
  const units = [...groups.values()].sort((a,b) => a.name.localeCompare(b.name));
  for (const u of units) $('unit').add(new Option(u.name, u.name));
  const named = rows.filter(f => f.named).length;
  const compiled = rows.filter(f => f.status === 'integrated').length;
  $('total').textContent = count(rows.length);
  $('named').textContent = count(named);
  $('remaining').textContent = percent(named / rows.length) + ' named · ' + count(rows.length - named) + ' still use addresses';
  $('compiled').textContent = count(compiled);
  $('retained').textContent = count(rows.length - compiled);
  for (const section of document.querySelectorAll('main > section')) section.hidden = false;
  const bytes = units.reduce((sum,u) => sum + u.registered_bytes,0);
  $('coverage').textContent = percent(bytes / history.code_bytes);
  $('coverage-meter').style.width = $('coverage').textContent;
  $('byte-count').textContent = formatBytes(bytes) + ' / ' + formatBytes(history.code_bytes);
  $('matched').textContent = count(compiled);
  $('asm-count').textContent = count(rows.length - compiled);
  $('asm-size').textContent = formatBytes(units.reduce((sum,u) => sum + u.code_bytes - u.registered_bytes,0)) + ' intentionally retained';
  $('units-total').textContent = count(units.length);
  $('units-named').textContent = units.filter(u => u.named).length + ' with named functions';
  $('unnamed').textContent = count(rows.length - named);
  renderHistory(history.points);
  const galaxy = createObservatory($('observatory-canvas'), {
    motionButton:$('motion'), expandButton:$('expand'), openRun:()=>{},
  });
  galaxy.setStale(false);
  galaxy.update({ready:true, units, runs:[], progress:named / rows.length});

  const byAddress = new Map(rows.map(f => [f.address, f]));
  let request = 0;
  async function inspect(f) {
    const token = ++request;
    $('code-title').textContent = f.name;
    $('code-info').textContent = f.unit + ' · 0x' + f.address.toString(16).toUpperCase() + ' · ' + formatBytes(f.size);
    $('code-link').hidden = true;
    $('code').textContent = 'Loading source…';
    $('code-dialog').showModal();
    $('code').scrollTop = $('code').scrollLeft = 0;
    if (f.status === 'retained_asm') {
      $('code').textContent = 'Retained assembly. Generate the listing locally with task vm-build.';
      return;
    }
    try {
      const response = await fetch('./source/' + f.unit.split('/').map(encodeURIComponent).join('/') + '.json');
      if (!response.ok) throw Error(response.status);
      const entry = (await response.json())[f.name];
      if (token !== request) return;
      $('code').textContent = entry.code;
      $('code-link').textContent = entry.path + ':' + entry.line + ' ↗';
      $('code-link').href = 'https://github.com/braheezy/vjoe-unmasked/blob/main/' + entry.path + '#L' + entry.line;
      $('code-link').hidden = false;
    } catch {
      if (token === request) $('code').textContent = 'Source unavailable. Reload the page and try again.';
    }
  }
  $('rows').onclick = event => {
    const button = event.target.closest('[data-address]');
    if (button) inspect(byAddress.get(Number(button.dataset.address)));
  };

  let page = 0, descending = true;
  const limit = 15;
  function table() {
    const names = $('names').value;
    const matches = filterFunctions(rows, {
      unit:$('unit').value, search:$('search').value, status:$('status').value,
      inventory:false, descending,
    }).filter(f => !names || f.named === (names === 'named'));
    const start = page * limit;
    $('scope').textContent = $('unit').value || 'All units';
    $('rows').innerHTML = matches.slice(start, start + limit).map(f => {
      const name = escape(f.name);
      return `<tr><td><button class="function-name" data-address="${f.address}">${f.named ? '<strong>'+name+'</strong>' : name}</button>
        <div class="unit-name">${escape(f.unit)} · 0x${f.address.toString(16).toUpperCase()}</div></td>
        <td><span class="badge ${f.status}">${f.status === 'integrated' ? 'Compiled' : 'Retained ASM'}</span></td>
        <td>${formatBytes(f.size)}</td></tr>`;
    }).join('') || '<tr><td colspan="3" class="empty">No functions match these filters.</td></tr>';
    $('range').textContent = matches.length ? `${count(start+1)}–${count(Math.min(start+limit,matches.length))} of ${count(matches.length)}` : '0 functions';
    $('prev').disabled = !page;
    $('next').disabled = start + limit >= matches.length;
  }
  function resetPage() { page = 0; table(); }
  for (const id of ['names','status','search']) $(id).oninput = resetPage;
  $('sort').onclick = () => {
    descending = !descending;
    $('sort').textContent = descending ? 'Size ↓' : 'Size ↑';
    resetPage();
  };
  $('prev').onclick = () => { page--; table(); };
  $('next').onclick = () => { page++; table(); };

  function view(id) {
    for (const tab of document.querySelectorAll('[data-view]')) {
      const active = tab.dataset.view === id;
      tab.setAttribute('aria-pressed', active);
      $(tab.dataset.view).hidden = !active;
    }
  }
  for (const tab of document.querySelectorAll('[data-view]')) tab.onclick = () => view(tab.dataset.view);
  function listUnits() {
    const search = $('unit-filter').value.trim().toLowerCase();
    $('unit-list').innerHTML = units.map((u,i) => u.name.toLowerCase().includes(search)
      ? `<tr><td><button class="function-name" data-index="${i}">${escape(u.name)}</button></td>
        <td>${u.named} / ${u.functions.length}</td><td>${percent(u.registered_bytes/u.code_bytes)}</td></tr>`
      : '').join('') || '<tr><td colspan="3" class="empty">No units match.</td></tr>';
  }
  $('unit-filter').oninput = listUnits;
  listUnits();
  $('unit-list').onclick = event => {
    const button = event.target.closest('[data-index]');
    if (button) select(units[button.dataset.index].name);
  };
  $('browse').onclick = () => {
    view('units');
    $('unit-filter').value = $('map-search').value;
    listUnits();
    $('unit-filter').focus();
  };
  $('reset-map').onclick = () => {
    $('map-search').value = $('search').value = $('names').value = '';
    $('status').value = 'all';
    select('');
  };
  $('map-search').oninput = draw;
  $('map-mode').onchange = draw;
  const map = $('treemap');
  const namingLegend = $('legend').innerHTML;
  function draw() {
    const unit = groups.get($('unit').value);
    const source = $('map-mode').value === 'source';
    $('legend').innerHTML = source
      ? '<span><i class="integrated"></i>Compiled</span><span><i class="retained_asm"></i>Retained ASM</span>Area shows code size. Green width shows the compiled share of function bytes.'
      : namingLegend;
    $('home').hidden = Boolean(!unit);
    $('map-search').hidden = Boolean(unit);
    const search = $('map-search').value.trim().toLowerCase();
    const items = unit ? unit.functions.map(f => {
      const compiled = f.status === 'integrated';
      return {id:f.name, value:f.size, ratio:Number(source ? compiled : f.named), address:f.address,
        detail:source ? (compiled ? 'Compiled':'Retained ASM') : (f.named ? 'Named':'Address only')};
    }) : units.filter(u => u.name.toLowerCase().includes(search)).map(u => ({
      id:u.name, value:u.code_bytes, ratio:source ? u.registered_bytes/u.code_bytes : u.named/u.functions.length,
      detail:source ? percent(u.registered_bytes/u.code_bytes) : u.named+'/'+u.functions.length+' named',
    }));
    $('caption').textContent = unit
      ? `${unit.named} of ${unit.functions.length} named · ${percent(unit.registered_bytes/unit.code_bytes)} compiled · Select a function to inspect its source.`
      : items.length ? `${items.length} units · Select a unit to explore its functions.` : 'No units match. Try another name.';
    map.style.display = items.length ? '' : 'none';
    if (!items.length) return;
    const width = Math.max(280, map.clientWidth);
    const height = width < 700 ? 460 : 480;
    map.setAttribute('viewBox', `0 0 ${width} ${height}`);
    map.style.aspectRatio = width + '/' + height;
    const cells = treemap(items, 0, 0, width, height);
    map.innerHTML = cells.map(({x,y,width:w,height:h,id,detail,value,ratio},i) => {
      const chars = Math.floor((w-14)/7);
      const label = id.length > chars ? id.slice(0,chars-1)+'…' : id;
      return `<g transform="translate(${x} ${y})" class="map-cell" role="button" tabindex="0" data-cell="${i}">
        <title>${escape(id)} · ${detail} · ${formatBytes(value)}</title>
        <rect width="${w}" height="${h}" fill="${source?'#718cb8':'#303d4d'}"/>
        ${ratio ? `<rect width="${w*ratio}" height="${h}" fill="#28694f"/>` : ''}
        ${chars>5 && h>23 ? `<text x="7" y="16">${escape(label)}</text>` : ''}
        ${chars>=detail.length && h>42 ? `<text class="cell-sub" x="7" y="33">${detail}</text>` : ''}
      </g>`;
    }).join('');
    map.onclick = event => {
      const cell = event.target.closest('[data-cell]');
      if (!cell) return;
      const item = cells[cell.dataset.cell];
      if (!unit) return select(item.id);
      inspect(byAddress.get(item.address));
    };
  }
  function select(name) {
    view('inventory');
    $('choose-run-unit').textContent = name || 'All supported units';
    $('unit').value = name;
    $('search').value = '';
    draw();
    resetPage();
  }
  map.onkeydown = e => {
    if (['Enter',' '].includes(e.key)) { e.preventDefault(); map.onclick(e); }
  };
  $('unit').onchange = () => select($('unit').value);
  $('home').onclick = () => select('');
  window.addEventListener('resize', draw);
  select('');
  $('loading').hidden = true;
}

try {
  const data = await Promise.all(['functions','history'].map(async file => {
    const response = await fetch('./' + file + '.json');
    if (!response.ok) throw Error(response.status);
    return response.json();
  }));
  dashboard(...data);
} catch (error) {
  $('loading').textContent = 'Could not load the function inventory. Reload to try again.';
  console.error(error);
}
