#include "Item.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

#include "Player.hpp"
#include "otari/dice.h"

namespace otari {

    bool Attack::has_trait(const std::string& trait) const {
        return std::find(traits.begin(), traits.end(), trait) != traits.end();
    }

    // ------------------------------------------------------------------ Item

    Item::Item(std::string name, int value_cp) : m_name(std::move(name)), m_value_cp(value_cp) {}

    std::string Item::describe() const { return m_name; }
    const std::string& Item::name() const { return m_name; }
    int Item::value_cp() const { return m_value_cp; }

    // ---------------------------------------------------------------- Weapon

    Weapon::Weapon(std::string name, std::string base_weapon, int item_bonus, int value_cp)
        : Item(std::move(name), value_cp), m_base_weapon(std::move(base_weapon)), m_item_bonus(item_bonus) {}

    UseResult Weapon::use(Player& owner, const UseContext&) {
        const Attack* base = owner.find_attack(m_base_weapon);
        if (base == nullptr) {
            std::cout << owner.name() << "'s sheet has no " << m_base_weapon << " Strike.\n";
            return UseResult::NotUsable;
        }
        if (m_item_bonus == 0 || owner.find_attack(name()) != nullptr) {
            std::cout << owner.name() << " already strikes with the " << name() << " (" << base->name << ").\n";
            return UseResult::NotUsable;
        }
        Attack strike = *base;
        strike.name = name();
        strike.bonus += m_item_bonus;
        owner.add_attack(strike);
        std::cout << owner.name() << " wields the " << name() << " (+" << strike.bonus << ", " << strike.damage
                  << ").\n";
        return UseResult::Used;
    }

    std::string Weapon::describe() const {
        return m_item_bonus > 0 ? name() + " (+" + std::to_string(m_item_bonus) + " item bonus to attack)" : name();
    }

    const std::string& Weapon::base_weapon() const { return m_base_weapon; }
    int Weapon::item_bonus() const { return m_item_bonus; }

    // ----------------------------------------------------------------- Armor

    Armor::Armor(std::string name, int ac_item_bonus) : Item(std::move(name)), m_ac_item_bonus(ac_item_bonus) {}

    UseResult Armor::use(Player& owner, const UseContext&) {
        std::cout << owner.name() << " is already wearing the " << name() << "; its AC is on the sheet.\n";
        return UseResult::NotUsable;
    }

    std::string Armor::describe() const {
        return name() + " (+" + std::to_string(m_ac_item_bonus) + " item to AC, included)";
    }

    int Armor::ac_item_bonus() const { return m_ac_item_bonus; }

    // ---------------------------------------------------------------- Shield

    Shield::Shield(std::string name, int hardness, int max_hp, int broken_threshold)
        : Item(std::move(name)), m_hardness(hardness), m_max_hp(max_hp), m_hp(max_hp),
          m_broken_threshold(broken_threshold) {}

    UseResult Shield::use(Player& owner, const UseContext&) {
        if (is_broken()) {
            std::cout << owner.name() << "'s " << name() << " is broken and cannot be raised.\n";
            return UseResult::NotUsable;
        }
        StatusEffect raised;
        raised.name = Player::kRaisedShield;
        raised.type = BonusType::Circumstance;
        raised.mods[Stat::ArmorClass] = 2;
        owner.add_effect(raised); // removed by Player::start_turn()
        std::cout << owner.name() << " raises the " << name() << " (+2 circumstance to AC).\n";
        return UseResult::Used;
    }

    std::string Shield::describe() const {
        return name() + " (hardness " + std::to_string(m_hardness) + ", HP " + std::to_string(m_hp) + "/" +
               std::to_string(m_max_hp) + (is_broken() ? ", broken" : "") + ")";
    }

    int Shield::block(int damage) {
        if (damage <= 0) return 0;
        const int leftover = std::max(0, damage - m_hardness);
        m_hp = std::max(0, m_hp - leftover);
        return leftover;
    }

    int Shield::hardness() const { return m_hardness; }
    int Shield::hp() const { return m_hp; }
    int Shield::max_hp() const { return m_max_hp; }
    bool Shield::is_broken() const { return m_hp <= m_broken_threshold || is_destroyed(); }
    bool Shield::is_destroyed() const { return m_hp <= 0; }

    // ------------------------------------------------------------ Consumable

    std::string Consumable::describe() const { return name() + " (consumable)"; }

    HealingPotion::HealingPotion() : Consumable("healing potion") {}

    UseResult HealingPotion::use(Player& owner, const UseContext& context) {
        Character* target = context.targets.empty() ? &owner : context.targets.front();
        if (target == nullptr || context.targets.size() > 1) return UseResult::NotUsable;
        const int healed = target->heal(dice().roll_expression("1d8"));
        std::cout << target->name() << " drinks a healing potion and regains " << healed << " HP.\n";
        return UseResult::UsedUp;
    }

    SpellScroll::SpellScroll(std::string name, std::string spell_id)
        : Consumable(std::move(name)), m_spell_id(std::move(spell_id)) {}

    UseResult SpellScroll::use(Player& owner, const UseContext& context) {
        SpellCaster* caster = owner.magic();
        if (caster == nullptr) {
            std::cout << owner.name() << " cannot cast spells from a scroll.\n";
            return UseResult::NotUsable;
        }
        const CastResult result = caster->cast_from_scroll(m_spell_id, context.actions, owner, context.targets);
        std::cout << result.text() << "\n";
        return result.ok ? UseResult::UsedUp : UseResult::NotUsable; // a failed cast keeps the scroll
    }

    const std::string& SpellScroll::spell_id() const { return m_spell_id; }

    // ------------------------------------------------------------- Equipment

    UseResult Equipment::use(Player& owner, const UseContext&) {
        std::cout << owner.name() << " has no use for the " << name() << " here.\n";
        return UseResult::NotUsable;
    }

    // ------------------------------------------------------------- make_item

    std::unique_ptr<Item> make_item(const std::string& name) {
        const int gp = 100; // copper pieces per gold piece
        if (name == "healing potion") return std::make_unique<HealingPotion>(); // GM Guide p. 8
        if (name == "scroll of force barrage") {                                  // p. 13
            return std::make_unique<SpellScroll>(name, spell_id::kForceBarrage);
        }
        if (name == "+1 shortsword") return std::make_unique<Weapon>(name, "Shortsword", 1); // p. 11
        if (name == "shortsword with an emerald pommel (5 gp)") {                           // p. 8
            return std::make_unique<Weapon>(name, "Shortsword", 0, 5 * gp);
        }
        if (name == "lion shield (5 gp)") return std::make_unique<Equipment>(name, 5 * gp); // p. 9, no stats printed
        if (name == "gold ring (5 gp)" || name == "silver bowl (5 gp)") return std::make_unique<Equipment>(name, 5 * gp);
        if (name == "emerald (20 gp)") return std::make_unique<Equipment>(name, 20 * gp);
        return std::make_unique<Equipment>(name); // everlight crystal, eggshell necklace, gear
    }

}
