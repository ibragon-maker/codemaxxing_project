# Milestone 3: Design — Part 2 (Skill Checks, Hazards & Floor Navigation)

Amin Rezaei, Group B

The class list here is the same as in my Milestone 2 analysis.

## 1. Class diagram

`on_enter` is the virtual function. It is pure virtual in `Room` and overridden in every concrete room class.
`Character` is the provided base class. `Hero` is the interface Part 2 expects from Part 1.

```mermaid
classDiagram
    direction TB

    class Character {
        <<provided>>
        +name() string
        +is_unconscious() bool
        +armor_class() int
        +perception_modifier() int
        +save_modifier(SaveType type) int
        +take_damage(int amount, DamageType type) int
        +heal(int amount) int
        +has_condition(Condition c) bool
        +add_condition(Condition c, int value)
        +remove_condition(Condition c)
        +add_effect(StatusEffect effect)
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
        +Room(RoomInfo info)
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
        +CombatRoom(RoomInfo info, int xp, Loot loot, SkillDc avoid, int requires_room)
        +on_enter(GameState state) void
    }

    class SkillChallengeRoom {
        <<abstract>>
        #int dc
        #int xp
        +SkillChallengeRoom(RoomInfo info, int dc, int xp)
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
        +HazardRoom(RoomInfo info, Hazard hazard, int notice_dc, int disable_dc, int xp)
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
        +Hazard(string name, int attack_bonus, string damage, DamageType type)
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

Getters, `passed`, `better_skill`, `give_item`, `ask_coins`, `Room::turn_back` and `GameState::party_defeated` are
one or two lines and have no chart.

### check

```mermaid
flowchart TD
    A(["check(modifier, dc, fixed_result)"]) --> B{"fixed_result > 0?"}
    B -->|yes| C["natural = 0<br/>total = fixed_result"]
    B -->|no| D["natural = d20<br/>total = natural + modifier"]
    C --> E{"total >= dc + 10?"}
    D --> E
    E -->|yes| F["degree = critical success"]
    E -->|no| G{"total >= dc?"}
    G -->|yes| H["degree = success"]
    G -->|no| I{"total > dc - 10?"}
    I -->|yes| J["degree = failure"]
    I -->|no| K["degree = critical failure"]
    F --> L{"natural is 20 and degree<br/>is below critical success?"}
    H --> L
    J --> L
    K --> L
    L -->|yes| M["raise degree one step"]
    L -->|no| N{"natural is 1 and degree<br/>is above critical failure?"}
    M --> N
    N -->|yes| O["lower degree one step"]
    N -->|no| P(["return degree, natural, total"])
    O --> P
```

### basic_save_damage

```mermaid
flowchart TD
    A(["basic_save_damage(save, damage)"]) --> B{"save?"}
    B -->|critical success| C(["return 0"])
    B -->|success| D(["return damage / 2"])
    B -->|failure| E(["return damage"])
    B -->|critical failure| F(["return damage * 2"])
```

### GameState::conscious

```mermaid
flowchart TD
    A(["conscious()"]) --> B{"more heroes in party?"}
    B -->|yes| C{"hero is unconscious?"}
    C -->|no| D["add hero to the list"]
    C -->|yes| B
    D --> B
    B -->|no| E(["return the list"])
```

### ask

```mermaid
flowchart TD
    A(["ask(prompt, low, high)"]) --> B["print prompt"]
    B --> C{"read a line: got one?"}
    C -->|no| D(["print Input closed, exit program"])
    C -->|yes| E{"line is a number<br/>from low to high?"}
    E -->|yes| F(["return the number"])
    E -->|no| B
```

### choose_hero

```mermaid
flowchart TD
    A(["choose_hero(heroes, prompt)"]) --> B["print prompt"]
    B --> C["print each hero with a number, starting at 1"]
    C --> D["n = ask from 1 to number of heroes"]
    D --> E(["return hero n"])
```

### skill_check

```mermaid
flowchart TD
    A(["skill_check(hero, skill, dc, bonus)"]) --> B{"skill is perception?"}
    B -->|yes| C["modifier = hero.perception_modifier() + bonus"]
    B -->|no| D["modifier = hero.skill_modifier(skill) + bonus"]
    C --> E["fixed = hero.assurance(skill)"]
    D --> E
    E --> F{"fixed >= dc?"}
    F -->|yes| G["result = check(modifier, dc, fixed)"]
    F -->|no| H["result = check(modifier, dc)"]
    G --> I["print hero, skill, total, DC, degree"]
    H --> I
    I --> J(["return degree"])
```

### award_xp

```mermaid
flowchart TD
    A(["award_xp(state, amount)"]) --> B{"more heroes in party?"}
    B -->|yes| C["hero.add_xp(amount)"]
    C --> B
    B -->|no| D["print the XP gained"]
    D --> E(["return"])
```

### hand_value

```mermaid
flowchart TD
    A(["hand_value(coins, fake)"]) --> B["value = 0"]
    B --> C{"more characters in coins?"}
    C -->|no| H(["return value"])
    C -->|yes| D{"character is a digit 1 to 9?"}
    D -->|no| C
    D -->|yes| E{"digit equals fake?"}
    E -->|yes| F["value = value + 1"]
    E -->|no| G["value = value + 2"]
    F --> C
    G --> C
```

### make_room

```mermaid
flowchart TD
    A(["make_room(info)"]) --> B{"info.id?"}
    B -->|1, 3, 5, 7, 11| C(["return CombatRoom with that area's XP, loot, avoid check, required room"])
    B -->|2| D(["return CliffRoom, DC 15, 10 XP"])
    B -->|4| E(["return BarricadeRoom, DC 15, 10 XP"])
    B -->|6| F(["return ShrineRoom"])
    B -->|8| G(["return HazardRoom with falling_ceiling, notice 20, disable 18, 8 XP"])
    B -->|9| H(["return PuzzleRoom"])
    B -->|10| I(["return VaultRoom"])
    B -->|anything else| J(["throw runtime_error"])
```

### Hazard::strike

```mermaid
flowchart TD
    A(["strike(target, ac_bonus)"]) --> B["result = check(attack_bonus, target AC + ac_bonus)"]
    B --> C["lost = 0"]
    C --> D{"success or critical success?"}
    D -->|no| I["print the Strike and the damage"]
    D -->|yes| E["amount = roll the damage dice"]
    E --> F{"critical success?"}
    F -->|yes| G["amount = amount * 2"]
    F -->|no| H["lost = target.take_damage(amount, type)"]
    G --> H
    H --> I
    I --> J(["return lost"])
```

### fire_central_spears

```mermaid
flowchart TD
    A(["fire_central_spears(state, kobold_warriors)"]) --> B{"state.central_spears_active?"}
    B -->|no| C(["return"])
    B -->|yes| D["print that the spears fire"]
    D --> E{"more warriors?"}
    E -->|yes| F["central_spears.strike(warrior)"]
    F --> E
    E -->|no| C
```

### CombatRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"requires_room set and<br/>that room is not cleared?"}
    B -->|yes| C(["turn_back, return"])
    B -->|no| D{"this room is cleared?"}
    D -->|yes| N
    D -->|no| E{"room has an avoid check?"}
    E -->|no| I
    E -->|yes| F["every conscious hero rolls skill_check(avoid.skill, avoid.dc)"]
    F --> G{"all passed?"}
    G -->|yes| H(["award XP if not yet awarded, return"])
    G -->|no| I["print trigger_text if there is any"]
    I --> J{"state.start_combat(id, state)<br/>returns true?"}
    J -->|no| K(["return, party defeated"])
    J -->|yes| L["add id to state.cleared"]
    L --> M["award XP if not yet awarded"]
    M --> N{"a conscious hero is stuck?"}
    N -->|yes| O["skill_check with the better of<br/>acrobatics and athletics, DC 17"]
    O --> P{"passed?"}
    P -->|yes| Q["remove the stuck condition"]
    P -->|no| N
    Q --> N
    N -->|no| R{"loot_taken?"}
    R -->|yes| S(["return"])
    R -->|no| T{"loot has checks?"}
    T -->|no| V
    T -->|yes| U["conscious heroes roll each loot check<br/>until one passes"]
    U --> W{"any passed?"}
    W -->|no| S
    W -->|yes| V["loot_taken = true"]
    V --> X["give_item for each item"]
    X --> Y["add loot coins to state.coins_cp"]
    Y --> S
```

### CliffRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B["top = first exit, bottom = last exit<br/>going_up = came from bottom"]
    B --> C["ask: climb, tie a rope first, or turn back"]
    C --> D{"choice?"}
    D -->|turn back| E(["turn_back, return"])
    D -->|tie a rope| F["state.rope_set = true"]
    D -->|climb| G
    F --> G{"state.rope_set?"}
    G -->|yes| H["climb_dc = 10"]
    G -->|no| I["climb_dc = dc"]
    H --> J{"more conscious heroes?"}
    I --> J
    J -->|yes| K["climbed = 0"]
    K --> L{"climbed < 2 and hero conscious?"}
    L -->|no| J
    L -->|yes| M["skill_check(hero, athletics, climb_dc)"]
    M --> N{"degree?"}
    N -->|critical success| O["climbed = 2"]
    N -->|success| P["climbed = climbed + 1"]
    N -->|failure| L
    N -->|critical failure| Q["height = steps above the ground<br/>damage 5 from the top, 2 from halfway, 0 on the ground"]
    Q --> R["hero.take_damage(damage, bludgeoning)<br/>hero is on the ground: climbed = 0 going up, 2 going down"]
    O --> L
    P --> L
    R --> L
    J -->|no| S{"going down and<br/>room not yet cleared?"}
    S -->|yes| T["add id to state.cleared, award XP"]
    S -->|no| U
    T --> U["previous_room = id<br/>current_room = top if going up, else bottom"]
    U --> V(["return"])
```

### BarricadeRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"this room is cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D["ask: examine, smash, take apart quietly, or leave it"]
    D --> E{"choice?"}
    E -->|leave it| C
    E -->|examine| F["every conscious hero rolls skill_check(perception, dc)"]
    F --> G{"any passed?"}
    G -->|yes| H["print the clattering noise"]
    G -->|no| D
    H --> D
    E -->|smash| I["noisy = true"]
    E -->|quietly| J["choose_hero"]
    J --> K["skill_check with the better of crafting and thievery, dc"]
    K --> L["noisy = check failed"]
    I --> M["state.barricade_noisy = noisy<br/>add id to state.cleared"]
    L --> M
    M --> N["print how the barricade came down"]
    N --> O{"noisy?"}
    O -->|no| P["award XP"]
    O -->|yes| C
    P --> C
```

### HazardRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"this room is cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D["every conscious hero rolls<br/>skill_check(perception, notice_dc, trap_bonus)"]
    D --> E{"any passed?"}
    E -->|no| K["triggered = true"]
    E -->|yes| F["print that a trap is noticed, choose_hero"]
    F --> G["skill_check(hero, thievery, disable_dc)"]
    G --> H{"degree?"}
    H -->|success or critical success| I["triggered = false"]
    H -->|failure| G
    H -->|critical failure| K
    I --> L{"triggered?"}
    K --> L
    L -->|yes| M["hazard.strike(hero, trap_bonus)<br/>for every hero in the party"]
    L -->|no| N["print that the trap is disarmed"]
    M --> O["add id to state.cleared, award XP"]
    N --> O
    O --> C
```

### PuzzleRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"state.puzzle_solved?"}
    B -->|yes| C(["return"])
    B -->|no| D["conscious heroes roll skill_check(religion, 10)<br/>until one passes, then print who the statue is"]
    D --> E["ask: weigh the coins or leave them"]
    E --> F{"weigh?"}
    F -->|no| C
    F -->|yes| G["fake = roll a d9"]
    G --> H["weighing = 1"]
    H --> I["read coins for the left hand and the right hand"]
    I --> J["left = hand_value(left coins, fake)<br/>right = hand_value(right coins, fake)"]
    J --> K["print which hand rises: the one with more value, or neither"]
    K --> L{"weighing < 2?"}
    L -->|yes| M["weighing = 2"]
    M --> I
    L -->|no| N["ask which coin is the fake"]
    N --> O{"answer equals fake?"}
    O -->|no| P["print that the coins reset"]
    P --> E
    O -->|yes| Q["state.puzzle_solved = true<br/>add id to state.cleared<br/>add 800 cp, award 80 XP"]
    Q --> C
```

### ShrineRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B["every conscious hero rolls skill_check(athletics, 10)<br/>those who pass are inside"]
    B --> C{"anyone inside?"}
    C -->|no| D(["turn_back, return"])
    C -->|yes| E["ask: study, Detect Magic, drink, take the bowl, or done"]
    E --> F{"choice?"}
    F -->|done| G(["return"])
    F -->|study| H["choose_hero, skill_check(religion, 15)<br/>on a pass print that the shrine is Gozreh's"]
    H --> E
    F -->|Detect Magic| I{"a hero inside has Detect Magic<br/>in the options() of its magic()?"}
    I -->|no| J["print that no one can cast it"]
    I -->|yes| K["cast(detect_magic, min_actions, hero, no targets) on its magic()<br/>print the result, and that magic is sensed if ok"]
    J --> E
    K --> E
    F -->|drink or take| L{"this room is cleared?"}
    L -->|yes| M["print that the bowl is gone"]
    M --> E
    L -->|no, take| N["give_item silver bowl, add id to state.cleared"]
    N --> E
    L -->|no, drink| O["choose_hero"]
    O --> P{"hero already in state.bowl_used?"}
    P -->|yes| Q["print no effect"]
    Q --> E
    P -->|no| R["add hero to state.bowl_used<br/>hero.heal(1d8)"]
    R --> S["save = check(Fortitude modifier, 20)"]
    S --> T{"passed?"}
    T -->|yes| U["hero.add_effect(Gozreh's Blessing)"]
    T -->|no| V["hero.add_condition(Sickened, 1)"]
    U --> E
    V --> E
```

### VaultRoom::on_enter

```mermaid
flowchart TD
    A(["on_enter(state)"]) --> B{"state.puzzle_solved?"}
    B -->|no| C(["turn_back, return"])
    B -->|yes| D{"this room is cleared?"}
    D -->|no| E["add id to state.cleared, add 734 cp<br/>give_item scroll of force barrage<br/>give_item emerald"]
    D -->|yes| F
    E --> F{"state.central_spears_active?"}
    F -->|yes| G(["return"])
    F -->|no| H["choose_hero, skill_check(crafting, 15)<br/>on a pass print what the lever controls"]
    H --> I["ask: set the lever to active?"]
    I --> J{"yes?"}
    J -->|no| G
    J -->|yes| K["state.central_spears_active = true<br/>award 30 XP"]
    K --> G
```

### load_rooms

```mermaid
flowchart TD
    A(["load_rooms(path)"]) --> B{"file opens?"}
    B -->|no| C(["throw runtime_error"])
    B -->|yes| D{"read a line: got one?"}
    D -->|no| E(["return rooms"])
    D -->|yes| F{"line is empty or starts with a hash sign?"}
    F -->|yes| D
    F -->|no| G["split the line on the bar character into<br/>id, level, name, exits, description, trigger_text"]
    G --> H["split exits on semicolons into numbers"]
    H --> I["rooms[id] = make_room(info)"]
    I --> D
```

### explore

```mermaid
flowchart TD
    A(["explore(rooms, state)"]) --> B["room = rooms[state.current_room]"]
    B --> C["print the area number, name and description"]
    C --> D["room.on_enter(state)<br/>virtual call through a Room reference"]
    D --> E{"state.party_defeated()?"}
    E -->|yes| F(["return Defeat"])
    E -->|no| G{"Area 11 is cleared?"}
    G -->|yes| H(["return Victory"])
    G -->|no| I{"current_room still this room?"}
    I -->|no, the room moved the party| B
    I -->|yes| J["print the exits<br/>in Area 1 also 0 for the stairs"]
    J --> K["next = ask for a number"]
    K --> L{"next is 0 or one of the exits?"}
    L -->|no| K
    L -->|yes| M{"next is 0?"}
    M -->|yes| N(["return Retreat"])
    M -->|no| O["previous_room = this room<br/>current_room = next"]
    O --> B
```
