# Part 1 Testing

## How to build and run

```sh
# Part 1 test driver (uses a test-only mock instead of the spell library)
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp part1_main.cpp -o part1_test
./part1_test 1

# Part 1 heroes inside Part 2's rooms (stand-in combat, mock spell library)
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Room.cpp part1_integration_main.cpp -o part1_integration
./part1_integration 7 data/rooms.txt < tests/part1_integration_input.txt
```

For the sanitizer build, add `-g -fsanitize=address,undefined` to the first command.

## What part1_main.cpp checks (67 checks)

- Stats, ability modifiers and Strikes match the pregen sheets.
- Part 2's `Hero` functions called through `Hero*`: skill modifiers, Assurance, `trap_bonus()`, `magic()`.
- Sickened 1 lowers skills and Perception.
- HP, healing, unconscious, XP, and starting coins handed over only once.
- Inventory: treasure names from `Room.cpp`, bad index, potion used up, +1 shortsword, armor does nothing.
- Scrolls: a failed cast keeps the scroll, a good cast uses it up, a non-caster can't read it.
- Reactions through `Player&`: Shield Block, Raise a Shield, `start_turn()`, Reactive Strike only for the Fighter.
- Sneak Attack, damage ranges, critical hits, deadly d10, and Runic Weapon.
- Kyra's and Ezren's spell setup.

## Results

| Date | Run | Compiler | Result |
|---|---|---|---|
| 2026-12-02 | `part1_test` seeds 1, 2, 3, 42, 2026, 99999 | MSVC 14.50, `/W4`, no warnings | 67 passed, 0 failed each |
| 2026-12-02 | `part1_integration 7` | MSVC 14.50 | Victory, 4634 cp, Areas 1–11 cleared, scroll used up |
| 2026-12-02 | Amin's `part2_test 1` (not changed) | MSVC 14.50 | its asserts pass, Retreat ending |
| 2026-12-03 | `part1_test 1` | g++ 13.3 on Ubuntu, no warnings | 67 passed, 0 failed |
| 2026-12-03 | `part1_test 1` with sanitizers | g++ 13.3 | 67 passed, 0 failed, no sanitizer errors |
| 2026-12-03 | `part1_integration 7` | g++ 13.3 | same output as the saved evidence |

Full outputs are in `docs/evidence/part1_test_seed1.txt` and `docs/evidence/part1_integration_seed7.txt`.

## Official supplied code (checked 2026-12-03)

I cloned https://github.com/1437-TCCD-Templates/project-supplied-code (commit `1686680`) into a separate folder.

- `character.h`, `dice.h` and `spellcasting.h` are exactly the same as ours.
- It has no `libotari_spells.a`, no releases and no build artifacts, so the library has to come from the instructor.
- `tests/test_contract.cpp` compiles with our headers but can't link without the library. So I couldn't run the
  contract tests or `make_party()` with the real library yet.
- The contract says Force Barrage needs a target. My integration driver used the scroll with no target, so I fixed
  it to target a test dummy, and the mock now refuses Force Barrage with no target.

Commands for when we get the library:

```sh
g++ -std=c++17 -Iinclude tests/test_contract.cpp -Llib -lotari_spells -o contract_tests && ./contract_tests
g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Party.cpp <main>.cpp -L<lib folder> -lotari_spells
```

## Official data files (checked 2026-12-03)

- The official `rooms.txt` is the same as ours (same MD5). `monsters.txt` and `spawns.txt` were added to `data/`
  without changes.
- All 6 monster lines have 17 fields, and every line in `spawns.txt` points to a real room and monster.
- Damage names match `otari::DamageType`, except `none` (no damage) and `unconscious` (an immunity).
- After adding the files, the tests still pass (67/67) and the integration output didn't change.

## Test-only stand-ins

- `MockSpellCaster` in both drivers, because we don't have the compiled spell library.
- `start_combat` in the integration driver wins every fight, because Part 3's combat isn't on `integration` yet.
