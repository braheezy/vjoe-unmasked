import copy
import unittest

from weekly_schedule import decide, fail_closed, SnapshotError


def snapshot(action: str = "plan") -> dict:
    return {
        "action": action,
        "now": "2026-09-27T09:00:00-07:00",
        "timezone": "America/Los_Angeles",
        "accounting": {
            "available": True,
            "week_key": "2026-W40",
            "weekly_allowance_cents": 1200,
            "batch_reserve_cents": 300,
            "sources": [
                {"name": "paperclip", "available": True, "complete": True, "cost_status": "reported", "cost_cents": 100},
                {"name": "harness_worker", "available": True, "complete": True, "cost_status": "reported", "cost_cents": 50},
                {"name": "harness_reviewer", "available": True, "complete": True, "cost_status": "reported", "cost_cents": 50},
            ],
        },
        "preflight": {
            "available": True,
            "passed": True,
            "checks": {
                "docker": True,
                "compiler": True,
                "input": True,
                "queue": True,
                "artifacts": True,
                "baseline_diff": True,
            },
        },
        "frontier": {
            "available": True,
            "dependencies_ready": True,
            "compiler": "prodg-c",
            "units": ["redhot/mvpl_sub"],
            "eligible_attempts": 12,
        },
        "outcomes": {"complete": True, "accepted_bytes": 320, "failed_attempts": 1},
        "batches": [],
        "active_verification": False,
    }


class WeeklyScheduleTests(unittest.TestCase):
    def test_plan_is_bounded_and_deterministic(self) -> None:
        first = decide(snapshot())
        second = decide(snapshot())
        self.assertEqual(first, second)
        self.assertEqual(first["week_key"], "2026-W40")
        self.assertEqual(len(first["operations"]), 3)
        for operation in first["operations"]:
            self.assertEqual(operation["limits"], {
                "attempts_per_batch": 4,
                "workers": 2,
                "attempts_per_function": 1,
                "worker_timeout_seconds": 900,
            })
            self.assertIn("--max-tasks", operation["factory_command"])
            self.assertNotIn("redhot/snd_seq2", operation["factory_command"])

    def test_applied_plan_is_idempotent_and_carries_forward(self) -> None:
        state = snapshot()
        planned = decide(state)
        for operation in planned["operations"]:
            state["batches"].append({
                "batch_key": operation["batch_key"],
                "week_key": operation["week_key"],
                "status": "backlog",
                "intended_release_date": operation["intended_release_date"],
                "reserved_cost_cents": operation["reserved_cost_cents"],
            })
        retry = decide(state)
        self.assertEqual(retry["operations"], [])
        self.assertEqual(len(retry["carried_batch_keys"]), 3)

    def test_release_promotes_at_most_one_and_retry_releases_none(self) -> None:
        state = snapshot("release")
        state["now"] = "2026-09-30T09:00:00-07:00"
        for number, intended in ((1, "2026-09-28"), (2, "2026-09-30")):
            state["batches"].append({
                "batch_key": f"2026-W40-B{number:02d}",
                "week_key": "2026-W40",
                "status": "backlog",
                "intended_release_date": intended,
                "reserved_cost_cents": 300,
            })
        released = decide(state)
        self.assertEqual([op["batch_key"] for op in released["operations"]], ["2026-W40-B01"])
        state["batches"][0]["status"] = "todo"
        retry = decide(state)
        self.assertEqual(retry["operations"], [])
        self.assertEqual(retry["reason"], "a decomp batch is active")

    def test_active_verification_suppresses_release(self) -> None:
        state = snapshot("release")
        state["now"] = "2026-09-28T09:00:00-07:00"
        state["active_verification"] = True
        state["batches"] = [{
            "batch_key": "2026-W40-B01",
            "week_key": "2026-W40",
            "status": "backlog",
            "intended_release_date": "2026-09-28",
            "reserved_cost_cents": 300,
        }]
        result = decide(state)
        self.assertEqual(result["operations"], [])
        self.assertEqual(result["reason"], "batch verification is active")

    def test_in_review_batch_suppresses_release(self) -> None:
        state = snapshot("release")
        state["now"] = "2026-09-30T09:00:00-07:00"
        state["batches"] = [
            {
                "batch_key": "2026-W40-B01",
                "week_key": "2026-W40",
                "status": "in_review",
                "intended_release_date": "2026-09-28",
                "reserved_cost_cents": 300,
            },
            {
                "batch_key": "2026-W40-B02",
                "week_key": "2026-W40",
                "status": "backlog",
                "intended_release_date": "2026-09-30",
                "reserved_cost_cents": 300,
            },
        ]
        result = decide(state)
        self.assertEqual(result["operations"], [])
        self.assertEqual(result["reason"], "a decomp batch is active")

    def test_accounting_scope_must_match_decision_week_for_every_action(self) -> None:
        for action in ("plan", "release"):
            for scope in ("missing", "stale"):
                with self.subTest(action=action, scope=scope):
                    state = snapshot(action)
                    if scope == "missing":
                        state["accounting"].pop("week_key")
                    else:
                        state["accounting"]["week_key"] = "1900-W01"
                    with self.assertRaisesRegex(SnapshotError, "accounting week_key must be 2026-W40"):
                        decide(state)

    def test_duplicate_batch_keys_fail_closed(self) -> None:
        state = snapshot()
        batch = {
            "batch_key": "2026-W40-B01",
            "week_key": "2026-W40",
            "status": "backlog",
            "intended_release_date": "2026-09-28",
            "reserved_cost_cents": 300,
        }
        state["batches"] = [batch, copy.deepcopy(batch)]
        with self.assertRaisesRegex(SnapshotError, "duplicate batch_key: 2026-W40-B01"):
            decide(state)

    def test_missing_allowance_fails_closed(self) -> None:
        state = snapshot()
        state["accounting"].pop("weekly_allowance_cents")
        with self.assertRaises(SnapshotError):
            decide(state)

    def test_unknown_nested_usage_fails_closed(self) -> None:
        state = snapshot()
        source = next(item for item in state["accounting"]["sources"] if item["name"] == "harness_reviewer")
        source["cost_status"] = "unpriced"
        with self.assertRaisesRegex(SnapshotError, "harness_reviewer usage is unpriced"):
            decide(state)

    def test_cpp_lane_fails_closed(self) -> None:
        state = snapshot()
        state["frontier"]["units"] = ["redhot/snd_seq2"]
        with self.assertRaisesRegex(SnapshotError, "unapproved unit"):
            decide(state)

    def test_allowance_including_reservations_is_enforced(self) -> None:
        state = snapshot()
        state["accounting"]["weekly_allowance_cents"] = 499
        state["batches"] = [{
            "batch_key": "2026-W39-B01",
            "week_key": "2026-W39",
            "status": "blocked",
            "intended_release_date": "2026-09-25",
            "reserved_cost_cents": 300,
        }]
        with self.assertRaisesRegex(SnapshotError, "exceeds allowance"):
            decide(state)


if __name__ == "__main__":
    unittest.main()
