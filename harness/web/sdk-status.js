// Shared wording and navigation for module controls, scan results and live work.
export function sdkJobs(runs = [], family = null) {
  const active = runs.filter(r => r.kind === 'donor' && ['queued','starting','running'].includes(r.status)
    && (!family || (r.options?.library_family || 'sdk') === family));
  return {scan:active.find(r => r.options?.discovery || r.options?.mode === 'scan'),
    importing:active.find(r => !r.options?.discovery && r.options?.mode !== 'scan')};
}

export function sdkStatus(run, scan = run?.donor_scan) {
  if (!run) return '';
  if (run.options?.library_family === 'runtime') {
    return sdkStatus({...run,options:{...run.options,library_family:'sdk'}},scan)
      .replaceAll('SDK','runtime/MSL').replace('Use Import verified matches to check and import eligible C.',
        'Compiler classification and exact standalone checks are required before runtime C can be imported.');
  }
  const p = run.pipeline || {}, summary = run.summary || {};
  const discovery = run.options?.discovery || run.options?.mode === 'scan';
  if (discovery) {
    const completed = p.sdk_scan?.completed_recipes ?? scan?.completed_hypotheses;
    const total = p.sdk_scan?.total_recipes;
    const progress = Number.isInteger(completed) ? `${completed}${total ? ` / ${total}` : ''} compiler recipes checked. ` : '';
    if (['starting','queued'].includes(run.status)) return 'Preparing SDK scan. Scanning finds candidates; it does not import C or use Codex.';
    if (run.status === 'running') return `${progress}Comparing MKDD and Wind Waker SDK code. No Codex usage; imports are a separate step.`;
    if (scan?.partial) return 'Scan stopped with partial results saved. Complete a scan before importing its candidates.';
    return summary.failure?.message || `${scan?.exact_candidates ?? summary.exact_candidates ?? 'Saved'} exact candidates found. Use Import verified matches to check and import eligible C.`;
  }
  const matched = p.matched ?? summary.matched;
  const count = Number.isInteger(matched) ? `${matched} byte-exact functions. ` : '';
  if (p.stage?.startsWith('waiting for active function work')) {
    return `${count}Legacy integration wait: ${p.reason || 'waiting for active function work'}. Saved matches are retained.`;
  }
  if (p.stage === 'waiting for SDK integration lock or overlapping target' || p.stage === 'waiting to integrate verified SDK C' || p.stage === 'waiting to integrate donor imports') {
    return `${count}Waiting for canonical integration: ${p.reason || 'acquiring the integration lock'}. Unrelated matching can continue. Continues automatically.`;
  }
  if (p.stage === 'reviewing verified SDK C' || p.stage === 'reviewing donor imports') return `${count}Independent review in progress.`;
  if (p.stage?.includes('integrating') || p.stage?.includes('verifying')) return `${count}Checking the full game and integrating approved C.`;
  if (p.stage === 'checking saved SDK C') return `${p.completed || 0} / ${p.total || '?'} functions checked. ${count}Failures stay saved; passing functions continue together.`;
  if (p.stage === 'waiting for source snapshot') return 'Waiting for the current source snapshot. The import will continue automatically.';
  if (['starting','running','queued'].includes(run.status)) return `${count}${p.stage || 'Preparing SDK import'}.`;
  return summary.failure?.message || summary.reason || `${summary.imported || 0} functions imported.`;
}
