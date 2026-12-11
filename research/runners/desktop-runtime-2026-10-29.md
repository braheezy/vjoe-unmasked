# Desktop runner runtime recovery

The initial desktop batch returned 13 matched candidates whose read-only reviewers
could not start a shell inside Docker, plus five candidates blocked by ProDG
object-generation failures. Those infrastructure failures are distinct from a
rejection of the proposed C.

## Review placement

Read-only review runs on the Lima coordinator. The Docker seccomp policy remains
unchanged. New job code defers review; the bootstrap wrapper returns a temporary
failure without starting an agent for legacy snapshot reviewer invocations. The
existing coordinator then reviews the saved match in its working read-only
sandbox. Infrastructure-only negative reviews are classified separately from
semantic rejection. Saved source, review events and original failed reviews are
retained. Recovery rechecks promoted-source bytes before re-review, with no new
matching attempt.

## ProDG executable path

On the Fedora x86-64 desktop, the identical ProDG 3.9.3 NgcAs.exe binary
(SHA-256 `83978d5025899b39a6d532a6e54cb79fcb80838fab756130f8529b29e6048679`)
segfaulted when launched from a long physical per-job compiler directory, even
with a short working directory. The same file ran from the short cache path;
a long alias pointing to that short physical path also ran. This isolates the
physical executable path, not compiler version or C codegen.

The bootstrap now creates a job-private compiler directory under `/state/t/c-*`
and links the job's compiler location to it before provisioning. Mutable compiler
configuration is still private; the shared download cache is not edited.
A real-object compile probe runs before agent work, including for old snapshots.
Compiler profiles, flags, original inputs, relocation handling and byte comparisons
remain unchanged.

Native ordinary rechecks of the five preserved candidates after the path repair:

| Function | Result |
| --- | --- |
| `game/stage_scene_events_028_054_front/fn_8014419C` | MATCH, 260 bytes |
| `game/actor_controller_18_97/fn_8006667C` | MATCH, 268 bytes |
| `game/save_card_service/fn_80008B30` | DIFF, 260 compiled / 264 original bytes |
| `game/actor_controller_05_front/fn_8002E4B0` | DIFF, 256 compiled / 264 original bytes |
| `game/wrapped_actor_geometry/fn_8003307C` | DIFF, 268 bytes, 77 differing bytes |

Thus the final three still require source work, but object generation now works.
The two exact candidates also passed ordinary scratch and promoted-source checks
in their coordinator workspaces and require independent review/integration.

Detailed recovery logs and receipts are retained under
`build/GVJE08/harness/dashboard/runs/071ddd4f40ba4a53a5851cc369b91f23/`:
`remote-review-recovery/` and `remote-tooling-recovery/`. Native compiler rechecks
are retained in the desktop volume at `/state/runtime-rechecks.json` and each
job's scratch experiment directory. No historical compiler failure is relabeled
as a successful check; fresh checks are recorded separately.

## Recovery outcome

All 13 namespace-blocked reviews were retried on Lima after fresh byte checks
and approved. Both additional exact candidates also received independent approval;
old negative reviews and the missing-evidence review remain in history. The
coordinator resumed their ordinary serial integration and original-DOL checks.
Seven stale ProDG runtime blocker keys were resolved under coordinator/source
locks after checking the current original DOL checksum. The three genuine DIFF
candidates remain unfinished and retain their source/history for further work.
The bootstrap/runtime and concurrency regression checks pass (15 focused tests).
