import {treemap, formatBytes, filterFunctions, filterUnits} from './layout.js';
import {createInsights} from './analytics.js';
import {createObservatory, observatoryCoverage} from './observatory.js';

const $ = id => document.getElementById(id);
const escape = value => String(value ?? '').replace(/[&<>"']/g, char => ({'&':'&amp;', '<':'&lt;', '>':'&gt;', '"':'&quot;', "'":'&#39;'}[char]));
const count = value => Number(value || 0).toLocaleString();
const percent = value => Number(value || 0).toFixed(2) + '%';
const date = value => value ? new Date(value).toLocaleString(undefined, {month:'short', day:'numeric', hour:'2-digit', minute:'2-digit'}) : '—';
const visualStatus = f => f.needs_deeper_work && ['blocked','ready'].includes(f.status) ? 'stubborn' : f.status;
const statusNames = {stubborn:'Needs deeper work',integrated:'In C', ready:'Ready', claimed:'Working', submitted:'In review', blocked:'Blocked', unclassified:'Needs compiler', unscaffolded:'Outside inventory'};
const colors = {stubborn:'#b44f55',integrated:'#3b9976', completeUnit:'#226347', ready:'#303d4d', claimed:'#439bbf', submitted:'#8971b8', blocked:'#a87d43', unclassified:'#494136', unscaffolded:'#29333f'};
const badge = status => `<span class="badge ${escape(status)}">${escape(statusNames[status] || status)}</span>`;
let state = null, selectedUnit = '', page = 0, descending = true, currentTab = 'functions';
let selectedRun = '', pending = false, connected = false, polling = false, mapSignature = '', toastTimer;
let runLog = '', runLogId = '';
let progressRun = null, progressCheckedAt = 0;
let batchHistorySignature = '';
let detailTask = null, detailRequest = 0, mapItems = [];
let blockerRequest = 0;
let vmState = null, vmPending = '', vmConnected = false, vmPolling = false, vmRequestError = '';
const PAGE_SIZE = 12;
let insights = null;
let floorSeen = new Map(), floorFinished = [], floorSignature = '', floorCheckedAt = 0;
const floorLive = run => ['queued', 'starting', 'running'].includes(run.status);
const floorKinds = {factory:'Matching batch', focused:'Dedicated attempt', region:'Region researcher', donor:'SDK source reuse', submission:'Source review', preflight:'Setup check'};
const observatory = createObservatory($('observatory-canvas'), {
  motionButton: $('observatory-motion'), expandButton: $('observatory-expand'),
  openRun: openFloorRun,
});

function floorElapsed(start) {
  const seconds = Math.max(0, Math.floor((Date.now() - Date.parse(start)) / 1000));
  if (!Number.isFinite(seconds)) return 'Starting';
  return seconds < 60 ? `${seconds}s` : seconds < 3600 ? `${Math.floor(seconds / 60)}m ${seconds % 60}s` : `${Math.floor(seconds / 3600)}h ${Math.floor(seconds % 3600 / 60)}m`;
}

function updateFloorClock() {
  const floor = $('factory-floor');
  const age = floorCheckedAt ? Math.floor((Date.now() - floorCheckedAt) / 1000) : null;
  const stale = age !== null && age > 30;
  floor.classList.toggle('is-stale', stale || !connected || state?.factory_available === false);
  observatory.setStale(stale || !connected || state?.factory_available === false);
  floor.classList.toggle('is-checking', polling);
  $('floor-sync').textContent = !connected ? (age === null && polling ? 'Connecting…' : 'Disconnected · retrying')
    : state?.factory_available === false ? 'VM unavailable · retrying'
    : stale ? `Status ${age}s old · reconnecting…`
    : polling ? 'Checking for updates…' : `Live · checked ${age || 0}s ago`;
  $('refresh').classList.toggle('is-refreshing', polling);
  $('refresh').setAttribute('aria-busy', String(polling));
  floor.querySelectorAll('[data-elapsed]').forEach(node => {node.textContent = floorElapsed(node.dataset.elapsed);});
}

function renderFactoryFloor(fresh = false) {
  const runs = state?.runs || [];
  const available = connected && state?.factory_available !== false;
  if (fresh && available) {
    floorCheckedAt = Date.now();
    const newlyFinished = runs.filter(run => floorSeen.has(run.id) && floorSeen.get(run.id) && !floorLive(run));
    if (newlyFinished.some(run => runOutcome(run).className === 'integrated')) observatory.celebrate();
    floorFinished = [...newlyFinished, ...floorFinished].slice(0, 20);
    floorSeen = new Map(runs.map(run => [run.id, floorLive(run)]));
  }
  const active = runs.filter(run => ['starting','running'].includes(run.status));
  const queued = runs.filter(run => run.status === 'queued');
  const cooldown = active.length && active.every(run => run.pipeline?.rate_limit?.paused);
  const working = active.length || state?.coordinator_busy;
  observatory.update({ready:available&&Boolean(state), runs:active, units:state?.units || [], total:state?.totals?.registered_functions});
  const coverage=observatoryCoverage(state?.units || []);
  $('observatory-percent').innerHTML = `${state ? (coverage.decompile*100).toFixed(2) : '—'}<small>%</small>`;
  $('observatory-discovery').innerHTML = `${state ? (coverage.discovery*100).toFixed(2) : '—'}<small>%</small>`;
  $('observatory-landed').textContent = state ? `${count(state.totals.registered_functions)} functions recovered` : '';
  $('observatory-key').textContent = state ? `${count(state.units.filter(u => u.code_bytes > 0).length)} modules · orbiting lights are runners` : 'Points are modules · orbiting lights are runners';
  $('factory-floor').dataset.mode = !available ? 'offline' : cooldown ? 'paused' : working ? 'working' : queued.length ? 'waiting' : 'idle';
  $('floor-heading').textContent = !state ? 'Warming up the display…' : !available ? 'Waiting for a fresh signal'
    : cooldown ? 'Taking a breather' : active.length ? `${active.length} runner${active.length === 1 ? '' : 's'} exploring`
    : state.coordinator_busy ? coordinatorActivity().label : queued.length ? 'Next batch is lined up' : 'Ready for the next take';
  $('floor-caption').textContent = !available ? floorCheckedAt ? 'Last known activity stays below. Reconnecting automatically.' : 'Gathering the first live snapshot. The ambient scene is ready; runners will appear when connected.'
    : cooldown ? 'Provider cooldown. Runners will retry automatically.'
    : working ? `${queued.length ? `${queued.length} batch${queued.length === 1 ? '' : 'es'} queued. ` : ''}Live stages below · select a runner to open its log.`
    : queued.length ? 'Queued work starts automatically when the coordinator is free.' : 'All quiet. The next discovery starts with a new batch.';
  $('floor-launch').disabled = batchUnavailable();
  $('floor-launch').textContent = working || queued.length ? 'Queue more work ↗' : 'Set up a batch ↗';
  const html = [...active, ...queued].map(run => {
    const p = run.pipeline || {}, paused = p.rate_limit?.paused, waiting = run.status === 'queued';
    const phase = run.stop_requested ? 'Finishing active work' : paused ? `Cooling down${p.rate_limit.retry_at ? ` · retry ${new Date(p.rate_limit.retry_at).toLocaleTimeString()}` : ''}`
      : waiting ? `Queue position ${run.queue_position || 'pending'}` : p.stage || (run.kind === 'factory' ? `${count(p.matching)} matching · ${count(p.reviewing)} reviewing · ${count(p.integrating)} integrating${p.investigating ? ` · ${count(p.investigating)} investigating` : ''}` : 'Starting session');
    const progress = run.kind === 'factory' && !waiting ? `${count(p.dispatched)} / ${count(run.options?.max_tasks)} attempts dispatched · ${count(p.integrated)} integrated`
      : Number.isInteger(p.matched) ? `${count(p.matched)} matched${p.targeted ? ` / ${count(p.targeted)} targets` : ''}` : 'Open live log →';
    return `<button class="floor-runner ${paused || waiting ? 'is-waiting' : ''}" data-floor-run="${escape(run.id)}" ${available ? '' : 'disabled'}><span class="floor-runner-top"><span class="floor-beacon" aria-hidden="true"></span><strong>${escape(floorKinds[run.kind] || run.kind)}</strong><time data-elapsed="${escape(run.started_at || run.created_at)}"></time></span><span class="floor-scope" title="${escape(runScope(run))}">${escape(runScope(run))}</span><span class="floor-phase">${escape(phase)}</span><span class="floor-progress">${escape(progress)}</span></button>`;
  }).join('');
  // Keep the animated nodes alive between identical polls.
  if (html !== floorSignature) {$('floor-runners').innerHTML = html; floorSignature = html;}
  const finished = floorFinished[0];
  $('floor-finished').hidden = !finished;
  if (finished) {
    const outcome = runOutcome(finished);
    $('floor-finished').dataset.outcome = outcome.className === 'integrated' ? 'success' : 'attention';
    $('floor-finished').querySelector('.floor-finish-icon').textContent = outcome.className === 'integrated' ? '✓' : '!';
    const result = `${floorKinds[finished.kind] || 'Run'} · ${outcome.label}. ${runScope(finished)}${Number.isInteger(finished.summary?.integrated_this_run) ? ` · ${finished.summary.integrated_this_run} integrated` : ''}${floorFinished.length > 1 ? ` · ${floorFinished.length - 1} more finished` : ''}`;
    if ($('floor-result').textContent !== result) $('floor-result').textContent = result;
    $('floor-result-log').disabled = !available;
  }
  document.title = !available ? 'Connecting · Decomp Factory' : active.length ? `${active.length} running · Decomp Factory`
    : finished ? `${runOutcome(finished).label} · Decomp Factory` : 'Ready · Decomp Factory';
  updateFloorClock();
}

function openFloorRun(id) {
  selectedRun = id;
  setTab('runs');
  $('view-runs').scrollIntoView({block:'nearest'});
}
$('floor-runners').addEventListener('click', event => {
  const button = event.target.closest('[data-floor-run]');
  if (button && !button.disabled) openFloorRun(button.dataset.floorRun);
});
$('floor-result-log').addEventListener('click', () => {if (floorFinished[0]) openFloorRun(floorFinished[0].id);});
$('floor-dismiss').addEventListener('click', () => {floorFinished.shift(); renderFactoryFloor();});
$('floor-launch').addEventListener('click', () => {
  $('control-heading').scrollIntoView({block:'center'});
  $('choose-run-unit').focus({preventScroll:true});
});
setInterval(() => {if (!document.hidden) {updateFloorClock(); updateBatchProgress();}}, 1000);

function refreshInsights() {
  insights ||= createInsights($('view-insights'), {request: api, openFunction});
  insights.refresh();
}

async function api(path, body) {
  // A hung status request must release the polling loop so it can reconnect.
  // Mutation requests keep their existing lifetime; don't encourage duplicate work.
  const controller = body === undefined ? new AbortController() : null;
  const timeout = controller ? setTimeout(() => controller.abort(), 45000) : null;
  try {
    const response = await fetch(path, body === undefined ? {cache:'no-store', signal:controller.signal} : {
      method:'POST', headers:{'Content-Type':'application/json', 'X-Factory-Token':state?.csrf_token || ''}, body:JSON.stringify(body)
    });
    let value;
    try { value = await response.json(); } catch (error) {
      if (error.name === 'AbortError') throw error;
      throw new Error(`Server returned ${response.status}; check the dashboard terminal.`);
    }
    if (!response.ok) throw new Error(value.error || `Request failed (${response.status})`);
    return value;
  } catch (error) {
    if (error.name === 'AbortError') throw new Error('Status request timed out. Live polling will retry automatically.');
    throw error;
  } finally { if (timeout !== null) clearTimeout(timeout); }
}

function notify(message) {
  $('toast').textContent = message;
  $('toast').hidden = false;
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => $('toast').hidden = true, 6000);
}

function fail(error) {
  $('error').textContent = error.message || String(error);
  $('error').hidden = false;
}

async function action(path, body, message) {
  if (pending) return null;
  pending = true;
  renderControls();
  try {
    const result = await api(path, body);
    if (message) notify(typeof message === 'function' ? message(result) : message);
    await refresh();
    return result;
  } catch (error) { fail(error); return null; }
  finally { pending = false; renderControls(); }
}

let unblockUnit = null;
function dedicatedTargets(run) { return run.options?.functions || [run.options?.function].filter(Boolean); }
function runScope(run) {
  const unit = run.options?.unit || 'All units';
  if (run.kind === 'submission') return `${unit}/${run.options.function} · Submitted C`;
  if (run.kind === 'region') return `${unit} · Region preparation`;
  if (run.kind === 'donor') return `${run.options?.unit || 'Supported SDK units'} · SDK ${run.options?.mode === 'scan' ? 'scan' : 'import'}`;
  if (run.kind !== 'focused') return unit;
  return run.options?.functions ? `${unit} · ${dedicatedTargets(run).length} functions · Unblock` : `${unit}/${run.options.function}`;
}
function blockedTargets(unit) {
  return (state?.functions || []).filter(f => f.unit === unit && f.status === 'blocked' && f.in_inventory && ['prodg', 'mwcc'].includes(f.compiler));
}
function renderGroupAction() {
  const button = $('unblock-unit');
  const focus = state?.runs.find(r => r.kind === 'focused' && ['starting','running'].includes(r.status));
  const targets = blockedTargets(selectedUnit);
  button.hidden = !selectedUnit || (!targets.length && focus?.options.unit !== selectedUnit);
  const viewing = focus?.options.unit === selectedUnit;
  button.textContent = viewing ? focus.kind === 'submission' ? 'View submitted replacement' : 'View dedicated session' : `Unblock ${targets.length} blocked function${targets.length === 1 ? '' : 's'}`;
  button.disabled = !connected || state?.factory_available === false || (!viewing && (!!focus || !targets.length));
  button.title = focus && !viewing ? 'A dedicated session is already running.' : 'Investigate blocked functions together in one dedicated session.';
}

let researchUnit = null;
function activeResearch() { return state?.runs.find(r => r.kind === 'region' && ['starting','running'].includes(r.status)); }
function openRegionOptions(unit) {
  const active = activeResearch();
  if (active?.options.unit === unit) { selectedRun=active.id; setTab('runs'); return; }
  const region=(state?.regions || []).find(r => r.name === unit);
  if (!region?.can_research) return;
  researchUnit=unit;
  $('region-unit').textContent=unit;
  $('region-scope').textContent=`${count(region.functions)} functions · ${formatBytes(region.code_bytes)} · ${region.ranges.map(r => `0x${r.start.toString(16).toUpperCase()}–0x${r.end.toString(16).toUpperCase()}`).join(', ')}`;
  $('region-error').textContent='';
  $('region-dialog').showModal();
}
function renderRegions() {
  const regions=state?.regions || [], active=activeResearch();
  const unknown=regions.filter(r => r.unknown);
  $('region-count').textContent=unknown.length ? unknown.length : '';
  $('regions-summary').textContent=`${unknown.length} anonymous regions · ${count(unknown.reduce((n,r)=>n+r.unprepared_functions,0))} functions outside the factory · ${regions.length-unknown.length} named modules still unprepared`;
  $('region-active').hidden=!active;
  $('region-active').innerHTML=active ? `${escape(active.options.unit)} · ${escape(active.pipeline?.stage || 'Starting research')} <button class="text-button" data-region-run="${escape(active.id)}">View session</button>` : '';
  const query=$('region-search').value.toLowerCase(), kind=$('region-filter').value;
  const selected=regions.filter(r => (kind==='all' || r.unknown) && r.name.toLowerCase().includes(query));
  $('regions-list').innerHTML=selected.length ? selected.map(r => {
    const own=active?.options.unit===r.name;
    const disabled=!connected || state?.factory_available===false || pending || (!own && (Boolean(active) || !r.can_research));
    const range=r.ranges.map(b => `0x${b.start.toString(16).toUpperCase()}–0x${b.end.toString(16).toUpperCase()}`).join(', ');
    return `<article class="region-card"><div class="region-heading"><button class="text-button mono" data-region-map="${escape(r.name)}">${escape(r.name)}</button><span class="badge ${r.unknown ? 'blocked' : ''}">${r.unknown ? 'Unknown' : 'Named'}</span></div><p class="muted">${count(r.unprepared_functions)} unprepared functions · ${formatBytes(r.code_bytes)}<br><span class="mono">${escape(range)}</span></p>${r.preparation_note ? `<p class="muted">${escape(r.preparation_note)}</p>` : ''}<button class="button quiet small" data-research-region="${escape(r.name)}" ${disabled ? 'disabled' : ''}>${own ? 'View research session' : 'Research and prepare'}</button></article>`;
  }).join('') : '<p class="empty">No unprepared regions match these filters.</p>';
  const mapRegion=regions.find(r => r.name===selectedUnit), mapButton=$('research-map-region');
  mapButton.hidden=!mapRegion;
  mapButton.disabled=!connected || state?.factory_available===false || pending || (!active || active.options.unit!==selectedUnit) && (Boolean(active) || !mapRegion?.can_research);
  mapButton.textContent=active?.options.unit===selectedUnit ? 'View research session' : 'Research and prepare region';
}

function activeRun() { return state?.runs.find(run => !['focused','submission','region','donor'].includes(run.kind) && ['starting','running'].includes(run.status)); }
let donorUnit = null;
function activeDonor() { return state?.runs.find(r => r.kind === 'donor' && ['starting','running'].includes(r.status)); }
function renderDonor() {
  const active = activeDonor(), source = state?.donor;
  const own = active?.options?.unit === selectedUnit;
  const button = $('donor-map-unit');
  button.hidden = !(source?.units || []).includes(selectedUnit);
  button.textContent = own ? 'View SDK session' : 'Import SDK matches';
  button.disabled = batchUnavailable() || (!!active && !own);
  button.title = active && !own ? `An SDK session is running for ${active.options?.unit || 'SDK units'}. See Run log.` : '';
  $('donor-path').textContent = (source?.projects || []).map(p => `${p.name}: ${p.path}${p.available ? '' : ' · checkout not found'}`).join('\n') || 'Restart the host dashboard server to load the SDK checkouts.';
  $('start-donor').disabled = batchUnavailable() || !source?.available || !!active;
}
function openDonor() {
  if (!(state?.donor?.units || []).includes(selectedUnit)) return;
  const active = activeDonor();
  if (active) {
    if (active.options?.unit === selectedUnit) { selectedRun = active.id; setTab('runs'); }
    return;
  }
  donorUnit = selectedUnit;
  $('donor-scope').textContent = donorUnit;
  $('donor-error').textContent = '';
  $('donor-dialog').showModal();
}
function queuedBatches() { return (state?.runs || []).filter(r => r.status === 'queued').sort((a,b) => a.created_at.localeCompare(b.created_at) || a.id.localeCompare(b.id)); }
function batchUnavailable() { return pending || !state || !connected || state.factory_available === false; }
function busy() { return batchUnavailable() || state.coordinator_busy || Boolean(activeRun()) || queuedBatches().length > 0; }

function coordinatorActivity() {
  const phases = {
    donor: ['integrating donor imports'],
    region: ['applying splits and preparing functions'],
    focused: ['integrating', 'integrating matches'],
    submission: ['integrating verified source', 'verifying full game build'],
  };
  const run = state?.runs.find(r => ['starting', 'running'].includes(r.status)
    && phases[r.kind]?.includes((r.pipeline?.stage || '').toLowerCase()));
  const labels = {donor: 'Importing SDK', region: 'Preparing units', focused: 'Integrating matches', submission: 'Integrating source'};
  const names = {donor: 'SDK import', region: 'Region preparation', focused: 'Dedicated attempt', submission: 'Source submission'};
  return run ? {
    label: labels[run.kind],
    message: `${names[run.kind]}${run.options?.unit ? ` for ${run.options.unit}` : ''} is integrating and verifying source. Progress is in Run log. You can queue batches to start when it finishes.`,
  } : {
    label: 'Build busy',
    message: 'The coordinator lock is held by another operation. You can queue batches to start when it finishes.',
  };
}

function recentBatches() {
  return (state?.runs || []).filter(run => ['factory','focused','submission','region','donor'].includes(run.kind) && run.execution !== 'host').slice(0, 5);
}

function weeklyBudget(run) { return run?.summary?.weekly_budget || run?.weekly_budget; }

function weeklyBudgetDetails(run) {
  const usage = weeklyBudget(run), floor = run?.options?.weekly_remaining_min;
  if (floor === undefined || floor === null) return '';
  const remaining = usage?.remaining_percent;
  return `${Number.isFinite(remaining) ? `${remaining}% weekly remaining` : 'Weekly usage pending'} · stop at ${floor}%`;
}

function runOutcome(run) {
  if (run.status === 'queued') return {label: run.stop_requested ? 'Cancelling' : 'Queued', className: 'claimed'};
  if (['starting', 'running'].includes(run.status)) return {label: run.stop_requested || weeklyBudget(run)?.stop_reason ? 'Stopping' : run.pipeline?.rate_limit?.paused ? 'Cooling down' : 'Running', className: 'claimed'};
  if (run.status === 'failed' || (Number.isInteger(run.exit_code) && run.exit_code !== 0)
      || run.summary?.halted_reason || run.summary?.final_check === 'failed') return {label: 'Failed', className: 'failed'};
  if (run.status === 'interrupted') return {label: state?.factory_available === false ? 'Unavailable' : 'Interrupted', className: 'blocked'};
  const stopReason = run.summary?.stop_reason || weeklyBudget(run)?.stop_reason;
  if (stopReason === 'cancelled before start') return {label: 'Cancelled', className: ''};
  if (run.kind === 'donor' && run.summary?.final_check === 'scan complete') return {label: 'Scanned', className: 'integrated'};
  if (run.kind === 'donor' && run.summary?.final_check === 'proposal preserved') return {label: run.summary.stopped ? 'Stopped · work saved' : 'Proposal saved', className: 'blocked'};
  if (stopReason === 'weekly budget reached') return {label: 'Budget reached', className: 'blocked'};
  if (stopReason === 'weekly usage unavailable') return {label: 'Usage unavailable', className: 'blocked'};
  if (run.kind === 'region' && run.summary?.final_check === 'research only') return {label:'Research only', className:'blocked'};
  if (run.kind === 'region' && run.summary?.final_check === 'proposal preserved') return {label:run.summary.stopped ? 'Stopped · proposal saved' : 'Proposal saved', className:'blocked'};
  if (run.options?.functions && run.summary?.final_check === 'passed' && (run.summary?.still_blocked || run.summary?.pending_integration)) return {label:'Partial', className:'blocked'};
  if (run.kind === 'focused' && run.summary?.final_check === 'blocked') return {label:'Still blocked', className:'blocked'};
  if (run.summary?.final_check === 'passed' || (run.kind === 'preflight' && run.status === 'completed' && run.exit_code === 0)) return {label: 'Succeeded', className: 'integrated'};
  return {label: run.status === 'stopped' ? 'Stopped' : 'Completed', className: ''};
}

function runDetails(run) {
  const summary = run.summary, details = [];
  if (run.status === 'queued') details.push(run.stop_requested ? 'Cancellation requested' : `Queue position ${run.queue_position || 'pending'} · starts when the coordinator is free`);
  if (run.kind === 'factory') details.push(`${run.options.workers} workers · ${run.options.max_tasks} attempt budget`);
  if (['starting', 'running'].includes(run.status) && run.pipeline) {
    const pipeline = run.pipeline;
    if (pipeline.rate_limit?.paused) {
      const retryAt = new Date(pipeline.rate_limit.retry_at).toLocaleTimeString();
      details.push(`Codex rate limit · paused until ${retryAt} · automatic retry (cooldown ${pipeline.rate_limit.cooldown}/6)`);
    }
    if (run.kind === 'focused') details.push(`${pipeline.stage} · ${run.options?.functions ? 'pass' : 'attempt'} ${pipeline.attempt}/${pipeline.attempt_limit}`);
    else if (['region','submission','donor'].includes(run.kind)) details.push(pipeline.stage);
    else details.push(`${count(pipeline.matching)} working · ${count(pipeline.reviewing)} reviewing · ${count(pipeline.integrating)} integrating`);
    if (run.options?.functions) details.push(`${count(pipeline.matched)} / ${count(pipeline.targeted)} matched`);
    if (pipeline.investigating) details.push('1 blocker specialist active');
    if (!['region','submission','donor'].includes(run.kind)) details.push(`${count(pipeline.integrated)} integrated`);
  }
  if (Number.isInteger(summary?.integrated_this_run)) details.push(`${count(summary.integrated_this_run)} integrated`);
  if (Number.isInteger(summary?.dispatched)) details.push(`${count(summary.dispatched)} function attempts`);
  if (run.options?.functions && summary) details.push(`${summary.passes || 0} shared passes · ${summary.matched || 0} matched · ${summary.still_blocked || 0} still blocked · ${summary.pending_integration || 0} awaiting review/integration`);
  if (run.kind === 'focused') details.push(`Dedicated · ${run.options.model || 'stronger model'} · ${run.options.reasoning_effort || 'xhigh'}`);
  if (run.kind === 'submission') details.push('User-supplied C · byte check and review');
  if (run.kind === 'region') details.push(`Researcher · ${run.options.model || 'project role'} · ${run.options.reasoning_effort || 'xhigh'}`);
  if (run.kind === 'donor') {
    details.push(run.options.mode === 'scan' ? 'Compiler scan · no agents' : `Up to ${run.options.max_functions} functions · ${run.options.agent_timeout_seconds / 60} shared minutes`);
    const donors = Object.keys(run.options.donor_snapshots || {mkdd: run.options.donor_snapshot});
    details.push(donors.map(name => name === 'tww' ? 'Wind Waker' : 'MKDD').join(' + '));
    if (summary) {
      details.push(`${summary.candidates || 0} candidates · ${summary.exact_candidates || 0} exact before adaptation`);
      if (summary.compile_failures) details.push(`${summary.compile_failures} donor files failed to compile`);
      if (summary.reason) details.push(summary.reason);
    }
  }
  if (run.kind === 'region' && summary) { details.push(`${summary.new_functions || 0} functions added · ${summary.new_units?.length || 0} new source units`); if (summary.reason) details.push(summary.reason); }
  if (summary?.blockers_resolved) details.push(`${count(summary.blockers_resolved)} shared blockers resolved`);
  const usageDetails = weeklyBudgetDetails(run);
  if (usageDetails) details.push(usageDetails);
  if (summary?.halted_reason) details.push(summary.halted_reason);
  else if (summary?.final_check === 'passed') details.push('DOL check passed');
  else if (summary?.final_check === 'failed') details.push('Verification failed');
  else if (summary?.final_check === 'skipped') details.push('DOL check not run');
  if (summary?.stop_reason) details.push(summary.stop_reason);
  else if (run.status === 'stopped') details.push('Stopped after batch');
  if (Number.isInteger(summary?.counts?.submitted) && summary.counts.submitted && summary?.weekly_budget?.stop_reason) details.push(`${summary.counts.submitted} awaiting review`);
  if (summary?.failure) details.push(`${summary.failure.task}: ${summary.failure.message}`);
  if (!details.length) details.push(['starting', 'running'].includes(run.status) ? 'Results pending' : run.error || 'Open log for details');
  return details.join(' · ');
}

function renderBatchHistory() {
  const runs = recentBatches(), unavailable = !connected || state?.factory_available === false;
  const html = !state ? '<li class="empty">Reading batch history…</li>' : runs.length ? runs.map((run, index) => {
    const outcome = runOutcome(run), details = runDetails(run), unit = runScope(run);
    return `<li><button class="batch-row" data-batch-run="${escape(run.id)}" ${unavailable ? 'disabled' : ''} title="${escape(`${unit} · ${details}. Open run log.`)}"><span class="batch-row-heading"><time datetime="${escape(run.created_at)}">${escape(date(run.created_at))}</time>${index === 0 ? '<span class="batch-latest">Latest</span>' : ''}<span class="badge ${outcome.className}">${escape(outcome.label)}</span></span><span class="batch-row-details">${escape(unit)} · ${escape(details)}</span><span class="sr-only">Open run log</span></button></li>`;
  }).join('') : `<li class="empty">${state.factory_available === false ? 'Start the VM to load batch history.' : 'No batches yet. Your last five will appear here.'}</li>`;
  if (html !== batchHistorySignature) {
    $('recent-batches').innerHTML = html;
    batchHistorySignature = html;
  }
}

function renderControls() {
  renderFactoryFloor();
  renderDonor();
  renderGroupAction();
  renderRegions();
  renderVM();
  renderBatchHistory();
  const active = activeRun(), coordinator = coordinatorActivity(), locked = busy();
  const queued = queuedBatches(), unavailable = batchUnavailable();
  const budget = weeklyBudget(active), budgetStopping = Boolean(budget?.stop_reason);
  const latest = recentBatches()[0], latestOutcome = latest ? runOutcome(latest) : null;
  $('run-fields').disabled = unavailable;
  $('batch-map-unit').disabled = unavailable;
  $('start-run').disabled = unavailable;
  $('check-setup').disabled = locked;
  $('sync-inventory').disabled = locked;
  $('start-run').innerHTML = active || state?.coordinator_busy || queued.length ? '<span>＋</span> Queue batch' : '<span>▶</span> Start batch';
  $('queued-batches-panel').hidden = !queued.length;
  $('queued-batch-count').textContent = queued.length;
  const queueHtml = queued.map(run => `<li><button class="batch-row" data-batch-run="${escape(run.id)}" ${unavailable ? 'disabled' : ''}><span class="batch-row-heading">${run.stop_requested ? 'Cancelling' : `#${run.queue_position || '…'} · Queued`}</span><span class="batch-row-details">${escape(runScope(run))} · ${run.options.workers} workers · ${run.options.max_tasks} attempts</span></button><button class="text-button" data-cancel-batch="${escape(run.id)}" ${unavailable || run.stop_requested ? 'disabled' : ''}>Cancel</button></li>`).join('');
  if ($('queued-batches').innerHTML !== queueHtml) $('queued-batches').innerHTML = queueHtml;
  $('stop-run').hidden = !active || active.kind !== 'factory';
  $('stop-run').disabled = pending || Boolean(active?.stop_requested) || budgetStopping;
  $('stop-run').textContent = active?.stop_requested || budgetStopping ? 'Stopping after batch…' : 'Stop after current batch';
  $('run-status').textContent = state?.factory_available === false ? 'VM unavailable' : active?.stop_requested || budgetStopping ? 'Stopping' : active ? active.kind === 'preflight' ? 'Checking' : 'Running' : state?.coordinator_busy ? coordinator.label : queued.length ? 'Queued' : latestOutcome ? `Last: ${latestOutcome.label}` : 'Idle';
  $('run-status').className = `badge ${active || state?.coordinator_busy || queued.length ? 'claimed' : state?.factory_available === false ? '' : latestOutcome?.className || ''}`;
  $('run-message').textContent = state?.factory_available === false ? state.factory_message : budgetStopping ? `${budget.stop_reason === 'weekly budget reached' ? 'Weekly budget reached.' : 'Weekly usage check unavailable.'} Active agents will finish; unreviewed matches are saved for the next batch.` : active?.stop_requested ? 'The current batch and final verification will finish before stopping.'
    : active ? `${active.kind === 'preflight' ? 'Setup check' : 'Factory run'} started ${date(active.started_at || active.created_at)}. Output is in Run log.`
    : state?.coordinator_busy ? coordinator.message : queued.length ? 'Waiting to start the next batch.' : latest ? `Last batch: ${runDetails(latest)}. Select it in Recent runs to open the log.` : 'Batches run in the VM. The attempt budget includes retries.';
  if (state?.factory_available !== false && (active || queued.length)) $('run-message').textContent += ` ${queued.length ? `${queued.length} batch${queued.length === 1 ? '' : 'es'} queued. ` : ''}New batches wait their turn and start automatically.`;
  const usageText = weeklyBudgetDetails(active);
  $('weekly-budget-status').hidden = !usageText;
  $('weekly-budget-status').textContent = usageText + (budget?.checked_at ? ` · checked ${date(budget.checked_at)}` : '') + (budget?.error ? ` · ${budget.error}` : '');
  if (!state) return;
  const runners = state.runner_pool?.runners || [];
  $('runner-pool').textContent = runners.length ? runners.map(r =>
    `${r.id}: ${r.online ? `${r.active}/${r.capacity} busy` : 'offline'}${r.kind === 'commit' ? ' · commit exports' : ''}`
  ).join(' · ') : 'No remote runners connected.';
  if ($('run-unit').value && !supportedUnits().some(u => u.name === $('run-unit').value)) setBatchUnit('');
  if ($('unit-dialog').open) renderUnitPicker();
}

function renderVM() {
  const status = vmPending || vmState?.operation || vmState?.status || 'checking';
  const names = {checking:'Checking', missing:'Not created', running:'Running', stopped:'Stopped', starting:'Starting', stopping:'Stopping', unavailable:'Unavailable', broken:'Error'};
  const locked = !vmConnected || !connected || Boolean(vmPending || vmState?.operation) || !vmState?.available;
  $('vm-name').textContent = vmState?.name || 'vjoe-factory';
  $('vm-status').textContent = names[status] || status;
  $('vm-status').className = `badge ${status === 'running' ? 'integrated' : ['starting','stopping'].includes(status) ? 'claimed' : ['unavailable','broken'].includes(status) ? 'blocked' : ''}`;
  $('vm-start').disabled = locked || vmState?.status === 'running';
  $('vm-stop').disabled = locked || !vmState?.exists || vmState?.status === 'stopped' || state?.coordinator_busy || Boolean(state?.runs.some(r => ['queued','starting','running'].includes(r.status)));
  $('vm-start').textContent = status === 'starting' ? 'Starting…' : 'Start VM';
  $('vm-stop').textContent = status === 'stopping' ? 'Stopping…' : 'Stop VM';
  const command = vmState?.ssh_command || '';
  if ($('vm-ssh-command').value !== command) $('vm-ssh-command').value = command;
  $('vm-copy').disabled = !command;
  $('vm-message').textContent = status === 'starting' ? 'Starting and preparing the VM. This can take a minute.'
    : status === 'stopping' ? 'Shutting down. The VM disk and build output are preserved.'
    : status === 'running' ? 'Ready for SSH. Project directory: /work.'
    : status === 'stopped' ? 'Start the VM to connect. Build output stays on its disk.'
    : status === 'missing' ? 'Start VM creates and prepares this project’s build VM.'
    : status === 'checking' ? 'Reading Lima status…' : 'Check the VM status or activity below.';
  const error = vmRequestError || vmState?.error || '';
  $('vm-error').textContent = error;
  $('vm-error').hidden = !error;
  $('vm-activity').hidden = !vmState?.log;
  const log = $('vm-log'), atBottom = log.scrollHeight - log.scrollTop - log.clientHeight < 40;
  log.textContent = vmState?.log || '';
  if (atBottom) log.scrollTop = log.scrollHeight;
}

async function refreshVM() {
  if (vmPolling) return;
  vmPolling = true;
  try {
    vmState = await api('/api/vm');
    vmConnected = true;
    vmRequestError = '';
  } catch (error) {
    vmConnected = false;
    vmState = {...vmState, status:'unavailable'};
    vmRequestError = error.message;
  } finally { vmPolling = false; renderVM(); }
}

async function changeVM(action) {
  if (vmPending || vmState?.operation) return;
  vmPending = action === 'start' ? 'starting' : 'stopping';
  vmRequestError = '';
  renderVM();
  try {
    vmState = await api(`/api/vm/${action}`, {});
    vmConnected = true;
  } catch (error) { vmRequestError = error.message; }
  finally { vmPending = ''; renderVM(); }
}

function renderSummary() {
  const total = state.totals;
  const profiles = state.compiler_profiles || (state.compiler_config ? [state.compiler_config] : []);
  $('compiler-summary').textContent = profiles.length
    ? profiles.map(compiler => `${compiler.scope || 'C'} · ${compiler.compiler === 'prodg' ? 'ProDG' : compiler.compiler === 'mwcc' ? 'CodeWarrior' : compiler.compiler} ${compiler.version} · ${(compiler.display_flags || compiler.flags || []).join(' ')}`).join(' | ')
    : 'Compiler settings unavailable';
  $('coverage').innerHTML = percent(total.source_percent).replace('%', '<span>%</span>');
  $('coverage-meter').style.width = `${Math.min(100, total.source_percent)}%`;
  $('coverage-caption').textContent = `${formatBytes(total.registered_bytes)} / ${formatBytes(total.code_bytes)} code`;
  $('matched').innerHTML = `${count(total.registered_functions)} <span>/ ${count(total.functions)}</span>`;
  $('ready').textContent = count(total.ready);
  $('inventory-caption').textContent = `${count(total.inventory_functions)} functions in the factory inventory`;
  $('blocked').textContent = count(total.statuses.blocked);
  const blockers = state.blockers.filter(b => b.status === 'open').length;
  $('blocked-caption').textContent = `${total.needs_deeper_work || 0} need deeper work · ${blockers} shared blocker${blockers === 1 ? '' : 's'} · specialists investigate during batches`;
  $('function-count').textContent = count(total.inventory_functions);
  $('blocker-count').textContent = blockers;
  $('last-updated').textContent = `Updated ${new Date(state.updated_at).toLocaleTimeString()}`;
  const history = state.progress_history;
  if (history.length < 2) {
    $('progress-chart').innerHTML = `<div class="empty"><strong class="mono">${formatBytes(total.registered_bytes)}</strong><br>Current source baseline recorded.</div>`;
  } else {
    const values = history.map(p => p.registered_bytes);
    const low = Math.min(...values), high = Math.max(...values), span = Math.max(high - low, 1);
    const points = values.map((value, index) => `${index / (values.length - 1) * 250},${70 - (value - low) / span * 55}`).join(' ');
    $('progress-chart').innerHTML = `<svg viewBox="0 0 250 85" role="img" aria-label="Registered source bytes over recorded changes"><line x1="0" y1="72" x2="250" y2="72" stroke="#35404e"/><polyline points="${points}" fill="none" stroke="currentColor" stroke-width="2"/></svg>`;
    $('progress-caption').textContent = `${date(history[0].at)} → ${date(history.at(-1).at)} · ${formatBytes(low)}–${formatBytes(high)}`;
  }
}

let unitPickerMode = 'browse', unitPickerLimit = 50, unitPickerSignature = '';
function supportedUnits() {
  return (state?.units || []).filter(u => u.inventory_functions && u.name !== 'redhot/snd_seq2');
}
function setBatchUnit(unit) {
  $('run-unit').value = unit;
  $('choose-run-unit').textContent = `${unit || 'All supported units'} · Change`;
}
function openUnitPicker(mode) {
  if (!state) return;
  unitPickerMode = mode;
  unitPickerLimit = 50;
  unitPickerSignature = '';
  $('unit-picker-title').textContent = mode === 'batch' ? 'Choose a batch unit' : 'Browse units';
  $('unit-picker-search').value = '';
  $('pick-all-units').hidden = mode !== 'batch';
  renderUnitPicker();
  $('unit-dialog').showModal();
  $('unit-picker-search').focus();
}
function renderUnitPicker() {
  const units = filterUnits(unitPickerMode === 'batch' ? supportedUnits() : state.units,
    {search:$('unit-picker-search').value});
  const signature = JSON.stringify([units, unitPickerLimit]);
  if (signature === unitPickerSignature) return;
  unitPickerSignature = signature;
  $('unit-picker-count').textContent = `${count(units.length)} units · showing ${Math.min(units.length, unitPickerLimit)}`;
  $('unit-picker-results').innerHTML = units.slice(0, unitPickerLimit).map(u => `<button type="button" class="unit-result" data-pick-unit="${escape(u.name)}"><span class="mono">${escape(u.name)}</span><span class="unit-result-meta"><span>${percent(u.code_bytes ? u.registered_bytes/u.code_bytes*100 : 0)} in C · ${u.ready} ready</span>${u.needs_deeper_work ? `<span class="badge stubborn">${u.needs_deeper_work} deeper work</span>` : u.blocked ? `<span class="badge blocked">${u.blocked} blocked</span>` : ''}</span></button>`).join('') || '<p class="empty">No units match this name.</p>';
  $('unit-picker-more').hidden = units.length <= unitPickerLimit;
}

function selectUnit(unit) {
  selectedUnit = unit;
  $('status-filter').value = 'all';
  $('search').value = '';
  page = 0;
  $('map-tooltip').hidden = true;
  if (unit && !state.units.find(u => u.name === unit)?.inventory_functions) $('inventory-only').checked = false;
  renderMap(); renderFunctions(); renderSummary();
}

function renderMap() {
  renderDonor();
  renderGroupAction();
  renderRegions();
  const mapHeight = window.matchMedia('(max-width:800px)').matches ? 850 : 480;
  const signature = JSON.stringify([mapHeight, selectedUnit, $('map-search').value, $('map-filter').value, state.units, state.functions.filter(f => f.unit === selectedUnit).map(f => [f.name,f.status,f.needs_deeper_work])]);
  if (signature === mapSignature) return;
  mapSignature = signature;
  const unit = state.units.find(u => u.name === selectedUnit);
  $('map-selection').textContent = selectedUnit ? `/ ${selectedUnit}` : '';
  $('map-browser').hidden = Boolean(selectedUnit);
  $('unit-summary').textContent = unit ? `${unit.registered_functions}/${unit.functions} in C · ${unit.ready} ready · ${unit.blocked} blocked · ${unit.needs_deeper_work || 0} need deeper work` : '';
  $('show-unit-blocked').hidden = !unit?.blocked;
  $('show-unit-blocked').textContent = `Show ${unit?.blocked || 0} blocked`;
  $('batch-map-unit').hidden = !unit || !supportedUnits().some(u => u.name === unit.name);
  $('batch-map-unit').disabled = $('run-fields').disabled;
  $('map-bytes').textContent = formatBytes(unit?.code_bytes ?? state.totals.code_bytes);
  $('map-caption').textContent = selectedUnit ? 'Each rectangle is a function. Select one to inspect its source and attempts.' : 'Area represents code size. Select a unit to explore its functions.';
  const items = selectedUnit ? state.functions.filter(f => f.unit === selectedUnit).map(f => ({id:f.name,value:f.size,task:f}))
    : filterUnits(state.units, {search:$('map-search').value, status:$('map-filter').value}).filter(u => u.code_bytes).map(u => ({id:u.name,value:u.code_bytes,unit:u}));
  if (!selectedUnit) {
    $('map-caption').textContent = `${count(items.length)} units shown · area represents code size. Select a unit to explore.`;
    $('map-bytes').textContent = formatBytes(items.reduce((sum, item) => sum + item.value, 0));
  }
  $('map-empty').hidden = Boolean(items.length);
  $('treemap').style.display = items.length ? '' : 'none';
  $('treemap').setAttribute('viewBox', `0 0 1100 ${mapHeight}`);
  $('map-tooltip').hidden = true;
  mapItems = treemap(items, 0, 0, 1100, mapHeight);
  $('treemap').innerHTML = mapItems.map((item, index) => {
    const x = item.x + 1, y = item.y + 1, width = Math.max(0, item.width - 2), height = Math.max(0, item.height - 2);
    const ratio = item.unit ? item.unit.registered_bytes / item.unit.code_bytes : item.task.registered ? 1 : 0;
    const completeUnit = item.unit && item.unit.code_bytes > 0 && item.unit.registered_bytes === item.unit.code_bytes;
    const status = item.task ? visualStatus(item.task) : 'unscaffolded';
    const text = item.unit ? item.unit.name : item.task.name;
    const short = text.length > Math.floor((width - 14) / 6.4) ? text.slice(0, Math.max(0, Math.floor((width - 14) / 6.4) - 1)) + '…' : text;
    const tooltip = `${text}\n${formatBytes(item.value)} · ${item.unit ? `${completeUnit ? 'Complete · 100%' : percent(ratio * 100)} source coverage · ${item.unit.ready} ready · ${item.unit.blocked} blocked · ${item.unit.needs_deeper_work || 0} need deeper work` : statusNames[status]}`;
    const blocked = item.unit?.blocked || 0;
    const deeper = item.unit?.needs_deeper_work || 0;
    const attention = blocked || deeper ? `<rect class="blocked-outline ${deeper ? 'stubborn-outline' : ''}" x="${x + 1}" y="${y + 1}" width="${Math.max(0,width-2)}" height="${Math.max(0,height-2)}" rx="2"/>${width > 88 && height > 76 ? `<text class="blocked-count ${deeper ? 'stubborn-count' : ''}" x="${x + 8}" y="${y + height - 12}">! ${deeper ? `${deeper} deeper work` : `${blocked} blocked`}</text>` : width > 15 && height > 15 ? `<path class="blocked-corner ${deeper ? 'stubborn-corner' : ''}" d="M${x+width-12},${y+2}h10v10z"/>` : ''}` : '';
    return `<g class="map-cell" data-map="${index}" tabindex="0" role="button" aria-label="${escape(tooltip)}"><title>${escape(tooltip)}</title><rect x="${x}" y="${y}" width="${width}" height="${height}" rx="2" fill="${colors[status]}"/>${item.unit && ratio > 0 ? `<rect x="${x}" y="${y}" width="${width * ratio}" height="${height}" rx="1" fill="${completeUnit ? colors.completeUnit : colors.integrated}" stroke="none"/>` : ''}${width > 65 && height > 27 ? `<text x="${x + 8}" y="${y + 18}">${escape(short)}</text>${height > 46 ? `<text class="cell-sub" x="${x + 8}" y="${y + 35}">${escape(formatBytes(item.value))}${width > 145 && item.unit ? ` · ${percent(ratio * 100)}` : ''}</text>` : ''}` : ''}${attention}</g>`;
  }).join('');
}

function filtered() {
  return filterFunctions(state.functions, {unit:selectedUnit, search:$('search').value, status:$('status-filter').value,
    inventory:$('inventory-only').checked, descending});
}

function renderFunctions() {
  if (!state) return;
  const functions = filtered();
  page = Math.max(0, Math.min(page, Math.ceil(functions.length / PAGE_SIZE) - 1));
  const visible = functions.slice(page * PAGE_SIZE, (page + 1) * PAGE_SIZE);
  $('functions-body').innerHTML = visible.length ? visible.map(f => `<tr><td><button class="function-name" data-unit="${escape(f.unit)}" data-function="${escape(f.name)}">${escape(f.name)}</button><div class="unit-name">${escape(f.unit)} · 0x${f.address.toString(16).toUpperCase()}</div></td><td>${badge(visualStatus(f))}</td><td class="mono">${formatBytes(f.size)}</td><td class="mono muted">${f.attempts || '—'}</td><td class="detail-col"><button class="text-button" data-unit="${escape(f.unit)}" data-function="${escape(f.name)}" aria-label="Inspect ${escape(f.name)}">↗</button></td></tr>`).join('')
    : '<tr><td colspan="5" class="empty">No functions match these filters. Try another unit or include functions outside the factory inventory.</td></tr>';
  $('page-info').textContent = functions.length ? `${page * PAGE_SIZE + 1}–${Math.min((page + 1) * PAGE_SIZE, functions.length)} of ${count(functions.length)}` : '0 functions';
  $('page-prev').disabled = page === 0;
  $('page-next').disabled = (page + 1) * PAGE_SIZE >= functions.length;
}

function renderBlockers() {
  const historyOpen = $('blockers-list').querySelector('.resolved-history')?.open;
  const open = state.blockers.filter(b => b.status === 'open'), resolved = state.blockers.filter(b => b.status !== 'open');
  const labels = {queued:'Queued', investigating:'Investigating', awaiting_review:'Awaiting review', reviewing:'Reviewing', awaiting_verification:'Awaiting verification', verifying:'Verifying', resolved:'Resolved', exhausted:'Investigation paused', needs_input:'Needs your input'};
  const card = b => {
    const job = b.investigation;
    const status = b.status === 'resolved' ? 'Resolved' : labels[job?.state] || 'Queued for next batch';
    const retry = b.status === 'open' && ['exhausted','needs_input'].includes(job?.state);
    return `<article class="blocker"><div class="blocker-heading"><h3>${escape(b.key)}</h3><span class="badge ${b.status === 'open' ? 'blocked' : 'integrated'}">${escape(status)}</span></div><p>${escape(b.summary)}</p>${job?.summary ? `<p><strong>Investigation:</strong> ${escape(job.summary)}</p>` : ''}${job?.input_needed ? `<p><strong>Input needed:</strong> ${escape(job.input_needed)}</p>` : ''}${b.resolution ? `<p><strong>Finding:</strong> ${escape(b.resolution)}</p>` : ''}<div class="blocker-heading"><small>${b.functions.length} affected function${b.functions.length === 1 ? '' : 's'} · ${escape(b.kind)}</small><div><button class="button quiet small" data-blocker-log="${escape(b.key)}">View investigation</button>${retry ? `<button class="button quiet small" data-investigate="${escape(b.key)}" ${busy() ? 'disabled' : ''}>Retry investigation</button>` : ''}</div></div>${b.status === 'open' ? `<details><summary class="muted">Manual resolution</summary><p class="muted">Use after independently fixing and verifying this blocker.</p><button class="button quiet small" data-resolve="${escape(b.key)}" ${busy() ? 'disabled' : ''}>Record verified finding</button></details>` : ''}</article>`;
  };
  $('blockers-list').innerHTML = (open.length ? open.map(card).join('')
    : '<p class="empty">No open shared blockers. Individual failed attempts are available under Functions → Blocked.</p>')
    + (resolved.length ? `<details class="resolved-history" ${historyOpen ? 'open' : ''}><summary>Resolved history (${resolved.length})</summary>${resolved.map(card).join('')}</details>` : '');
}

function setTab(tab) {
  currentTab = tab;
  for (const name of ['functions','blockers','regions','runs','insights']) {
    $(`view-${name}`).hidden = name !== tab;
    $(`tab-${name}`).setAttribute('aria-selected', String(name === tab));
    $(`tab-${name}`).tabIndex = name === tab ? 0 : -1;
  }
  if (tab === 'runs') renderRuns();
  if (tab === 'insights') refreshInsights();
}

function updateBatchProgress() {
  const card = $('batch-progress'), run = progressRun;
  card.hidden = !run || run.id !== selectedRun || run.kind !== 'factory';
  if (card.hidden || currentTab !== 'runs') return;
  const live = ['starting', 'running'].includes(run.status), queued = run.status === 'queued';
  const p = run.pipeline || {}, summary = run.summary || {};
  const numeric = value => Number.isFinite(Number(value)) ? Math.max(0, Number(value)) : 0;
  const total = numeric(run.options?.max_tasks);
  const completed = numeric(live ? p.dispatched : summary.dispatched ?? p.dispatched);
  const integrated = live ? p.integrated : summary.integrated_this_run ?? p.integrated;
  const matching = live ? numeric(p.matching) : 0;
  const reviewing = live ? numeric(p.reviewing) : 0;
  const integrating = live ? numeric(p.integrating) : 0;
  const investigating = live ? numeric(p.investigating) : 0;
  const remaining = Math.max(0, total - completed - matching);
  const stale = live && (!connected || state?.factory_available === false || Date.now() - progressCheckedAt > 15000);
  const paused = live && p.rate_limit?.paused;
  const stopping = live && (run.stop_requested || weeklyBudget(run)?.stop_reason);
  const hasCounts = p.dispatched !== undefined || summary.dispatched !== undefined;
  const working = matching + reviewing + integrating + investigating;
  const finishing = live && hasCounts && !working && total > 0 && completed >= total;
  let phase = queued ? 'Waiting to start' : !live ? runOutcome(run).label
    : stopping ? 'Saving active work' : paused ? 'Cooling down'
    : p.stage || (!hasCounts ? 'Preparing the batch' : finishing ? 'Finishing batch' : working ? 'Work in motion' : 'Coordinating next steps');
  if (stale) phase = 'Reconnecting · last known progress';
  card.classList.toggle('is-flowing', live && !stale && !paused && !stopping && !p.stage && Boolean(working));
  card.classList.toggle('is-paused', Boolean(paused || stopping || stale));
  $('batch-phase').textContent = phase;
  $('batch-integrated').textContent = integrated === undefined ? '—' : count(integrated);
  $('batch-attempts').textContent = hasCounts ? count(completed) : '—';
  $('batch-limit').textContent = total ? ` / ${count(total)}` : '';
  const end = live ? Date.now() : Date.parse(run.ended_at);
  const seconds = Math.max(0, Math.floor((end - Date.parse(run.started_at)) / 1000));
  $('batch-elapsed').textContent = queued || !Number.isFinite(seconds) ? '—'
    : seconds < 60 ? `${seconds}s` : seconds < 3600 ? `${Math.floor(seconds / 60)}m ${seconds % 60}s`
    : `${Math.floor(seconds / 3600)}h ${Math.floor(seconds % 3600 / 60)}m`;
  const doneWidth = total ? Math.min(100, completed / total * 100) : 0;
  const activeWidth = total ? Math.min(100 - doneWidth, matching / total * 100) : 0;
  $('batch-track-done').style.width = `${doneWidth}%`;
  $('batch-track-active').style.width = `${activeWidth}%`;
  $('batch-track').setAttribute('aria-valuemax', total || 1);
  $('batch-track').setAttribute('aria-valuenow', Math.min(total, completed));
  $('batch-track').setAttribute('aria-valuetext', hasCounts
    ? `${completed} of ${total} attempts completed, ${matching} in flight; ${numeric(integrated)} functions integrated`
    : 'Waiting for attempt progress');
  $('batch-remaining').textContent = total
    ? `${count(remaining)} ${live || queued ? 'unassigned' : 'unused'}${matching ? ` · ${count(matching)} in flight` : ''}` : 'Budget unavailable';
  for (const [name, value] of Object.entries({matching, reviewing, integrating})) {
    $(`batch-${name}`).textContent = count(value);
    $(`batch-${name}-stage`).classList.toggle('is-active', value > 0);
  }
  $('batch-specialist').hidden = !investigating;
  let rule = 'Ends at the attempt limit or when eligible work runs out; reviews and final verification follow. Retries count toward the limit.';
  if (queued) rule = 'Starts when the coordinator is free. The attempt budget includes retries.';
  else if (!live) rule = summary.halted_reason || summary.stop_reason || (summary.final_check === 'passed'
    ? 'Batch finished · final game verification passed.' : 'Batch ended · see the log for verification and saved work.');
  else if (stopping) rule = 'No new attempts. Active work is being saved before the batch stops.';
  else if (paused) {
    const retry = Date.parse(p.rate_limit.retry_at);
    rule = Number.isFinite(retry) ? `Codex rate limit · automatic retry ${retry > Date.now() ? `at ${new Date(retry).toLocaleTimeString()}` : 'pending'}. Saved progress is retained.`
      : 'Codex rate limit · waiting to retry automatically. Saved progress is retained.';
  } else if (p.stage) rule = 'Batch progress is preserved while the coordinator completes this phase.';
  else if (hasCounts && completed >= total && total) rule = 'Attempt budget reached · finishing remaining reviews, integration and verification.';
  $('batch-end-rule').textContent = rule;
  const weekly = weeklyBudgetDetails(run);
  $('batch-weekly').hidden = !weekly;
  $('batch-weekly').textContent = weekly ? `${weekly}${live || queued ? ' · may end the batch before the attempt limit.' : ''}` : '';
}

async function renderRuns() {
  if (!state) return;
  if (!selectedRun || !state.runs.some(r => r.id === selectedRun)) selectedRun = state.runs[0]?.id || '';
  const options = state.runs.map(r => `<option value="${r.id}">${escape(date(r.created_at))} · ${r.kind === 'preflight' ? 'Setup check' : escape(runScope(r) + (r.kind === 'focused' && !r.options?.functions ? ' · Dedicated' : ''))} · ${escape(r.status)}${r.execution === 'host' ? ' · host history' : ' · VM'}</option>`).join('');
  $('run-select').innerHTML = options || '<option value="">No dashboard runs yet</option>';
  $('run-select').value = selectedRun;
  if (progressRun?.id !== selectedRun) {
    progressRun = state.runs.find(run => run.id === selectedRun) || null;
    progressCheckedAt = 0;
  }
  updateBatchProgress();
  $('copy-run-log').disabled = !selectedRun || runLogId !== selectedRun || !runLog;
  if (!selectedRun || currentTab !== 'runs') return;
  const requested = selectedRun;
  try {
    const run = await api(`/api/run?id=${encodeURIComponent(requested)}`);
    if (requested !== selectedRun) return;
    progressRun = run;
    progressCheckedAt = Date.now();
    updateBatchProgress();
    const outcome = runOutcome(run);
    const details = run.kind === 'factory' && ['queued', 'starting', 'running'].includes(run.status)
      ? `${run.options?.unit || 'All supported units'} · ${count(run.pipeline?.worker_limit ?? (Number(run.options?.workers || 0) + Number(run.options?.remote_workers || 0)))} workers`
      : runDetails(run);
    $('run-summary').innerHTML = `<span class="badge ${outcome.className}">${escape(outcome.label)}</span><span>${run.execution === 'host' ? 'Host history' : 'Build VM'}</span><span>${escape(details)}</span>`;
    if (run.kind === 'submission' && run.byte_check?.status) {
      const check = run.byte_check, measurement = document.createElement('div');
      measurement.className = `notice ${check.status === 'error' ? 'error' : ''}`;
      measurement.textContent = check.status === 'match'
        ? `Byte-exact match · ${formatBytes(check.expected_size)} · checked in ${check.elapsed_seconds}s. ${run.summary?.final_check === 'passed' ? 'Review and integration passed.' : 'Review and integration are separate steps; progress is shown below.'}`
        : check.status === 'diff'
          ? `${check.mismatched_bytes} differing bytes · ${check.actual_size}/${check.expected_size} bytes · checked in ${check.elapsed_seconds}s.`
          : `Compiler check failed: ${check.error || check.diagnostic || 'See the log below.'}`;
      $('run-summary').append(measurement);
    }
    $('stop-selected-run').hidden = !['queued','starting','running'].includes(run.status) || !['factory','focused','submission','region','donor'].includes(run.kind);
    $('stop-selected-run').disabled=pending || run.stop_requested;
    const failure = run.summary?.failure;
    $('run-error').hidden = !failure;
    $('run-error').textContent = failure ? `${failure.task} · ${failure.stage}: ${failure.message}` : '';
    const log = $('run-log'), atBottom = log.scrollHeight - log.scrollTop - log.clientHeight < 40;
    $('region-report').hidden = run.kind !== 'region' || !run.report;
    $('region-report-text').textContent = run.report || '';
    $('donor-report').hidden = run.kind !== 'donor' || !Number.isInteger(run.donor_scan?.compiled_files);
    $('donor-report-text').textContent = run.kind === 'donor' ? JSON.stringify({scan:run.donor_scan, result:run.donor_result, review:run.donor_review, integrated:run.donor_imported}, null, 2) : '';
    if (run.status === 'queued') $('stop-selected-run').textContent = run.stop_requested ? 'Cancelling…' : 'Cancel queued batch';
    else if (['region','donor'].includes(run.kind)) $('stop-selected-run').textContent = 'Stop after phase';
    else if (run.kind === 'submission') $('stop-selected-run').textContent = 'Stop before integration';
    else $('stop-selected-run').textContent = 'Stop after attempt';
    runLog = run.log || '';
    runLogId = requested;
    $('copy-run-log').disabled = !runLog;
    log.textContent = runLog || 'Starting the coordinator…';
    if (atBottom) log.scrollTop = log.scrollHeight;
  } catch (error) { fail(error); }
}

async function openFunction(unit, name) {
  const request = ++detailRequest;
  detailTask = {unit, name};
  $('detail-unit').textContent = unit;
  $('detail-title').textContent = name;
  $('detail-content').innerHTML = '<p class="empty">Reading source and saved experiments…</p>';
  if (!$('function-dialog').open) $('function-dialog').showModal();
  try {
    const detail = await api(`/api/task?unit=${encodeURIComponent(unit)}&function=${encodeURIComponent(name)}`);
    if (request !== detailRequest) return;
    const f = detail.task, comparison = detail.comparison;
    const releaseReason = f.review_retry_pending ? 'A review retry is already queued.'
      : f.open_dependencies.length ? `Waiting on shared blockers: ${f.open_dependencies.join(', ')}`
      : !connected || state?.factory_available === false ? 'Connect to the build VM to return this function to the queue.'
      : pending ? 'Another dashboard request is finishing. Reopen this function in a moment.' : '';
    $('detail-content').innerHTML = `<div class="detail-meta">${badge(visualStatus(f))}<span>0x${f.address.toString(16).toUpperCase()}</span><span>${formatBytes(f.size)}</span><span>${escape(f.compiler)}</span><span>${f.attempts} attempts</span>${f.status === 'blocked' && f.in_inventory ? `<button class="button quiet" id="release-task" ${releaseReason ? 'disabled' : ''} aria-describedby="release-message">${f.review_retry_pending ? 'Review retry queued' : f.can_retry_review ? 'Retry review' : 'Return to queue'}</button>` : ''}</div>${f.status === 'blocked' && f.in_inventory ? `<p id="release-message" class="muted" role="status">${escape(releaseReason)}</p>` : ''}${f.needs_deeper_work ? `<p class="notice stubborn-notice">Needs deeper work: ${f.normal_attempts} normal attempts followed by ${f.dedicated_attempts} dedicated matching attempts without an exact match.${f.dedicated_infrastructure_failures ? ` ${f.dedicated_infrastructure_failures} interrupted dedicated attempts excluded.` : ''}</p>` : ''}${f.last_failure ? `<div class="notice error">${escape(f.last_failure)}</div>` : ''}${f.next_experiment ? `<p class="muted"><strong>Next experiment:</strong> ${escape(f.next_experiment)}</p>` : ''}${comparison ? `<div class="comparison">Best saved experiment: <span class="mono">${comparison.mismatched_bytes} differing bytes</span> · ${comparison.actual_size} / ${comparison.expected_size} bytes · ${escape(comparison.compiler === 'mwcc' ? 'CodeWarrior' : 'ProDG')} ${escape(comparison.compiler_version)}<br><small>Historical search evidence. A fresh check is required before integration.</small></div>` : ''}<div class="code-columns"><section><div class="code-heading"><h3>ORIGINAL ASSEMBLY</h3><button type="button" class="button quiet small" id="copy-assembly">Copy assembly</button></div><pre tabindex="0">${escape(detail.assembly || 'No assembly listing is available for this function.')}</pre></section><section><div class="code-heading"><h3>${escape(detail.source_label.toUpperCase())}</h3><div class="code-copy-actions"><button type="button" class="button quiet small" id="copy-source">Copy C</button><button type="button" class="button quiet small" id="copy-header-context">Copy header context</button></div></div><pre tabindex="0">${escape(detail.source || 'No candidate has been saved. New attempts preserve their source and compiler experiments.')}</pre></section></div><p class="muted code-copy-help">${detail.header_context ? 'Paste header context before the C source; resolved local includes are omitted from the C copy.' : 'No separate saved header definitions are available.'}${detail.missing_headers?.length ? ` Includes not bundled: ${escape(detail.missing_headers.join(', '))}.` : ''}</p><p class="muted" id="detail-copy-status" role="status" aria-live="polite"></p>${f.can_retry_review ? '<p class="muted">A matched source patch is preserved. Retry review reuses it without spending another function attempt. The saved match will be reviewed in the next batch; you can queue it while this batch runs.</p>' : ''}<h3>Attempt history</h3>${detail.history.length ? detail.history.slice().reverse().map(a => `<article class="attempt"><div class="attempt-header"><strong>Attempt ${a.attempt}</strong><span class="badge ${a.status === 'matched' ? 'integrated' : 'blocked'}">${escape(a.status)}</span><span class="muted">${escape(a.failure_kind === 'none' ? 'exact match reported' : a.failure_kind)}</span></div><p>${escape(a.summary)}</p>${a.next_experiment ? `<p><strong>Next:</strong> ${escape(a.next_experiment)}</p>` : ''}${a.experiments?.length ? `<ul>${a.experiments.map(e => `<li>${escape(e)}</li>`).join('')}</ul>` : ''}${a.review?.summary ? `<p><strong>Review:</strong> ${escape(a.review.summary)}</p>` : ''}</article>`).join('') : '<p class="empty">No attempts recorded for this function.</p>'}${detail.log ? `<details><summary>Latest worker log</summary><pre class="log">${escape(detail.log)}</pre></details>` : ''}${detail.review_log ? `<details><summary>Latest reviewer log</summary><pre class="log">${escape(detail.review_log)}</pre></details>` : ''}`;
    for (const [id, text, label] of [
      ['copy-assembly', detail.assembly, 'Assembly'],
      ['copy-source', detail.source_copy ?? detail.source, 'C source'],
      ['copy-header-context', detail.header_context, 'Header context'],
    ]) {
      const button = $(id);
      button.disabled = !text;
      button.addEventListener('click', async () => {
        button.disabled = true;
        try {
          await navigator.clipboard.writeText(text);
          if (request === detailRequest) $('detail-copy-status').textContent = `${label} copied.`;
        } catch (error) {
          if (request === detailRequest) $('detail-copy-status').textContent = `Could not copy ${label.toLowerCase()}: ${error.message}`;
        } finally { button.disabled = false; }
      });
    }
    const focus = state?.runs.find(r => ['focused','submission'].includes(r.kind) && r.options.unit === unit && dedicatedTargets(r).includes(name) && ['starting','running'].includes(r.status));
    if (focus) {
      const button = document.createElement('button'); button.className='button quiet'; button.textContent=focus.kind === 'submission' ? 'View submitted replacement' : 'View dedicated attempt';
      button.onclick=() => {selectedRun=focus.id; $('function-dialog').close(); setTab('runs');};
      $('detail-content').prepend(button);
    } else if (f.status === 'blocked' && f.in_inventory && ['prodg', 'mwcc'].includes(f.compiler)) {
      const panel=document.createElement('section'); panel.className='focus-controls';
      panel.innerHTML='<h3>Dedicated attempt</h3><p class="muted">A stronger model investigates this function using its saved candidate, history, and compiler experiments. It can work alongside a batch; integration waits for the batch to finish.</p><div class="focus-fields"><label>New attempts <input id="focus-attempts" type="number" min="1" max="20" value="2"></label><label>Minutes per attempt <input id="focus-minutes" type="number" min="1" max="120" value="30"></label><button class="button" id="start-focus">Launch dedicated attempt</button></div>';
      $('detail-content').prepend(panel);
      $('start-focus').disabled=pending || !connected || state?.factory_available === false;
      $('start-focus').onclick=async () => {
        const result=await action('/api/run/start', {kind:'focused',unit,function:name,max_attempts:Number($('focus-attempts').value),agent_timeout_seconds:Number($('focus-minutes').value)*60}, 'Dedicated attempt started.');
        if(result){selectedRun=result.id; $('function-dialog').close(); setTab('runs');}
      };
    }
    if (!f.registered && f.in_inventory && ['prodg', 'mwcc'].includes(f.compiler) && ['ready','blocked'].includes(f.status)) {
      const panel = document.createElement('details');
      panel.className = 'submission-panel';
      panel.innerHTML = '<summary>Submit matching C replacement</summary><p class="muted">Paste your matching function and its declarations. This runs a compiler byte check and a brief independent review, then verifies the merged game build. Integration waits for any active batch.</p><form id="submission-form"><label>C source<textarea id="submission-source" rows="14" maxlength="200000" spellcheck="false" required></textarea></label><label>Header context / declarations (optional)<textarea id="submission-context" rows="8" maxlength="200000" spellcheck="false"></textarea></label><button class="button primary" type="submit" id="submit-source">Check and submit for review</button><p class="submission-error" id="submission-error" role="alert"></p></form>';
      $('detail-content').prepend(panel);
      $('submission-source').value = detail.source_copy ?? detail.source ?? '';
      $('submission-context').value = detail.header_context || '';
      $('submit-source').disabled = !connected || state?.factory_available === false;
      $('submission-form').addEventListener('submit', async event => {
        event.preventDefault();
        const button = $('submit-source');
        button.disabled = true;
        $('submission-error').textContent = '';
        try {
          const result = await api('/api/run/start', {kind:'submission', unit, function:name,
            source:$('submission-source').value, context:$('submission-context').value});
          if (state) state.runs = [result, ...state.runs.filter(run => run.id !== result.id)];
          selectedRun = result.id;
          $('function-dialog').close();
          setTab('runs');
          notify('Replacement submitted for byte checks and review.');
          await refresh();
        } catch (error) {
          if (request === detailRequest) $('submission-error').textContent = error.message;
        } finally { button.disabled = false; }
      });
    }
    $('release-task')?.addEventListener('click', async event => {
      const button = event.currentTarget;
      button.disabled = true;
      $('release-message').textContent = 'Returning function to the queue…';
      const result = await action('/api/task/release', {unit, function:name}, result => result.message);
      if (request !== detailRequest) return;
      if (result) {
        await openFunction(unit, name);
      } else {
        $('release-message').textContent = $('error').textContent || 'Another dashboard request is in progress. Please try again.';
        button.disabled = false;
      }
    });
  } catch (error) { $('detail-content').textContent = error.message; }
}

async function refresh() {
  if (polling) return;
  polling = true;
  updateFloorClock();
  try {
    state = await api('/api/state');
    connected = true;
    renderFactoryFloor(true);
    $('error').hidden = true;
    $('connection').textContent = 'LOCAL · CONNECTED';
    $('connection-dot').classList.add('online');
    renderSummary(); renderControls(); renderMap(); renderFunctions(); renderBlockers();
    if (currentTab === 'runs') await renderRuns();
    if (currentTab === 'insights') refreshInsights();
  } catch (error) {
    fail(error);
    $('connection').textContent = 'DISCONNECTED';
    $('connection-dot').classList.remove('online');
    connected = false;
    renderControls();
  } finally { polling = false; updateFloorClock(); }
}

$('refresh').addEventListener('click', refresh);
$('refresh').addEventListener('click', refreshVM);
$('vm-start').addEventListener('click', () => changeVM('start'));
$('vm-stop').addEventListener('click', () => changeVM('stop'));
$('vm-copy').addEventListener('click', async () => {
  const command = $('vm-ssh-command');
  try {
    await navigator.clipboard.writeText(command.value);
    notify('SSH command copied.');
  } catch {
    command.focus(); command.select();
    notify('SSH command selected. Press Ctrl+C or ⌘C to copy.');
  }
});
$('vm-ssh-command').addEventListener('click', event => event.currentTarget.select());
window.addEventListener('resize', () => state && renderMap());
$('browse-units').addEventListener('click', () => openUnitPicker('browse'));
$('choose-run-unit').addEventListener('click', () => openUnitPicker('batch'));
$('donor-map-unit').addEventListener('click', openDonor);
$('close-donor').addEventListener('click', () => $('donor-dialog').close());
$('donor-mode').addEventListener('change', () => {
  const scan = $('donor-mode').value === 'scan';
  $('donor-limits').disabled = scan;
  $('start-donor').textContent = scan ? 'Scan SDK sources' : 'Scan and import';
});
$('donor-form').addEventListener('submit', async event => {
  event.preventDefault();
  const result = await action('/api/run/start', {kind:'donor', unit:donorUnit, mode:$('donor-mode').value,
    max_functions:Number($('donor-limit').value), agent_timeout_seconds:Number($('donor-minutes').value)*60},
    'SDK session started. Compiler scan results and import progress are in Run log.');
  if (result) {$('donor-dialog').close(); selectedRun = result.id; setTab('runs');}
  else $('donor-error').textContent = $('error').textContent;
});
$('close-unit-picker').addEventListener('click', () => $('unit-dialog').close());
$('unit-picker-search').addEventListener('input', () => {unitPickerLimit = 50; renderUnitPicker();});
$('unit-picker-more').addEventListener('click', () => {unitPickerLimit += 50; renderUnitPicker();});
$('pick-all-units').addEventListener('click', () => {setBatchUnit(''); $('unit-dialog').close();});
$('unit-picker-results').addEventListener('click', event => {
  const button = event.target.closest('[data-pick-unit]');
  if (!button) return;
  if (unitPickerMode === 'batch') setBatchUnit(button.dataset.pickUnit);
  else selectUnit(button.dataset.pickUnit);
  $('unit-dialog').close();
});
for (const id of ['map-search','map-filter']) $(id).addEventListener(id === 'map-search' ? 'input' : 'change', () => state && renderMap());
$('reset-map').addEventListener('click', () => {$('map-search').value = ''; $('map-filter').value = 'all'; if (state) renderMap();});
$('show-unit-blocked').addEventListener('click', () => {
  $('status-filter').value = 'blocked'; $('search').value = ''; $('inventory-only').checked = false; page = 0;
  setTab('functions'); renderFunctions(); $('view-functions').scrollIntoView({block:'start'});
});
$('batch-map-unit').addEventListener('click', () => {
  if ($('run-fields').disabled) return;
  setBatchUnit(selectedUnit); $('control-heading').scrollIntoView({block:'start'}); $('choose-run-unit').focus();
});
$('map-home').addEventListener('click', () => state && selectUnit(''));
for (const id of ['search','status-filter','inventory-only']) $(id).addEventListener(id === 'search' ? 'input' : 'change', () => {page = 0; renderFunctions();});
$('sort-size').addEventListener('click', () => {descending = !descending; $('sort-size').textContent = `Size ${descending ? '↓' : '↑'}`; renderFunctions();});
$('page-prev').addEventListener('click', () => {page--; renderFunctions();});
$('page-next').addEventListener('click', () => {page++; renderFunctions();});
$('functions-body').addEventListener('click', event => {const button = event.target.closest('[data-function]'); if (button) openFunction(button.dataset.unit, button.dataset.function);});
for (const button of document.querySelectorAll('[data-tab]')) {
  button.addEventListener('click', () => setTab(button.dataset.tab));
  button.addEventListener('keydown', event => {if (!['ArrowLeft','ArrowRight'].includes(event.key)) return; event.preventDefault(); const tabs = ['functions','blockers','regions','runs','insights']; const next = tabs[(tabs.indexOf(currentTab) + (event.key === 'ArrowRight' ? 1 : tabs.length-1)) % tabs.length]; setTab(next); $(`tab-${next}`).focus();});
}
function activateMap(event) {
  const cell = event.target.closest('[data-map]');
  if (!cell) return;
  const item = mapItems[Number(cell.dataset.map)];
  if (item.unit) selectUnit(item.unit.name); else openFunction(item.task.unit, item.task.name);
}
$('treemap').addEventListener('click', activateMap);
$('treemap').addEventListener('keydown', event => {if (['Enter',' '].includes(event.key)) {event.preventDefault(); activateMap(event);}});
for (const eventName of ['pointerover','focusin']) $('treemap').addEventListener(eventName, event => {const cell = event.target.closest('[data-map]'); if (cell) {$('map-tooltip').textContent = cell.getAttribute('aria-label'); $('map-tooltip').hidden = false;}});
for (const eventName of ['pointerleave','focusout']) $('treemap').addEventListener(eventName, () => $('map-tooltip').hidden = true);
$('close-detail').addEventListener('click', () => $('function-dialog').close());
$('region-search').addEventListener('input',renderRegions);
$('region-filter').addEventListener('change',renderRegions);
$('research-map-region').addEventListener('click',()=>openRegionOptions(selectedUnit));
$('view-regions').addEventListener('click',event=>{
  const run=event.target.closest('[data-region-run]');
  if(run){selectedRun=run.dataset.regionRun;setTab('runs');return;}
  const map=event.target.closest('[data-region-map]');
  if(map){selectUnit(map.dataset.regionMap);$('inventory-only').checked=false;setTab('functions');renderFunctions();return;}
  const button=event.target.closest('[data-research-region]');
  if(button && !button.disabled) openRegionOptions(button.dataset.researchRegion);
});
$('close-region').addEventListener('click',()=>$('region-dialog').close());
$('region-form').addEventListener('submit',async event=>{
  event.preventDefault();$('start-region').disabled=true;
  try {
    const result=await action('/api/run/start',{kind:'region',unit:researchUnit,
      agent_timeout_seconds:Number($('region-minutes').value)*60},'Region researcher started.');
    if(result){$('region-dialog').close();selectedRun=result.id;setTab('runs');}
    else $('region-error').textContent=$('error').textContent;
  } finally {$('start-region').disabled=false;}
});
$('unblock-unit').addEventListener('click', () => {
  const focus = state?.runs.find(r => r.kind === 'focused' && r.options.unit === selectedUnit && ['starting','running'].includes(r.status));
  if (focus) { selectedRun = focus.id; setTab('runs'); return; }
  unblockUnit = selectedUnit;
  const targets = blockedTargets(unblockUnit);
  $('unblock-file').textContent = unblockUnit;
  $('unblock-title').textContent = `Unblock ${targets.length} function${targets.length === 1 ? '' : 's'}`;
  $('unblock-targets').innerHTML = targets.map(f => `<li>${escape(f.name)} <span class="muted">${formatBytes(f.size)}</span></li>`).join('');
  $('unblock-error').textContent = '';
  $('unblock-dialog').showModal();
});
$('close-unblock').addEventListener('click', () => $('unblock-dialog').close());
$('unblock-form').addEventListener('submit', async event => {
  event.preventDefault();
  $('start-unblock').disabled = true;
  try {
    const result = await action('/api/run/start', {kind:'focused',scope:'unit',unit:unblockUnit,
      max_attempts:Number($('unblock-passes').value),agent_timeout_seconds:Number($('unblock-minutes').value)*60},
      result => `Unblock session started for ${result.options.functions.length} functions.`);
    if (result) { $('unblock-dialog').close(); selectedRun=result.id; setTab('runs'); }
    else $('unblock-error').textContent = $('error').textContent;
  } finally { $('start-unblock').disabled = false; }
});
$('function-dialog').addEventListener('close', () => {detailRequest++; detailTask = null;});
$('run-form').addEventListener('submit', async event => {
  event.preventDefault();
  const options = {kind:'factory', unit:$('run-unit').value, workers:Number($('workers').value), remote_workers:Number($('remote-workers').value), max_tasks:Number($('max-tasks').value), max_attempts:Number($('max-attempts').value), agent_timeout_seconds:Number($('timeout').value) * 60};
  options.max_blocker_investigations = Number($('max-blocker-investigations').value);
  options.blocker_timeout_seconds = Number($('blocker-timeout').value) * 60;
  if ($('weekly-remaining-min').value !== '') options.weekly_remaining_min = Number($('weekly-remaining-min').value);
  const result = await action('/api/run/start', options, 'Batch queued. It will start automatically when the coordinator is free.');
  if (result) {selectedRun = result.id; setTab('runs');}
});
$('check-setup').addEventListener('click', async () => {const result = await action('/api/run/start', {kind:'preflight'}, 'Setup check started.'); if (result) {selectedRun = result.id; setTab('runs');}});
$('stop-run').addEventListener('click', () => {const run = activeRun(); if (run) action('/api/run/stop', {id:run.id}, result => result.message);});
$('sync-inventory').addEventListener('click', () => action('/api/queue/sync', {}, result => `Synced ${result.discovered} inventory functions.`));
$('run-select').addEventListener('change', () => {selectedRun = $('run-select').value; renderRuns();});
function openBatchLog(event) {
  const button = event.target.closest('[data-batch-run]');
  if (!button || button.disabled) return;
  selectedRun = button.dataset.batchRun;
  setTab('runs');
  $('view-runs').scrollIntoView({block:'nearest'});
}
$('recent-batches').addEventListener('click', openBatchLog);
$('queued-batches').addEventListener('click', event => {
  const cancel = event.target.closest('[data-cancel-batch]');
  if (cancel && !cancel.disabled) action('/api/run/stop', {id:cancel.dataset.cancelBatch}, result => result.message);
  else openBatchLog(event);
});
$('copy-run-log').addEventListener('click', async () => {
  if (!runLog || runLogId !== selectedRun) return;
  try {
    await navigator.clipboard.writeText(runLog);
    notify('Run log copied.');
  } catch {
    const log = $('run-log');
    log.focus();
    const selection = window.getSelection(), range = document.createRange();
    range.selectNodeContents(log);
    selection.removeAllRanges(); selection.addRange(range);
    notify('Run log selected. Press Ctrl+C or ⌘C to copy.');
  }
});
$('blockers-list').addEventListener('click', async event => {
  const inspect = event.target.closest('[data-blocker-log]');
  if (inspect) {
    const request = ++blockerRequest;
    $('blocker-title').textContent = inspect.dataset.blockerLog;
    $('blocker-log').textContent = 'Loading investigation…';
    $('blocker-dialog').showModal();
    try {
      const detail = await api(`/api/blocker?key=${encodeURIComponent(inspect.dataset.blockerLog)}`);
      if (request !== blockerRequest) return;
      const job = detail.blocker.investigation;
      $('blocker-log').textContent = [job?.summary, job?.input_needed, detail.result ? JSON.stringify(detail.result, null, 2) : '', detail.patch, detail.log].filter(Boolean).join('\n\n');
    } catch (error) { if (request === blockerRequest) $('blocker-log').textContent = error.message; }
    return;
  }
  const retry = event.target.closest('[data-investigate]');
  if (retry) { await action('/api/blocker/investigate', {key:retry.dataset.investigate}, result => result.message); return; }
  const button = event.target.closest('[data-resolve]');
  if (!button) return;
  $('resolve-key').textContent = button.dataset.resolve; $('resolution-evidence').value = ''; $('resolve-error').textContent = ''; $('resolve-dialog').showModal();
});
$('close-blocker').addEventListener('click', () => $('blocker-dialog').close());
$('blocker-dialog').addEventListener('close', () => { blockerRequest++; });
$('copy-blocker-log').addEventListener('click', async () => {
  try { await navigator.clipboard.writeText($('blocker-log').textContent); notify('Investigation log copied.'); }
  catch { notify('Clipboard unavailable. Select the investigation text to copy it.'); }
});
$('close-resolve').addEventListener('click', () => $('resolve-dialog').close());
$('resolve-form').addEventListener('submit', async event => {
  event.preventDefault();
  const result = await action('/api/blocker/resolve', {key:$('resolve-key').textContent, evidence:$('resolution-evidence').value}, result => `Resolution recorded. ${result.released} functions returned to the queue.`);
  if (result) $('resolve-dialog').close(); else $('resolve-error').textContent = $('error').textContent;
});
renderControls();
refresh();
refreshVM();
setInterval(() => {if (!document.hidden) {refresh(); refreshVM();}}, 3000);
document.addEventListener('visibilitychange', () => {if (!document.hidden) {refresh(); refreshVM();}});

$('stop-selected-run').addEventListener('click', () => {if(selectedRun) action('/api/run/stop', {id:selectedRun}, result=>result.message);});
