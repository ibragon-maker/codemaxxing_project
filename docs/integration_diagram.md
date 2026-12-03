# Milestone 3: Integration Diagram (team) — DRAFT

Draft by Ignacio R. for the team to review. Part 1 and Part 2 calls are the real signatures on the code;
the Part 3 box shows the calls Part 3 needs to make, because its combat routine is not on `integration` yet.
Encounter traced: Area 11 (the lever set in Area 10 arms the Central Spears).

```mermaid
sequenceDiagram
    autonumber
    participant Main as explore() (Part 2)
    participant Room as CombatRoom (Part 2)
    participant GS as GameState
    participant Hero as Player / Hero (Part 1)
    participant Combat as start_combat (Part 3)
    box rgb(235,235,235) Provided spellcasting library
    participant Lib as SpellCaster
    end

    Main->>Room: room.on_enter(state)  [virtual via Room&]
    Room->>GS: read cleared.count(11)
    Room->>Combat: state.start_combat(11, state)
    Combat->>GS: read central_spears_active (written in Area 10)
    Combat->>Room: fire_central_spears(state, kobold_warriors)
    Combat->>GS: write central_spears_active = false
    Combat->>Hero: perception_modifier()  (initiative)
    Combat->>Hero: start_turn()
    Combat->>Hero: attacks(), attack_modifier(attack)
    Combat->>Combat: check(modifier, monster AC)  [Check.hpp]
    Combat->>Hero: damage_roll(attack, monster, degree) -> bonus_damage() [virtual]
    Combat->>Combat: monster.take_damage(amount, type) [virtual]
    Combat->>Hero: magic()->cast("heal", 2, kyra, {ally})
    Hero->>Lib: SpellCaster::cast(...) [virtual]
    Lib-->>Combat: CastResult (ok, lines)
    Combat->>Hero: reaction({IncomingDamage, kobold, dmg, type}) [virtual]
    Combat->>Hero: take_damage(result.damage_to_take, type)
    Combat->>Hero: trap_bonus() (spike trap save/AC) [virtual]
    Combat-->>Room: true (monsters defeated)
    Room->>GS: write cleared.insert(11)
    Room->>Hero: add_xp(136) for every hero [virtual via Hero*]
    Room->>Hero: add_item("eggshell necklace") [virtual via Hero*] -> make_item -> inventory
    Room->>GS: write coins_cp += loot coins
    Main->>GS: read party_defeated(), cleared.count(11) -> Victory
```

GameState flags: `barricade_noisy` written in Area 4 / read when Area 5's combat starts; `rope_set` Area 2;
`puzzle_solved` written in Area 9 / read in Area 10; `central_spears_active` written in Area 10 / read in Area 11;
`bowl_used` Area 6; `cleared` every room.
