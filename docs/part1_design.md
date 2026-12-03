# Part 1 Design: Characters & Inventory (Milestone 3)

Ignacio Rincón, codemaxxing_project

## 1. Class diagrams

The classes in my part are split into four smaller diagrams:

- 1.1 Characters
- 1.2 Items and Inventory
- 1.3 Supporting Classes
- 1.4 Spellcasting

Each class is drawn in full only once. If a class from another diagram is needed for a relationship, it shows up
as an empty box that says which diagram has it, for example `«see 1.1 Characters»`.

`Character` is the provided base class (the guide's `Creature`), and `Hero` is the contract Amin wrote in
`GameState.hpp`.

Notation (standard UML):

- `+` means public, `-` private, `#` protected.
- A static member is underlined.
- A pure virtual function is in italics (in the Mermaid source it ends with `*`). A class that has one is marked
  `«abstract»`.
- `«virtual»` marks a virtual function that has a body, including the virtual destructors. `«override»` marks a
  function that replaces a base class virtual function.
- Types are written without `const` and `&`. A function that returns a pointer shows just the type name, because
  a `*` at the end would mean pure virtual.
- Hollow triangle arrow: inheritance. Filled diamond: the class owns the other one. Plain arrow: it keeps a
  pointer. Dashed arrow: it only uses the other class.

### 1.1 Characters

```mermaid
classDiagram
    direction TB

    class Character {
        <<provided>>
        +~Character() «virtual»
        +name() string
        +hp() int
        +armor_class() int
        +perception_modifier() int
        +save_modifier(SaveType) int
        +modifier(Stat stat) int
        +take_damage(int amount, DamageType type) int «virtual»
        +immune(DamageType) bool «virtual»
        +resistance(DamageType) int «virtual»
        +weakness(DamageType) int «virtual»
        +is_undead() bool «virtual»
        +heal(int amount) int
        +add_effect(StatusEffect)
        +add_condition(Condition, int, string, int)
        +describe() string «virtual»
    }

    class Hero {
        <<abstract>>
        +skill_modifier(string skill) int*
        +assurance(string skill) int «virtual»
        +trap_bonus() int «virtual»
        +magic() SpellCaster «virtual»
        +add_item(string item)*
        +add_xp(int amount)*
    }

    class Player {
        <<abstract>>
        -int m_speed_feet
        -AbilityScores m_abilities
        -map~string,int~ m_skills
        -vector~Attack~ m_attacks
        -vector~unique_ptr~Item~~ m_inventory
        -unique_ptr~SpellCaster~ m_caster
        -Shield* m_shield
        -int m_xp
        -int m_coins_cp
        -bool m_reaction_ready
        +const char* kRaisedShield$
        #Player(HeroSheet sheet)
        #shield_block(ReactionEvent event) ReactionResult
        #spend_reaction() bool
        #equip_shield(unique_ptr~Shield~ shield)
        #add_gear(vector~string~ names)
        +skill_modifier(string skill) int «override»
        +magic() SpellCaster «override»
        +add_item(string item) «override»
        +add_xp(int amount) «override»
        +bonus_damage(Character target, Attack attack) int «virtual»
        +reaction(ReactionEvent event) ReactionResult «virtual»
        +attack_modifier(Attack attack) int
        +damage_roll(Attack attack, Character target, Degree degree) int
        +start_turn()
        +reaction_ready() bool
        +raise_shield() bool
        +speed_feet() int
        +abilities() AbilityScores
        +attacks() vector~Attack~
        +find_attack(string name) Attack
        +add_attack(Attack attack)
        +xp() int
        +take_coins() int
        +add_item(unique_ptr~Item~ item)
        +use_item(size_t index, UseContext context) UseResult
        +find_item(string name) int
        +inventory() vector~unique_ptr~Item~~
        +shield() Shield
        +set_spellcaster(unique_ptr~SpellCaster~ caster)
    }

    class Fighter {
        +Fighter()
        +assurance(string skill) int «override»
        +reaction(ReactionEvent event) ReactionResult «override»
    }
    class Cleric {
        +Cleric(unique_ptr~SpellCaster~ caster)
        +reaction(ReactionEvent event) ReactionResult «override»
        +spell_config()$ SpellcasterConfig
    }
    class Rogue {
        -bool m_surprise_attack
        +Rogue()
        +trap_bonus() int «override»
        +bonus_damage(Character target, Attack attack) int «override»
        +set_surprise_attack(bool active)
    }
    class Wizard {
        +Wizard(unique_ptr~SpellCaster~ caster)
        +assurance(string skill) int «override»
        +spell_config()$ SpellcasterConfig
    }

    class Party {
        +unique_ptr~Fighter~ valeros
        +unique_ptr~Cleric~ kyra
        +unique_ptr~Rogue~ merisiel
        +unique_ptr~Wizard~ ezren
        +heroes() vector~Hero*~
        +players() vector~Player*~
    }

    class Dummy {
        <<test only>>
        +Dummy()
    }

    Character <|-- Hero
    Hero <|-- Player
    Player <|-- Fighter
    Player <|-- Cleric
    Player <|-- Rogue
    Player <|-- Wizard
    Character <|-- Dummy
    Party *-- "1" Fighter : valeros
    Party *-- "1" Cleric : kyra
    Party *-- "1" Rogue : merisiel
    Party *-- "1" Wizard : ezren
```

`Fighter`, `Cleric`, `Rogue` and `Wizard` are Valeros, Kyra, Merisiel and Ezren. `Dummy` is a test-only target
in `part1_main.cpp`.

### 1.2 Items and Inventory

```mermaid
classDiagram
    direction TB

    class Player {
        «see 1.1 Characters»
    }

    class Item {
        <<abstract>>
        -string m_name
        -int m_value_cp
        +Item(string name, int value_cp)
        +~Item() «virtual»
        +use(Player owner, UseContext context) UseResult*
        +describe() string «virtual»
        +name() string
        +value_cp() int
    }
    class Weapon {
        -string m_base_weapon
        -int m_item_bonus
        +Weapon(string name, string base_weapon, int item_bonus, int value_cp)
        +use(Player owner, UseContext context) UseResult «override»
        +describe() string «override»
        +base_weapon() string
        +item_bonus() int
    }
    class Armor {
        -int m_ac_item_bonus
        +Armor(string name, int ac_item_bonus)
        +use(Player owner, UseContext context) UseResult «override»
        +describe() string «override»
        +ac_item_bonus() int
    }
    class Shield {
        -int m_hardness
        -int m_max_hp
        -int m_hp
        -int m_broken_threshold
        +Shield(string name, int hardness, int max_hp, int broken_threshold)
        +use(Player owner, UseContext context) UseResult «override»
        +describe() string «override»
        +block(int damage) int
        +hardness() int
        +hp() int
        +max_hp() int
        +is_broken() bool
        +is_destroyed() bool
    }
    class Consumable {
        <<abstract>>
        +describe() string «override»
    }
    class HealingPotion {
        +HealingPotion()
        +use(Player owner, UseContext context) UseResult «override»
    }
    class SpellScroll {
        -string m_spell_id
        +SpellScroll(string name, string spell_id)
        +use(Player owner, UseContext context) UseResult «override»
        +spell_id() string
    }
    class Equipment {
        +use(Player owner, UseContext context) UseResult «override»
    }

    class UseContext {
        +vector~Character*~ targets
        +int actions
    }
    class UseResult {
        <<enumeration>>
        NotUsable
        Used
        UsedUp
    }

    Item <|-- Weapon
    Item <|-- Armor
    Item <|-- Shield
    Item <|-- Consumable
    Item <|-- Equipment
    Consumable <|-- HealingPotion
    Consumable <|-- SpellScroll
    Player "1" *-- "0..*" Item : m_inventory
    Player "1" --> "0..1" Shield : m_shield, Shield Block
    Item ..> UseContext
    Item ..> UseResult
```

`Consumable` and `Equipment` use `Item`'s constructor (`using Item::Item;`). `Consumable` is still abstract because
it does not override `use`. Free function: `make_item(name)` in `Item.cpp`.

### 1.3 Supporting Classes

```mermaid
classDiagram
    direction TB

    class Player {
        «see 1.1 Characters»
    }

    class Attack {
        +string name
        +int bonus
        +string damage
        +DamageType type
        +vector~string~ traits
        +bool ranged
        +int range_feet
        +int reload
        +has_trait(string trait) bool
    }
    class AbilityScores {
        +int strength
        +int dexterity
        +int constitution
        +int intelligence
        +int wisdom
        +int charisma
    }
    class HeroSheet {
        +string name
        +int max_hp
        +int ac
        +int perception
        +int fortitude
        +int reflex
        +int will
        +int speed_feet
        +AbilityScores abilities
        +map~string,int~ skills
        +vector~Attack~ attacks
        +int coins_cp
    }
    class ReactionTrigger {
        <<enumeration>>
        EnemyRangedStrike
        EnemyQuickTrap
        IncomingDamage
    }
    class ReactionEvent {
        +ReactionTrigger trigger
        +Character* source
        +int incoming_damage
        +DamageType damage_type
    }
    class ReactionResult {
        +bool used
        +bool reactive_strike
        +Attack strike_attack
        +int damage_blocked
        +int damage_to_take
        +string text
    }

    Player "1" *-- "0..*" Attack : m_attacks
    Player "1" *-- "1" AbilityScores : m_abilities
    Player ..> HeroSheet : built from
    Player ..> ReactionEvent
    Player ..> ReactionResult
    ReactionEvent --> ReactionTrigger
```

These are plain structs, so every member is public. `Attack` is in `Item.hpp`, and the rest are in `Player.hpp`.

### 1.4 Spellcasting

```mermaid
classDiagram
    direction TB

    class Player {
        «see 1.1 Characters»
    }
    class Cleric {
        «see 1.1 Characters»
    }
    class Wizard {
        «see 1.1 Characters»
    }
    class SpellScroll {
        «see 1.2 Items and Inventory»
    }
    class SpellcasterConfig {
        <<provided>>
    }

    class SpellCaster {
        <<provided, abstract>>
        +~SpellCaster() «virtual»
        +config() SpellcasterConfig*
        +options() vector~CastOption~*
        +can_cast(string spell_id, int actions) bool*
        +slots_remaining(string spell_id) int*
        +focus_points() int*
        +arcane_bond_available() bool*
        +cast(string spell_id, int actions, Character caster, vector~Character*~ targets, string option) CastResult*
        +cast_from_scroll(string spell_id, int actions, Character caster, vector~Character*~ targets, string option) CastResult*
        +cast_with_arcane_bond(string spell_id, int actions, Character caster, vector~Character*~ targets, string option) CastResult*
        +rest()*
    }

    class MockSpellCaster {
        <<test only>>
        -SpellcasterConfig m_config
        +bool succeed
        +int scroll_casts
        +MockSpellCaster(SpellcasterConfig config)
        +config() SpellcasterConfig «override»
        +options() vector~CastOption~ «override»
        +can_cast(string spell_id, int actions) bool «override»
        +slots_remaining(string spell_id) int «override»
        +focus_points() int «override»
        +arcane_bond_available() bool «override»
        +cast(...) CastResult «override»
        +cast_from_scroll(...) CastResult «override»
        +cast_with_arcane_bond(...) CastResult «override»
        +rest() «override»
    }

    SpellCaster <|-- MockSpellCaster
    Player "1" *-- "0..1" SpellCaster : m_caster, only Kyra and Ezren
    SpellScroll ..> SpellCaster : cast_from_scroll
    Cleric ..> SpellcasterConfig : spell_config
    Wizard ..> SpellcasterConfig : spell_config
```

`MockSpellCaster` is the test-only mock in `part1_main.cpp`. The integration driver (`part1_integration_main.cpp`)
has its own smaller test-only `MockSpellCaster` that only answers Detect Magic and scrolls, plus a `Dummy` target
for the scroll. Both mocks get replaced by `make_spellcaster()` once we have the library.

### Relationships between the diagrams

| From (diagram) | Relationship | To (diagram) |
|---|---|---|
| `Player` (1.1) | owns 0..* in `m_inventory` | `Item` (1.2) |
| `Player` (1.1) | keeps a pointer for Shield Block | `Shield` (1.2) |
| `Player` (1.1) | owns 0..* in `m_attacks`, owns 1 in `m_abilities` | `Attack`, `AbilityScores` (1.3) |
| `Player` (1.1) | is built from, and uses | `HeroSheet`, `ReactionEvent`, `ReactionResult` (1.3) |
| `Player` (1.1) | owns 0..1 in `m_caster` (Kyra, Ezren) | `SpellCaster` (1.4) |
| `Cleric`, `Wizard` (1.1) | `spell_config()` returns | `SpellcasterConfig` (1.4) |
| `SpellScroll` (1.2) | calls `cast_from_scroll` | `SpellCaster` (1.4) |
| `Item::use` (1.2) | takes the owner as a parameter | `Player` (1.1) |

### Virtual functions and where they are called through a base pointer or reference

| Virtual function | Declared in | Overridden by | Called through a base pointer/reference in |
|---|---|---|---|
| `skill_modifier`, `add_item(string)`, `add_xp`, `magic` | `Hero` | `Player` | `Room.cpp` (`Hero*` in `GameState::party`) |
| `assurance` | `Hero` | `Fighter`, `Wizard` | `Room.cpp` `skill_check()` |
| `trap_bonus` | `Hero` | `Rogue` | `Room.cpp` `HazardRoom::on_enter()` |
| `bonus_damage` | `Player` | `Rogue` | `Player::damage_roll()` |
| `reaction` | `Player` | `Fighter`, `Cleric` | Part 3 combat; `part1_main.cpp` loop over `Player*` |
| `use` | `Item` | `Weapon`, `Armor`, `Shield`, `HealingPotion`, `SpellScroll`, `Equipment` | `Player::use_item()` (`unique_ptr<Item>`) |
| `describe` | `Item` | `Weapon`, `Armor`, `Shield`, `Consumable` | inventory display loops |
| `~Item` (virtual destructor) | `Item` | (every item class) | `unique_ptr<Item>` in `m_inventory` deletes through `Item*` |
| `~SpellCaster` (virtual destructor, provided) | `SpellCaster` | `MockSpellCaster` (test only) | `unique_ptr<SpellCaster>` in `m_caster` deletes through `SpellCaster*` |

Free functions: `make_item(name)` in `Item.cpp` and `make_party()` in `Party.cpp`.

## 2. Flowcharts

I made a flowchart for every function that has a branch, a loop or several steps. The short ones are in the
table at the end.

### Player::skill_modifier
```mermaid
flowchart LR
    A(["skill_modifier(skill)"]) --> B["key = lowercase(skill)"]
    B --> C{"key == perception?"}
    C -->|yes| D(["return perception_modifier()"])
    C -->|no| E{"skill on the sheet?"}
    E -->|yes| F["base = sheet value"]
    E -->|no| G["base = 0"]
    F --> H["add modifier(Athletics) for athletics,<br/>else modifier(Skills)"]
    G --> H
    H --> I(["return total"])
```

### Player::add_item(string) and make_item
```mermaid
flowchart LR
    A(["add_item(name)"]) --> B["make_item(name)"]
    B --> C{"name?"}
    C -->|healing potion| D["HealingPotion"]
    C -->|scroll of force barrage| E["SpellScroll(force_barrage)"]
    C -->|+1 shortsword / emerald-pommel shortsword| F["Weapon(base Shortsword, +1 / +0)"]
    C -->|ring, bowl, lion shield, emerald| G["Equipment with gp value"]
    C -->|anything else| H["Equipment, no effect"]
    D --> I["push into inventory, print who took it"]
    E --> I
    F --> I
    G --> I
    H --> I
    I --> J(["done"])
```

### Player::use_item
```mermaid
flowchart LR
    A(["use_item(index, context)"]) --> B{"index < inventory size?"}
    B -->|no| C(["print error, return NotUsable"])
    B -->|yes| D["result = inventory[index]->use(*this, context)<br/>virtual call through Item"]
    D --> E{"result == UsedUp?"}
    E -->|yes| F["erase the item"]
    E -->|no| G(["return result"])
    F --> G
```

### Weapon::use
```mermaid
flowchart LR
    A(["use(owner, context)"]) --> B{"owner has a Strike<br/>for the base weapon?"}
    B -->|no| C(["NotUsable"])
    B -->|yes| D{"item bonus 0 or<br/>already wielded?"}
    D -->|yes| C
    D -->|no| E["copy the base Strike,<br/>rename, bonus + item bonus"]
    E --> F["owner.add_attack(strike)"]
    F --> G(["Used"])
```

### Shield::use (Raise a Shield)
```mermaid
flowchart LR
    A(["use(owner, context)"]) --> B{"shield broken?"}
    B -->|yes| C(["NotUsable"])
    B -->|no| D["add effect Raised Shield:<br/>+2 circumstance AC"]
    D --> E(["Used"])
```

### Shield::block
```mermaid
flowchart LR
    A(["block(damage)"]) --> B{"damage > 0?"}
    B -->|no| C(["return 0"])
    B -->|yes| D["leftover = max(0, damage - hardness)"]
    D --> E["shield HP -= leftover (not below 0)"]
    E --> F(["return leftover"])
```

### HealingPotion::use
```mermaid
flowchart LR
    A(["use(owner, context)"]) --> B["target = first target, or the owner"]
    B --> C{"exactly one valid target?"}
    C -->|no| D(["NotUsable"])
    C -->|yes| E["target.heal(roll 1d8)"]
    E --> F(["UsedUp"])
```

### SpellScroll::use
```mermaid
flowchart LR
    A(["use(owner, context)"]) --> B{"owner.magic() exists?"}
    B -->|no| C(["NotUsable, scroll kept"])
    B -->|yes| D["cast_from_scroll(spell, actions,<br/>owner, targets)"]
    D --> E{"result.ok?"}
    E -->|yes| F(["UsedUp"])
    E -->|no| C
```

### Player::shield_block
```mermaid
flowchart LR
    A(["shield_block(event)"]) --> B["damage_to_take = incoming damage"]
    B --> C{"incoming damage, physical,<br/>shield not broken, shield raised,<br/>reaction ready?"}
    C -->|no| D(["return: not used"])
    C -->|yes| E["spend reaction<br/>damage_to_take = shield.block(damage)<br/>damage_blocked = damage - damage_to_take"]
    E --> F{"shield broken now?"}
    F -->|yes| G["lower the shield"]
    F -->|no| H(["return result"])
    G --> H
```

### Fighter::reaction
```mermaid
flowchart LR
    A(["reaction(event)"]) --> B{"ranged Strike or Quick Trap?"}
    B -->|no| C(["return shield_block(event)"])
    B -->|yes| D{"source conscious, melee Strike,<br/>reaction ready?"}
    D -->|no| E(["return: not used"])
    D -->|yes| F["spend reaction<br/>reactive_strike = true<br/>strike_attack = first melee Strike"]
    F --> G(["return result"])
```

### Rogue::bonus_damage
```mermaid
flowchart LR
    A(["bonus_damage(target, attack)"]) --> B{"ranged, agile or finesse?"}
    B -->|no| C(["return 0"])
    B -->|yes| D{"target off-guard or<br/>Surprise Attack active?"}
    D -->|no| C
    D -->|yes| E(["return roll 1d6"])
```

### Player::damage_roll
```mermaid
flowchart LR
    A(["damage_roll(attack, target, degree)"]) --> B{"hit or critical?"}
    B -->|no| C(["return 0"])
    B -->|yes| D["parse damage; Runic Weapon doubles the dice"]
    D --> E["roll dice + bonus + modifier(Damage)<br/>+ bonus_damage(target, attack) (virtual)"]
    E --> F["at least 1"]
    F --> G{"critical?"}
    G -->|no| H(["return total"])
    G -->|yes| I["total x 2, then add each deadly die"]
    I --> H
```

### Player constructor and hero constructors
```mermaid
flowchart LR
    A(["Fighter() / Cleric(caster) / Rogue() / Wizard(caster)"]) --> B["build HeroSheet from the pregen sheet"]
    B --> C["Player(sheet): Hero/Character get HP, AC,<br/>Perception, saves; store speed, abilities,<br/>skills, Strikes, coins"]
    C --> D["add weapons and armor"]
    D --> E{"has a shield?<br/>(Fighter, Cleric)"}
    E -->|yes| F["equip_shield"]
    E -->|no| G["add plain gear"]
    F --> G
    G --> H{"caster?<br/>(Cleric, Wizard)"}
    H -->|yes| I["set_spellcaster(caster)"]
    H -->|no| J(["done"])
    I --> J
```

### make_party
```mermaid
flowchart LR
    A(["make_party()"]) --> B["Fighter()"]
    B --> C["Cleric(make_spellcaster(Cleric::spell_config()))"]
    C --> D["Rogue()"]
    D --> E["Wizard(make_spellcaster(Wizard::spell_config()))"]
    E --> F(["return party"])
```

### Player::find_attack / find_item
```mermaid
flowchart LR
    A(["find_attack(name) / find_item(name)"]) --> B{"another entry?"}
    B -->|no| C(["nullptr / -1"])
    B -->|yes| D{"names match?<br/>(find_attack ignores case)"}
    D -->|yes| E(["return it / its index"])
    D -->|no| B
```

### Player::add_xp
```mermaid
flowchart LR
    A(["add_xp(amount)"]) --> B{"amount > 0?"}
    B -->|yes| C["xp += amount"]
    B -->|no| D(["done"])
    C --> D
```

### Player::spend_reaction
```mermaid
flowchart LR
    A(["spend_reaction()"]) --> B{"reaction ready?"}
    B -->|no| C(["return false"])
    B -->|yes| D["reaction ready = false"]
    D --> E(["return true"])
```

### Player::raise_shield
```mermaid
flowchart LR
    A(["raise_shield()"]) --> B{"has a shield?"}
    B -->|no| C(["return false"])
    B -->|yes| D["result = shield->use(*this, {})"]
    D --> E(["return result == Used"])
```

### Player::start_turn
```mermaid
flowchart LR
    A(["start_turn()"]) --> B["remove the Raised Shield effect"]
    B --> C["reaction ready = true"]
    C --> D(["done"])
```

### Player::take_coins
```mermaid
flowchart LR
    A(["take_coins()"]) --> B["coins = stored coins"]
    B --> C["stored coins = 0"]
    C --> D(["return coins"])
```

### Player::add_item(unique_ptr) and Player::equip_shield
```mermaid
flowchart LR
    A(["add_item(item)"]) --> B{"item not null?"}
    B -->|yes| C["push into inventory"]
    B -->|no| D(["done"])
    C --> D
    E(["equip_shield(shield)"]) --> F["m_shield = shield.get()"]
    F --> G["push the shield into inventory"]
    G --> H(["done"])
```

### Player::add_gear
```mermaid
flowchart LR
    A(["add_gear(names)"]) --> B{"another name?"}
    B -->|yes| C["push Equipment(name) into inventory"]
    C --> B
    B -->|no| D(["done"])
```

### Player::reaction (base version)
```mermaid
flowchart LR
    A(["reaction(event)"]) --> B["result: not used"]
    B --> C["damage_to_take = incoming damage"]
    C --> D(["return result"])
```

### Fighter::assurance and Wizard::assurance
```mermaid
flowchart LR
    A(["assurance(skill)"]) --> B{"lowercase(skill) is Athletics (Fighter)<br/>or Arcana (Wizard)?"}
    B -->|yes| C(["return 13"])
    B -->|no| D(["return 0"])
```

### Weapon::describe and Shield::describe
```mermaid
flowchart LR
    A(["Weapon::describe()"]) --> B{"item bonus > 0?"}
    B -->|yes| C(["name + item bonus text"])
    B -->|no| D(["name"])
    E(["Shield::describe()"]) --> F["name + hardness + HP / max HP"]
    F --> G{"is_broken()?"}
    G -->|yes| H["add ', broken'"]
    G -->|no| I(["return text"])
    H --> I
```

### Shield::is_broken
```mermaid
flowchart LR
    A(["is_broken()"]) --> B{"HP <= broken threshold?"}
    B -->|yes| C(["true"])
    B -->|no| D{"HP <= 0 (destroyed)?"}
    D -->|yes| C
    D -->|no| E(["false"])
```

### Armor::use and Equipment::use
```mermaid
flowchart LR
    A(["use(owner, context)"]) --> B["print why it can't be used<br/>(armor is already on the sheet / no use here)"]
    B --> C(["NotUsable"])
```

### Hero sheets and spell configs (valeros_sheet ... ezren_sheet, spell_config)
```mermaid
flowchart LR
    A(["*_sheet() / spell_config()"]) --> B["make an empty HeroSheet / SpellcasterConfig"]
    B --> C["fill name, numbers and lists<br/>from the pregen sheet"]
    C --> D(["return it"])
```

### Helpers in Player.cpp: lowercase and is_physical
```mermaid
flowchart LR
    A(["lowercase(text)"]) --> B{"another character?"}
    B -->|yes| C["tolower(character)"]
    C --> B
    B -->|no| D(["return text"])
    E(["is_physical(type)"]) --> F{"Bludgeoning, Piercing<br/>or Slashing?"}
    F -->|yes| G(["true"])
    F -->|no| H(["false"])
```

### Test driver: check_that and main (part1_main.cpp)
```mermaid
flowchart LR
    A(["main(argc, argv)"]) --> B["seed = argv[1] or 1<br/>dice().seed(seed)"]
    B --> C["build the party with MockSpellCaster<br/>for Kyra and Ezren"]
    C --> D["run each test section,<br/>calling check_that(condition, text)"]
    D --> E["print passed / failed totals"]
    E --> F{"any failed?"}
    F -->|yes| G(["return 1"])
    F -->|no| H(["return 0"])
    I(["check_that(condition, text)"]) --> J{"condition?"}
    J -->|yes| K["passed++, print [pass]"]
    J -->|no| L["failed++, print [FAIL]"]
```

### Integration driver: main (part1_integration_main.cpp)
```mermaid
flowchart LR
    A(["main(argc, argv)"]) --> B["seed and rooms path from args<br/>dice().seed(seed)"]
    B --> C["build the party (mock library)"]
    C --> D["state.party = heroes()<br/>add every hero's take_coins()"]
    D --> E["state.start_combat = stand-in<br/>(wins; Area 3 web leaves hero stuck)"]
    E --> F["explore(load_rooms(path), state)"]
    F --> G["print ending, coins, cleared rooms,<br/>each hero and inventory"]
    G --> H{"Merisiel has the +1 shortsword?"}
    H -->|yes| I["use_item(sword)"]
    H -->|no| J{"Ezren has the scroll?"}
    I --> J
    J -->|yes| K["use_item(scroll, {dummy}, 1 action)"]
    J -->|no| L(["print result, return 0"])
    K --> L
```

### Functions with no chart (one line, no branch)

| Function | What it does |
|---|---|
| `Player::attack_modifier` | printed bonus + `modifier(Stat::Attack)` |
| `Cleric::reaction` | `return shield_block(event)` |
| `Rogue::trap_bonus` | returns 1 |
| `Rogue::set_surprise_attack`, `Player::set_spellcaster`, `Player::add_attack` | store the argument |
| `Item::describe`, `Armor::describe`, `Consumable::describe` | build one string |
| `Party::heroes`, `Party::players` | return the four pointers |
| getters (`name`, `value_cp`, `base_weapon`, `item_bonus`, `ac_item_bonus`, `hardness`, `hp`, `max_hp`, `spell_id`, `xp`, `speed_feet`, ...) | return a member |
| `MockSpellCaster` methods other than `cast` (test only) | return a fixed answer, or call `cast` |

### MockSpellCaster::cast (test only, part1_main.cpp)
```mermaid
flowchart LR
    A(["cast(id, actions, ...)"]) --> B["result.ok = succeed<br/>store spell id and actions"]
    B --> C{"succeed?"}
    C -->|no| D["result.error = mock refused the cast"]
    C -->|yes| E(["return result"])
    D --> E
```

### MockSpellCaster::cast (test only, part1_integration_main.cpp)
```mermaid
flowchart LR
    A(["cast(id, actions, caster, targets)"]) --> B["store spell id and actions"]
    B --> C{"force barrage with actions outside 1-3<br/>or no target?"}
    C -->|yes| D(["return ok = false with an error"])
    C -->|no| E["ok = true, one narration line"]
    E --> F(["return result"])
```
