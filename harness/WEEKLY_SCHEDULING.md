# Weekly decomp scheduling

`weekly_schedule.py` is the decision gate for the two paused Forge routines.
It consumes a live JSON snapshot and emits proposed Paperclip operations; it
does not mutate Paperclip or start the factory. This keeps fixture tests and
setup dry-runs safe.

The Sunday routine uses `action: "plan"`. The Monday/Wednesday/Friday routine
uses `action: "release"`. Both must collect fresh queue, dependency, preflight,
outcome, batch, verification, and accounting state. The required accounting
sources are `paperclip`, `harness_worker`, and `harness_reviewer`. Every source
must be available, complete, priced, and scoped to the decision's exact
`week_key`; a missing or stale accounting scope blocks both planning and release.
The weekly allowance and per-batch cost reserve must be positive values set by
Cid; neither has a default. Missing or unknown data exits 2 with no operations.

```sh
python3 harness/weekly_schedule.py snapshot.json
python3 -m unittest discover -s harness -p 'test_weekly_schedule.py'
```

Batch issues store the emitted `week_key`, `batch_key`, intended release date,
and reserve. Before applying an operation, the routine re-lists project issues
and skips an existing key. Planning carries all unfinished batches into its
three-batch capacity. Release promotes only the oldest eligible `backlog`
batch and emits nothing while any batch is `todo`, `in_progress`, or `in_review`,
or while Gauge verification is otherwise active.
Intended dates remain issue metadata; only routine cron triggers schedule work.

The only emitted factory command is explicitly bounded to four attempts, two
workers, one attempt per function, and 900 seconds per worker/reviewer. It is
limited to the known ProDG C units and cannot select `redhot/snd_seq2`.
Integration remains single-writer under Forge, followed by Gauge verification;
compiler exceptions may be routed to Trace only within a batch's existing
bounds.

Operational limits: Paperclip routine scheduling depends on the host process
being available at the scheduled instant. `skip_missed` deliberately drops a
slot missed during downtime, and `skip_if_active` suppresses overlap without a
later burst. Paused routines and disabled timer heartbeats do not run at all.
Activation remains a separate Cid decision after Gauge verifies this setup and
Cid supplies the allowance and priced nested-usage feed.
