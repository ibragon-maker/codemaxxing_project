#include "Player.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <utility>

#include "otari/dice.h"

namespace otari {

    namespace {

        std::string lowercase(std::string text) {
            std::transform(text.begin(), text.end(), text.begin(),
                           [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            return text;
        }

        bool is_physical(DamageType type) {
            return type == DamageType::Bludgeoning || type == DamageType::Piercing || type == DamageType::Slashing;
        }

        // Pregen Fighter, p. 2.
        HeroSheet valeros_sheet() {
            HeroSheet sheet;
            sheet.name = "Valeros";
            sheet.max_hp = 24;
            sheet.ac = 18;
            sheet.perception = 5;
            sheet.fortitude = 7;
            sheet.reflex = 7;
            sheet.will = 3;
            sheet.speed_feet = 25;
            sheet.abilities = {4, 2, 2, 1, 0, 0};
            sheet.skills = {{"acrobatics", 5}, {"arcana", 1},      {"athletics", 7},   {"crafting", 4},
                            {"deception", 0},  {"diplomacy", 3},   {"intimidation", 3}, {"farming lore", 4},
                            {"medicine", 0},   {"nature", 0},      {"occultism", 1},   {"performance", 0},
                            {"religion", 0},   {"society", 1},     {"stealth", 2},     {"survival", 3},
                            {"thievery", 2}};
            sheet.attacks = {
                {"Longsword", 9, "1d8+4", DamageType::Slashing, {"versatile P"}, false, 0, 0},
                {"Dagger", 9, "1d4+4", DamageType::Piercing, {"agile", "finesse", "thrown 10 feet", "versatile S"},
                 false, 0, 0},
                {"Shortbow", 7, "1d6", DamageType::Piercing, {"deadly d10"}, true, 60, 0},
            };
            sheet.coins_cp = 100; // 1 gp
            return sheet;
        }

        // Pregen Cleric, p. 2.
        HeroSheet kyra_sheet() {
            HeroSheet sheet;
            sheet.name = "Kyra";
            sheet.max_hp = 21;
            sheet.ac = 16;
            sheet.perception = 7;
            sheet.fortitude = 6;
            sheet.reflex = 4;
            sheet.will = 9;
            sheet.speed_feet = 25;
            sheet.abilities = {1, 1, 1, 0, 4, 2};
            sheet.skills = {{"acrobatics", 1}, {"arcana", 0},    {"athletics", 1},    {"crafting", 0},
                            {"deception", 2},  {"diplomacy", 5}, {"intimidation", 2}, {"scribing lore", 3},
                            {"medicine", 7},   {"nature", 4},    {"occultism", 0},    {"performance", 2},
                            {"religion", 7},   {"society", 0},   {"stealth", 1},      {"survival", 7},
                            {"thievery", 1}};
            sheet.attacks = {
                {"Scimitar", 4, "1d6+1", DamageType::Slashing, {"forceful", "sweep"}, false, 0, 0},
            };
            sheet.coins_cp = 100; // 1 gp
            return sheet;
        }

        // Pregen Rogue, p. 2.
        HeroSheet merisiel_sheet() {
            HeroSheet sheet;
            sheet.name = "Merisiel";
            sheet.max_hp = 15;
            sheet.ac = 18;
            sheet.perception = 7;
            sheet.fortitude = 4;
            sheet.reflex = 9;
            sheet.will = 7;
            sheet.speed_feet = 30;
            sheet.abilities = {1, 4, 1, 1, 2, 0};
            sheet.skills = {{"acrobatics", 7}, {"arcana", 1},    {"athletics", 4},    {"crafting", 4},
                            {"deception", 3},  {"diplomacy", 3}, {"intimidation", 3}, {"underworld lore", 4},
                            {"medicine", 5},   {"nature", 2},    {"occultism", 1},    {"performance", 0},
                            {"religion", 2},   {"society", 4},   {"stealth", 7},      {"survival", 5},
                            {"thievery", 7}};
            // Thief: Dexterity is already in the printed damage of the finesse weapons.
            sheet.attacks = {
                {"Rapier", 7, "1d6+4", DamageType::Piercing, {"deadly d8", "finesse"}, false, 0, 0},
                {"Shortsword", 7, "1d6+4", DamageType::Piercing, {"agile", "finesse", "versatile S"}, false, 0, 0},
                {"Dagger", 7, "1d4+1", DamageType::Piercing, {"agile", "finesse", "versatile S"}, true, 10, 1},
            };
            sheet.coins_cp = 100; // 1 gp
            return sheet;
        }

        // Pregen Wizard, p. 2.
        HeroSheet ezren_sheet() {
            HeroSheet sheet;
            sheet.name = "Ezren";
            sheet.max_hp = 16;
            sheet.ac = 15;
            sheet.perception = 4;
            sheet.fortitude = 5;
            sheet.reflex = 5;
            sheet.will = 6;
            sheet.speed_feet = 25;
            sheet.abilities = {0, 2, 2, 4, 1, 0};
            sheet.skills = {{"acrobatics", 5}, {"arcana", 7},    {"athletics", 0},    {"crafting", 7},
                            {"deception", 0},  {"diplomacy", 3}, {"intimidation", 0}, {"academia lore", 7},
                            {"medicine", 4},   {"nature", 4},    {"occultism", 7},    {"performance", 0},
                            {"religion", 4},   {"society", 7},   {"stealth", 2},      {"survival", 4},
                            {"thievery", 5}};
            sheet.attacks = {
                {"Dagger", 5, "1d4", DamageType::Piercing, {"agile", "finesse", "thrown 10 feet", "versatile S"},
                 false, 0, 0},
                {"Staff", 3, "1d8", DamageType::Bludgeoning, {}, false, 0, 0},
                {"Crossbow", 5, "1d8", DamageType::Piercing, {}, true, 120, 1},
            };
            sheet.coins_cp = 800; // 8 gp
            return sheet;
        }

    }

    const char* const Player::kRaisedShield = "Raised Shield";

    // ---------------------------------------------------------------- Player

    Player::Player(const HeroSheet& sheet)
        : Hero(sheet.name, sheet.max_hp, sheet.ac, sheet.perception, sheet.fortitude, sheet.reflex, sheet.will),
          m_speed_feet(sheet.speed_feet), m_abilities(sheet.abilities), m_skills(sheet.skills),
          m_attacks(sheet.attacks), m_coins_cp(sheet.coins_cp) {}

    int Player::skill_modifier(const std::string& skill) const {
        const std::string key = lowercase(skill);
        if (key == "perception") return perception_modifier();
        const auto found = m_skills.find(key);
        const int base = found == m_skills.end() ? 0 : found->second;
        return base + modifier(key == "athletics" ? Stat::Athletics : Stat::Skills);
    }

    SpellCaster* Player::magic() { return m_caster.get(); }

    void Player::add_item(const std::string& item) {
        add_item(make_item(item));
        std::cout << name() << " takes the " << item << ".\n";
    }

    void Player::add_xp(int amount) {
        if (amount > 0) m_xp += amount;
    }

    int Player::bonus_damage(const Character&, const Attack&) const { return 0; }

    ReactionResult Player::reaction(const ReactionEvent& event) {
        ReactionResult result;
        result.damage_to_take = event.incoming_damage;
        return result;
    }

    bool Player::spend_reaction() {
        if (!m_reaction_ready) return false;
        m_reaction_ready = false;
        return true;
    }

    ReactionResult Player::shield_block(const ReactionEvent& event) {
        ReactionResult result;
        result.damage_to_take = event.incoming_damage;
        if (event.trigger != ReactionTrigger::IncomingDamage || event.incoming_damage <= 0) return result;
        if (!is_physical(event.damage_type) || m_shield == nullptr || m_shield->is_broken()) return result;
        if (!has_effect(kRaisedShield) || !spend_reaction()) return result;
        result.used = true;
        result.damage_to_take = m_shield->block(event.incoming_damage);
        result.damage_blocked = event.incoming_damage - result.damage_to_take;
        result.text = name() + " blocks with the " + m_shield->name() + ": " + std::to_string(result.damage_blocked) +
                      " damage stopped, " + std::to_string(result.damage_to_take) + " gets through.";
        if (m_shield->is_broken()) {
            result.text += " The shield breaks.";
            remove_effect(kRaisedShield);
        }
        return result;
    }

    int Player::attack_modifier(const Attack& attack) const { return attack.bonus + modifier(Stat::Attack); }

    int Player::damage_roll(const Attack& attack, const Character& target, Degree degree) const {
        if (degree != Degree::Success && degree != Degree::CriticalSuccess) return 0;
        DiceExpression dice_expr = Dice::parse(attack.damage);
        if (weapon_dice_doubled()) dice_expr.count *= 2; // Runic Weapon
        int total = dice().roll(dice_expr.count, dice_expr.sides) + dice_expr.bonus + modifier(Stat::Damage);
        total += bonus_damage(target, attack); // virtual: Sneak Attack for the rogue
        if (total < 1) total = 1;
        if (degree == Degree::CriticalSuccess) {
            total *= 2;
            for (const std::string& trait : attack.traits) {
                if (trait.rfind("deadly d", 0) == 0) total += dice().roll(std::stoi(trait.substr(8)));
            }
        }
        return total;
    }

    void Player::start_turn() {
        remove_effect(kRaisedShield);
        m_reaction_ready = true;
    }

    bool Player::reaction_ready() const { return m_reaction_ready; }

    bool Player::raise_shield() {
        if (m_shield == nullptr) return false;
        return m_shield->use(*this, {}) == UseResult::Used;
    }

    int Player::speed_feet() const { return m_speed_feet; }
    const AbilityScores& Player::abilities() const { return m_abilities; }
    const std::vector<Attack>& Player::attacks() const { return m_attacks; }

    const Attack* Player::find_attack(const std::string& attack_name) const {
        const std::string key = lowercase(attack_name);
        for (const Attack& attack : m_attacks) {
            if (lowercase(attack.name) == key) return &attack;
        }
        return nullptr;
    }

    void Player::add_attack(Attack attack) { m_attacks.push_back(std::move(attack)); }
    int Player::xp() const { return m_xp; }

    int Player::take_coins() {
        const int coins = m_coins_cp;
        m_coins_cp = 0;
        return coins;
    }

    void Player::add_item(std::unique_ptr<Item> item) {
        if (item) m_inventory.push_back(std::move(item));
    }

    void Player::equip_shield(std::unique_ptr<Shield> shield) {
        m_shield = shield.get();
        m_inventory.push_back(std::move(shield));
    }

    void Player::add_gear(const std::vector<std::string>& names) {
        for (const std::string& item : names) m_inventory.push_back(std::make_unique<Equipment>(item));
    }

    UseResult Player::use_item(std::size_t index, const UseContext& context) {
        if (index >= m_inventory.size()) {
            std::cout << name() << " has no item number " << index << ".\n";
            return UseResult::NotUsable;
        }
        const UseResult result = m_inventory[index]->use(*this, context); // virtual call through Item
        if (result == UseResult::UsedUp) {
            m_inventory.erase(m_inventory.begin() + static_cast<std::ptrdiff_t>(index));
        }
        return result;
    }

    int Player::find_item(const std::string& item_name) const {
        for (std::size_t i = 0; i < m_inventory.size(); ++i) {
            if (m_inventory[i]->name() == item_name) return static_cast<int>(i);
        }
        return -1;
    }

    const std::vector<std::unique_ptr<Item>>& Player::inventory() const { return m_inventory; }
    Shield* Player::shield() { return m_shield; }

    void Player::set_spellcaster(std::unique_ptr<SpellCaster> caster) { m_caster = std::move(caster); }

    // --------------------------------------------------------------- Fighter

    Fighter::Fighter() : Player(valeros_sheet()) {
        // Pregen Fighter, p. 3.
        add_item(std::make_unique<Weapon>("longsword", "Longsword"));
        add_item(std::make_unique<Weapon>("dagger", "Dagger"));
        add_item(std::make_unique<Weapon>("shortbow with 60 arrows", "Shortbow"));
        add_item(std::make_unique<Armor>("breastplate", 4));
        equip_shield(std::make_unique<Shield>("shield", 5, 20, 10)); // hardness 5, HP 20, BT 10
        add_gear({"backpack", "bedroll", "chalk (10 pieces)", "flint and steel", "rations (2 weeks)",
                  "repair toolkit", "rope (50 feet)", "soap", "torches (5)", "waterskin"});
    }

    int Fighter::assurance(const std::string& skill) const {
        return lowercase(skill) == "athletics" ? 13 : 0; // Farmhand background
    }

    ReactionResult Fighter::reaction(const ReactionEvent& event) {
        const bool strike_trigger =
            event.trigger == ReactionTrigger::EnemyRangedStrike || event.trigger == ReactionTrigger::EnemyQuickTrap;
        if (!strike_trigger) return shield_block(event);
        ReactionResult result;
        const auto melee = std::find_if(attacks().begin(), attacks().end(), [](const Attack& a) { return !a.ranged; });
        if (event.source == nullptr || event.source->is_unconscious() || melee == attacks().end() ||
            !spend_reaction()) {
            return result;
        }
        result.used = true;
        result.reactive_strike = true;
        result.strike_attack = *melee;
        result.text = name() + " uses Reactive Strike against " + event.source->name() + " with the " + melee->name +
                      ".";
        return result;
    }

    // ---------------------------------------------------------------- Cleric

    Cleric::Cleric(std::unique_ptr<SpellCaster> caster) : Player(kyra_sheet()) {
        // Pregen Cleric, p. 3.
        add_item(std::make_unique<Weapon>("scimitar", "Scimitar"));
        add_item(std::make_unique<Armor>("chain shirt", 2));
        equip_shield(std::make_unique<Shield>("shield", 5, 20, 0)); // reduce by 5, max 20 HP; no BT printed
        add_gear({"backpack", "bedroll", "chalk (10 pieces)", "flint and steel", "healer's toolkit",
                  "rations (2 weeks)", "religious symbol of Sarenrae", "rope (50 feet)", "soap", "torches (5)",
                  "waterskin"});
        set_spellcaster(std::move(caster));
    }

    ReactionResult Cleric::reaction(const ReactionEvent& event) { return shield_block(event); }

    SpellcasterConfig Cleric::spell_config() {
        SpellcasterConfig config;
        config.owner = "Kyra";
        config.spell_attack = 7;
        config.spell_dc = 17;
        config.cantrips = {spell_id::kDetectMagic, spell_id::kLight, spell_id::kMessage, spell_id::kStabilize,
                           spell_id::kVitalityLash};
        config.prepared = {spell_id::kBreatheFire, spell_id::kRunicWeapon};
        config.font_slots = {{spell_id::kHeal, 4}}; // Divine Font
        return config;
    }

    // ----------------------------------------------------------------- Rogue

    Rogue::Rogue() : Player(merisiel_sheet()) {
        // Pregen Rogue, p. 3.
        add_item(std::make_unique<Weapon>("rapier", "Rapier"));
        add_item(std::make_unique<Weapon>("shortsword", "Shortsword"));
        add_item(std::make_unique<Weapon>("dagger", "Dagger"));
        add_item(std::make_unique<Armor>("leather armor", 1));
        add_gear({"backpack", "bedroll", "chalk (10 pieces)", "flint and steel", "grappling hook",
                  "healer's toolkit", "rations (2 weeks)", "replacement picks (3 sets)", "rope (50 feet)", "soap",
                  "thieves' toolkit", "torches (5)", "waterskin"});
    }

    int Rogue::trap_bonus() const { return 1; } // Trap Spotter

    int Rogue::bonus_damage(const Character& target, const Attack& attack) const {
        // Sneak Attack: agile or finesse melee weapon, thrown dagger, or ranged weapon.
        const bool eligible = attack.ranged || attack.has_trait("agile") || attack.has_trait("finesse");
        const bool off_guard = target.has_condition(Condition::OffGuard) || m_surprise_attack;
        return eligible && off_guard ? dice().roll_expression("1d6") : 0;
    }

    void Rogue::set_surprise_attack(bool active) { m_surprise_attack = active; }

    // ---------------------------------------------------------------- Wizard

    Wizard::Wizard(std::unique_ptr<SpellCaster> caster) : Player(ezren_sheet()) {
        // Pregen Wizard, p. 3.
        add_item(std::make_unique<Weapon>("crossbow with 60 bolts", "Crossbow"));
        add_item(std::make_unique<Weapon>("dagger", "Dagger"));
        add_item(std::make_unique<Weapon>("staff", "Staff"));
        add_gear({"backpack", "bedroll", "chalk (10 pieces)", "compass", "flint and steel", "rations (2 weeks)",
                  "rope (50 feet)", "soap", "spellbook", "waterskin", "writing set"});
        set_spellcaster(std::move(caster));
    }

    int Wizard::assurance(const std::string& skill) const {
        return lowercase(skill) == "arcana" ? 13 : 0; // Scholar background
    }

    SpellcasterConfig Wizard::spell_config() {
        SpellcasterConfig config;
        config.owner = "Ezren";
        config.spell_attack = 7;
        config.spell_dc = 17;
        config.cantrips = {spell_id::kDaze,  spell_id::kDetectMagic, spell_id::kGougingClaw,
                           spell_id::kLight, spell_id::kMessage,     spell_id::kTelekineticProjectile};
        config.prepared = {spell_id::kForceBarrage, spell_id::kForceBarrage, spell_id::kMysticArmor};
        config.school_spells = {spell_id::kForceBolt};
        config.focus_points = 1;
        config.arcane_bond = true;
        return config;
    }

    // ----------------------------------------------------------------- Party

    std::vector<Hero*> Party::heroes() const { return {valeros.get(), kyra.get(), merisiel.get(), ezren.get()}; }

    std::vector<Player*> Party::players() const {
        return {valeros.get(), kyra.get(), merisiel.get(), ezren.get()};
    }

}
