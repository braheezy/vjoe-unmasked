# Concurrent batch throughput regression

The October 27 four-local-worker run `9fca4cf59a144e7dbd233c0780948e4a`
integrated 197 functions in 163 minutes (1.21/minute). The October 29 shared-pool
run `071ddd4f40ba4a53a5851cc369b91f23` integrated 74 in 233 minutes
(0.32/minute). These are whole-run rates, not size-normalized comparisons.

During run `174d245d68174ecaa8861dfc63233a20`, ten matching slots were
reported while only one remote job had reached the broker after about nine
minutes. Seven other remote packages were still being constructed. Each copied
roughly 4,572 assembly snippets and 1,428 research files. A full canonical relink
was also running after the first integrated function, holding the source lock
needed by further worker preparation. A completed remote job could therefore
coexist with idle desktop capacity and busy coordinator preparation.

Changes:

- Send assigned-unit assembly, shared sources/headers/config, and research
  reports; omit unrelated assembly and generated region artifacts. Preserve
  repository bundle and normal independent runner checkout/verification.
- Limit concurrent remote preparation to two per batch and use gzip level 1.
- Coalesce approved results before the full canonical DOL gate: up to current
  worker capacity (bounded 2–16), flush when workers drain, or after 180 seconds.
  Individual byte checks, rollback, and full DOL verification remain required
  before publishing integration to the canonical ledger.
- Bound simultaneous Lima reviews to two and report preparation, matching,
  review, and total in-flight work separately.

A saved real workspace packaged with the narrowed snapshot in 21.02 seconds:
14.56 seconds snapshot, 1,764 files, 6.9 MiB archive. This is a preparation
measurement, not proof of restored end-to-end decompilation throughput.
Seventeen focused tests cover reservation races, coalescing/final flush,
rollback, shared slots, runner setup and snapshot context preservation.

Running coordinator processes retain their loaded Python code. Changes take
effect on subsequent batches; do not kill active agents to refresh the harness.

## October 30 follow-up

The previous coalescing rule still verified every two results with a two-worker
pool, and flushed whenever workers drained between admissions. Replaced it with
a 16-result boundary, true exhaustion/budget flush, and a ten-minute fallback.
Machine admission limits each batch to two remote preparations; FIFO waiters
prevent a busy batch reclaiming slots ahead of another waiting batch. Waiters
are process-fenced and expire when no longer refreshed.

Source extraction now indexes declarations and function starts once per exact
source content. This retains declaration order and excludes definitions appearing
after the target function. Content keys avoid stale compiler input after edits
that preserve size/timestamps on the shared filesystem. On 40 real replacement
functions, old/new compiler inputs were identical; initial measurement was
2.135 seconds versus 0.075 seconds. This is a source extraction measurement,
not a full-build benchmark.

Added safe resumption of drained concurrent batches: retain completed-attempt
and integration counts, the original total budget, and approved submissions.
Saved submissions are reattached only if canonical attempts/artifacts agree;
changed or foreign reservations require inspection. No automatic restart of
active coordinators: a previewed local reload helper requires explicit execution.
