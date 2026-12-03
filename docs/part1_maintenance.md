# Part 1 — Integration Notes and Open Issues

Found while running the real heroes against the `integration` branch on 2026-12-02. These are observations to
hand to the part owners; Part 1 did not change any other part's files.

## Blocking for the merged build (Milestone 5)

1. **Part 3 `Monster` does not derive from the provided `Character`** (`origin/part3-combat`, `Monster.hpp`).
   It declares its own `otari::DamageType` with 8 values, while `include/otari/character.h` declares
   `otari::DamageType` with 14. Including both headers in one translation unit is a redefinition error, so the
   merged build cannot compile until `Monster` uses `character.h`.
   Suggested change for Part 3 (owner: Ibrahim): `class Monster : public Character`, remove the local enum,
   and override `take_damage(int, DamageType)` returning `int` (resistances/weaknesses through the
   `resistance()`/`weakness()`/`immune()` hooks).
2. **No combat entry point yet.** `GameState::start_combat` needs a Part 3 function with the signature
   `bool(int room_id, GameState& state)`. Part 1 already exposes what it needs: `attacks()`,
   `attack_modifier()`, `damage_roll()`, `reaction()`, `start_turn()`, `raise_shield()`.
3. **`libotari_spells` is not in the repository.** `Party.cpp` (`make_party()`) needs it to link. Until it is
   added, the drivers use a mock that is clearly labeled.

## Observations in Part 2 (not changed by Part 1)

- After a failed Fortitude save at the shrine (Area 6) the hero stays sickened 1 for the rest of the game
  (seed 7 run: Valeros AC 17 at the end). The guide's sickened can be removed; Part 2 may want an end condition.
- `Room.cpp` hands out `"lion shield (5 gp)"`; the guide gives no hardness/HP for it, so Part 1 carries it
  as treasure (`Equipment`) instead of inventing shield statistics.

## Part 1 decisions recorded for the team

- Damage to a hero: call `reaction()` with `IncomingDamage` first, then `take_damage(result.damage_to_take, type)`,
  so Shield Block never doubles or loses damage.
- Spike traps (Part 3): add `hero->trap_bonus()` to the hero's AC/save against the trap (Trap Spotter).
- Surprise Attack: Part 3 calls `Rogue::set_surprise_attack(true)` in round 1 when Merisiel rolled Stealth for
  initiative, and `false` after the target has acted.

## Debugging log (Milestone 5) — Part 1 bugs

None recorded with a symbolic debugger yet. The Milestone 5 log must come from real gdb/Visual Studio debugger
sessions on the merged build; nothing is pre-filled here.
