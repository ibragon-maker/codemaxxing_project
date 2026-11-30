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
        -int xp, requires_room
        -Loot loot
        -SkillDc avoid
        -bool loot_taken, xp_awarded
        +on_enter(GameState state) void
    }

    class SkillChallengeRoom {
        <<abstract>>
        #int dc, xp
    }

    class CliffRoom {
        +on_enter(GameState state) void
    }

    class BarricadeRoom {
        +on_enter(GameState state) void
    }

    class HazardRoom {
        -Hazard hazard
        -int notice_dc, disable_dc, xp
        +on_enter(GameState state) void
    }

    class PuzzleRoom {
        +on_enter(GameState state) void
    }

    class ShrineRoom {
        +on_enter(GameState state) void
    }

    class VaultRoom {
        -bool lever_pulled
        +on_enter(GameState state) void
    }

    class Hazard {
        -string name, damage
        -int attack_bonus
        -DamageType type
        +strike(Character target, int ac_bonus) int
    }

    class GameState {
        +vector~Hero~ party
        +function start_combat
        +int current_room, previous_room, coins_cp
        +bool barricade_noisy, rope_set
        +bool puzzle_solved, central_spears_active
        +set~string~ bowl_used
        +set~int~ cleared
        +conscious() vector~Hero~
        +party_defeated() bool
    }

    class RoomInfo {
        +int id
        +string name, description, trigger_text
        +vector~int~ exits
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
        +int natural, total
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

Free functions: `check`, `passed`, `basic_save_damage` (`Check.hpp`); `fire_central_spears`, `load_rooms`, `explore`
(`Room.cpp`).

## 2. Flowcharts

### check

```mermaid
flowchart LR
    A(["check(modifier, dc, fixed_result)"]) --> B{"Assurance?"}
    B -->|yes| C["total = fixed_result"]
    B -->|no| D["total = d20 + modifier"]
    C --> E["dc + 10 or more: critical success<br/>dc or more: success<br/>above dc - 10: failure<br/>else critical failure<br/>natural 20 one better, natural 1 one worse"]
    D --> E
    E --> F(["return degree"])
```

### Hazard::strike

```mermaid
flowchart LR
    A(["strike(target, ac_bonus)"]) --> B["check(attack_bonus, AC + ac_bonus)"]
    B --> C{"hit?"}
    C -->|yes| D["roll damage, double on a critical<br/>target.take_damage"]
    C -->|no| E(["return HP lost"])
    D --> E
```

### explore

```mermaid
flowchart LR
    A(["explore(rooms, state)"]) --> B["room.on_enter(state)<br/>virtual call through Room"]
    B --> C{"party defeated?"}
    C -->|yes| D(["Defeat"])
    C -->|no| E{"Area 11 cleared?"}
    E -->|yes| F(["Victory"])
    E -->|no| G["player picks an exit<br/>unless the room moved the party"]
    G --> H{"the stairs?"}
    H -->|yes| I(["Retreat"])
    H -->|no| B
```

### CombatRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"required room cleared?"}
    B -->|no| C(["turn_back"])
    B -->|yes| D{"this room cleared?"}
    D -->|yes| J
    D -->|no| E0{"has avoid check?"}
    E0 -->|no| G["start_combat(id, state)"]
    E0 -->|yes| E{"every hero passes the avoid check?"}
    E -->|yes| F(["award XP once"])
    E -->|no| G
    G --> H{"won?"}
    H -->|no| K(["return"])
    H -->|yes| I["mark cleared, award XP once"]
    I --> J["stuck heroes Escape<br/>loot check passes: give loot once"]
    J --> K
```

### CliffRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"climb or turn back?"}
    B -->|turn back| C(["turn_back"])
    B -->|climb| D["each hero rolls athletics<br/>DC 15, or DC 10 with a rope"]
    D --> E["critical success: climb finished<br/>success: one step of two<br/>failure: no progress<br/>critical failure: falls, 5 or 2 damage"]
    E --> F{"everyone finished?"}
    F -->|no| D
    F -->|yes| G(["first time down and party awake: award XP<br/>move the party"])
```

### BarricadeRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"already cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D{"choice?"}
    D -->|leave| C
    D -->|examine| E["perception checks"]
    E --> D
    D -->|smash| F["noisy"]
    D -->|take apart| G["crafting or thievery check<br/>fail: noisy"]
    F --> H["save barricade_noisy, mark cleared<br/>quiet: award XP"]
    G --> H
    H --> C
```

### HazardRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"already cleared?"}
    B -->|yes| C(["return"])
    B -->|no| D{"trap noticed?"}
    D -->|no| G["hazard.strike on every hero"]
    D -->|yes| E["hero rolls thievery"]
    E --> F{"result?"}
    F -->|failure| E
    F -->|critical failure| G
    F -->|success| H["trap disarmed"]
    G --> I["mark cleared, award XP"]
    H --> I
    I --> C
```

### PuzzleRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"already solved?"}
    B -->|yes| C(["return"])
    B -->|no| D["religion check on the statue"]
    D --> E{"weigh the coins?"}
    E -->|no| C
    E -->|yes| F["random fake coin<br/>two weighings (distinct coins)"]
    F --> G{"fake named?"}
    G -->|no| E
    G -->|yes| H["puzzle_solved = true<br/>800 cp, 80 XP"]
    H --> C
```

### ShrineRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"a hero reaches the ledge?"}
    B -->|no| C(["turn_back"])
    B -->|yes| D{"choice?"}
    D -->|done| E(["return"])
    D -->|study| F["religion check"]
    D -->|Detect Magic| G["cast through magic()"]
    D -->|drink| H["once per hero: heal 1d8<br/>Fortitude save: blessing or sickened"]
    D -->|take the bowl| I["give the bowl, mark cleared<br/>after that the bowl is gone"]
    F --> D
    G --> D
    H --> D
    I --> D
```

### VaultRoom::on_enter

```mermaid
flowchart LR
    A(["on_enter(state)"]) --> B{"puzzle solved?"}
    B -->|no| C(["turn_back"])
    B -->|yes| D["first visit: mark cleared, 734 cp<br/>scroll and emerald"]
    D --> E{"spears already active?"}
    E -->|yes| F(["return"])
    E -->|no| G["crafting check on the lever"]
    G --> H{"set it to active?"}
    H -->|no| F
    H -->|yes| I["central_spears_active = true<br/>30 XP"]
    I --> F
```

### load_rooms

```mermaid
flowchart LR
    A(["load_rooms(path)"]) --> B{"file opens?"}
    B -->|no| C(["throw runtime_error"])
    B -->|yes| D{"another line?"}
    D -->|no| E(["return rooms"])
    D -->|yes| F["skip comments and empty lines<br/>split the fields<br/>rooms[id] = make_room(info)"]
    F --> D
```

### make_room

```mermaid
flowchart LR
    A(["make_room(info)"]) --> B{"info.id?"}
    B -->|1, 3, 5, 7, 11| C(["CombatRoom"])
    B -->|2| D(["CliffRoom"])
    B -->|4| E(["BarricadeRoom"])
    B -->|6| F(["ShrineRoom"])
    B -->|8| G(["HazardRoom"])
    B -->|9| H(["PuzzleRoom"])
    B -->|10| I(["VaultRoom"])
    B -->|other| J(["throw runtime_error"])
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

### skill_check

```mermaid
flowchart LR
    A(["skill_check(hero, skill, dc, bonus)"]) --> B["modifier = perception or skill modifier<br/>plus bonus"]
    B --> C{"assurance(skill) >= dc?"}
    C -->|yes| D["check with the assurance result"]
    C -->|no| E["check with a roll"]
    D --> F(["print the result, return degree"])
    E --> F
```

### Small helpers

These are a few lines each, so they have no chart.

| Function | What it does |
|---|---|
| `passed` | returns `true` for `Success` or `CriticalSuccess` |
| `basic_save_damage` | 0, half, full or double damage by save result |
| `GameState::conscious` | the heroes who are not unconscious |
| `Room::turn_back` | prints a reason and restores `current_room` to `previous_room` |
| `choose_hero` | prints the heroes with numbers and returns the one the player picks |
| `better_skill` | picks whichever of two skills has the higher modifier |
| `give_item` | asks which hero takes an item and calls `add_item` |
| `award_xp` | adds XP to every hero |
| `ask_coins` | reads distinct coin numbers 1–9 not already in the other hand |
| `hand_value` | adds up the coins in one hand; the fake counts less |
| `fire_central_spears` | if active, clears the flag and makes one strike at each kobold warrior |
