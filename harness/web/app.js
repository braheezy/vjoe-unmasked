import {treemap, formatBytes, filterFunctions} from './layout.js';

const $ = id => document.getElementById(id);
const escape = value => String(value ?? '').replace(/[&<>"']/g, char => ({'&':'&amp;', '<':'&lt;', '>':'&gt;', '"':'&quot;', "'":'&#39;'}[char]));
const count = value => Number(value || 0).toLocaleString();
const percent = value => Number(value || 0).toFixed(2) + '%';
const date = value => value ? new Date(value).toLocaleString(undefined, {month:'short', day:'numeric', hour:'2-digit', minute:'2-digit'}) : '—';
const statusNames = {integrated:'In C', ready:'Ready', claimed:'Working', submitted:'In review', blocked:'Blocked', unclassified:'Needs compiler', unscaffolded:'Outside inventory'};
const colors = {integrated:'#3b9976', ready:'#303d4d', claimed:'#439bbf', submitted:'#8971b8', blocked:'#a87d43', unclassified:'#494136', unscaffolded:'#29333f'};
const badge = status => `<span class="badge ${escape(status)}">${escape(statusNames[status] || status)}</span>`;
let state = null, selectedUnit = '', page = 0, descending = true, currentTab = 'functions';
let selectedRun = '', pending = false, connected = false, polling = false, mapSignature = '', runOptionsSignature = '', toastTimer;
let runLog = '', runLogId = '';
let batchHistorySignature = '';
let detailTask = null, detailRequest = 0, mapItems = [];
let blockerRequest = 0;
let vmState = null, vmPending = '', vmConnected = false, vmPolling = false, vmRequestError = '';
const PAGE_SIZE = 12;

async function api(path, body) {
  const response = await fetch(path, body === undefined ? {cache:'no-store'} : {
    method:'POST', headers:{'Content-Type':'application/json', 'X-Factory-Token':state?.csrf_token || ''}, body:JSON.stringify(body)
  });
  let value;
  try { value = await response.json(); } catch { throw new Error(`Server returned ${response.status}; check the dashboard terminal.`); }
  if (!response.ok) throw new Error(value.error || `Request failed (${response.status})`);
  return value;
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
  if (run.kind !== 'focused') return unit;
  return run.options?.functions ? `${unit} · ${dedicatedTargets(run).length} functions · Unblock` : `${unit}/${run.options.function}`;
}
function blockedTargets(unit) {
  return (state?.functions || []).filter(f => f.unit === unit && f.status === 'blocked' && f.in_inventory && f.compiler === 'prodg');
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

function activeRun() { return state?.runs.find(run => !['focused','submission','region'].includes(run.kind) && ['starting','running'].includes(run.status)); }
function busy() { return pending || !state || !connected || state.factory_available === false || state.coordinator_busy || Boolean(activeRun()); }

function recentBatches() {
  return (state?.runs || []).filter(run => ['factory','focused','submission','region'].includes(run.kind) && run.execution !== 'host').slice(0, 5);
}

function weeklyBudget(run) { return run?.summary?.weekly_budget || run?.weekly_budget; }

function weeklyBudgetDetails(run) {
  const usage = weeklyBudget(run), floor = run?.options?.weekly_remaining_min;
  if (floor === undefined || floor === null) return '';
  const remaining = usage?.remaining_percent;
  return `${Number.isFinite(remaining) ? `${remaining}% weekly remaining` : 'Weekly usage pending'} · stop at ${floor}%`;
}

function runOutcome(run) {
  if (['starting', 'running'].includes(run.status)) return {label: run.stop_requested || weeklyBudget(run)?.stop_reason ? 'Stopping' : 'Running', className: 'claimed'};
  if (run.status === 'failed' || (Number.isInteger(run.exit_code) && run.exit_code !== 0)
      || run.summary?.halted_reason || run.summary?.final_check === 'failed') return {label: 'Failed', className: 'failed'};
  if (run.status === 'interrupted') return {label: state?.factory_available === false ? 'Unavailable' : 'Interrupted', className: 'blocked'};
  const stopReason = run.summary?.stop_reason || weeklyBudget(run)?.stop_reason;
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
  if (['starting', 'running'].includes(run.status) && run.pipeline) {
    const pipeline = run.pipeline;
    if (run.kind === 'focused') details.push(`${pipeline.stage} · ${run.options?.functions ? 'pass' : 'attempt'} ${pipeline.attempt}/${pipeline.attempt_limit}`);
    else if (['region','submission'].includes(run.kind)) details.push(pipeline.stage);
    else details.push(`${count(pipeline.matching)} working · ${count(pipeline.reviewing)} reviewing · ${count(pipeline.integrating)} integrating`);
    if (run.options?.functions) details.push(`${count(pipeline.matched)} / ${count(pipeline.targeted)} matched`);
    if (pipeline.investigating) details.push('1 blocker specialist active');
    if (!['region','submission'].includes(run.kind)) details.push(`${count(pipeline.integrated)} integrated`);
  }
  if (Number.isInteger(summary?.integrated_this_run)) details.push(`${count(summary.integrated_this_run)} integrated`);
  if (Number.isInteger(summary?.dispatched)) details.push(`${count(summary.dispatched)} function attempts`);
  if (run.options?.functions && summary) details.push(`${summary.passes || 0} shared passes · ${summary.matched || 0} matched · ${summary.still_blocked || 0} still blocked · ${summary.pending_integration || 0} awaiting review/integration`);
  if (run.kind === 'focused') details.push(`Dedicated · ${run.options.model || 'stronger model'} · ${run.options.reasoning_effort || 'xhigh'}`);
  if (run.kind === 'submission') details.push('User-supplied C · byte check and review');
  if (run.kind === 'region') details.push(`Researcher · ${run.options.model || 'project role'} · ${run.options.reasoning_effort || 'xhigh'}`);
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
  renderGroupAction();
  renderRegions();
  renderVM();
  renderBatchHistory();
  const active = activeRun(), research = activeResearch(), locked = busy();
  const budget = weeklyBudget(active), budgetStopping = Boolean(budget?.stop_reason);
  const latest = recentBatches()[0], latestOutcome = latest ? runOutcome(latest) : null;
  $('run-fields').disabled = locked;
  $('start-run').disabled = locked;
  $('check-setup').disabled = locked;
  $('sync-inventory').disabled = locked;
  $('start-run').innerHTML = active ? 'Run in progress' : '<span>▶</span> Start batch';
  $('stop-run').hidden = !active || active.kind !== 'factory';
  $('stop-run').disabled = pending || Boolean(active?.stop_requested) || budgetStopping;
  $('stop-run').textContent = active?.stop_requested || budgetStopping ? 'Stopping after batch…' : 'Stop after current batch';
  $('run-status').textContent = state?.factory_available === false ? 'VM unavailable' : active?.stop_requested || budgetStopping ? 'Stopping' : active ? active.kind === 'preflight' ? 'Checking' : 'Running' : state?.coordinator_busy ? research ? 'Preparing units' : 'External run' : latestOutcome ? `Last: ${latestOutcome.label}` : 'Idle';
  $('run-status').className = `badge ${active || state?.coordinator_busy ? 'claimed' : state?.factory_available === false ? '' : latestOutcome?.className || ''}`;
  $('run-message').textContent = state?.factory_available === false ? state.factory_message : budgetStopping ? `${budget.stop_reason === 'weekly budget reached' ? 'Weekly budget reached.' : 'Weekly usage check unavailable.'} Active agents will finish; unreviewed matches are saved for the next batch.` : active?.stop_requested ? 'The current batch and final verification will finish before stopping.'
    : active ? `${active.kind === 'preflight' ? 'Setup check' : 'Factory run'} started ${date(active.started_at || active.created_at)}. Output is in Run log.`
    : state?.coordinator_busy ? research ? 'Region preparation owns the build while verifying new source units. Progress is in Run log.' : 'A coordinator started outside this dashboard owns the repository.' : latest ? `Last batch: ${runDetails(latest)}. Select it in Recent batches to open the log.` : 'Batches run in the VM. The attempt budget includes retries.';
  const usageText = weeklyBudgetDetails(active);
  $('weekly-budget-status').hidden = !usageText;
  $('weekly-budget-status').textContent = usageText + (budget?.checked_at ? ` · checked ${date(budget.checked_at)}` : '') + (budget?.error ? ` · ${budget.error}` : '');
  if (!state) return;
  const supported = state.units.filter(unit => unit.inventory_functions && unit.name !== 'redhot/snd_seq2');
  const signature = supported.map(u => u.name).join('|');
  if (signature !== runOptionsSignature) {
    const previous = $('run-unit').value;
    $('run-unit').innerHTML = '<option value="">All supported units</option>' + supported.map(u => `<option value="${escape(u.name)}">${escape(u.name)}</option>`).join('');
    if (supported.some(u => u.name === previous)) $('run-unit').value = previous;
    runOptionsSignature = signature;
  }
}

function renderVM() {
  const status = vmPending || vmState?.operation || vmState?.status || 'checking';
  const names = {checking:'Checking', missing:'Not created', running:'Running', stopped:'Stopped', starting:'Starting', stopping:'Stopping', unavailable:'Unavailable', broken:'Error'};
  const locked = !vmConnected || !connected || Boolean(vmPending || vmState?.operation) || !vmState?.available;
  $('vm-name').textContent = vmState?.name || 'vjoe-factory';
  $('vm-status').textContent = names[status] || status;
  $('vm-status').className = `badge ${status === 'running' ? 'integrated' : ['starting','stopping'].includes(status) ? 'claimed' : ['unavailable','broken'].includes(status) ? 'blocked' : ''}`;
  $('vm-start').disabled = locked || vmState?.status === 'running';
  $('vm-stop').disabled = locked || !vmState?.exists || vmState?.status === 'stopped' || state?.coordinator_busy || Boolean(state?.runs.some(r => ['starting','running'].includes(r.status)));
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
  const compiler = state.compiler_config;
  $('compiler-summary').textContent = compiler
    ? `${compiler.scope || 'Game C'} · ${compiler.compiler === 'prodg' ? 'ProDG' : compiler.compiler} ${compiler.version} · ${(compiler.flags || []).join(' ')}`
    : 'Game C compiler settings unavailable';
  $('coverage').innerHTML = percent(total.source_percent).replace('%', '<span>%</span>');
  $('coverage-meter').style.width = `${Math.min(100, total.source_percent)}%`;
  $('coverage-caption').textContent = `${formatBytes(total.registered_bytes)} / ${formatBytes(total.code_bytes)} code`;
  $('matched').innerHTML = `${count(total.registered_functions)} <span>/ ${count(total.functions)}</span>`;
  $('ready').textContent = count(total.ready);
  $('inventory-caption').textContent = `${count(total.inventory_functions)} functions in the factory inventory`;
  $('blocked').textContent = count(total.statuses.blocked);
  const blockers = state.blockers.filter(b => b.status === 'open').length;
  $('blocked-caption').textContent = `${blockers} shared blocker${blockers === 1 ? '' : 's'} · specialists investigate during batches`;
  $('function-count').textContent = count(total.inventory_functions);
  $('blocker-count').textContent = blockers;
  $('last-updated').textContent = `Updated ${new Date(state.updated_at).toLocaleTimeString()}`;
  $('lanes-list').innerHTML = state.units.filter(u => u.inventory_functions).map(u => {
    const progress = u.code_bytes ? u.registered_bytes / u.code_bytes * 100 : 0;
    return `<button class="lane ${selectedUnit === u.name ? 'current' : ''}" data-unit="${escape(u.name)}"><span class="lane-heading"><span>${escape(u.name.split('/').pop())}</span><span>${percent(progress)}</span></span><div class="meter"><span style="width:${progress}%"></span></div><span class="lane-meta"><span>${u.name === 'redhot/snd_seq2' ? 'Awaiting C++ adapter' : `${u.ready} ready · ${u.blocked} blocked`}</span><span>${u.registered_functions}/${u.functions} in C</span></span></button>`;
  }).join('');
  $('lane-count').textContent = state.units.filter(u => u.inventory_functions).length;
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

function selectUnit(unit) {
  selectedUnit = unit;
  page = 0;
  $('map-tooltip').hidden = true;
  if (unit && !state.units.find(u => u.name === unit)?.inventory_functions) $('inventory-only').checked = false;
  renderMap(); renderFunctions(); renderSummary();
}

function renderMap() {
  renderGroupAction();
  renderRegions();
  const signature = JSON.stringify([selectedUnit, state.units, state.functions.filter(f => f.unit === selectedUnit).map(f => [f.name,f.status])]);
  if (signature === mapSignature) return;
  mapSignature = signature;
  const unit = state.units.find(u => u.name === selectedUnit);
  $('map-selection').textContent = selectedUnit ? `/ ${selectedUnit}` : '';
  $('map-bytes').textContent = formatBytes(unit?.code_bytes ?? state.totals.code_bytes);
  $('map-caption').textContent = selectedUnit ? 'Each rectangle is a function. Select one to inspect its source and attempts.' : 'Area represents code size. Select a unit to explore its functions.';
  const items = selectedUnit ? state.functions.filter(f => f.unit === selectedUnit).map(f => ({id:f.name,value:f.size,task:f}))
    : state.units.filter(u => u.code_bytes).map(u => ({id:u.name,value:u.code_bytes,unit:u}));
  mapItems = treemap(items);
  $('treemap').innerHTML = mapItems.map((item, index) => {
    const x = item.x + 1, y = item.y + 1, width = Math.max(0, item.width - 2), height = Math.max(0, item.height - 2);
    const ratio = item.unit ? item.unit.registered_bytes / item.unit.code_bytes : item.task.registered ? 1 : 0;
    const status = item.task?.status || 'unscaffolded';
    const text = item.unit ? item.unit.name : item.task.name;
    const short = text.length > Math.floor((width - 14) / 6.4) ? text.slice(0, Math.max(0, Math.floor((width - 14) / 6.4) - 1)) + '…' : text;
    const tooltip = `${text}\n${formatBytes(item.value)} · ${item.unit ? `${percent(ratio * 100)} source coverage` : statusNames[status]}`;
    return `<g class="map-cell" data-map="${index}" tabindex="0" role="button" aria-label="${escape(tooltip)}"><title>${escape(tooltip)}</title><rect x="${x}" y="${y}" width="${width}" height="${height}" rx="2" fill="${colors[status]}"/>${item.unit && ratio > 0 ? `<rect x="${x}" y="${y}" width="${width * ratio}" height="${height}" rx="1" fill="${colors.integrated}" stroke="none"/>` : ''}${width > 65 && height > 27 ? `<text x="${x + 8}" y="${y + 18}">${escape(short)}</text>${height > 46 ? `<text class="cell-sub" x="${x + 8}" y="${y + 35}">${escape(formatBytes(item.value))}${width > 145 && item.unit ? ` · ${percent(ratio * 100)}` : ''}</text>` : ''}` : ''}</g>`;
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
  $('functions-body').innerHTML = visible.length ? visible.map(f => `<tr><td><button class="function-name" data-unit="${escape(f.unit)}" data-function="${escape(f.name)}">${escape(f.name)}</button><div class="unit-name">${escape(f.unit)} · 0x${f.address.toString(16).toUpperCase()}</div></td><td>${badge(f.status)}</td><td class="mono">${formatBytes(f.size)}</td><td class="mono muted">${f.attempts || '—'}</td><td class="detail-col"><button class="text-button" data-unit="${escape(f.unit)}" data-function="${escape(f.name)}" aria-label="Inspect ${escape(f.name)}">↗</button></td></tr>`).join('')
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
  for (const name of ['functions','blockers','regions','runs']) {
    $(`view-${name}`).hidden = name !== tab;
    $(`tab-${name}`).setAttribute('aria-selected', String(name === tab));
    $(`tab-${name}`).tabIndex = name === tab ? 0 : -1;
  }
  if (tab === 'runs') renderRuns();
}

async function renderRuns() {
  if (!state) return;
  if (!selectedRun || !state.runs.some(r => r.id === selectedRun)) selectedRun = state.runs[0]?.id || '';
  const options = state.runs.map(r => `<option value="${r.id}">${escape(date(r.created_at))} · ${r.kind === 'preflight' ? 'Setup check' : escape(runScope(r) + (r.kind === 'focused' && !r.options?.functions ? ' · Dedicated' : ''))} · ${escape(r.status)}${r.execution === 'host' ? ' · host history' : ' · VM'}</option>`).join('');
  $('run-select').innerHTML = options || '<option value="">No dashboard runs yet</option>';
  $('run-select').value = selectedRun;
  $('copy-run-log').disabled = !selectedRun || runLogId !== selectedRun || !runLog;
  if (!selectedRun || currentTab !== 'runs') return;
  const requested = selectedRun;
  try {
    const run = await api(`/api/run?id=${encodeURIComponent(requested)}`);
    if (requested !== selectedRun) return;
    const outcome = runOutcome(run);
    $('run-summary').innerHTML = `<span class="badge ${outcome.className}">${escape(outcome.label)}</span><span>${run.execution === 'host' ? 'Host history' : 'Build VM'}</span><span>${escape(runDetails(run))}</span>`;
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
    $('stop-selected-run').hidden = !['starting','running'].includes(run.status) || !['factory','focused','submission','region'].includes(run.kind);
    $('stop-selected-run').disabled=pending || run.stop_requested;
    const failure = run.summary?.failure;
    $('run-error').hidden = !failure;
    $('run-error').textContent = failure ? `${failure.task} · ${failure.stage}: ${failure.message}` : '';
    const log = $('run-log'), atBottom = log.scrollHeight - log.scrollTop - log.clientHeight < 40;
    $('region-report').hidden = run.kind !== 'region' || !run.report;
    $('region-report-text').textContent = run.report || '';
    if (run.kind === 'region') $('stop-selected-run').textContent = 'Stop after phase';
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
    $('detail-content').innerHTML = `<div class="detail-meta">${badge(f.status)}<span>0x${f.address.toString(16).toUpperCase()}</span><span>${formatBytes(f.size)}</span><span>${escape(f.compiler)}</span><span>${f.attempts} attempts</span>${f.status === 'blocked' && f.in_inventory ? `<button class="button quiet" id="release-task" ${(busy() && !f.can_retry_review) || f.open_dependencies.length || f.review_retry_pending ? 'disabled' : ''}>${f.review_retry_pending ? 'Review retry queued' : f.can_retry_review ? 'Retry review' : 'Return to queue'}</button>` : ''}</div>${f.last_failure ? `<div class="notice error">${escape(f.last_failure)}</div>` : ''}${f.next_experiment ? `<p class="muted"><strong>Next experiment:</strong> ${escape(f.next_experiment)}</p>` : ''}${comparison ? `<div class="comparison">Best saved experiment: <span class="mono">${comparison.mismatched_bytes} differing bytes</span> · ${comparison.actual_size} / ${comparison.expected_size} bytes · ProDG ${escape(comparison.compiler_version)}<br><small>Historical search evidence. A fresh check is required before integration.</small></div>` : ''}<div class="code-columns"><section><div class="code-heading"><h3>ORIGINAL ASSEMBLY</h3><button type="button" class="button quiet small" id="copy-assembly">Copy assembly</button></div><pre tabindex="0">${escape(detail.assembly || 'No assembly listing is available for this function.')}</pre></section><section><div class="code-heading"><h3>${escape(detail.source_label.toUpperCase())}</h3><div class="code-copy-actions"><button type="button" class="button quiet small" id="copy-source">Copy C</button><button type="button" class="button quiet small" id="copy-header-context">Copy header context</button></div></div><pre tabindex="0">${escape(detail.source || 'No candidate has been saved. New attempts preserve their source and compiler experiments.')}</pre></section></div><p class="muted code-copy-help">${detail.header_context ? 'Paste header context before the C source; resolved local includes are omitted from the C copy.' : 'No separate saved header definitions are available.'}${detail.missing_headers?.length ? ` Includes not bundled: ${escape(detail.missing_headers.join(', '))}.` : ''}</p><p class="muted" id="detail-copy-status" role="status" aria-live="polite"></p>${f.can_retry_review ? '<p class="muted">A matched source patch is preserved. Retry review reuses it without spending another function attempt. The saved match will be reviewed in the next batch; you can queue it while this batch runs.</p>' : ''}<h3>Attempt history</h3>${detail.history.length ? detail.history.slice().reverse().map(a => `<article class="attempt"><div class="attempt-header"><strong>Attempt ${a.attempt}</strong><span class="badge ${a.status === 'matched' ? 'integrated' : 'blocked'}">${escape(a.status)}</span><span class="muted">${escape(a.failure_kind === 'none' ? 'exact match reported' : a.failure_kind)}</span></div><p>${escape(a.summary)}</p>${a.next_experiment ? `<p><strong>Next:</strong> ${escape(a.next_experiment)}</p>` : ''}${a.experiments?.length ? `<ul>${a.experiments.map(e => `<li>${escape(e)}</li>`).join('')}</ul>` : ''}${a.review?.summary ? `<p><strong>Review:</strong> ${escape(a.review.summary)}</p>` : ''}</article>`).join('') : '<p class="empty">No attempts recorded for this function.</p>'}${detail.log ? `<details><summary>Latest worker log</summary><pre class="log">${escape(detail.log)}</pre></details>` : ''}${detail.review_log ? `<details><summary>Latest reviewer log</summary><pre class="log">${escape(detail.review_log)}</pre></details>` : ''}`;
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
    } else if (f.status === 'blocked' && f.in_inventory && f.compiler === 'prodg') {
      const panel=document.createElement('section'); panel.className='focus-controls';
      panel.innerHTML='<h3>Dedicated attempt</h3><p class="muted">A stronger model investigates this function using its saved candidate, history, and compiler experiments. It can work alongside a batch; integration waits for the batch to finish.</p><div class="focus-fields"><label>New attempts <input id="focus-attempts" type="number" min="1" max="20" value="2"></label><label>Minutes per attempt <input id="focus-minutes" type="number" min="1" max="120" value="30"></label><button class="button" id="start-focus">Launch dedicated attempt</button></div>';
      $('detail-content').prepend(panel);
      $('start-focus').disabled=pending || !connected || state?.factory_available === false;
      $('start-focus').onclick=async () => {
        const result=await action('/api/run/start', {kind:'focused',unit,function:name,max_attempts:Number($('focus-attempts').value),agent_timeout_seconds:Number($('focus-minutes').value)*60}, 'Dedicated attempt started.');
        if(result){selectedRun=result.id; $('function-dialog').close(); setTab('runs');}
      };
    }
    if (!f.registered && f.in_inventory && f.compiler === 'prodg' && ['ready','blocked'].includes(f.status)) {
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
    $('release-task')?.addEventListener('click', async () => {
      const result = await action('/api/task/release', {unit, function:name}, result => result.message);
      if (result) openFunction(unit, name);
    });
  } catch (error) { $('detail-content').textContent = error.message; }
}

async function refresh() {
  if (polling) return;
  polling = true;
  try {
    state = await api('/api/state');
    connected = true;
    $('error').hidden = true;
    $('connection').textContent = 'LOCAL · CONNECTED';
    $('connection-dot').classList.add('online');
    renderSummary(); renderControls(); renderMap(); renderFunctions(); renderBlockers();
    await renderRuns();
  } catch (error) {
    fail(error);
    $('connection').textContent = 'DISCONNECTED';
    $('connection-dot').classList.remove('online');
    connected = false;
    renderControls();
  } finally { polling = false; }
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
$('map-home').addEventListener('click', () => state && selectUnit(''));
for (const id of ['search','status-filter','inventory-only']) $(id).addEventListener(id === 'search' ? 'input' : 'change', () => {page = 0; renderFunctions();});
$('sort-size').addEventListener('click', () => {descending = !descending; $('sort-size').textContent = `Size ${descending ? '↓' : '↑'}`; renderFunctions();});
$('page-prev').addEventListener('click', () => {page--; renderFunctions();});
$('page-next').addEventListener('click', () => {page++; renderFunctions();});
$('functions-body').addEventListener('click', event => {const button = event.target.closest('[data-function]'); if (button) openFunction(button.dataset.unit, button.dataset.function);});
$('lanes-list').addEventListener('click', event => {const button = event.target.closest('[data-unit]'); if (button) selectUnit(button.dataset.unit);});
for (const button of document.querySelectorAll('[data-tab]')) {
  button.addEventListener('click', () => setTab(button.dataset.tab));
  button.addEventListener('keydown', event => {if (!['ArrowLeft','ArrowRight'].includes(event.key)) return; event.preventDefault(); const tabs = ['functions','blockers','regions','runs']; const next = tabs[(tabs.indexOf(currentTab) + (event.key === 'ArrowRight' ? 1 : tabs.length-1)) % tabs.length]; setTab(next); $(`tab-${next}`).focus();});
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
  const options = {kind:'factory', unit:$('run-unit').value, workers:Number($('workers').value), max_tasks:Number($('max-tasks').value), max_attempts:Number($('max-attempts').value), agent_timeout_seconds:Number($('timeout').value) * 60};
  options.max_blocker_investigations = Number($('max-blocker-investigations').value);
  options.blocker_timeout_seconds = Number($('blocker-timeout').value) * 60;
  if ($('weekly-remaining-min').value !== '') options.weekly_remaining_min = Number($('weekly-remaining-min').value);
  const result = await action('/api/run/start', options, 'Factory batch started.');
  if (result) {selectedRun = result.id; setTab('runs');}
});
$('check-setup').addEventListener('click', async () => {const result = await action('/api/run/start', {kind:'preflight'}, 'Setup check started.'); if (result) {selectedRun = result.id; setTab('runs');}});
$('stop-run').addEventListener('click', () => {const run = activeRun(); if (run) action('/api/run/stop', {id:run.id}, result => result.message);});
$('sync-inventory').addEventListener('click', () => action('/api/queue/sync', {}, result => `Synced ${result.discovered} inventory functions.`));
$('run-select').addEventListener('change', () => {selectedRun = $('run-select').value; renderRuns();});
$('recent-batches').addEventListener('click', event => {
  const button = event.target.closest('[data-batch-run]');
  if (!button || button.disabled) return;
  selectedRun = button.dataset.batchRun;
  setTab('runs');
  $('view-runs').scrollIntoView({block:'nearest'});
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
