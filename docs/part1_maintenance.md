# Part 1 — Integration Notes and Open Issues

I found these on 2026-12-02 while running my heroes on the `integration` branch. I wrote them down for the
other part owners. I didn't change any files from the other parts.

## Things that stop the merged build (Milestone 5)

1. **Part 3's `Monster` doesn't inherit from the provided `Character`** (`origin/part3-combat`, `Monster.hpp`).
   It has its own `otari::DamageType` with 8 values, but `include/otari/character.h` already has
   `otari::DamageType` with 14. If both headers end up in the same file, it's a redefinition error, so the
   merged build won't compile until `Monster` uses `character.h`.
   What I'd suggest to Ibrahim: make it `class Monster : public Character`, delete the local enum, and override
   `take_damage(int, DamageType)` returning `int` (resistances and weaknesses go through the
   `resistance()`, `weakness()` and `immune()` hooks).
2. **There is no combat entry point yet.** `GameState::start_combat` needs a Part 3 function like
   `bool(int room_id, GameState& state)`. My part already has what combat needs: `attacks()`,
   `attack_modifier()`, `damage_roll()`, `reaction()`, `start_turn()` and `raise_shield()`.
3. **`libotari_spells` isn't in the repository.** `Party.cpp` (`make_party()`) needs it to link. It isn't in the
   official supplied-code repo either (checked 2026-12-03: no `lib/` folder, releases or artifacts; the headers
   there match ours exactly). We need to get it from the instructor. Until then, my test drivers use a mock that
   is labeled as test-only.
4. **`monsters.txt` and `spawns.txt` are missing too**, both from our repo and from the official supplied code.
   Part 3 needs them.

## Things I noticed in Part 2 (I didn't change them)

- If a hero fails the Fortitude save at the shrine (Area 6), they stay sickened 1 for the rest of the game.
  In my seed 7 run, Valeros ended with AC 17. The guide's sickened can be removed, so Part 2 might want a way
  to end it.
- `Room.cpp` gives out `"lion shield (5 gp)"`, but the guide doesn't list hardness or HP for it. So I keep it as
  treasure (`Equipment`) instead of making up shield stats.

## Decisions for the team

- When a hero takes damage: call `reaction()` with `IncomingDamage` first, then
  `take_damage(result.damage_to_take, type)`. That way Shield Block never counts damage twice or loses it.
- Spike traps (Part 3): add `hero->trap_bonus()` to the hero's AC or save against the trap (Trap Spotter).
- Surprise Attack: Part 3 calls `Rogue::set_surprise_attack(true)` in round 1 when Merisiel rolled Stealth for
  initiative, and `false` once the target has acted.

## Debugging log (Milestone 5) — Part 1 bugs

I haven't logged any bugs with a symbolic debugger yet. The Milestone 5 log has to come from real gdb or Visual
Studio debugger sessions on the merged build, so I'm not filling anything in ahead of time.
