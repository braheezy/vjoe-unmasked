const $ = id => document.getElementById(id);
const count = n => n.toLocaleString('en-US');
const date = day => new Date(day + 'T00:00:00Z').toLocaleDateString('en-US', {
  month:'short', day:'numeric', year:'numeric', timeZone:'UTC',
});
const link = p => 'https://github.com/braheezy/vjoe-unmasked/commit/' + p.commit;

export function renderHistory(points) {
  const plot = $('plot');
  const times = points.map(p => Date.parse(p.date));
  const span = times.at(-1) - times[0] || 1;
  let index = points.length - 1;
  plot.setAttribute('tabindex', '0');
  plot.setAttribute('role', 'slider');
  plot.setAttribute('aria-valuemin', '1');
  plot.setAttribute('aria-valuemax', points.length);
  $('history-list').innerHTML = points.slice().reverse().map(p =>
    `<tr><td><a class="text-button" href="${link(p)}">${date(p.date)} ↗</a></td>
      <td>${count(p.registered_bytes)}</td><td>${count(p.compiled)}</td><td>${count(p.named)}</td></tr>`
  ).join('');

  function draw() {
    const metric = $('metric').value;
    const label = $('metric').selectedOptions[0].textContent.toLowerCase();
    const width = plot.clientWidth;
    const left = width < 600 ? 46 : 64, right = width - 22, bottom = 178;
    const values = points.map(p => p[metric]);
    const max = Math.max(1, ...values);
    const x = i => left + (times[i] - times[0]) / span * (right - left);
    const y = i => bottom - values[i] / max * 156;
    const ticks = width < 600 ? 3 : 6;
    plot.setAttribute('viewBox', `0 0 ${width} 218`);
    const path = points.map((_,i) => `${x(i)},${y(i)}`).join(' ');
    plot.innerHTML = `
      <defs><linearGradient id="area" x2="0" y2="1">
        <stop stop-color="#ffcc31" stop-opacity=".32"/><stop offset="1" stop-color="#ffcc31" stop-opacity=".02"/>
      </linearGradient></defs>
      ${[0,1,2,3,4].map(i => {
        const v = Math.round(max*i/4), h = bottom-i*39;
        const tick = v.toLocaleString('en-US',{notation:'compact', maximumFractionDigits:2});
        return `<path stroke="#494252" d="M${left} ${h}H${right}"/><text x="${left-7}" y="${h+4}" text-anchor="end">${tick}</text>`;
      }).join('')}
      ${Array.from({length:ticks}, (_,i) => {
        const f = i/(ticks-1);
        const day = new Date(times[0]+span*f).toISOString().slice(0,10);
        return `<text x="${left+(right-left)*f}" y="204" text-anchor="${i===ticks-1?'end':i?'middle':'start'}">${date(day).split(',')[0]}</text>`;
      }).join('')}
      <polygon fill="url(#area)" points="${left},${bottom} ${path} ${x(points.length-1)},${bottom}"/>
      <polyline fill="none" stroke="#ffcc31" stroke-width="3" stroke-linejoin="round" points="${path}"/>
      ${points.map((_,i)=>`<circle cx="${x(i)}" cy="${y(i)}" r="3" fill="#ffcc31"/>`).join('')}
      <line id="cursor" y1="10" y2="${bottom}" stroke="#fff2ce" stroke-dasharray="3 4"/>
      <circle id="sample" r="6" fill="#e12929" stroke="#fff2ce" stroke-width="2"/>`;
    function show(i) {
      index = Math.max(0, Math.min(i, points.length - 1));
      const p = points[index], value = count(values[index]) + ' ' + label;
      const delta = values[index] - values[Math.max(0,index-1)];
      $('value').textContent = value;
      $('change').textContent = index ? (delta >= 0 ? '+' : '') + count(delta) + ' since ' + date(points[index-1].date) : 'First snapshot';
      $('revision').textContent = date(p.date) + ' ↗';
      $('revision').href = link(p);
      plot.setAttribute('aria-valuenow', index+1);
      plot.setAttribute('aria-valuetext', date(p.date) + ', ' + value);
      $('cursor').setAttribute('x1', x(index));
      $('cursor').setAttribute('x2', x(index));
      $('sample').setAttribute('cx', x(index));
      $('sample').setAttribute('cy', y(index));
    }
    plot.onpointerdown = plot.onpointermove = event => {
      const px = event.clientX - plot.getBoundingClientRect().left;
      show(points.reduce((best,_,i) => Math.abs(px-x(i)) < Math.abs(px-x(best)) ? i : best, 0));
    };
    plot.onkeydown = e => {
      const keys = {Home:0, End:points.length-1, ArrowLeft:index-1, ArrowRight:index+1, ArrowUp:index+1, ArrowDown:index-1};
      if (Object.hasOwn(keys,e.key)) { e.preventDefault(); show(keys[e.key]); }
    };
    show(index);
  }
  $('metric').onchange = draw;
  new ResizeObserver(draw).observe(plot);
  draw();
}
