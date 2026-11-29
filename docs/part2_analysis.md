# Milestone 2: Analysis — Part 2 (Skill Checks, Hazards & Floor Navigation)

Amin Rezaei, Group B

Sources: Game Masters Guide (GMG) pages 4–15, the four pregen sheets, `rooms.txt`, and the supplied headers
`otari/dice.h`, `otari/character.h` and `otari/spellcasting.h`. Rules that the Project Overview changes are marked
"Rules Adaptations".

## 1. Class and data requirements

### Inheritance

`Room` is the base class. It has one pure virtual function, `on_enter(GameState&)`. Each encounter type in the guide
is a derived class that overrides it. The game loop calls `on_enter` through a `Room&`, so it never checks what kind
of room it is.

| Class | Parent | Areas | What `on_enter` does differently |
|---|---|---|---|
| `Room` | none | all | pure virtual |
| `CombatRoom` | `Room` | 1, 3, 5, 7, 11 | hands off to Part 3, then loot and XP |
| `SkillChallengeRoom` | `Room` | 2, 4 | holds the DC and XP both challenges share; still abstract |
| `CliffRoom` | `SkillChallengeRoom` | 2 | climb with the four-degree table |
| `BarricadeRoom` | `SkillChallengeRoom` | 4 | examine, smash, or take apart quietly |
| `HazardRoom` | `Room` | 8 | notice, disable, or get hit by the Falling Ceiling |
| `PuzzleRoom` | `Room` | 9 | nine coins, two weighings |
| `ShrineRoom` | `Room` | 6 | climb to the ledge, study, Detect Magic, drink, take the bowl |
| `VaultRoom` | `Room` | 10 | chest and lever |

### Data each class needs

**`Room`** — id, name, exits, description, trigger text. All of it comes from `rooms.txt`
(`id|level|name|exits|description|trigger_text`, exits split on `;`).

**`CombatRoom`** — from the guide:

| Area | XP | Check to avoid the fight | Loot | Source |
|---|---|---|---|---|
| 1 Hungry Rats | 80 | none | none | GMG p. 4 |
| 3 The Spider's Web | 40, for defeating or avoiding, once | Acrobatics DC 15 by every hero | Perception DC 15: shortsword with an emerald pommel (5 gp), healing potion | GMG pp. 7–8 |
| 5 Forgotten Crypt | 100 | none | everlight crystal, lion shield (5 gp) | GMG p. 9 |
| 7 Abandoned Storeroom | 80 | none | Thievery DC 15 or Athletics DC 25: 200 sp, gold ring (5 gp), +1 shortsword | GMG p. 11 |
| 11 Kobolds and Traps | 136 | none | eggshell necklace | GMG pp. 14–15 |

Also: Area 5 cannot be entered until the barricade in Area 4 is gone (GMG p. 8). A hero stuck in the spider's web
must Escape, DC 17 with Acrobatics or Athletics, before the party leaves Area 3 (GMG p. 8, Rules Adaptations).
The monsters themselves come from `monsters.txt` and `spawns.txt`, which Part 3 reads, not Part 2.

**`CliffRoom`** — Athletics DC 15; DC 10 with a rope tied. 10-foot cliff climbed in two 5-foot steps. Critical
success: reach the end. Success: 5 feet. Failure: no progress. Critical failure: fall, 5 damage from the top, 2 from
halfway, none from the ground. 10 XP once everyone is down (GMG p. 6). Every pregen sheet lists a rope.

**`BarricadeRoom`** — Perception DC 15 to hear the clattering. Smashing is noisy. Crafting or Thievery DC 15 to
take it apart quietly; a failure is noisy. The barricade is removed either way. 10 XP if quiet (GMG p. 8).

**`HazardRoom`** — Falling Ceiling: notice with Perception DC 20, disable with Thievery DC 18, a critical failure
sets it off, 8 XP whether it is disabled or it goes off (GMG p. 12). It holds a reference to a `Hazard`.

**`PuzzleRoom`** — Religion DC 10 to recognise Abadar. Nine coins, one fake that is worth less; the statue raises the
hand holding more value; two weighings, then name the fake. A wrong answer resets with a new fake. Solved: eight
coins at 1 gp each, 80 XP, the door to Area 10 opens (GMG pp. 12–13).

**`ShrineRoom`** — Athletics DC 10 to reach the ledge. Religion DC 15 to recognise Gozreh. Detect Magic senses
magic. Drinking heals 1d8 and needs a DC 20 Fortitude save: on a failure −1 to d20 rolls and AC, on a success one
critical hit can be turned into a normal hit. Once per hero. The bowl can be taken (5 gp) and then loses its magic
(GMG p. 10).

**`VaultRoom`** — only open after the puzzle. Chest: 214 cp, 22 sp, 3 gp, a scroll of force barrage, an emerald
(20 gp). Lever: Crafting DC 15 to understand it; setting it to active arms the Central Spears and gives 30 XP
(GMG p. 13).

### Supporting classes

**`Hazard`** — a trap that makes ranged Strikes: name, attack bonus, damage dice, damage type.

| Hazard | Strike | Damage | Source |
|---|---|---|---|
| Falling Ceiling | falling block +8 | 1d8 bludgeoning | GMG p. 12 |
| Central Spears | spear +10 | 1d8+4 piercing | GMG p. 14 |

The Falling Ceiling strikes every hero in the hallway. The Central Spears fire once, at the start of the kobold
warriors' first turn, one Strike at each warrior, and only if the lever was set (Rules Adaptations).

**`GameState`** — the party, the Part 3 combat function, the current and previous room, the party's coins in cp, and
the flags from the project page:

| Flag | Type | Set in | Read in |
|---|---|---|---|
| `barricade_noisy` | `bool` | Area 4 | Area 5 |
| `rope_set` | `bool` | Area 2 | Area 2 |
| `puzzle_solved` | `bool` | Area 9 | Area 10 |
| `central_spears_active` | `bool` | Area 10 | Area 11 |
| `bowl_used` | `std::set<std::string>` (hero names) | Area 6 | Area 6 |
| `cleared` | `std::set<int>` (room ids) | every room | every room |

**`RoomInfo`** — one parsed line of `rooms.txt`. **`SkillDc`** — a skill name and a DC. **`Loot`** — the checks
that unlock it, the items, and coins in cp. **`CheckResult`** — degree of success, the d20, and the total.
**`Ending`** — `Victory`, `Defeat` or `Retreat` (Project Overview, How the Game Ends).

**`Hero`** — not a class I build. It is the list of functions Part 2 needs on a Part 1 hero, written as an abstract
class derived from the supplied `Character`, so Part 2 compiles on its own. Part 1's hero class has to provide
these. Data it stands for, from the pregen sheets: skill modifiers, Valeros's Assurance for Athletics (a result
of 13), Merisiel's Trap Spotter (+1), the spell list for Kyra and Ezren, the inventory and XP.

### Where the data comes from

- From the provided files: everything in `Room` (`rooms.txt`).
- Read from the guide myself: every DC, XP award, loot list, and both hazards' numbers.
- From Part 1: hero skill modifiers and the rest of `Hero`.
- From the supplied headers: dice, `Degree`, hit points, AC, saves, conditions.

## 2. Interface contract

Everything is in `namespace otari`.

### What Part 2 exposes

**The shared check routine** (`Check.hpp`)

```cpp
struct CheckResult { Degree degree; int natural; int total; };

CheckResult check(int modifier, int dc, int fixed_result = 0);
bool passed(Degree degree);
int basic_save_damage(Degree save, int damage);
```

- `check` rolls a d20, adds `modifier`, and compares with `dc` (a skill DC, an AC, or a save DC). Meeting the DC is
  a success, 10 over is a critical success, 10 under is a critical failure. A natural 20 raises the result one
  degree and a natural 1 lowers it one.
- `fixed_result` above 0 is Assurance: it is used as the total and no die is rolled (`natural` is 0).
- `passed` is true for a success or critical success.
- `basic_save_damage` returns 0, half, full or double `damage` for critical success, success, failure and
  critical failure.

**Game state** (`GameState.hpp`)

```cpp
struct GameState {
    std::vector<Hero*> party;
    std::function<bool(int room_id, GameState& state)> start_combat;
    int current_room{1};
    int previous_room{0};
    int coins_cp{0};
    bool barricade_noisy{false};
    bool rope_set{false};
    bool puzzle_solved{false};
    bool central_spears_active{false};
    std::set<std::string> bowl_used;
    std::set<int> cleared;

    std::vector<Hero*> conscious() const;
    bool party_defeated() const;
};
```

**Rooms and traversal** (`Room.hpp`)

```cpp
virtual void Room::on_enter(GameState& state) = 0;
int Room::id() const;
const std::string& Room::name() const;
const std::vector<int>& Room::exits() const;
const std::string& Room::description() const;
const std::string& Room::trigger_text() const;

enum class Ending { Victory, Defeat, Retreat };
std::map<int, std::unique_ptr<Room>> load_rooms(const std::string& path);
Ending explore(const std::map<int, std::unique_ptr<Room>>& rooms, GameState& state);
```

- `load_rooms` reads `rooms.txt` and returns one room per line, keyed by room id. It throws `std::runtime_error`
  if the file cannot be opened or a room id is unknown.
- `explore` is the main game loop. The caller fills in `state.party` and `state.start_combat`, seeds the dice, and
  calls it once. It returns how the game ended.

**Hazards** (`Room.hpp`)

```cpp
int Hazard::strike(Character& target, int ac_bonus = 0) const;
inline const Hazard falling_ceiling{"falling block", 8, "1d8", DamageType::Bludgeoning};
inline const Hazard central_spears{"spear", 10, "1d8+4", DamageType::Piercing};
void fire_central_spears(GameState& state, const std::vector<Character*>& kobold_warriors);
```

- `strike` makes one attack roll against the target's AC plus `ac_bonus`, doubles the damage on a critical hit,
  applies it with `take_damage`, and returns the HP lost.
- Part 3 calls `fire_central_spears` once, at the start of the kobold warriors' first turn in Area 11. It does
  nothing if `central_spears_active` is false.

### What Part 2 needs from Part 1

```cpp
class Hero : public Character {
public:
    virtual int skill_modifier(const std::string& skill) const = 0;
    virtual int assurance(const std::string& skill) const;   // fixed result, 0 if none
    virtual int trap_bonus() const;                          // Trap Spotter, 0 if none
    virtual SpellCaster* magic();                            // nullptr if not a caster
    virtual void add_item(const std::string& item) = 0;
    virtual void add_xp(int amount) = 0;
};
```

Skill names Part 2 passes: `"acrobatics"`, `"athletics"`, `"crafting"`, `"religion"`, `"thievery"`. Perception
comes from `Character::perception_modifier()`. `skill_modifier` should already include the hero's active bonuses
and penalties.

### What Part 2 needs from Part 3

```cpp
bool start_combat(int room_id, GameState& state);
```

Stored in `GameState::start_combat`. It runs the whole fight for the room and returns `true` if the monsters were
defeated, `false` if the party was. The setup it needs is in `state`: `barricade_noisy` says whether the undead in
Area 5 are already standing, and `central_spears_active` says whether to call `fire_central_spears` in Area 11.
A hero caught by the spider's web is left with `Condition::Stuck`; Part 2 resolves the Escape after the fight.

### Calls into the supplied headers

`otari/dice.h`

```cpp
Dice& dice();
int Dice::d20();
int Dice::roll(int sides);
int Dice::roll_expression(const std::string& text);
```

`otari/character.h`

```cpp
const std::string& Character::name() const;
bool Character::is_unconscious() const;
int Character::armor_class() const;
int Character::perception_modifier() const;
int Character::save_modifier(SaveType type) const;
virtual int Character::take_damage(int amount, DamageType type);
int Character::heal(int amount);
bool Character::has_condition(Condition c) const;
void Character::add_condition(Condition c, int value = 1, std::string detail = "", int rounds = -1);
void Character::remove_condition(Condition c);
void Character::add_effect(StatusEffect effect);
const char* to_string(Degree d);
const char* to_string(DamageType t);
```

Also the types `Degree`, `DamageType`, `SaveType`, `Condition` (`Stuck`, `Sickened`) and `StatusEffect`.

`otari/spellcasting.h` (Detect Magic in the shrine)

```cpp
virtual std::vector<CastOption> SpellCaster::options() const = 0;
virtual CastResult SpellCaster::cast(const std::string& spell_id, int actions, Character& caster,
                                     const std::vector<Character*>& targets,
                                     const std::string& option = "") = 0;
std::string CastResult::text() const;
```

Also `spell_id::kDetectMagic`, `CastOption::spell_id`, `CastOption::min_actions` and `CastResult::ok`. Part 2
looks for Detect Magic in `options()` and casts it with `min_actions` and no targets.
