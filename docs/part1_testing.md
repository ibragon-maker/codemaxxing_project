# Part 1 — Build, Run and Test Evidence

## Build and run

```sh
# Standalone Part 1 test driver (no spell library needed; a clearly marked mock is used)
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp part1_main.cpp -o part1_test
./part1_test 1

# Part 1 heroes inside Part 2's navigation (stand-in combat, mock spell library)
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Room.cpp part1_integration_main.cpp -o part1_integration
./part1_integration 7 data/rooms.txt < tests/part1_integration_input.txt

# With the real spell library (once libotari_spells is available)
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Party.cpp <your main>.cpp -L<lib dir> -lotari_spells
```

Optional sanitizer build: add `-fsanitize=address,undefined -g` to the first command.

## What `part1_main.cpp` checks (67 checks)

- Every statistic, ability modifier and Strike against the pregen sheets.
- Part 2's `Hero` contract called through `Hero*`: skill modifiers (Amin's test table), Assurance, `trap_bonus()`, `magic()`.
- Typed penalties from the provided `Character` (sickened 1 lowers skills and Perception).
- HP, healing, unconscious; XP; starting coins handed over once.
- Inventory: treasure names from `Room.cpp`, invalid index, healing potion used up, +1 shortsword adds a +8 Strike for Merisiel and nothing for Valeros, armor does nothing.
- Scrolls: a failed cast keeps the scroll, a successful cast uses it up, a non-caster cannot read it.
- Reactions through `Player&`: Shield Block (needs a raised shield, physical damage, one per round), Raise a Shield AC, `start_turn()`, Reactive Strike only for the Fighter.
- Sneak Attack (off-guard, Surprise Attack, weapon traits), damage ranges for hits, critical hits, deadly d10, and Runic Weapon (+1 attack, doubled dice).
- Kyra's and Ezren's `SpellcasterConfig`.

## Results recorded on 2026-12-02

| Run | Compiler | Result |
|---|---|---|
| `part1_test` seeds 1, 2, 3, 42, 2026, 99999 | MSVC 14.50, `/std:c++17 /W4 /permissive-`, no warnings | 67 passed, 0 failed each |
| `part1_integration 7` with `tests/part1_integration_input.txt` | MSVC 14.50 | Areas 1–11 visited, **Victory**, 4634 cp, every room cleared, loot in the chosen heroes' inventories, scroll used up |
| Amin's `part2_test 1` (unchanged) | MSVC 14.50 | its asserts pass, Retreat ending as expected |

Full outputs: `docs/evidence/part1_test_seed1.txt`, `docs/evidence/part1_integration_seed7.txt`.

**Still to run:** the same commands with `g++ -Wall -Wextra` on the course Ubuntu server (the grading compiler),
and a run with the real `libotari_spells` instead of the mocks.

## Stand-ins (not part of the shipped code)

- `MockSpellCaster` in both drivers: the provided spell library is not in the repository yet.
- `start_combat` in the integration driver wins every fight; Part 3's combat is not on `integration` yet.
