# Part 1 Design: Characters & Inventory

Ignacio Rincon

## 1. Class diagrams

Each class is drawn in full once. In the other diagrams it is an empty box that says where it is, for example
`«see 1.1 Characters»`. `Character` is provided (the guide's `Creature`), and `Hero` is Amin's contract in
`GameState.hpp`.

Notation:

- `+` means public, `-` private, `#` protected.
- A static member is underlined.
- Pure virtual functions are in italics, and classes with one are `«abstract»`.
- `«virtual»` marks a virtual function with a body (including destructors). `«override»` marks an override.
- Types are shown without `const`, `&` or a returned `*`.
- Triangle: inheritance. Filled diamond: owns. Plain arrow: keeps a pointer. Dashed arrow: uses.

### 1.1 Characters

![1.1 Characters](diagrams/part1/01-1-1-characters.svg)

`Fighter`, `Cleric`, `Rogue` and `Wizard` are Valeros, Kyra, Merisiel and Ezren. `Dummy` is a test-only target
in `part1_main.cpp`.

### 1.2 Items and Inventory

![1.2 Items and Inventory](diagrams/part1/02-1-2-items-and-inventory.svg)

`Consumable` and `Equipment` use `Item`'s constructor (`using Item::Item;`). `Consumable` stays abstract because it
does not override `use`.

### 1.3 Supporting Classes

![1.3 Supporting Classes](diagrams/part1/03-1-3-supporting-classes.svg)

These are structs, so every member is public.

### 1.4 Spellcasting

![1.4 Spellcasting](diagrams/part1/04-1-4-spellcasting.svg)

`MockSpellCaster` is the mock in `part1_main.cpp`. `part1_integration_main.cpp` has a smaller one that only handles
Detect Magic and scrolls. Both are replaced by `make_spellcaster()` once we have the library.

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

### Virtual function calls

| Virtual function | Declared in | Overridden by | Called through a base pointer in |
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

Every function with a branch, a loop or several steps has a flowchart. One-line functions are in the table at the end.

### Player::skill_modifier
![Player::skill_modifier](diagrams/part1/05-player-skill-modifier.svg)

### Player::add_item(string) and make_item
![Player::add_item(string) and make_item](diagrams/part1/06-player-add-item-string-and-make-item.svg)

### Player::use_item
![Player::use_item](diagrams/part1/07-player-use-item.svg)

### Weapon::use
![Weapon::use](diagrams/part1/08-weapon-use.svg)

### Shield::use (Raise a Shield)
![Shield::use (Raise a Shield)](diagrams/part1/09-shield-use-raise-a-shield.svg)

### Shield::block
![Shield::block](diagrams/part1/10-shield-block.svg)

### HealingPotion::use
![HealingPotion::use](diagrams/part1/11-healingpotion-use.svg)

### SpellScroll::use
![SpellScroll::use](diagrams/part1/12-spellscroll-use.svg)

### Player::shield_block
![Player::shield_block](diagrams/part1/13-player-shield-block.svg)

### Fighter::reaction
![Fighter::reaction](diagrams/part1/14-fighter-reaction.svg)

### Rogue::bonus_damage
![Rogue::bonus_damage](diagrams/part1/15-rogue-bonus-damage.svg)

### Player::damage_roll
![Player::damage_roll](diagrams/part1/16-player-damage-roll.svg)

### Player constructor and hero constructors
![Player constructor and hero constructors](diagrams/part1/17-player-constructor-and-hero-constructors.svg)

### make_party
![make_party](diagrams/part1/18-make-party.svg)

### Player::find_attack / find_item
![Player::find_attack / find_item](diagrams/part1/19-player-find-attack-find-item.svg)

### Player::add_xp
![Player::add_xp](diagrams/part1/20-player-add-xp.svg)

### Player::spend_reaction
![Player::spend_reaction](diagrams/part1/21-player-spend-reaction.svg)

### Player::raise_shield
![Player::raise_shield](diagrams/part1/22-player-raise-shield.svg)

### Player::start_turn
![Player::start_turn](diagrams/part1/23-player-start-turn.svg)

### Player::take_coins
![Player::take_coins](diagrams/part1/24-player-take-coins.svg)

### Player::add_item(unique_ptr) and Player::equip_shield
![Player::add_item(unique_ptr) and Player::equip_shield](diagrams/part1/25-player-add-item-unique-ptr-and-player-equip-s.svg)

### Player::add_gear
![Player::add_gear](diagrams/part1/26-player-add-gear.svg)

### Player::reaction (base version)
![Player::reaction (base version)](diagrams/part1/27-player-reaction-base-version.svg)

### Fighter::assurance and Wizard::assurance
![Fighter::assurance and Wizard::assurance](diagrams/part1/28-fighter-assurance-and-wizard-assurance.svg)

### Weapon::describe and Shield::describe
![Weapon::describe and Shield::describe](diagrams/part1/29-weapon-describe-and-shield-describe.svg)

### Shield::is_broken
![Shield::is_broken](diagrams/part1/30-shield-is-broken.svg)

### Armor::use and Equipment::use
![Armor::use and Equipment::use](diagrams/part1/31-armor-use-and-equipment-use.svg)

### Hero sheets and spell configs (valeros_sheet ... ezren_sheet, spell_config)
![Hero sheets and spell configs (valeros_sheet ... ezren_sheet, spell_config)](diagrams/part1/32-hero-sheets-and-spell-configs-valeros-sheet-e.svg)

### Helpers in Player.cpp: lowercase and is_physical
![Helpers in Player.cpp: lowercase and is_physical](diagrams/part1/33-helpers-in-player-cpp-lowercase-and-is-physic.svg)

### Test driver: check_that and main (part1_main.cpp)
![Test driver: check_that and main (part1_main.cpp)](diagrams/part1/34-test-driver-check-that-and-main-part1-main-cp.svg)

### Integration driver: main (part1_integration_main.cpp)
![Integration driver: main (part1_integration_main.cpp)](diagrams/part1/35-integration-driver-main-part1-integration-mai.svg)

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
![MockSpellCaster::cast (test only, part1_main.cpp)](diagrams/part1/36-mockspellcaster-cast-test-only-part1-main-cpp.svg)

### MockSpellCaster::cast (test only, part1_integration_main.cpp)
![MockSpellCaster::cast (test only, part1_integration_main.cpp)](diagrams/part1/37-mockspellcaster-cast-test-only-part1-integrat.svg)
