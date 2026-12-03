# Part 1 Maintenance Notes

I found these on 2026-12-02 and 2026-12-03 while running my heroes on the `integration` branch. I didn't change
any files from the other parts.

## Problems that stop the merged build

1. Part 3's `Monster` doesn't inherit from the provided `Character` (`origin/part3-combat`, `Monster.hpp`). It
   defines its own `otari::DamageType`, which `character.h` already has, so the merged build won't compile.
   Suggestion for Ibrahim: `class Monster : public Character`, remove the local enum, and override
   `int take_damage(int, DamageType)`. Resistances and weaknesses then go through `resistance()`, `weakness()` and
   `immune()`.
2. There is no combat function yet. `GameState::start_combat` needs a Part 3 function with the signature
   `bool(int room_id, GameState& state)`. My part already gives combat `attacks()`, `attack_modifier()`,
   `damage_roll()`, `reaction()`, `start_turn()` and `raise_shield()`.
3. We don't have `libotari_spells`. `Party.cpp` (`make_party()`) needs it to link, and it isn't in the official
   supplied-code repo either. Until we get it from the instructor, my drivers use a test-only mock.

Fixed on 2026-12-03: the official `monsters.txt` and `spawns.txt` are now in `data/`. `spawns.txt` uses 2 kobold
warriors in Area 11. For Part 3: `none` and `unconscious` in `monsters.txt` are not damage types.

## Things I noticed in Part 2 (I didn't change them)

- A hero who fails the Fortitude save at the shrine (Area 6) stays sickened 1 for the rest of the game. In my
  seed 7 run, Valeros ended with AC 17.
- `Room.cpp` gives out the "lion shield (5 gp)", but the guide has no hardness or HP for it, so I keep it as
  treasure (`Equipment`).

## How Part 3 should call my part

- When a hero takes damage: call `reaction()` with `IncomingDamage` first, then
  `take_damage(result.damage_to_take, type)`, so Shield Block never counts damage twice.
- Ranged Strikes from monsters (spider web, kobold spears) and the trapmaster's Quick Trap trigger Valeros's
  Reactive Strike (`EnemyRangedStrike`, `EnemyQuickTrap`).
- Spike traps: add `hero->trap_bonus()` to the hero's save against the trap (Merisiel's Trap Spotter).
- Surprise Attack: call `Rogue::set_surprise_attack(true)` in round 1 when Merisiel rolled Stealth for initiative,
  and `false` once the target has acted.

## Debugging log (Milestone 5)

No entries yet. The Milestone 5 log has to come from real gdb sessions on the merged build, so I'm not filling
anything in ahead of time.
