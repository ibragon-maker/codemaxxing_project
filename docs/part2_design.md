# Milestone 3: Design — Part 2 (Skill Checks, Hazards & Floor Navigation)

Amin Rezaei, Group B

## 1. Class diagram

`on_enter` is the virtual function: pure virtual in `Room`, overridden in every room class. `Character` is the
provided base class. `Hero` is what Part 2 needs from a Part 1 hero.

```mermaid
classDiagram
    direction TB

    class Character {
        <<provided>>
    }

    class Hero {
        <<Part 1 interface>>
        +skill_modifier(string skill) int*
        +assurance(string skill) int
        +trap_bonus() int
        +magic() SpellCaster
        +add_item(string item)*
        +add_xp(int amount)*
    }

    class Room {
        <<abstract>>
        -RoomInfo info
        +on_enter(GameState state)* void
        +id() int
        +name() string
        +exits() vector~int~
        +description() string
        +trigger_text() string
        #turn_back(GameState state, string reason)
    }

    class CombatRoom {
        -int xp
        -Loot loot
        -SkillDc avoid
        -int requires_room
        -bool loot_taken
        -bool xp_awarded
        +on_enter(GameState state) void
    }

    class SkillChallengeRoom {
        <<abstract>>
        #int dc
        #int xp
    }

    class CliffRoom {
        +on_enter(GameState state) void
    }

    class BarricadeRoom {
        +on_enter(GameState state) void
    }

    class HazardRoom {
        -Hazard hazard
        -int notice_dc
        -int disable_dc
        -int xp
        +on_enter(GameState state) void
    }

    class PuzzleRoom {
        +on_enter(GameState state) void
    }

    class ShrineRoom {
        +on_enter(GameState state) void
    }

    class VaultRoom {
        +on_enter(GameState state) void
    }

    class Hazard {
        -string name
        -int attack_bonus
        -string damage
        -DamageType type
        +strike(Character target, int ac_bonus) int
    }

    class GameState {
        +vector~Hero~ party
        +function start_combat
        +int current_room
        +int previous_room
        +int coins_cp
        +bool barricade_noisy
        +bool rope_set
        +bool puzzle_solved
        +bool central_spears_active
        +set~string~ bowl_used
        +set~int~ cleared
        +conscious() vector~Hero~
        +party_defeated() bool
    }

    class RoomInfo {
        +int id
        +string name
        +vector~int~ exits
        +string description
        +string trigger_text
    }

    class SkillDc {
        +string skill
        +int dc
    }

    class Loot {
        +vector~SkillDc~ checks
        +vector~string~ items
        +int coins_cp
    }

    class CheckResult {
        +Degree degree
        +int natural
        +int total
    }

    class Ending {
        <<enumeration>>
        Victory
        Defeat
        Retreat
    }

    Character <|-- Hero
    Room <|-- CombatRoom
    Room <|-- SkillChallengeRoom
    Room <|-- HazardRoom
    Room <|-- PuzzleRoom
    Room <|-- ShrineRoom
    Room <|-- VaultRoom
    SkillChallengeRoom <|-- CliffRoom
    SkillChallengeRoom <|-- BarricadeRoom
    Room *-- RoomInfo
    CombatRoom *-- Loot
    CombatRoom *-- SkillDc
    Loot *-- SkillDc
    HazardRoom --> Hazard
    GameState o-- Hero
    Room ..> GameState : on_enter
    Hazard ..> Character : strike
    Hazard ..> CheckResult
```

Free functions:

| Function | File |
|---|---|
| `CheckResult check(int modifier, int dc, int fixed_result = 0)` | `Check.hpp` |
| `bool passed(Degree degree)` | `Check.hpp` |
| `int basic_save_damage(Degree save, int damage)` | `Check.hpp` |
| `void fire_central_spears(GameState& state, const std::vector<Character*>& kobold_warriors)` | `Room.cpp` |
| `std::map<int, std::unique_ptr<Room>> load_rooms(const std::string& path)` | `Room.cpp` |
| `Ending explore(const std::map<int, std::unique_ptr<Room>>& rooms, GameState& state)` | `Room.cpp` |

Helpers used only inside `Room.cpp`: `ask`, `choose_hero`, `skill_check`, `better_skill`, `give_item`, `award_xp`,
`hand_value`, `ask_coins`, `make_room`.

## 2. Flowcharts

One chart for every function with a branch or a loop. Getters, `passed`, `better_skill`, `give_item`, `ask_coins`,
`turn_back` and `party_defeated` are one or two lines and have no chart.

### check

```mermaid
flowchart TD
    A(["check(modifier, dc, fixed_result)"]) --> B{"fixed_result > 0?"}
    B -->|yes| C["total = fixed_result, no roll"]
    B -->|no| D["roll d20<br/>total = roll + modifier"]
    C --> E["degree from total:<br/>dc + 10 or more = critical success<br/>dc or more = success<br/>above dc - 10 = failure<br/>else critical failure"]
    D --> E
    E --> F{"rolled 20?"}
    F -->|yes| G["one degree better"]
    F -->|no| H{"rolled 1?"}
    H -->|yes| I["one degree worse"]
    H -->|no| J(["return degree, roll, total"])
    G --> J
    I --> J
```

### basic_save_damage

```mermaid
flowchart LR
    A(["basic_save_damage(save, damage)"]) --> B{"save?"}
    B -->|critical success| C(["0"])
    B -->|success| D(["half"])
    B -->|failure| E(["full"])
    B -->|critical failure| F(["double"])
```

### GameState::conscious

```mermaid
flowchart LR
    A(["conscious()"]) --> B{"more heroes?"}
    B -->|yes| C{"unconscious?"}
    C -->|no| D["add to list"]
    C -->|yes| B
    D --> B
    B -->|no| E(["return list"])
```

### ask

```mermaid
flowchart LR
    A(["ask(prompt, low, high)"]) --> B["print prompt, read a line"]
    B --> C{"input closed?"}
    C -->|yes| D(["exit program"])
    C -->|no| E{"number from low to high?"}
    E -->|yes| F(["return it"])
    E -->|no| B
```

### choose_hero

```mermaid
flowchart LR
    A(["choose_hero(heroes, prompt)"]) --> B["print prompt and the numbered heroes"]
    B --> C["n = ask(1 to number of heroes)"]
    C --> D(["return hero n"])
```

### skill_check

```mermaid
flowchart TD
    A(["skill_check(hero, skill, dc, bonus)"]) --> B{"skill is perception?"}
    B -->|yes| C["modifier = perception_modifier + bonus"]
    B -->|no| D["modifier = skill_modifier(skill) + bonus"]
    C --> E{"assurance(skill) >= dc?"}
    D --> E
    E -->|yes| F["check with the assurance result"]
    E -->|no| G["check with a roll"]
    F --> H(["print the result, return degree"])
    G --> H
```

### award_xp

```mermaid
flowchart LR
    A(["award_xp(state, amount)"]) --> B{"more heroes?"}
    B -->|yes| C["hero.add_xp(amount)"]
    C --> B
    B -->|no| D(["print the XP, return"])
```

### hand_value

```mermaid
flowchart LR
    A(["hand_value(coins, fake)"]) --> B{"more characters?"}
    B -->|no| F(["return value"])
    B -->|yes| C{"digit 1 to 9?"}
    C -->|no| B
    C -->|yes| D{"the fake coin?"}
    D -->|yes| E["value + 1"]
    D -->|no| G["value + 2"]
    E --> B
    G --> B
```

### make_room

```mermaid
flowchart LR
    A(["make_room(info)"]) --> B{"info.id?"}
    B -->|1, 3, 5, 7, 11| C(["CombatRoom with that area's XP and loot"])
    B -->|2| D(["CliffRoom"])
    B -->|4| E(["BarricadeRoom"])
    B -->|6| F(["ShrineRoom"])
    B -->|8| G(["HazardRoom with falling_ceiling"])
    B -->|9| H(["PuzzleRoom"])
    B -->|10| I(["VaultRoom"])
    B -->|other| J(["throw runtime_error"])
```

### Hazard::strike

```mermaid
flowchart TD
    A(["strike(target, ac_bonus)"]) --> B["check(attack_bonus, target AC + ac_bonus)"]
    B --> C{"hit?"}
    C -->|no| F["print the strike"]
    C -->|yes| D["roll the damage, double on a critical success"]
    D --> E["lost = target.take_damage(damage, type)"]
    E --> F
    F --> G(["return lost"])
```

### fire_central_spears

```mermaid
flowchart LR
    A(["fire_central_spears(state, kobold_warriors)"]) --> B{"central_spears_active?"}
    B -->|no| C(["return"])
    B -->|yes| D{"more warriors?"}
    D -->|yes| E["central_spears.strike(warrior)"]
    E --> D
    D -->|no| C
```

### CombatRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"required room not cleared?"}
    B -->|yes| C(["turn_back"])
    B -->|no| D{"this room cleared?"}
    D -->|yes| J
    D -->|no| E{"avoid check and every hero passes?"}
    E -->|yes| F(["award XP once, return"])
    E -->|no| G["print trigger text<br/>start_combat(id, state)"]
    G --> H{"party won?"}
    H -->|no| I(["return"])
    H -->|yes| K["mark cleared, award XP once"]
    K --> J["stuck heroes roll Escape, DC 17, until free"]
    J --> L{"loot not taken and a loot check passes?"}
    L -->|no| I
    L -->|yes| M["give each item, add the coins<br/>loot_taken = true"]
    M --> I
```

### CliffRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B["ask: climb, tie a rope, or turn back"]
    B --> C{"turn back?"}
    C -->|yes| D(["turn_back"])
    C -->|no| E["DC 10 with a rope, else DC 15"]
    E --> F["next hero rolls athletics"]
    F --> G{"degree?"}
    G -->|critical success| H["finishes the climb"]
    G -->|success| I["climbs one step of two"]
    G -->|failure| F
    G -->|critical failure| K["falls: 5 damage from the top,<br/>2 from halfway, 0 on the ground"]
    I --> F
    K --> F
    H --> L{"everyone finished?"}
    L -->|no| F
    L -->|yes| M["first time down: mark cleared, award XP"]
    M --> N(["move the party to the other side"])
```

### BarricadeRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"already cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D["ask: examine, smash, take apart, or leave"]
    D --> E{"choice?"}
    E -->|leave| C
    E -->|examine| F["perception checks, print the noise if heard"]
    F --> D
    E -->|smash| G["noisy = true"]
    E -->|take apart| H["chosen hero rolls crafting or thievery<br/>noisy = failed"]
    G --> I["barricade_noisy = noisy, mark cleared"]
    H --> I
    I --> J{"noisy?"}
    J -->|no| K["award XP"]
    J -->|yes| C
    K --> C
```

### HazardRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"already cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D{"any hero notices the trap?"}
    D -->|no| G["hazard.strike on every hero"]
    D -->|yes| E["chosen hero rolls thievery"]
    E --> F{"degree?"}
    F -->|success| H["trap disarmed"]
    F -->|failure| E
    F -->|critical failure| G
    G --> I["mark cleared, award XP"]
    H --> I
    I --> C
```

### PuzzleRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"already solved?"}
    B -->|yes| C(["return"])
    B -->|no| D["religion checks to recognise the statue"]
    D --> E{"weigh the coins?"}
    E -->|no| C
    E -->|yes| F["pick a random fake coin<br/>two weighings: print which hand rises"]
    F --> G{"player names the fake?"}
    G -->|no| H["coins reset"]
    H --> E
    G -->|yes| I["puzzle_solved = true, mark cleared<br/>add 800 cp, award 80 XP"]
    I --> C
```

### ShrineRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"any hero climbs to the ledge?"}
    B -->|no| C(["turn_back"])
    B -->|yes| D["ask: study, Detect Magic, drink, take the bowl, done"]
    D --> E{"choice?"}
    E -->|done| F(["return"])
    E -->|study| G["religion check: name the shrine"]
    E -->|Detect Magic| H["a caster inside casts it through magic(),<br/>or print that no one can"]
    E -->|drink| I{"bowl gone or hero already drank?"}
    I -->|yes| J["no effect"]
    I -->|no| K["heal 1d8, Fortitude save:<br/>pass = blessing, fail = sickened 1"]
    E -->|take| L["if the bowl is still there:<br/>give it, mark cleared"]
    G --> D
    H --> D
    J --> D
    K --> D
    L --> D
```

### VaultRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"puzzle solved?"}
    B -->|no| C(["turn_back"])
    B -->|yes| D{"first visit?"}
    D -->|yes| E["mark cleared, add 734 cp<br/>give the scroll and the emerald"]
    D -->|no| F
    E --> F{"spears already active?"}
    F -->|yes| G(["return"])
    F -->|no| H["chosen hero rolls crafting on the lever"]
    H --> I{"set the lever to active?"}
    I -->|no| G
    I -->|yes| J["central_spears_active = true, award 30 XP"]
    J --> G
```

### load_rooms

```mermaid
flowchart TD
    A(["load_rooms(path)"]) --> B{"file opens?"}
    B -->|no| C(["throw runtime_error"])
    B -->|yes| D{"another line?"}
    D -->|no| E(["return rooms"])
    D -->|yes| F{"empty or a comment?"}
    F -->|yes| D
    F -->|no| G["split the line on the bar, the exits on semicolons<br/>rooms[id] = make_room(info)"]
    G --> D
```

### explore

```mermaid
flowchart TD
    A(["explore(rooms, state)"]) --> B["room = rooms[current_room]<br/>print it, call room.on_enter(state)"]
    B --> C{"party defeated?"}
    C -->|yes| D(["return Defeat"])
    C -->|no| E{"Area 11 cleared?"}
    E -->|yes| F(["return Victory"])
    E -->|no| G{"the room moved the party?"}
    G -->|yes| B
    G -->|no| H["print the exits, ask for one<br/>0 is the stairs, only in Area 1"]
    H --> I{"chose the stairs?"}
    I -->|yes| J(["return Retreat"])
    I -->|no| K["previous_room = this room<br/>current_room = the choice"]
    K --> B
```
