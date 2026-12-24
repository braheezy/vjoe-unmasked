# Finding an active entity by ID

At `0x8011C894` in [game/entity_lookup](../../src/game/entity_lookup.c),
`fn_8011C894` became `findActiveEntityById`. This is a descriptive name.
The parameter is now `entity_id`, the array base is `entities` and the
current record is `entity`.

The [region analysis](../regions/game_systems_2.md#1-entity-lookup-helper)
and the loop agree on a 0x7C8 stride, a flags check at 0x8C and a 16-bit
ID at 0x7B8. The first eligible match wins. Returning zero on a miss explains
“find”. “Active” describes the combined test `(flags & 3) == 3`. The two
bits may have distinct meanings. The loop gives no guarantee of unique IDs.

In [fn_80154970](../../src/game/stage_actor_environment_events.c), the caller
looks up several IDs, checks the pointers and toggles bit 2 of the returned
flags. In [fn_80114B88](../../src/game/stage_progression_support.c), a different
caller looks up ID 0x204. These uses support a general entity lookup.
Keep the partial type `EntityLookupRecord` until more of its layout is known.

## Integration

The symbol map and replacement manifest use the new name. The alias map
retains the address name for saved candidates. Nine caller files changed.
The [naming skill](../../.agents/skills/name-decomp-symbols/SKILL.md) describes
how to group future proposals for a single split and relink.

The regenerated listings contain 202 direct calls in 26 functions. This
includes calls through the `LOOK` macro in stage_event_027_sequence.c.
All 26 callers and the 84-byte lookup passed relocated byte checks.
The VM build passed dtk diff and the rebuilt DOL matched the original
with cmp, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
The existing integrated task was migrated in place after verification.
Coverage remained 5,452 compiled and 200 retained.
