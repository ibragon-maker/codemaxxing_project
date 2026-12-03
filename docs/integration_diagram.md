# Milestone 3: Integration Diagram (team) — DRAFT

Draft by Ignacio R. for the team to review. I traced one full encounter, **Area 3**, because it has all the
steps the rubric asks for: a skill check, a fight with a spell, then loot and XP.

- Part 1 and Part 2 calls use the real signatures in our code (`Player.hpp`, `Room.cpp`, `GameState.hpp`).
- Part 3 calls use Ibrahim's Milestone 2 contract (`take_turn()`, `take_damage(int, DamageType)`). His combat
  entry point doesn't have a name yet, so I show it as the function stored in `GameState::start_combat`.
- The spell library is drawn as its own box because we only call it through `spellcasting.h`.

```mermaid
sequenceDiagram
    autonumber
    participant Main as explore() (Part 2)
    participant Room as CombatRoom Area 3 (Part 2)
    participant GS as GameState
    participant Hero as Player / Hero (Part 1)
    participant Item as make_item / Item (Part 1)
    participant Combat as start_combat fn (Part 3)
    participant Mon as Monster (Part 3)
    box rgb(235,235,235) Provided spellcasting library
    participant Lib as SpellCaster
    end

    Main->>Room: room.on_enter(state) [virtual via Room&]
    Room->>GS: read cleared.count(3)
    Note over Room,Hero: Avoid check: Acrobatics DC 15 for each conscious hero
    Room->>Hero: skill_modifier("acrobatics") [virtual via Hero&]
    Room->>Hero: assurance("acrobatics") [virtual]
    Room->>Room: check(modifier, 15, fixed) [Check.hpp]
    Note over Room: any failure means fight = true
    Room->>GS: start_combat(3, state)
    GS->>Combat: call the Part 3 function
    Note over Combat,Mon: spawns.txt line "3|giant_spider|1" + monsters.txt stats -> 1 Monster
    Combat->>Hero: perception_modifier() (initiative)
    Combat->>Hero: start_turn(), attacks(), attack_modifier(attack)
    Combat->>Combat: check(modifier, monster AC)
    Combat->>Hero: damage_roll(attack, monster, degree)
    Hero->>Hero: bonus_damage(target, attack) [virtual, Rogue = Sneak Attack]
    Combat->>Mon: take_damage(amount, type) [virtual]
    Combat->>Hero: magic() on Ezren
    Hero-->>Combat: SpellCaster*
    Combat->>Lib: cast("force_barrage", 2, ezren, {monster}) [virtual]
    Lib->>Mon: take_damage(force damage)
    Lib-->>Combat: CastResult (ok, lines)
    Combat->>Mon: take_turn() [virtual]
    Combat->>Hero: reaction({IncomingDamage, monster, damage, type}) [virtual]
    Hero-->>Combat: ReactionResult (damage_to_take)
    Combat->>Hero: take_damage(result.damage_to_take, type)
    Combat-->>Room: true (monsters defeated)
    Room->>GS: write cleared.insert(3)
    Room->>Hero: add_xp(40) for each hero in state.party [virtual via Hero*]
    Room->>Hero: has_condition(Stuck)? then skill_check to escape the web
    Note over Room,Hero: Loot check: Perception DC 15
    Room->>Hero: perception_modifier(), assurance("perception")
    Room->>Room: check(modifier, 15, fixed)
    Room->>Hero: give_item: add_item("healing potion") [virtual via Hero&]
    Hero->>Item: make_item("healing potion")
    Item-->>Hero: unique_ptr<HealingPotion> into inventory
    Room->>Hero: add_item("shortsword with an emerald pommel (5 gp)")
    Room->>GS: write coins_cp += loot.coins_cp (0 in Area 3)
    Main->>GS: read party_defeated(), current_room
```

## GameState flags between rooms

| Flag | Written in | Read in |
|---|---|---|
| `cleared` | every room when it is done | `CombatRoom::on_enter` (skip the fight), Area 5 needs Area 4, `explore()` checks Area 11 for Victory |
| `coins_cp` | `take_coins()` at start, Areas 7, 9, 10 loot | final score |
| `barricade_noisy` | Area 4 (`BarricadeRoom`) | nobody yet; Part 3 should read it when Area 5's fight starts |
| `central_spears_active` | Area 10 lever (`VaultRoom`) | Part 3 in Area 11 through `fire_central_spears()`, which sets it back to `false` |
| `puzzle_solved` | Area 9 (`PuzzleRoom`) | Area 9 (don't repeat) and Area 10 (vault opens) |
| `rope_set` | Area 2 (`CliffRoom`) | Area 2 when the party climbs again (DC 10) |
| `bowl_used` (hero names) | Area 6 (`ShrineRoom`) | Area 6, so each hero only touches the bowl once |

## Data files

| File | Read by | Used for |
|---|---|---|
| `data/rooms.txt` | Part 2, `load_rooms()` | room names, descriptions, exits, trigger text |
| `data/monsters.txt` | Part 3 | the 6 monster stat blocks (AC, saves, HP, attacks, immunities, resistances, weaknesses) |
| `data/spawns.txt` | Part 3 | which monsters fight in Areas 1, 3, 5, 7 and 11, and how many (Area 11: 2 kobold warriors and the trapmaster) |

## Things that still have to match

- Ibrahim's contract has `void take_damage(int, DamageType)`, but the provided `Character` has
  `int take_damage(int, DamageType)`. `Monster` has to inherit from `Character` and use the `int` version, or the
  library can't hit it (its targets are `Character*`).
- The Part 3 function has to match `std::function<bool(int room_id, GameState& state)>`.
