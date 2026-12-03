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

### Re-run on 2026-12-03 on the Ubuntu server (g++ 13.3, `-std=c++17 -Wall -Wextra`)

| Run | Result |
|---|---|
| `part1_test 1` | 67 passed, 0 failed, no warnings |
| `part1_test 1` with `-g -fsanitize=address,undefined` | 67 passed, 0 failed, no sanitizer errors |
| `part1_integration 7` | same output as `docs/evidence/part1_integration_seed7.txt` (Victory, 4634 cp, Areas 1–11 cleared) |

## Checked against the official supplied code

I cloned https://github.com/1437-TCCD-Templates/project-supplied-code (branch `main`, commit `1686680`) into a
separate folder and compared it with our repo.

- `character.h`, `dice.h` and `spellcasting.h` are byte-for-byte the same as ours (`diff` shows no change).
- The repo has no `lib/` folder, no `libotari_spells.a`, no `monsters.txt` and no `spawns.txt`. (I got the
  official `monsters.txt`, `spawns.txt` and `rooms.txt` separately and checked them below.) It also has no
  tags, no releases and no Actions artifacts (its only workflow builds the Doxygen pages). Its README lists
  `lib/libotari_spells.a`, so the library has to come from the instructor.
- `tests/test_contract.cpp` and `examples/usage_example.cpp` compile with our headers. Linking stops because these
  library functions are missing: `make_spellcaster`, `find_spell`, `all_spell_ids` and
  `spellcasting_library_version`. So I could **not** run the contract tests or build `make_party()` with the real
  library yet.
- From the contract, Force Barrage needs 1–3 actions and at least one target. My integration driver used the
  scroll with no target, which the real library would refuse. I fixed the driver to give Ezren a target, and the
  driver's mock now refuses Force Barrage without a target, like the contract does.

When we get the library, these are the commands (run from the supplied-code folder, then from our repo):

```sh
g++ -std=c++17 -Iinclude tests/test_contract.cpp -Llib -lotari_spells -o contract_tests && ./contract_tests
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Party.cpp <your main>.cpp -L<lib dir> -lotari_spells
```

## Official data files (checked 2026-12-03)

| Check | Result |
|---|---|
| Official `rooms.txt` vs `data/rooms.txt` on `part1-characters`, `integration` and `part2-navigation` | identical (same MD5) |
| `data/monsters.txt`, `data/spawns.txt` copied in | identical to the official files (`cmp`) |
| Fields per monster line | 17 on all 6 lines, as the header says |
| `spawns.txt` ids | all 7 lines point to a room in `rooms.txt` and a monster in `monsters.txt` |
| Damage names vs `otari::DamageType` | all map, except `none` (no damage) and `unconscious` (an immunity) |
| `part1_test 1` and `part1_integration 7` after adding the files | 67 passed, 0 failed; integration output unchanged |

Part 1 doesn't read these files itself (Part 2 reads `rooms.txt`, Part 3 will read `monsters.txt` and
`spawns.txt`).

## Stand-ins (not part of the shipped code)

- `MockSpellCaster` in both drivers: the compiled spell library isn't in our repo or in the official supplied
  code.
- `start_combat` in the integration driver wins every fight; Part 3's combat is not on `integration` yet.
