# Milestone 1 Planning: Menace Under Otari

Status: pending team review. Draft by Ignacio R. from the Level 1 pages of the GM Guide and the four pregen sheets.

Page numbers are the printed page numbers of the *Beginner Box Game Master's Guide*. On the pregen sheets, p. 2 is
the stats page and p. 3 is the equipment and spells page.

## Scope

### Rooms (Level 1, Areas 1–11)

| Area | Name | Page | Encounter, hazard or challenge | Monsters | Items found |
|---|---|---|---|---|---|
| 1 | Hungry Rats | p. 4 | Combat as soon as the party enters | 4 giant rats | — |
| 2 | Drop into Darkness | p. 6 | Climb a 10 ft cliff: Athletics DC 15 (DC 10 with a rope tied); crit fail = fall (5 or 2 damage) | — | — |
| 3 | The Spider's Web | pp. 7–8 | Cross without touching webs: Acrobatics DC 15 each, any failure starts the fight; spider venom (Fort DC 16, 1d12 poison + off-guard 1 round); web Strike makes a hero stuck (Escape DC 17); search the lair: Perception DC 15 | 1 giant spider | shortsword with an emerald pommel (5 gp, not magic), healing potion (1d8 HP) |
| 4 | The Barricade | p. 8 | Perception DC 15 to hear noise; take it apart quietly: Crafting or Thievery DC 15 (fail or smash = Area 5 is alerted) | — | — |
| 5 | Forgotten Crypt | p. 9 | Combat; if Area 4 was quiet, the undead spend their first action to Stand | 4 skeleton guards, 1 zombie shambler | everlight crystal, lion shield (5 gp) |
| 6 | Forgotten Shrine | p. 10 | Ledge: Athletics DC 10; Religion DC 15 (Gozreh); drink from the bowl: 1d8 HP, then Fort DC 20 (fail = –1 status penalty for 1 hour; success = reaction that turns a crit into a normal hit) | — | silver bowl (5 gp, loses its magic if removed) |
| 7 | Abandoned Storeroom | p. 11 | Combat (kobolds flank and Sneak Attack 1d4); open the cell: Thievery DC 15 or Athletics DC 25 | 4 kobold warriors | 200 sp, gold ring (5 gp), +1 shortsword; kobold gear (dried fish, leather armor, spears) |
| 8 | Trapped Hallway | p. 12 | Falling ceiling hazard: notice Perception DC 20, disable Thievery DC 18 (crit fail sets it off); ranged Strike +8, 1d8 bludgeoning vs each hero | — | — |
| 9 | Gold Puzzle | pp. 12–13 | Religion DC 10 (Abadar); find the fake coin of 9 with two weighings; success opens Area 10 | — | 8 real gold coins (1 gp each) |
| 10 | Abadar's Vault | p. 13 | Only open if Area 9 is solved; Crafting DC 15 to understand the lever; lever "active" arms the Area 11 trap | — | 214 cp, 22 sp, 3 gp (+ coins lost in Area 9), scroll of *force barrage*, emerald (20 gp) |
| 11 | Kobolds and Traps | pp. 14–15 | Combat; central spears hazard if the lever is active (notice DC 20, disable Thievery DC 18, ranged Strike +10, 1d8+4 piercing, resets after 1 minute); trapmaster's spike traps (2d8 piercing, basic Reflex DC 17, disable Thievery DC 15) | 2 kobold warriors, 1 kobold trapmaster | eggshell necklace, trapmaster gear (leather armor, shortsword, spears, spike traps) |

The game ends in Victory when Area 11 is overcome, Defeat when all four heroes are unconscious, or Retreat when the
party leaves by the Area 1 stairs.

Unclear spots in the guide:
- Area 11: the text says two kobold warriors (p. 14), but the stat block is titled "Kobold Warriors (3)". We use two,
  like `data/spawns.txt`.
- Area 5: the guide gives no hardness or HP for the lion shield (p. 9).
- The healing potion points to page 52, which is outside Level 1. Page 8 already gives the effect (1d8 HP).

### Monsters

| Monster | Areas | Stats page | Special rules |
|---|---|---|---|
| Giant rat | 1 | p. 4 | jaws +7 (agile), 1d6+1 piercing |
| Giant spider | 3 | p. 8 | fangs + giant spider venom; web Strike (web trap, Escape DC 17) |
| Skeleton guard | 5 | p. 9 | immunities (mental, poison, unconscious); resistances 5 (cold, electricity, fire, piercing, slashing) |
| Zombie shambler | 5 | p. 9 | slow (2 actions, no reactions); weaknesses slashing 5, vitality 5 |
| Kobold warrior | 7, 11 | pp. 11, 14 | spear melee/thrown; Scamper; Sneak Attack 1d4 |
| Kobold trapmaster | 11 | p. 15 | Quick Trap (spike trap); Scamper; Sneak Attack 1d6 |

### Heroes and starting items (sheet p. 3)

| Hero | Class | Starting items |
|---|---|---|
| Valeros | Fighter | backpack, bedroll, breastplate, chalk, dagger, flint and steel, longsword, rations, repair toolkit, rope, shield, shortbow with 60 arrows, soap, torches, waterskin, 1 gp |
| Kyra | Cleric | backpack, bedroll, chain shirt, chalk, flint and steel, healer's toolkit, rations, religious symbol of Sarenrae, rope, scimitar, shield, soap, torches, waterskin, 1 gp |
| Merisiel | Rogue | backpack, bedroll, chalk, dagger, flint and steel, grappling hook, healer's toolkit, leather armor, rapier, rations, replacement picks, rope, shortsword, soap, thieves' toolkit, torches, waterskin, 1 gp |
| Ezren | Wizard | backpack, bedroll, chalk, compass, crossbow with 60 bolts, dagger, flint and steel, rations, rope, soap, spellbook, staff, waterskin, writing set, 8 gp |

Class abilities in scope (sheets pp. 2–3): Assurance (Valeros Athletics, Ezren Arcana), Reactive Strike and Shield
Block (Valeros), Shield Block and Divine Font (Kyra), Sneak Attack, Surprise Attack and Trap Spotter (Merisiel),
Arcane Bond (Ezren).

### Spells (sheet p. 3)

| Caster | Cantrips | Prepared 1st rank | Other |
|---|---|---|---|
| Kyra | detect magic, light, message, stabilize, vitality lash | breathe fire, runic weapon | heal ×4 (Divine Font) |
| Ezren | daze, detect magic, gouging claw, light, message, telekinetic projectile | force barrage ×2, mystic armor | force bolt (school spell); Arcane Bond recast once per day |

The *scroll of force barrage* (Area 10, p. 13) also casts a spell.

### Provided components

- Data files in `data/`: `rooms.txt`, `monsters.txt` and `spawns.txt`
- The `Creature` header (`include/otari/character.h`, class `otari::Character`)
- The dice header (`include/otari/dice.h`)
- Part 4: the spellcasting library and its header (`include/otari/spellcasting.h`)

### Out of scope

- Level 2 (Areas 12–19) and anything only in the *Hero's Handbook*
- Spells the sheets only list as other options, and Spell Substitution
- Town of Otari: Tamily's reward and extra potions (p. 15), shopping, selling treasure, resting
- Dying and wounded rules, leveling up, maps, range and positioning

## Part assignments

| Part | Owner |
|---|---|
| Part 1 — Characters & Inventory | Ignacio R |
| Part 2 — Skill Checks, Hazards & Floor Navigation | Amin R |
| Part 3 — Combat Encounters | Ibrahim G |
| Part 4 — Spellcasting | provided library |

## Repository

https://github.com/ibragon-maker/codemaxxing_project, with the branches `part1-characters`, `part2-navigation`,
`part3-combat` and `integration`.

## Milestone calendar

| Milestone | Date |
|---|---|
| 1 — Planning | October 1 |
| 2 — Analysis | October 30 |
| 3 — Design | November 6 |
| 4 — Development | November 26 |
| 5 — Maintenance | December 3, 11:59 PM CT |

Milestones 1–4 are the team dates in `README.md`. The Milestone 5 date is the official Canvas deadline; the team has
not agreed on its own target date.
