# Milestone 1: Planning — codemaxxing_project (Menace Under Otari)

> **Status: PENDING TEAM REVIEW.** Draft prepared by Ignacio R. from the Level 1 pages of the GM Guide and the
> four pregen sheets. Amin and Ibrahim have not reviewed it yet, and nothing below says the team approved it.

Page numbers are the **printed** page numbers of the *Beginner Box Game Master's Guide* ("p. 7"). For the
pregen sheets, "sheet p. 2" is the stats page and "sheet p. 3" is the equipment and spells page.

## 1. Scope statement

### 1.1 Rooms, encounters and hazards (Level 1, Areas 1–11)

| Area | Name (guide) | Page | Encounter / hazard / challenge | Monsters | Found items | XP |
|---|---|---|---|---|---|---|
| 1 | Hungry Rats | p. 4 | Combat as soon as the party enters | 4 giant rats (stats p. 4) | — | 80 |
| 2 | Drop into Darkness | p. 6 | Climb a 10 ft cliff: Athletics DC 15 (DC 10 with a rope tied); crit fail = fall (5 or 2 damage) | — | — | 10 |
| 3 | The Spider's Web | pp. 7–8 | Cross without touching webs: Acrobatics DC 15 each, any failure starts the fight; spider venom (Fort DC 16, 1d12 poison + off-guard 1 round); web Strike makes a hero stuck (Escape DC 17, Acrobatics or Athletics); search the lair: Perception DC 15 | 1 giant spider (stats p. 8) | shortsword with an emerald pommel (5 gp, not magic), healing potion (1d8 HP) | 40 (fight or avoid, once) |
| 4 | The Barricade | p. 8 | Perception DC 15 to hear noise; take it apart quietly: Crafting or Thievery DC 15 (fail or smash = Area 5 is alerted) | — | — | 10 (quiet only) |
| 5 | Forgotten Crypt | p. 9 | Combat; if Area 4 was quiet, the undead spend their first action to Stand | 4 skeleton guards, 1 zombie shambler (stats p. 9) | everlight crystal, lion shield (5 gp) | 100 |
| 6 | Forgotten Shrine | p. 10 | Ledge: Athletics DC 10; Religion DC 15 (Gozreh); drink from the bowl: 1d8 HP, then Fort DC 20 (fail = –1 status penalty for 1 hour; success = reaction that turns a crit into a normal hit) | — | silver bowl (5 gp, loses its magic if removed) | — |
| 7 | Abandoned Storeroom | p. 11 | Combat (kobolds flank and Sneak Attack 1d4); open the cell: Thievery DC 15 or Athletics DC 25 | 4 kobold warriors (stats p. 11) | 200 sp, gold ring (5 gp), +1 shortsword; kobold gear (dried fish, leather armor, spears) | 80 |
| 8 | Trapped Hallway | p. 12 | Falling ceiling hazard: notice Perception DC 20, disable Thievery DC 18 (crit fail sets it off); ranged Strike +8, 1d8 bludgeoning vs each hero | — | — | 8 |
| 9 | Gold Puzzle | pp. 12–13 | Religion DC 10 (Abadar); find the fake coin of 9 with two weighings; success opens Area 10 | — | 8 real gold coins (1 gp each) | 80 |
| 10 | Abadar's Vault | p. 13 | Only open if Area 9 is solved; Crafting DC 15 to understand the lever; lever "active" arms the Area 11 trap | — | 214 cp, 22 sp, 3 gp (+ coins lost in Area 9), scroll of *force barrage*, emerald (20 gp) | 30 (lever set) |
| 11 | Kobolds and Traps | pp. 14–15 | Combat; central spears hazard if the lever is active (notice DC 20, disable Thievery DC 18, ranged Strike +10, 1d8+4 piercing, resets after 1 minute); trapmaster's spike traps (2d8 piercing, basic Reflex DC 17, disable Thievery DC 15) | kobold warriors (stats p. 14), 1 kobold trapmaster (stats p. 15) | eggshell necklace, trapmaster gear (leather armor, shortsword, spears, spike traps) | 136 |

**Game end (project overview):** Victory when Area 11 is overcome, Defeat when all four heroes are
unconscious, Retreat when the party leaves by the Area 1 stairs.

**Unclear spots in the guide:**
- Area 11: the text says "two kobold warriors" (p. 14) but the stat block is titled "Kobold Warriors (3)".
  The provided `data/spawns.txt` settles this: it uses **two** (its header comment says so).
- Area 5: the lion shield "can be used as a shield" (p. 9), but the guide gives no hardness or HP for it.
- The healing potion says "see page 52 for details", which is outside the Level 1 pages. Page 8 already gives the
  effect (1d8 HP), so that is what is in scope.

### 1.2 Monsters (all stat blocks are on the Level 1 pages)

| Monster | Areas | Stats page | Special rules |
|---|---|---|---|
| Giant rat | 1 | p. 4 | jaws +7 (agile), 1d6+1 piercing |
| Giant spider | 3 | p. 8 | fangs + giant spider venom; web Strike (web trap, Escape DC 17) |
| Skeleton guard | 5 | p. 9 | immunities (mental, poison, unconscious); resistances 5 (cold, electricity, fire, piercing, slashing) |
| Zombie shambler | 5 | p. 9 | slow (2 actions, no reactions); weaknesses slashing 5, vitality 5 |
| Kobold warrior | 7 (×4), 11 (×2) | pp. 11, 14–15 | spear melee/thrown; Scamper; Sneak Attack 1d4 |
| Kobold trapmaster | 11 | p. 15 | Quick Trap (spike trap); Scamper; Sneak Attack 1d6 |

### 1.3 Heroes and starting items (pregen sheets)

| Hero | Class | Stats | Starting items (sheet p. 3) |
|---|---|---|---|
| Valeros | Fighter | Fighter sheet p. 2 | backpack, bedroll, breastplate, chalk, dagger, flint and steel, longsword, rations, repair toolkit, rope, shield, shortbow with 60 arrows, soap, torches, waterskin, 1 gp |
| Kyra | Cleric | Cleric sheet p. 2 | backpack, bedroll, chain shirt, chalk, flint and steel, healer's toolkit, rations, religious symbol of Sarenrae, rope, scimitar, shield, soap, torches, waterskin, 1 gp |
| Merisiel | Rogue | Rogue sheet p. 2 | backpack, bedroll, chalk, dagger, flint and steel, grappling hook, healer's toolkit, leather armor, rapier, rations, replacement picks, rope, shortsword, soap, thieves' toolkit, torches, waterskin, 1 gp |
| Ezren | Wizard | Wizard sheet p. 2 | backpack, bedroll, chalk, compass, crossbow with 60 bolts, dagger, flint and steel, rations, rope, soap, spellbook, staff, waterskin, writing set, 8 gp |

Class abilities in scope come from sheet p. 2 (class box) and p. 3: Assurance (Valeros Athletics, Ezren Arcana),
Reactive Strike and Shield Block (Valeros), Shield Block and Divine Font (Kyra), Sneak Attack, Surprise Attack and
Trap Spotter (Merisiel), Arcane Bond (Ezren).

### 1.4 Spells Kyra and Ezren can cast

| Caster | Source | Spell attack / DC | Cantrips | Prepared 1st rank | Other |
|---|---|---|---|---|---|
| Kyra | Cleric sheet p. 3 | +7 / 17 | detect magic, light, message, stabilize, vitality lash | breathe fire, runic weapon | heal ×4 (Divine Font, sheet p. 2) |
| Ezren | Wizard sheet p. 3 | +7 / 17 | daze, detect magic, gouging claw, light, message, telekinetic projectile | force barrage ×2, mystic armor | force bolt (school spell); Arcane Bond recast once per day (sheet p. 2) |

Items that cast a spell: *scroll of force barrage* (Area 10, p. 13).

### 1.5 Provided components (we use them, we don't build them)

- Data files, in `data/`: `rooms.txt` (Areas 1–11 and their exits), `monsters.txt` (the 6 Level 1 monster stat
  blocks above) and `spawns.txt` (which monsters appear in Areas 1, 3, 5, 7 and 11, and how many)
- The `Creature` header (`include/otari/character.h`, class `otari::Character`)
- The dice header (`include/otari/dice.h`)
- Part 4: the spellcasting library and its header (`include/otari/spellcasting.h`)

### 1.6 Out of scope

- Level 2 (Areas 12–19, pp. 16 and up) and anything only in the *Hero's Handbook*
- Spells the sheets only mention as other options (Kyra's "Other Spells", the rest of Ezren's spellbook) and
  Spell Substitution, because they need the *Hero's Handbook*
- Town of Otari: Tamily's reward, her two extra healing potions (p. 15), shopping, selling treasure, resting
- Dying and wounded rules, leveling up, maps, range and positioning (so difficult terrain and flanking positions
  are not tracked)

## 2. Part assignments

| Part | Owner |
|---|---|
| Part 1 — Characters & Inventory | Ignacio R |
| Part 2 — Skill Checks, Hazards & Floor Navigation | Amin R |
| Part 3 — Combat Encounters | Ibrahim G |
| Part 4 — Spellcasting | provided library |

## 3. Shared Git repository

- Repository: https://github.com/ibragon-maker/codemaxxing_project
- Branches: `part1-characters`, `part2-navigation`, `part3-combat`, and `integration`
- `integration` has `include/otari/spellcasting.h`. The compiled library still has to be added.
- `data/rooms.txt` is on `integration`. `data/monsters.txt` and `data/spawns.txt` are on `part1-characters` for
  now, and they go to `integration` with that branch's PR.

## 4. Milestone calendar

Milestones 1–4 use the dates already in `README.md` on `main`. That README has no date for Milestone 5, so the
team hasn't agreed on a target date for it yet. For Milestone 5 I only list the official Canvas deadline.

| Milestone | Date | Where the date comes from |
|---|---|---|
| Milestone 1 — Planning | October 1 | team calendar (`README.md`) |
| Milestone 2 — Analysis | October 30 | team calendar (`README.md`) |
| Milestone 3 — Design | November 6 | team calendar (`README.md`) |
| Milestone 4 — Development | November 26 | team calendar (`README.md`) |
| Milestone 5 — Maintenance | December 3, 2026, 11:59 PM CT | **official Canvas deadline**, not a team-agreed target date (team target: _to be agreed_) |
