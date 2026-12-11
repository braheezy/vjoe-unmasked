const n = value => Number.isFinite(Number(value)) ? Math.max(0, Number(value)) : 0;
const escape = value => String(value).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const minutesPerFunction = value => n(value) > 0 ? 1 / n(value) : null;
const pace = value => minutesPerFunction(value)?.toFixed(2) ?? '—';
const percent = value => value == null ? '—' : `${n(value).toFixed(0)}%`;
const clock = value => new Date(value * 1000).toLocaleTimeString([], {hour:'2-digit',minute:'2-digit'});

export function createFactoryHealth({element, request, getState}) {
  const $ = id => element.querySelector(`#${id}`);
  let data = null, hours = '1', busy = false, updated = 0, error = '';
  function render() {
    const window = data?.windows?.[hours];
    const stale = updated && Date.now()-updated > 90000;
    element.classList.toggle('is-stale', Boolean(error || stale));
    if (!window) {
      $('pulse-status').textContent = error ? `History unavailable · ${error}. Retrying automatically.` : 'Loading factory history independently of live status…';
      return;
    }
    $('pulse-rate').textContent = pace(window.per_minute);
    $('pulse-comparison').textContent = `${n(window.integrated)} integrated · previous ${hours}h: ${pace(window.previous_per_minute)} min/function`;
    $('pulse-infra').textContent = percent(window.infrastructure_percent);
    $('pulse-unmatched').textContent = percent(window.unmatched_percent);
    $('pulse-infra-count').textContent = `${n(window.infrastructure)} / ${n(window.attempts)} attempts`;
    $('pulse-unmatched-count').textContent = `${n(window.unmatched)} / ${n(window.attempts)} attempts`;
    $('pulse-infra').classList.toggle('has-errors', n(window.infrastructure)>0);
    $('pulse-unmatched').classList.toggle('has-unmatched', n(window.unmatched)>0);
    const bins = window.bins || [];
    const maxMinutes = Math.max(0, ...bins.map(b => minutesPerFunction(b.per_minute) ?? 0)) || 1;
    const peakRate = Math.max(0, ...bins.map(b => n(b.per_minute)));
    $('pulse-chart').innerHTML = bins.map(bin => {
      const minutes = minutesPerFunction(bin.per_minute);
      const title = `${clock(bin.start)}–${clock(bin.end)}: ${n(bin.integrated)} verified (${minutes == null ? 'no completed functions' : `${pace(bin.per_minute)} min/function`}); ${n(bin.infrastructure)} infrastructure failures, ${n(bin.unmatched)} unmatched / ${n(bin.attempts)} attempts`;
      return `<div class="pulse-bin" title="${escape(title)}"><div class="pulse-bar-space"><span class="pulse-bar" style="height:${(minutes ?? 0)/maxMinutes*100}%;${minutes == null ? 'visibility:hidden' : ''}"></span></div><div class="pulse-outcomes"><i style="width:${bin.attempts ? n(bin.infrastructure)/n(bin.attempts)*100 : 0}%"></i><b style="width:${bin.attempts ? n(bin.unmatched)/n(bin.attempts)*100 : 0}%"></b></div></div>`;
    }).join('');
    $('pulse-chart').setAttribute('aria-label', `Last ${hours} hours: ${n(window.integrated)} verified functions, ${window.integrated ? `${pace(window.per_minute)} minutes per function` : 'no completed functions'}; ${n(window.infrastructure)} worker infrastructure failures and ${n(window.unmatched)} unmatched out of ${n(window.attempts)} attempts. Green bars show minutes per function; lower is faster. Empty bins have no completed functions. Lower red and amber strips show worker outcomes.`);
    $('pulse-range').textContent = bins.length ? `${clock(bins[0].start)} → ${clock(bins.at(-1).end)} · fastest ${pace(peakRate)} min/function` : '';
    let size = window.median_size == null ? '' : ` · median target ${Math.round(window.median_size)} B`;
    if (window.median_size != null && window.previous_median_size > 0) {
      const change = (window.median_size/window.previous_median_size-1)*100;
      size += ` (${change>=0?'+':''}${change.toFixed(0)}% vs previous window)`;
    }
    const active = (getState()?.runs || []).some(r=>['running','starting'].includes(r.status));
    const message = !window.attempts ? 'No completed worker attempts in this window'
      : window.infrastructure_percent >= 25 ? 'Infrastructure is interrupting attempts'
      : window.unmatched_percent >= 50 ? 'Most worker attempts are unfinished · inspect codegen, research and time limits'
      : `${window.attempts} completed worker attempts`;
    $('pulse-status').textContent = error ? `Last known rates · ${error}. Retrying automatically.`
      : `${stale?'History is stale · ':''}${message}${size} · ${n(data.pending_verification)} awaiting verification${active?'':' · factory idle'} · updated ${new Date(data.generated_at).toLocaleTimeString([], {hour:'2-digit',minute:'2-digit'})}`;
    $('pulse-clock-note').textContent = window.estimated_attempt_times
      ? `${window.estimated_attempt_times} older attempt timestamps in this window use receipt-save time. Integration times use the canonical ledger.`
      : 'Attempt timestamps are recorded on completion. Integration times use the canonical ledger.';
  }
  async function refresh() {
    if (busy || (updated && Date.now()-updated<30000 && !error)) {render();return;}
    busy = true;
    try {data = await request('/api/health'); updated = Date.now(); error = '';}
    catch (e) {error = e.message;}
    finally {busy = false; render();}
  }
  element.querySelectorAll('[data-hours]').forEach(button=>button.addEventListener('click',()=>{
    hours=button.dataset.hours;
    element.querySelectorAll('[data-hours]').forEach(b=>b.setAttribute('aria-pressed',String(b===button)));
    render();
  }));
  return {refresh, render};
}

export function createCodexUsage({element, request}) {
  const $ = id => element.querySelector(`#${id}`);
  let data = null, busy = false, fetched = 0, transportError = '';
  const resetTime = epoch => new Date(epoch*1000).toLocaleString([], {weekday:'short',hour:'2-digit',minute:'2-digit'});
  function render() {
    const value = data?.remaining_percent;
    const expired = data?.resets_at && data.resets_at*1000 <= Date.now();
    const known = Number.isFinite(value) && !expired;
    const stale = Boolean(transportError || data?.error || expired || (data?.checked_at && Date.now()-Date.parse(data.checked_at)>120000));
    $('codex-weekly-value').textContent = known ? (value>0 && value<10 ? value.toFixed(1) : value.toFixed(0)) : '—';
    $('codex-quota').classList.toggle('is-stale',stale);
    $('codex-quota').classList.toggle('is-low',known && value<=30);
    $('codex-quota').classList.toggle('is-critical',known && value<=10);
    $('codex-usage-fill').style.width = `${known ? Math.max(0,Math.min(100,value)) : 0}%`;
    if (known) $('codex-usage-meter').setAttribute('aria-valuenow',String(value));
    else $('codex-usage-meter').removeAttribute('aria-valuenow');
    $('codex-weekly-reset').textContent = data?.resets_at ? `Resets ${resetTime(data.resets_at)}` : 'Reading subscription usage…';
    const short = data?.short_window;
    $('codex-short-window').textContent = short && short.resets_at*1000>Date.now()
      ? `${short.duration_minutes%60===0 ? `${short.duration_minutes/60}h` : `${short.duration_minutes}m`} window: ${short.remaining_percent.toFixed(0)}% left · resets ${resetTime(short.resets_at)}` : '';
    const error = transportError || data?.error;
    $('codex-usage-status').classList.toggle('is-error',Boolean(error || expired));
    $('codex-usage-status').textContent = error
      ? `Codex usage ${known?'· last known reading':'unavailable'} · ${error}. Retrying automatically.${data?.checked_at?` Last checked ${new Date(data.checked_at).toLocaleTimeString()}.`:''}`
      : expired ? 'Codex usage reading expired at reset · checking again shortly.'
      : `Codex allowance is account-wide across machines · signed-in VM account · ${data?.checked_at?`checked ${new Date(data.checked_at).toLocaleTimeString()}`:'checking…'} · refreshes every minute.`;
  }
  async function refresh() {
    if (busy || (fetched && Date.now()-fetched<60000 && !transportError)) {render(); return;}
    busy = true;
    try {data = await request('/api/usage'); fetched = Date.now(); transportError = '';}
    catch (error) {transportError = error.message;}
    finally {busy = false; render();}
  }
  return {refresh, render};
}
