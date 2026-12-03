# Milestone 2: Analysis — Part 1 (Characters & Inventory)

Ignacio Rincón, codemaxxing_project

## 1. Overview

I am in charge of Part 1: the four pregen heroes (Valeros, Kyra, Merisiel, Ezren), their attacks, their class
abilities and their inventories. The provided `otari::Character` header (the guide calls it `Creature`) already
has HP, AC, saves, Perception, conditions, bonuses and `take_damage()`, so I don't rewrite any of that.

Amin already made `otari::Hero` in `GameState.hpp`. It lists the functions his rooms call on a hero. I made my
base class `Player` inherit from `Hero`, so my heroes can go straight into `GameState::party`:

```
otari::Character   (provided)
  └─ otari::Hero   (Part 2's contract, GameState.hpp)
       └─ Player   (my base class)
            ├─ Fighter  (Valeros)
            ├─ Cleric   (Kyra)
            ├─ Rogue    (Merisiel)
            └─ Wizard   (Ezren)
```

## 2. Classes and where their data comes from

| Class / structure | What it stores or does | Source |
|---|---|---|
| `Player : Hero` | Speed, ability modifiers, all skill modifiers, attack list, inventory, XP, starting coins, optional `SpellCaster`, the shield used for Shield Block, whether the reaction is spent | All pregen sheets, p. 2 |
| `Fighter : Player` | Valeros; Athletics Assurance 13, Reactive Strike, Shield Block; starting gear | Fighter sheet, pp. 2–3 |
| `Cleric : Player` | Kyra; Shield Block; spell setup (cantrips, prepared, Divine Font) | Cleric sheet, pp. 2–3 |
| `Rogue : Player` | Merisiel; Sneak Attack 1d6, Surprise Attack, Trap Spotter +1 (Thief is already in her printed damage) | Rogue sheet, pp. 2–3 |
| `Wizard : Player` | Ezren; Arcana Assurance 13; spell setup (cantrips, prepared, Force Bolt, focus point, Arcane Bond) | Wizard sheet, pp. 2–3 |
| `Item` (abstract) | Name, value in cp, virtual `use()` and `describe()` | Equipment lists, guide |
| `Weapon : Item` | Base weapon on the sheet and item bonus (the +1 shortsword) | Sheets p. 2; guide pp. 8, 11 |
| `Armor : Item` | Armor's item bonus to AC (already counted in the sheet's AC) | Sheets p. 2 (AC "Item" box) |
| `Shield : Item` | Hardness, HP, broken threshold; Raise a Shield and Shield Block | Fighter/Cleric sheets p. 3 |
| `Consumable : Item` (abstract) | Base for items that get used up | Guide |
| `HealingPotion : Consumable` | Heals 1d8 HP | Guide p. 8 |
| `SpellScroll : Consumable` | One cast with no slot; only used up if the cast works | Guide p. 13; `spellcasting.h` |
| `Equipment : Item` | Gear and treasure with no rules effect (rope, emerald, gold ring...) | Sheets p. 3; guide |
| `Attack` (struct) | Name, attack bonus, damage dice, damage type, traits, ranged, range, reload | Sheets p. 2 |
| `AbilityScores` (struct) | STR, DEX, CON, INT, WIS, CHA modifiers | Sheets p. 2 |
| `HeroSheet` (struct) | Everything printed on p. 2, passed to `Player`'s constructor | Sheets p. 2 |
| `ReactionEvent` / `ReactionResult` (structs) | What triggered a reaction and what the hero did | Sheets p. 3; Rules Adaptations |
| `UseContext` (struct), `UseResult` (enum) | Targets/actions for `use()`, and whether the item stays or is used up | My design choice |
| `ReactionTrigger` (enum) | Enemy ranged Strike, Quick Trap, incoming damage | Rules Adaptations ("Hero reactions") |
| `Party` (struct) | Holds the four heroes; `make_party()` builds them with the real spell library | — |
| `MockSpellCaster`, `Dummy` (test only) | Stand-in for the spell library and a plain target, only inside my test drivers | — |

**Data files.** Part 1 doesn't read `rooms.txt`, `monsters.txt` or `spawns.txt`. I typed the hero data in by hand
from the pregen sheets, and the item effects come from the Level 1 pages of the GM Guide. Part 2 (`Room.cpp`)
gives me the item names as strings.

## 3. Hero statistics (pregen sheets, p. 2)

| Stat | Valeros | Kyra | Merisiel | Ezren |
|---|---:|---:|---:|---:|
| STR / DEX / CON | +4 / +2 / +2 | +1 / +1 / +1 | +1 / +4 / +1 | +0 / +2 / +2 |
| INT / WIS / CHA | +1 / +0 / +0 | +0 / +4 / +2 | +1 / +2 / +0 | +4 / +1 / +0 |
| HP / AC / Speed | 24 / 18 / 25 | 21 / 16 / 25 | 15 / 18 / 30 | 16 / 15 / 25 |
| Perception | +5 | +7 | +7 | +4 |
| Fort / Ref / Will | +7 / +7 / +3 | +6 / +4 / +9 | +4 / +9 / +7 | +5 / +5 / +6 |

| Skill | Valeros | Kyra | Merisiel | Ezren |
|---|---:|---:|---:|---:|
| Acrobatics | +5 | +1 | +7 | +5 |
| Arcana | +1 | +0 | +1 | +7 |
| Athletics | +7 | +1 | +4 | +0 |
| Crafting | +4 | +0 | +4 | +7 |
| Deception | +0 | +2 | +3 | +0 |
| Diplomacy | +3 | +5 | +3 | +3 |
| Intimidation | +3 | +2 | +3 | +0 |
| Lore | Farming +4 | Scribing +3 | Underworld +4 | Academia +7 |
| Medicine | +0 | +7 | +5 | +4 |
| Nature | +0 | +4 | +2 | +4 |
| Occultism | +1 | +0 | +1 | +7 |
| Performance | +0 | +2 | +0 | +0 |
| Religion | +0 | +7 | +2 | +4 |
| Society | +1 | +0 | +4 | +7 |
| Stealth | +2 | +1 | +7 | +2 |
| Survival | +3 | +7 | +5 | +4 |
| Thievery | +2 | +1 | +7 | +5 |

I store skills as total modifiers with lowercase names (`"athletics"`, `"farming lore"`), because those are the
names Part 2 uses.

## 4. Attacks (sheets, p. 2) and starting equipment (p. 3)

| Hero | Strike | Bonus | Damage | Traits / notes |
|---|---|---:|---|---|
| Valeros | Longsword | +9 | 1d8+4 slashing | versatile P |
| Valeros | Dagger | +9 | 1d4+4 piercing | agile, finesse, thrown 10 feet, versatile S |
| Valeros | Shortbow | +7 | 1d6 piercing | deadly d10; range 60 ft, reload 0 |
| Kyra | Scimitar | +4 | 1d6+1 slashing | forceful, sweep |
| Merisiel | Rapier | +7 | 1d6+4 piercing | deadly d8, finesse |
| Merisiel | Shortsword | +7 | 1d6+4 piercing | agile, finesse, versatile S |
| Merisiel | Dagger (ranged) | +7 | 1d4+1 piercing | agile, finesse, versatile S; range 10 ft, reload 1 |
| Ezren | Dagger | +5 | 1d4 piercing | agile, finesse, thrown 10 feet, versatile S |
| Ezren | Staff | +3 | 1d8 bludgeoning | — |
| Ezren | Crossbow | +5 | 1d8 piercing | range 120 ft, reload 1 |

- **Valeros:** backpack, bedroll, breastplate, chalk (10 pieces), dagger, flint and steel, longsword, rations (2 weeks), repair toolkit, rope (50 feet), soap, shortbow with 60 arrows, torches (5), waterskin, shield, 1 gp.
- **Kyra:** backpack, bedroll, chain shirt, chalk, flint and steel, healer's toolkit, rations, religious symbol of Sarenrae, rope, scimitar, shield, soap, torches, waterskin, 1 gp.
- **Merisiel:** backpack, bedroll, chalk, dagger, flint and steel, grappling hook, healer's toolkit, leather armor, rapier, rations, replacement picks (3 sets), rope, shortsword, soap, thieves' toolkit, torches, waterskin, 1 gp.
- **Ezren:** backpack, bedroll, chalk, compass, crossbow with 60 bolts, dagger, flint and steel, rations, rope, soap, spellbook, staff, waterskin, writing set, 8 gp.

Coins are shared by the party, so `take_coins()` hands each hero's coins to `GameState::coins_cp` once:
100 + 100 + 100 + 800 = 1100 cp.

## 5. Class abilities and the virtual functions for them

| Ability | Rule (sheet p. 3) | Where I put it |
|---|---|---|
| Assurance (Valeros, Athletics) | Use 13 instead of rolling | `Fighter::assurance()` overrides `Hero::assurance()` |
| Assurance (Ezren, Arcana) | Use 13 instead of rolling | `Wizard::assurance()` |
| Trap Spotter (Merisiel) | +1 circumstance to Perception to find traps, AC and saves vs traps | `Rogue::trap_bonus()` overrides `Hero::trap_bonus()` |
| Sneak Attack (Merisiel) | +1d6 vs off-guard with agile/finesse melee, thrown dagger or ranged weapon | `Rogue::bonus_damage()` overrides `Player::bonus_damage()` |
| Surprise Attack (Merisiel) | Round 1, Stealth initiative: foes that haven't acted are off-guard to her | `Rogue::set_surprise_attack()`; Part 3 turns it on and off |
| Thief (Merisiel) | DEX to damage with finesse melee | Already in the printed damage (1d6+4) |
| Reactive Strike (Valeros) | Project rule: only on an enemy ranged Strike or Quick Trap | `Fighter::reaction()` |
| Raise a Shield / Shield Block (Valeros, Kyra) | +2 circumstance AC until next turn; block physical damage, reduce by 5, shield takes the rest (20 HP; Valeros BT 10) | `Shield::use()`, `Fighter::reaction()`, `Cleric::reaction()` |
| Divine Font (Kyra) | Four extra 1st-rank Heal | `Cleric::spell_config()` (`font_slots`) |
| Arcane Bond, Force Bolt (Ezren) | Once-per-day recast; school spell with 1 focus point | `Wizard::spell_config()`; the library keeps track of them |
| Spell Substitution (Ezren) | Swap a prepared spell (10 minutes) | Not done: the project says changing preparation is out of scope |
| Student of the Canon (Kyra) | No false info on a critically failed Religion Recall Knowledge | Nothing to do: Part 2 never prints false info |

## 6. Spell data (we are a team of 3, so the library is provided)

| Hero | Attack / DC | Cantrips | Prepared rank 1 | Other |
|---|---|---|---|---|
| Kyra | +7 / 17 | detect_magic, light, message, stabilize, vitality_lash | breathe_fire, runic_weapon | font_slots: heal × 4 |
| Ezren | +7 / 17 | daze, detect_magic, gouging_claw, light, message, telekinetic_projectile | force_barrage, force_barrage, mystic_armor | school: force_bolt; 1 focus point; arcane_bond |

Ezren's sheet has two check boxes for Force Barrage and one for Mystic Armor, so I gave him three 1st-rank slots.

## 7. Items found in Level 1 (printed guide page numbers)

| Area | Name Part 2 gives me | My class | Effect |
|---|---|---|---|
| 3 | healing potion | `HealingPotion` | 1d8 HP, used up (p. 8) |
| 3 | shortsword with an emerald pommel (5 gp) | `Weapon` (base Shortsword, +0) | Not magic; 5 gp |
| 5 | everlight crystal | `Equipment` | Only gives light (p. 9) |
| 5 | lion shield (5 gp) | `Equipment` | The guide has no hardness/HP for it, so I keep it as treasure |
| 6 | silver bowl (5 gp) | `Equipment` | Loses its magic once it is taken (p. 10) |
| 7 | gold ring (5 gp), +1 shortsword | `Equipment`, `Weapon` (+1 item bonus) | p. 11 |
| 10 | scroll of force barrage | `SpellScroll` | `cast_from_scroll()`; only used up when `ok` is true (p. 13) |
| 10 | emerald (20 gp) | `Equipment` | p. 13 |
| 11 | eggshell necklace | `Equipment` | No effect in my code |

Any other name turns into plain `Equipment` in `make_item()`, so I never make up an effect.

## 8. Interface contract

### What I give Part 2 (already in `GameState.hpp`, implemented by `Player`)
```cpp
int  skill_modifier(const std::string& skill) const;   // total modifier incl. bonuses/penalties
int  assurance(const std::string& skill) const;        // 13 for Valeros/athletics, Ezren/arcana, else 0
int  trap_bonus() const;                               // 1 for Merisiel, else 0
SpellCaster* magic();                                  // Kyra and Ezren; nullptr for the others
void add_item(const std::string& item);                // Room loot -> make_item() -> inventory
void add_xp(int amount);
```

### What I give Part 3 (combat)
```cpp
const std::vector<Attack>& attacks() const;
int  attack_modifier(const Attack& attack) const;                        // printed bonus + active modifiers
int  damage_roll(const Attack& attack, const Character& target, Degree degree) const;
virtual int bonus_damage(const Character& target, const Attack& attack) const;
virtual ReactionResult reaction(const ReactionEvent& event);
void start_turn();                     // call at the start of the hero's turn
bool raise_shield();                   // Raise a Shield action
void Rogue::set_surprise_attack(bool active);
// From Character: armor_class(), perception_modifier() (initiative),
// save_modifier(SaveType), take_damage(int, DamageType), add_condition(...), is_unconscious().
```
**How damage gets to a hero (so it isn't counted twice):** when a monster hits a hero, Part 3 calls
`hero.reaction({ReactionTrigger::IncomingDamage, monster, damage, type})` first and then
`hero.take_damage(result.damage_to_take, type)`. When an enemy makes a ranged Strike or uses Quick Trap,
Part 3 calls `reaction()` with that trigger, and if `result.reactive_strike` is true it resolves a Strike with
`result.strike_attack`.

### Inventory (used by Parts 2 and 3)
```cpp
void add_item(std::unique_ptr<Item> item);
UseResult use_item(std::size_t index, const UseContext& context = {});
int  find_item(const std::string& name) const;   // -1 if not found
const std::vector<std::unique_ptr<Item>>& inventory() const;
virtual UseResult Item::use(Player& owner, const UseContext& context) = 0;
std::unique_ptr<Item> make_item(const std::string& name);
Party make_party();                              // needs libotari_spells to link
```

### What I call in the provided headers (exact signatures)
```cpp
otari::Character(std::string name, int max_hp, int base_ac, int perception,
                 int fortitude, int reflex, int will);
const std::string& name() const;  bool is_unconscious() const;
int  perception_modifier() const;
int  heal(int amount);
int  modifier(Stat stat) const;
void add_effect(StatusEffect effect);  bool has_effect(const std::string& name) const;
void remove_effect(const std::string& name);  bool weapon_dice_doubled() const;
bool has_condition(Condition c) const;
otari::Dice& otari::dice();
int  Dice::roll(int count, int sides);   int Dice::roll(int sides);
int  Dice::roll_expression(const std::string& text);
static DiceExpression Dice::parse(const std::string& text);
std::unique_ptr<SpellCaster> make_spellcaster(const SpellcasterConfig& config);
CastResult SpellCaster::cast_from_scroll(const std::string& spell_id, int actions, Character& caster,
                                         const std::vector<Character*>& targets,
                                         const std::string& option = "");
```

### What I need from Part 3
A combat function plugged into `GameState::start_combat` that calls the functions above. Part 3's `Monster` also
has to inherit from `otari::Character` (see `docs/part1_maintenance.md`).

## 9. Limits
I only cover the four Level 1 pregens and the items in the Level 1 guide. No leveling, shopping, resting or new
spells. Changing spell preparation (Spell Substitution) is out of scope. Monster turns, room flags and the combat
loop belong to the other parts.
