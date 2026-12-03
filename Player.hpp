#pragma once

// Part 1 — Characters & Inventory: the four pregenerated heroes.
// Every number comes from the pregen sheets (p. 2 statistics, p. 3 abilities
// and equipment). Hierarchy: Character (provided) <- Hero (GameState.hpp,
// Part 2's contract) <- Player <- Fighter, Cleric, Rogue, Wizard.

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "GameState.hpp"
#include "Item.hpp"
#include "otari/spellcasting.h"

namespace otari {

    struct AbilityScores {
        int strength{0};
        int dexterity{0};
        int constitution{0};
        int intelligence{0};
        int wisdom{0};
        int charisma{0};
    };

    // Everything Character's constructor and Player need from a sheet.
    struct HeroSheet {
        std::string name;
        int max_hp{0};
        int ac{0};
        int perception{0};
        int fortitude{0};
        int reflex{0};
        int will{0};
        int speed_feet{0};
        AbilityScores abilities;
        std::map<std::string, int> skills; // lowercase skill name -> total modifier
        std::vector<Attack> attacks;
        int coins_cp{0};
    };

    // What can trigger a hero's reaction (Rules Adaptations, "Hero reactions").
    enum class ReactionTrigger {
        EnemyRangedStrike, // Reactive Strike
        EnemyQuickTrap,    // Reactive Strike
        IncomingDamage     // Shield Block (physical damage only)
    };

    struct ReactionEvent {
        ReactionTrigger trigger{ReactionTrigger::IncomingDamage};
        Character* source{nullptr}; // the enemy that triggered it
        int incoming_damage{0};     // IncomingDamage only, before it is applied
        DamageType damage_type{DamageType::Untyped};
    };

    struct ReactionResult {
        bool used{false};            // the hero spent the reaction
        bool reactive_strike{false}; // Part 3 resolves a melee Strike with strike_attack
        Attack strike_attack;
        int damage_blocked{0};       // Shield Block: damage stopped by the shield
        int damage_to_take{0};       // IncomingDamage: what Part 3 passes to take_damage()
        std::string text;            // ready-to-print narration, empty if nothing happened
    };

    // Shared base for the four heroes. Implements Part 2's Hero contract.
    class Player : public Hero {
        int m_speed_feet;
        AbilityScores m_abilities;
        std::map<std::string, int> m_skills;
        std::vector<Attack> m_attacks;
        std::vector<std::unique_ptr<Item>> m_inventory;
        std::unique_ptr<SpellCaster> m_caster;
        Shield* m_shield{nullptr}; // points into m_inventory; shields are never removed
        int m_xp{0};
        int m_coins_cp{0};
        bool m_reaction_ready{true};

    protected:
        explicit Player(const HeroSheet& sheet);
        // Shield Block, shared by Fighter and Cleric.
        ReactionResult shield_block(const ReactionEvent& event);
        // Uses up the reaction for this round; false if it was already spent.
        bool spend_reaction();
        // Puts the sheet's shield in the inventory and remembers it for Shield Block.
        void equip_shield(std::unique_ptr<Shield> shield);
        // Adds plain gear (rope, rations...) from the sheet's equipment list.
        void add_gear(const std::vector<std::string>& names);

    public:
        static const char* const kRaisedShield; // effect name for Raise a Shield

        // ---- Part 2's Hero contract (GameState.hpp) ----
        int skill_modifier(const std::string& skill) const override;
        SpellCaster* magic() override;
        void add_item(const std::string& item) override;
        void add_xp(int amount) override;
        // assurance() and trap_bonus() keep Hero's defaults unless a class overrides them.

        // ---- Class-specific behavior (virtual, overridden per class) ----
        // Extra damage on a Strike against this target (Sneak Attack). Default 0.
        virtual int bonus_damage(const Character& target, const Attack& attack) const;
        // A reaction to an enemy action. Default: no reaction.
        virtual ReactionResult reaction(const ReactionEvent& event);

        // ---- Combat helpers for Part 3 ----
        // Attack modifier for a Strike: the printed bonus plus active bonuses/penalties.
        int attack_modifier(const Attack& attack) const;
        // Rolls a Strike's damage for a hit or critical hit (all dice through otari::dice()).
        int damage_roll(const Attack& attack, const Character& target, Degree degree) const;
        // Call at the start of this hero's turn: lowers the shield, readies the reaction.
        void start_turn();
        bool reaction_ready() const;
        // Raise a Shield through the inventory; false if the hero has no usable shield.
        bool raise_shield();

        // ---- Statistics ----
        int speed_feet() const;
        const AbilityScores& abilities() const;
        const std::vector<Attack>& attacks() const;
        const Attack* find_attack(const std::string& name) const;
        void add_attack(Attack attack);
        int xp() const;
        // Starting coins from the sheet; Part 2 moves them into GameState::coins_cp.
        int take_coins();

        // ---- Inventory ----
        void add_item(std::unique_ptr<Item> item);
        // Uses the item at index; removes it when it is used up. NotUsable for a bad index.
        UseResult use_item(std::size_t index, const UseContext& context = {});
        // Index of the first item with this name, or -1.
        int find_item(const std::string& name) const;
        const std::vector<std::unique_ptr<Item>>& inventory() const;
        Shield* shield();

        // ---- Spellcasting (Part 4 library) ----
        void set_spellcaster(std::unique_ptr<SpellCaster> caster);
    };

    // Valeros (Pregen Fighter, pp. 2-3).
    class Fighter : public Player {
    public:
        Fighter();
        int assurance(const std::string& skill) const override; // Athletics 13
        ReactionResult reaction(const ReactionEvent& event) override; // Reactive Strike, Shield Block
    };

    // Kyra (Pregen Cleric, pp. 2-3).
    class Cleric : public Player {
    public:
        explicit Cleric(std::unique_ptr<SpellCaster> caster = nullptr);
        ReactionResult reaction(const ReactionEvent& event) override; // Shield Block
        static SpellcasterConfig spell_config();
    };

    // Merisiel (Pregen Rogue, pp. 2-3).
    class Rogue : public Player {
        bool m_surprise_attack{false};

    public:
        Rogue();
        int trap_bonus() const override; // Trap Spotter +1
        int bonus_damage(const Character& target, const Attack& attack) const override; // Sneak Attack 1d6
        // Surprise Attack: Part 3 turns this on for round 1 when Merisiel rolled Stealth
        // for initiative, and off once the target has acted.
        void set_surprise_attack(bool active);
    };

    // Ezren (Pregen Wizard, pp. 2-3).
    class Wizard : public Player {
    public:
        explicit Wizard(std::unique_ptr<SpellCaster> caster = nullptr);
        int assurance(const std::string& skill) const override; // Arcana 13
        static SpellcasterConfig spell_config();
    };

    // The four heroes, owned in one place.
    struct Party {
        std::unique_ptr<Fighter> valeros;
        std::unique_ptr<Cleric> kyra;
        std::unique_ptr<Rogue> merisiel;
        std::unique_ptr<Wizard> ezren;

        std::vector<Hero*> heroes() const;
        std::vector<Player*> players() const;
    };

    // Builds the party with Kyra's and Ezren's casters from make_spellcaster().
    // Defined in Party.cpp, which needs the libotari_spells library to link.
    Party make_party();

}
