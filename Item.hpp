#pragma once

// Part 1 — Characters & Inventory: the Item hierarchy.
// Sources: equipment sections of the four pregen sheets (p. 3) and the
// Level 1 treasure in the GM Guide (pp. 8-15).

#include <memory>
#include <string>
#include <vector>

#include "otari/character.h"

namespace otari {

    class Player;

    // What happened when a hero tried to use an item.
    enum class UseResult {
        NotUsable, // nothing happened; the item stays in the inventory
        Used,      // the item did something and stays (a shield was raised)
        UsedUp     // the item did something and must be removed (potion, scroll)
    };

    // What the caller supplies when an item is used.
    struct UseContext {
        std::vector<Character*> targets; // empty means "the owner"
        int actions{2};                  // actions spent (only scrolls care)
    };

    // One line of the hero's attack list, exactly as printed on the pregen sheet.
    struct Attack {
        std::string name;              // "Longsword"
        int bonus{0};                  // total attack modifier, e.g. +9
        std::string damage;            // dice expression, e.g. "1d8+4"
        DamageType type{DamageType::Untyped};
        std::vector<std::string> traits; // "agile", "finesse", "deadly d10", ...
        bool ranged{false};            // ranged or thrown Strike
        int range_feet{0};             // range increment, 0 for melee
        int reload{0};

        bool has_trait(const std::string& trait) const;
    };

    // Base class: anything a hero can carry.
    class Item {
        std::string m_name;
        int m_value_cp;

    public:
        explicit Item(std::string name, int value_cp = 0);
        virtual ~Item() = default;

        // Polymorphic action: what happens when the owner uses this item.
        virtual UseResult use(Player& owner, const UseContext& context) = 0;
        // One line for the inventory display.
        virtual std::string describe() const;

        const std::string& name() const;
        int value_cp() const;
    };

    // A weapon. base_weapon names the Strike on the pregen sheet it uses
    // ("Shortsword"); the sheet's numbers are never recomputed.
    class Weapon : public Item {
        std::string m_base_weapon;
        int m_item_bonus; // +1 shortsword (GM Guide p. 11)

    public:
        Weapon(std::string name, std::string base_weapon, int item_bonus = 0, int value_cp = 0);
        // Wielding a found weapon adds a Strike to the owner's attack list, built from
        // the owner's printed Strike with the same base weapon plus the item bonus.
        // NotUsable if the owner's sheet has no such Strike or it is already listed.
        UseResult use(Player& owner, const UseContext& context) override;
        std::string describe() const override;
        const std::string& base_weapon() const;
        int item_bonus() const;
    };

    // Worn armor. Its AC is already part of the sheet's AC, so use() does nothing.
    class Armor : public Item {
        int m_ac_item_bonus;

    public:
        Armor(std::string name, int ac_item_bonus);
        UseResult use(Player& owner, const UseContext& context) override;
        std::string describe() const override;
        int ac_item_bonus() const;
    };

    // A shield: Raise a Shield (+2 circumstance AC) and Shield Block.
    class Shield : public Item {
        int m_hardness;
        int m_max_hp;
        int m_hp;
        int m_broken_threshold; // 0 when the sheet does not print one

    public:
        Shield(std::string name, int hardness, int max_hp, int broken_threshold);
        // Raise a Shield: +2 circumstance bonus to AC until the owner's next turn.
        UseResult use(Player& owner, const UseContext& context) override;
        std::string describe() const override;

        // Shield Block: reduces the damage by the hardness; the shield takes the rest.
        // Returns the damage that still reaches the owner.
        int block(int damage);

        int hardness() const;
        int hp() const;
        int max_hp() const;
        bool is_broken() const;
        bool is_destroyed() const;
    };

    // Base for items that are used up.
    class Consumable : public Item {
    public:
        using Item::Item;
        std::string describe() const override;
    };

    // Healing potion: restores 1d8 HP (GM Guide p. 8).
    class HealingPotion : public Consumable {
    public:
        HealingPotion();
        UseResult use(Player& owner, const UseContext& context) override;
    };

    // A scroll: one cast with no slot, through SpellCaster::cast_from_scroll.
    // The scroll is used up only when the cast succeeds.
    class SpellScroll : public Consumable {
        std::string m_spell_id;

    public:
        SpellScroll(std::string name, std::string spell_id);
        UseResult use(Player& owner, const UseContext& context) override;
        const std::string& spell_id() const;
    };

    // Gear and treasure with no rules effect in Level 1 (rope, rations, emerald...).
    class Equipment : public Item {
    public:
        using Item::Item;
        UseResult use(Player& owner, const UseContext& context) override;
    };

    // Turns the item names that Part 2 hands out (Room.cpp) into item objects.
    // Unknown names become plain Equipment, so no effect is ever invented.
    std::unique_ptr<Item> make_item(const std::string& name);

}
