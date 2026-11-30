# Milestone 2: Analysis — Part 2 (Skill Checks, Hazards & Floor Navigation)

Amin Rezaei, Group B

Sources: Game Masters Guide (GMG) pages 4–15, the four pregen sheets, `rooms.txt` and the supplied headers.

## 1. Classes and data

`Room` is the base class with one pure virtual function, `on_enter(GameState&)`. Each encounter type is a derived
class that overrides it. The game loop calls it through a `Room&`.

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

`Room`: id, name, exits, description and trigger text, all from `rooms.txt`.

`CombatRoom`:

| Area | XP | Check to avoid the fight | Loot | Source |
|---|---|---|---|---|
| 1 Hungry Rats | 80 | none | none | GMG p. 4 |
| 3 The Spider's Web | 40, for defeating or avoiding, once | Acrobatics DC 15 by every hero | Perception DC 15: shortsword with an emerald pommel (5 gp), healing potion | GMG pp. 7–8 |
| 5 Forgotten Crypt | 100 | none | everlight crystal, lion shield (5 gp) | GMG p. 9 |
| 7 Abandoned Storeroom | 80 | none | Thievery DC 15 or Athletics DC 25: 200 sp, gold ring (5 gp), +1 shortsword | GMG p. 11 |
| 11 Kobolds and Traps | 136 | none | eggshell necklace | GMG pp. 14–15 |

Area 5 cannot be entered until the barricade in Area 4 is gone (GMG p. 8). A hero stuck in the spider's web must
Escape, DC 17 Acrobatics or Athletics, before the party leaves Area 3 (GMG p. 8).

| Class | Data from the guide | Source |
|---|---|---|
| `CliffRoom` | Athletics DC 15, DC 10 with a rope. Two 5-foot steps. Critical success: reach the end. Success: 5 feet. Failure: no progress. Critical failure: fall, 5 damage from the top, 2 from halfway. 10 XP once everyone is down. | GMG p. 6 |
| `BarricadeRoom` | Perception DC 15 to hear the clattering. Smashing is noisy. Crafting or Thievery DC 15 to take it apart quietly; a failure is noisy. 10 XP if quiet. | GMG p. 8 |
| `HazardRoom` | Falling Ceiling: Perception DC 20 to notice, Thievery DC 18 to disable, a critical failure sets it off. 8 XP either way. | GMG p. 12 |
| `PuzzleRoom` | Religion DC 10 to recognise Abadar. Nine coins, one fake worth less, two weighings, then name the fake. Solved: eight coins at 1 gp, 80 XP, the door to Area 10 opens. | GMG pp. 12–13 |
| `ShrineRoom` | Athletics DC 10 to reach the ledge. Religion DC 15 to recognise Gozreh. Drinking heals 1d8 and needs a DC 20 Fortitude save: failure, −1 to d20 rolls and AC; success, one critical hit becomes a normal hit. Once per hero. The bowl is worth 5 gp. | GMG p. 10 |
| `VaultRoom` | Open only after the puzzle. Chest: 214 cp, 22 sp, 3 gp, a scroll of force barrage, an emerald (20 gp). Lever: Crafting DC 15 to understand it; setting it arms the Central Spears and gives 30 XP. | GMG p. 13 |

### Supporting classes

`Hazard`: a trap that makes ranged Strikes. Falling Ceiling: falling block +8, 1d8 bludgeoning (GMG p. 12).
Central Spears: spear +10, 1d8+4 piercing (GMG p. 14).

`GameState`: the party, the Part 3 combat function, the current and previous room, the coins in cp, and the flags
`barricade_noisy` (set in Area 4, read in Area 5), `rope_set` (Area 2), `puzzle_solved` (Area 9, read in Area 10),
`central_spears_active` (Area 10, read in Area 11), `bowl_used` per hero (Area 6) and `cleared` per room.

`RoomInfo`: one line of `rooms.txt`. `SkillDc`: a skill and a DC. `Loot`: its checks, items and coins.
`CheckResult`: degree, d20 and total. `Ending`: `Victory`, `Defeat` or `Retreat`.

`Hero`: what Part 2 needs from a Part 1 hero, as an abstract class derived from the supplied `Character`: skill
modifiers, Valeros's Assurance for Athletics (13), Merisiel's Trap Spotter (+1), spells, inventory and XP.

Data sources: `Room` comes from `rooms.txt`. Every DC, XP award, loot list and both hazards come from the guide.
`Hero` comes from Part 1. Dice, `Degree`, HP, AC, saves and conditions come from the supplied headers.

## 2. Interface contract

Everything is in `namespace otari`.

### What Part 2 exposes

`Check.hpp`:

```cpp
struct CheckResult { Degree degree; int natural; int total; };

CheckResult check(int modifier, int dc, int fixed_result = 0);
bool passed(Degree degree);
int basic_save_damage(Degree save, int damage);
```

`check` rolls a d20, adds `modifier` and compares with `dc`. A `fixed_result` above 0 is Assurance and replaces the
roll. `basic_save_damage` returns 0, half, full or double `damage`.

`GameState.hpp`:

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

`Room.hpp`:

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

`load_rooms` throws `std::runtime_error` if the file cannot be opened or a room id is unknown. `explore` is the
game loop: the caller fills in `party` and `start_combat`, seeds the dice and calls it once.

Hazards (`Room.hpp`):

```cpp
int Hazard::strike(Character& target, int ac_bonus = 0) const;
inline const Hazard falling_ceiling{"falling block", 8, "1d8", DamageType::Bludgeoning};
inline const Hazard central_spears{"spear", 10, "1d8+4", DamageType::Piercing};
void fire_central_spears(GameState& state, const std::vector<Character*>& kobold_warriors);
```

Part 3 calls `fire_central_spears` once, at the start of the kobold warriors' first turn in Area 11. After firing, `fire_central_spears` clears `central_spears_active` so the trap cannot fire a second time.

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
comes from `Character::perception_modifier()`. Part 1's `skill_modifier` must include
`Character::modifier(Stat::Athletics)` for `"athletics"` and `Character::modifier(Stat::Skills)` for all other skills
so conditions such as `Condition::Sickened` (from Area 6) apply to skill checks.

### What Part 2 needs from Part 3

```cpp
bool start_combat(int room_id, GameState& state);
```

Stored in `GameState::start_combat`. It runs the fight and returns `true` if the monsters were defeated. It reads
`barricade_noisy` (undead already standing in Area 5) and `central_spears_active`. A hero caught in the web keeps
`Condition::Stuck`, and Part 2 handles the Escape after the fight. A hero who succeeds on the Area 6 shrine save gains
a `StatusEffect` named `"Gozreh's Blessing"`; Part 3 checks for and removes it when turning one critical hit into a
normal hit.

### Calls into the supplied headers

```cpp
// otari/dice.h
Dice& dice();
int Dice::d20();
int Dice::roll(int sides);
int Dice::roll_expression(const std::string& text);

// otari/character.h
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

// otari/spellcasting.h
virtual std::vector<CastOption> SpellCaster::options() const = 0;
virtual CastResult SpellCaster::cast(const std::string& spell_id, int actions, Character& caster,
                                     const std::vector<Character*>& targets,
                                     const std::string& option = "") = 0;
std::string CastResult::text() const;
```

Also the types `Degree`, `DamageType`, `SaveType`, `Condition` (`Stuck`, `Sickened`) and `StatusEffect`, and
`spell_id::kDetectMagic`, `CastOption::spell_id`, `CastOption::min_actions` and `CastResult::ok`.
