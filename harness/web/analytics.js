// Saved receipts only: no model calls, inferred clocks, or subscription pricing.
const escape = value => String(value ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const count = value => value == null ? '—' : Number(value).toLocaleString();
const duration = seconds => seconds == null ? '—' : seconds < 60 ? `${Math.round(seconds)}s` : seconds < 3600 ? `${(seconds / 60).toFixed(1)}m` : `${(seconds / 3600).toFixed(1)}h`;
const median = values => {const v = values.filter(Number.isFinite).sort((a,b) => a-b); return v.length ? (v[Math.floor((v.length-1)/2)] + v[Math.floor(v.length/2)]) / 2 : null;};
const percent = (a,b) => a == null || !b ? '—' : `${(a / b * 100).toFixed(0)}%`;
const date = value => value ? new Date(value).toLocaleString(undefined, {month:'short',day:'numeric',hour:'2-digit',minute:'2-digit'}) : '—';
const card = (label, value, note) => `<article><span>${escape(label)}</span><strong>${escape(value)}</strong><small>${escape(note)}</small></article>`;
const table = (head, rows) => `<div class="table-scroll"><table><thead><tr>${head.map(h => `<th scope="col">${escape(h)}</th>`).join('')}</tr></thead><tbody>${rows.length ? rows.join('') : `<tr><td colspan="${head.length}" class="empty">No saved records for this selection.</td></tr>`}</tbody></table></div>`;

export function createInsights(container, {request, openFunction}) {
  let data = null, loaded = 0, busy = false, page = 0, visiblePoints = [];
  let measure = 'function', logScales = true;
  container.innerHTML = `<div class="insights-heading"><div><h3>Where the time goes</h3><p class="muted">Wall-clock history from saved attempts and sessions.</p></div><button class="button quiet small" id="insights-refresh">Update history</button></div>
    <div class="filters insights-filters"><label>Work type<select id="insights-kind"><option value="matching">Function matching</option><option value="factory">Factory batches</option><option value="focused">Dedicated sessions</option><option value="region">Region research</option><option value="donor">Dolphin SDK reuse</option></select></label><label class="search">Unit or function<input type="search" id="insights-search" placeholder="Filter history…"></label><label id="insights-origin-label">Attempt origin<select id="insights-origin"><option value="all">All origins</option><option value="factory">Factory</option><option value="dedicated">Dedicated</option><option value="unrecorded">Not recorded (older)</option><option value="submission">User submission</option></select></label></div>
    <p id="insights-status" class="insights-note muted" role="status">Open this view to load history.</p><div id="insights-content"></div>`;
  const $ = id => container.querySelector(`#${id}`);
  const content = $('insights-content');
  const matches = item => `${item.unit || ''}/${item.function || ''}`.toLowerCase().includes($('insights-search').value.trim().toLowerCase());

  function matching() {
    const origin = $('insights-origin').value;
    const attempts = data.attempts.filter(a => matches(a) && (origin === 'all' || a.kind === origin));
    const timed = attempts.filter(a => a.elapsed_seconds != null);
    const successful = timed.filter(a => a.matched);
    const groups = new Map();
    for (const a of attempts) {
      const key = `${a.unit}/${a.function}`;
      if (!groups.has(key)) groups.set(key, {...a, attempts:0, timed:0, seconds:0, shared:0, matched:false, output_tokens:0, token_samples:0});
      const g = groups.get(key);
      g.attempts++;
      g.matched ||= a.matched;
      g.shared += a.shared_session ? 1 : 0;
      if (a.elapsed_seconds != null) {g.seconds += a.elapsed_seconds; g.timed++;}
      if (a.usage?.output_tokens != null) {g.output_tokens += a.usage.output_tokens; g.token_samples++;}
    }
    const functions = [...groups.values()].sort((a,b) => b.seconds-a.seconds);
    const missing = attempts.filter(a => a.elapsed_seconds == null && !a.shared_session).length;
    const shared = attempts.filter(a => a.shared_session).length;
    content.innerHTML = `<div class="insights-stats">${card('Median matched attempt', duration(median(successful.map(a => a.elapsed_seconds))), `${successful.length} timed attempts reporting an exact match`)}${card('Timed attempts', `${count(timed.length)} / ${count(attempts.length)}`, `${missing} missing clocks · ${shared} share a group clock`)}${card('Recorded matching time', duration(timed.reduce((n,a) => n+a.elapsed_seconds,0)), 'Sum across attempts; concurrent work overlaps')}</div>
      <div class="insights-chart-heading"><h3>Function size vs. time</h3><label>Measure<select id="insights-measure"><option value="function">Total recorded time per function</option><option value="attempt">Individual timed attempts</option></select></label><label class="checkbox"><input type="checkbox" id="insights-log" checked> Log scales</label></div><div id="insights-chart"></div>
      <p class="insights-note muted">Function totals sum recorded matching attempts, including failed attempts and provider waits. They exclude review, integration and unallocated group time. Partial histories are lower bounds, not time-to-completion. Select a point or function to inspect its attempts.</p>
      <h3 class="insights-subheading">Functions by recorded matching time</h3><div id="insights-function-table"></div><div class="pagination"><span id="insights-page"></span><div><button class="button quiet small" id="insights-prev" aria-label="Previous history page">←</button><button class="button quiet small" id="insights-next" aria-label="Next history page">→</button></div></div>
      <p class="insights-note muted">Output tokens cover only receipts that recorded usage. They do not measure subscription percentage or monetary cost. “In C” is current project state; a reported match still needs review and integration.</p>`;
    function draw() {
      const perAttempt = $('insights-measure').value === 'attempt';
      visiblePoints = perAttempt ? timed.filter(a => a.size > 0).map(a => ({...a, seconds:a.elapsed_seconds, complete:true, label:`attempt ${a.attempt} · ${a.kind}`}))
        : functions.filter(g => g.timed && g.size > 0).map(g => ({...g, complete:g.timed === g.attempts, label:`${g.timed}/${g.attempts} attempts timed`}));
      const points = visiblePoints;
      if (!points.length) { $('insights-chart').innerHTML = '<p class="empty">No individual timings with a known size.</p>'; return; }
      const log = $('insights-log').checked, scale = n => log ? Math.log2(1+n) : n;
      const maxX = Math.max(...points.map(p => p.size)), maxY = Math.max(...points.map(p => p.seconds),1);
      const x = n => 70 + scale(n) / scale(maxX) * 660, y = n => 300 - scale(n) / scale(maxY) * 255;
      const ticks = (max, choices) => log ? [0, ...choices.filter(n => n < max), max] : [0,max*.25,max*.5,max*.75,max];
      const xs = ticks(maxX,[16,64,256,1024,4096]), ys = ticks(maxY,[10,60,300,1800,7200]);
      $('insights-chart').innerHTML = `<svg viewBox="0 0 770 355" class="insights-scatter" role="group" aria-label="Scatter plot of function size in bytes and recorded matching time">
        ${ys.map(n => `<line x1="70" x2="730" y1="${y(n)}" y2="${y(n)}"/><text x="60" y="${y(n)+4}" text-anchor="end">${escape(duration(n))}</text>`).join('')}
        ${xs.map(n => `<text x="${x(n)}" y="323" text-anchor="middle">${count(Math.round(n))}</text>`).join('')}
        <text x="400" y="347" text-anchor="middle">Original function size (bytes)${log ? ' · logarithmic axes' : ''}</text>
        <text x="70" y="22">Recorded matching time</text>
        ${points.map((p,i) => {const label=`${p.unit}/${p.function} · ${count(p.size)} B · ${duration(p.seconds)} · ${p.label}${p.complete ? '' : ' · partial timing'}`; return `<circle cx="${x(p.size)}" cy="${y(p.seconds)}" r="4.5" class="${p.current_status === 'integrated' ? 'done' : 'unfinished'} ${p.complete ? '' : 'partial'}" tabindex="0" role="button" data-insight-point="${i}" aria-label="${escape(label)}"><title>${escape(label)}</title></circle>`;}).join('')}</svg><p class="insights-note muted">Green: currently in C · Amber: unfinished · Hollow: incomplete timing history · ${points.length} points</p>`;
    }
    function renderPage() {
      page = Math.min(page, Math.max(0, Math.ceil(functions.length/15)-1));
      $('insights-function-table').innerHTML = table(['Function / unit','Size','Recorded time','Timed / attempts','Current state','Output tokens'], functions.slice(page*15,page*15+15).map(g => `<tr><td><button class="text-button insights-function" data-insight-unit="${escape(g.unit)}" data-insight-function="${escape(g.function)}">${escape(g.function)}</button><small class="unit-name">${escape(g.unit)}</small></td><td>${count(g.size)} B</td><td>${g.timed ? duration(g.seconds) + (g.timed < g.attempts ? ' +' : '') : g.shared ? 'Shared clock' : '—'}</td><td>${g.timed} / ${g.attempts}</td><td>${escape(g.current_status === 'integrated' ? 'In C' : g.current_status)}</td><td title="${g.token_samples} of ${g.attempts} receipts have output token usage">${g.token_samples ? count(g.output_tokens) : '—'}</td></tr>`));
      $('insights-page').textContent = `${count(functions.length)} functions · page ${page+1} of ${Math.max(1,Math.ceil(functions.length/15))} · + indicates partial timing`;
      $('insights-prev').disabled = page === 0;
      $('insights-next').disabled = (page+1)*15 >= functions.length;
    }
    $('insights-measure').value = measure; $('insights-log').checked = logScales;
    $('insights-measure').onchange = () => {measure = $('insights-measure').value; draw();};
    $('insights-log').onchange = () => {logScales = $('insights-log').checked; draw();};
    $('insights-prev').onclick = () => {page--; renderPage();};
    $('insights-next').onclick = () => {page++; renderPage();};
    draw(); renderPage();
  }

  function phaseDetails(run) {
    const phases = Object.entries(run.timings_seconds || {}).filter(([,v]) => Number.isFinite(v));
    if (!phases.length) return '';
    return `<details><summary>Phase timings</summary>${phases.map(([k,v]) => `<small>${escape(k.replaceAll('_',' '))}: ${duration(v)}</small>`).join('')}</details>`;
  }

  function sessions(kind) {
    const rows = data.runs.filter(r => r.kind === kind && matches(r));
    const finished = rows.filter(r => r.wall_seconds != null);
    const header = r => `<td><time>${escape(date(r.started_at || r.created_at))}</time><small class="unit-name">${escape(r.unit || 'All supported units')}${r.function ? `<br>${escape(r.function)}` : ''}</small><small title="${escape(r.id)}">${escape(r.status)} · ${escape(r.final_check || 'No final receipt')}</small></td>`;
    if (kind === 'region') {
      const admitted = rows.reduce((n,r) => n+(r.new_functions || 0),0);
      content.innerHTML = `<div class="insights-stats">${card('Median research session', duration(median(finished.map(r => r.wall_seconds))), `${finished.length} sessions with both timestamps`)}${card('Factory functions added', count(admitted), 'From completed promotion receipts')}${card('Research sessions', count(rows.length), 'Research, review, checks and integration wait included')}</div>` + table(['Region / session','Proposed scope','Wall time','Functions added','New units','Output tokens'], rows.map(r => `<tr>${header(r)}<td>${r.scope_bytes == null ? '—' : count(r.scope_bytes)+' B'}</td><td>${duration(r.wall_seconds)}${phaseDetails(r)}</td><td>${count(r.new_functions)}</td><td title="${escape(r.new_units.join(', '))}">${r.new_units.length}</td><td>${count(r.usage?.output_tokens)}</td></tr>`)) + '<p class="insights-note muted">Scope size comes from saved proposed ranges, where present. Functions added means admitted to the factory, not decompiled. Output tokens cover the researcher receipt, not every review/tool step.</p>';
    } else if (kind === 'donor') {
      content.innerHTML = `<div class="insights-stats">${card('Median SDK session', duration(median(finished.map(r => r.wall_seconds))), `${finished.length} sessions with both timestamps`)}${card('Verified imports', count(rows.reduce((n,r) => n+(r.imported || 0),0)), 'Reviewed and integrated exact matches')}${card('SDK sessions', count(rows.length), 'Scan and adaptation outcomes below')}</div><p class="insights-note muted">Scan exactness and import conversion answer different questions. Candidate lists overlap between sessions; rates below apply to each session, not the entire SDK. Unselected or deferred candidates are not disproven matches.</p>` + table(['SDK session','Wall time','Scan exact / candidates','Shortlisted','Verified imports','Import conversion'], rows.map(r => `<tr>${header(r)}<td>${duration(r.wall_seconds)}${phaseDetails(r)}</td><td>${count(r.exact_candidates)} / ${count(r.candidates)}<small>${percent(r.exact_candidates,r.candidates)} exact before adaptation</small></td><td>${count(r.selected)}</td><td>${count(r.imported)}</td><td>${percent(r.imported,r.selected)}<small>${r.mode === 'scan' ? 'Scan only' : 'Imported / shortlisted'}</small></td></tr>`)) + '<p class="insights-note muted">Every integrated import must pass exact byte checks and the full DOL check. “Exact before adaptation” is the compiler scan’s result; relocation-pattern candidates still require verification. Wall time includes scanning, adaptation, review, verification and coordinator waits.</p>';
    } else {
      const total = finished.reduce((n,r) => n+r.wall_seconds,0);
      const integrated = finished.reduce((n,r) => n+(r.integrated || 0),0);
      content.innerHTML = `<div class="insights-stats">${card('Median session', duration(median(finished.map(r => r.wall_seconds))), `${finished.length} sessions with both timestamps`)}${card('Integrated / run hour', total ? (integrated*3600/total).toFixed(1) : '—', 'Includes failed runs; session clocks may overlap')}${card('Sessions', count(rows.length), 'All saved history, including older dashboard runs')}</div>` + table(['Session','Wall time','Queue wait','Workers / scope','Attempts','Integrated','Matching / review / integration'], rows.map(r => `<tr>${header(r)}<td>${duration(r.wall_seconds)}${phaseDetails(r)}</td><td>${duration(r.queue_seconds)}</td><td>${kind === 'factory' ? count(r.workers) : escape(r.scope)}</td><td>${count(r.dispatched)}</td><td>${count(r.integrated)}</td><td>${duration(r.pipeline.worker_seconds)} / ${duration(r.pipeline.review_seconds)} / ${duration(r.pipeline.integration_seconds)}</td></tr>`)) + '<p class="insights-note muted">Wall time runs from admission to completion, including setup, verification and any cooldowns. Queue wait is separate. Stage times are summed across concurrent jobs and cannot be added to get wall time. Phase clocks distinguish agent execution, lock waits, checkout, cleanup and checks; lock-held totals include their nested phases. Dedicated group sessions keep one shared clock; it is not divided among functions. Missing completion timestamps remain blank.</p>';
    }
  }

  function render() {
    if (!data) return;
    const kind = $('insights-kind').value;
    $('insights-origin-label').hidden = kind !== 'matching';
    $('insights-status').textContent = `Saved history · ${date(data.generated_at)} · ${count(data.coverage.attempts)} attempts, ${count(data.coverage.timed_attempts)} individually timed, ${count(data.coverage.shared_passes)} shared passes${data.coverage.unreadable_receipts ? ` · ${data.coverage.unreadable_receipts} unreadable receipts omitted` : ''}`;
    if (kind === 'matching') matching(); else sessions(kind);
  }
  async function refresh(force=false) {
    if (busy || (!force && Date.now()-loaded < 60000)) return;
    busy = true; $('insights-refresh').disabled = true;
    $('insights-status').textContent = 'Reading saved history from the VM…';
    try {data = await request('/api/analytics'); loaded = Date.now(); render();}
    catch (error) {$('insights-status').textContent = `Could not load history: ${error.message}`; loaded = Date.now();}
    finally {busy = false; $('insights-refresh').disabled = false;}
  }
  $('insights-refresh').onclick = () => refresh(true);
  for (const id of ['insights-kind','insights-origin','insights-search']) $(id).addEventListener(id.endsWith('search') ? 'input' : 'change', () => {page=0; render();});
  function activate(event) {
    const point = event.target.closest('[data-insight-point]');
    const button = event.target.closest('[data-insight-function]');
    if (point) {const p=visiblePoints[Number(point.dataset.insightPoint)]; if (p) openFunction(p.unit,p.function);}
    else if (button) openFunction(button.dataset.insightUnit,button.dataset.insightFunction);
  }
  content.addEventListener('click', activate);
  content.addEventListener('keydown', event => {if (event.target.matches('[data-insight-point]') && ['Enter',' '].includes(event.key)) {event.preventDefault(); activate(event);}});
  return {refresh};
}
