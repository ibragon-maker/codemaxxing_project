// Standalone driver for Part 1 (Characters & Inventory).
// Build: g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp part1_main.cpp -o part1_test
// Run:   ./part1_test [seed]
//
// The spellcasting library is not linked here. MockSpellCaster below is a TEST-ONLY
// stand-in so the scroll rules can be checked; the real game uses make_party() (Party.cpp).

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Player.hpp"

using namespace otari;

namespace {

    int g_passed = 0;
    int g_failed = 0;

    void check_that(bool condition, const std::string& what) {
        if (condition) {
            ++g_passed;
            std::cout << "  [pass] " << what << "\n";
        } else {
            ++g_failed;
            std::cout << "  [FAIL] " << what << "\n";
        }
    }

    // TEST-ONLY mock of the Part 4 interface. It records calls and succeeds or fails on demand.
    class MockSpellCaster : public SpellCaster {
        SpellcasterConfig m_config;

    public:
        bool succeed{true};
        int scroll_casts{0};

        explicit MockSpellCaster(SpellcasterConfig config) : m_config(std::move(config)) {}
        const SpellcasterConfig& config() const override { return m_config; }
        std::vector<CastOption> options() const override { return {}; }
        bool can_cast(const std::string&, int) const override { return succeed; }
        int slots_remaining(const std::string&) const override { return 0; }
        int focus_points() const override { return m_config.focus_points; }
        bool arcane_bond_available() const override { return m_config.arcane_bond; }
        CastResult cast(const std::string& id, int actions, Character&, const std::vector<Character*>&,
                        const std::string& = "") override {
            CastResult result;
            result.ok = succeed;
            result.spell_id = id;
            result.actions = actions;
            if (!succeed) result.error = "mock refused the cast";
            return result;
        }
        CastResult cast_from_scroll(const std::string& id, int actions, Character& caster,
                                    const std::vector<Character*>& targets, const std::string& option = "") override {
            ++scroll_casts;
            CastResult result = cast(id, actions, caster, targets, option);
            result.source = SlotSource::Scroll;
            if (result.ok) result.lines = {caster.name() + " reads the scroll of " + id + " (mock)."};
            return result;
        }
        CastResult cast_with_arcane_bond(const std::string& id, int actions, Character& caster,
                                         const std::vector<Character*>& targets,
                                         const std::string& option = "") override {
            return cast(id, actions, caster, targets, option);
        }
        void rest() override {}
    };

    // A plain target for Strikes.
    class Dummy : public Character {
    public:
        Dummy() : Character("Training Dummy", 20, 15, 0, 0, 0, 0) {}
    };

    void section(const std::string& title) { std::cout << "\n== " << title << " ==\n"; }

}

int main(int argc, char** argv) {
    const std::uint64_t seed = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1;
    dice().seed(seed);
    std::cout << "Part 1 test driver, seed " << seed << "\n";

    auto kyra_magic = std::make_unique<MockSpellCaster>(Cleric::spell_config());
    auto ezren_magic = std::make_unique<MockSpellCaster>(Wizard::spell_config());
    MockSpellCaster* ezren_mock = ezren_magic.get();

    Party party;
    party.valeros = std::make_unique<Fighter>();
    party.kyra = std::make_unique<Cleric>(std::move(kyra_magic));
    party.merisiel = std::make_unique<Rogue>();
    party.ezren = std::make_unique<Wizard>(std::move(ezren_magic));
    Fighter& valeros = *party.valeros;
    Cleric& kyra = *party.kyra;
    Rogue& merisiel = *party.merisiel;
    Wizard& ezren = *party.ezren;

    section("Statistics from the pregen sheets");
    check_that(valeros.max_hp() == 24 && valeros.armor_class() == 18 && valeros.perception_modifier() == 5,
               "Valeros HP 24, AC 18, Perception +5");
    check_that(valeros.save_modifier(SaveType::Fortitude) == 7 && valeros.save_modifier(SaveType::Reflex) == 7 &&
                   valeros.save_modifier(SaveType::Will) == 3,
               "Valeros saves +7/+7/+3");
    check_that(kyra.max_hp() == 21 && kyra.armor_class() == 16 && kyra.perception_modifier() == 7 &&
                   kyra.save_modifier(SaveType::Will) == 9,
               "Kyra HP 21, AC 16, Perception +7, Will +9");
    check_that(merisiel.max_hp() == 15 && merisiel.armor_class() == 18 && merisiel.speed_feet() == 30 &&
                   merisiel.save_modifier(SaveType::Reflex) == 9,
               "Merisiel HP 15, AC 18, Speed 30, Reflex +9");
    check_that(ezren.max_hp() == 16 && ezren.armor_class() == 15 && ezren.perception_modifier() == 4 &&
                   ezren.save_modifier(SaveType::Will) == 6,
               "Ezren HP 16, AC 15, Perception +4, Will +6");
    check_that(valeros.abilities().strength == 4 && kyra.abilities().wisdom == 4 &&
                   merisiel.abilities().dexterity == 4 && ezren.abilities().intelligence == 4,
               "key ability modifiers (STR/WIS/DEX/INT +4)");
    check_that(valeros.attacks().size() == 3 && kyra.attacks().size() == 1 && merisiel.attacks().size() == 3 &&
                   ezren.attacks().size() == 3,
               "attack lists: 3, 1, 3, 3 Strikes");
    check_that(valeros.find_attack("Longsword")->bonus == 9 && valeros.find_attack("Longsword")->damage == "1d8+4",
               "Valeros Longsword +9, 1d8+4");
    check_that(ezren.find_attack("Crossbow")->range_feet == 120 && ezren.find_attack("Crossbow")->reload == 1,
               "Ezren Crossbow 120 ft, reload 1");

    section("Part 2 contract through Hero* (virtual dispatch)");
    const std::vector<Hero*> heroes = party.heroes();
    const int expected_athletics[] = {7, 1, 4, 0};
    const int expected_religion[] = {0, 7, 2, 4};
    const int expected_thievery[] = {2, 1, 7, 5};
    const int expected_assurance_athletics[] = {13, 0, 0, 0};
    const int expected_trap[] = {0, 0, 1, 0};
    for (std::size_t i = 0; i < heroes.size(); ++i) {
        Hero* hero = heroes[i];
        check_that(hero->skill_modifier("athletics") == expected_athletics[i] &&
                       hero->skill_modifier("religion") == expected_religion[i] &&
                       hero->skill_modifier("thievery") == expected_thievery[i],
                   hero->name() + " athletics/religion/thievery match the sheet");
        check_that(hero->assurance("athletics") == expected_assurance_athletics[i],
                   hero->name() + " Athletics Assurance = " + std::to_string(expected_assurance_athletics[i]));
        check_that(hero->trap_bonus() == expected_trap[i],
                   hero->name() + " trap_bonus() = " + std::to_string(expected_trap[i]));
    }
    check_that(ezren.assurance("arcana") == 13 && valeros.assurance("arcana") == 0, "Ezren Arcana Assurance 13");
    check_that(heroes[0]->magic() == nullptr && heroes[2]->magic() == nullptr && heroes[1]->magic() != nullptr &&
                   heroes[3]->magic() != nullptr,
               "magic(): only Kyra and Ezren have a SpellCaster");
    check_that(valeros.skill_modifier("unknown skill") == 0, "unknown skill gives +0");

    section("Typed bonuses and penalties (provided Character)");
    merisiel.add_condition(Condition::Sickened, 1);
    check_that(merisiel.skill_modifier("thievery") == 6 && merisiel.perception_modifier() == 6,
               "sickened 1: Thievery +6, Perception +6");
    merisiel.remove_condition(Condition::Sickened);
    check_that(merisiel.skill_modifier("thievery") == 7, "sickened removed: Thievery +7");

    section("Hit points, healing and unconscious");
    check_that(kyra.take_damage(30, DamageType::Slashing) == 21 && kyra.is_unconscious(),
               "30 damage to Kyra: loses 21, unconscious");
    kyra.heal(5);
    check_that(kyra.hp() == 5 && !kyra.is_unconscious(), "healed 5: conscious at 5 HP");
    kyra.set_hp(kyra.max_hp());

    section("XP and coins");
    heroes[0]->add_xp(80);
    heroes[0]->add_xp(-5);
    check_that(valeros.xp() == 80, "add_xp(80) through Hero*; negative XP ignored");
    int party_coins = 0;
    for (Player* player : party.players()) party_coins += player->take_coins();
    check_that(party_coins == 1100, "starting coins 1+1+1+8 gp = 1100 cp");
    check_that(valeros.take_coins() == 0, "coins are handed over only once");

    section("Inventory and treasure from Part 2's item names");
    const std::size_t before = merisiel.inventory().size();
    heroes[2]->add_item("healing potion");
    heroes[2]->add_item("+1 shortsword");
    heroes[2]->add_item("emerald (20 gp)");
    check_that(merisiel.inventory().size() == before + 3, "add_item(string) adds 3 objects");
    check_that(merisiel.inventory()[static_cast<std::size_t>(merisiel.find_item("emerald (20 gp)"))]->value_cp() ==
                   2000,
               "emerald is worth 20 gp");
    check_that(merisiel.use_item(999) == UseResult::NotUsable && merisiel.inventory().size() == before + 3,
               "invalid index: nothing happens");

    merisiel.take_damage(6, DamageType::Piercing);
    const int hp_before = merisiel.hp();
    const int potion = merisiel.find_item("healing potion");
    check_that(merisiel.use_item(static_cast<std::size_t>(potion)) == UseResult::UsedUp,
               "healing potion is used up");
    check_that(merisiel.hp() > hp_before && merisiel.hp() <= hp_before + 8 && merisiel.find_item("healing potion") < 0,
               "potion healed 1d8 and left the inventory");

    const int sword = merisiel.find_item("+1 shortsword");
    check_that(merisiel.use_item(static_cast<std::size_t>(sword)) == UseResult::Used &&
                   merisiel.find_attack("+1 shortsword") != nullptr &&
                   merisiel.find_attack("+1 shortsword")->bonus == 8,
               "Merisiel wields the +1 shortsword: +8 Strike");
    check_that(merisiel.use_item(static_cast<std::size_t>(sword)) == UseResult::NotUsable,
               "wielding it twice does nothing");
    valeros.add_item("+1 shortsword");
    check_that(valeros.use_item(static_cast<std::size_t>(valeros.find_item("+1 shortsword"))) == UseResult::NotUsable,
               "Valeros has no Shortsword Strike on his sheet, so no Strike is invented");
    const int armor = valeros.find_item("breastplate");
    check_that(armor >= 0 && valeros.use_item(static_cast<std::size_t>(armor)) == UseResult::NotUsable,
               "armor use() does nothing (AC already on the sheet)");

    section("Scrolls: used up only when the cast succeeds");
    Dummy dummy;
    heroes[3]->add_item("scroll of force barrage");
    const std::size_t scroll = static_cast<std::size_t>(ezren.find_item("scroll of force barrage"));
    ezren_mock->succeed = false;
    check_that(ezren.use_item(scroll, {{&dummy}, 2}) == UseResult::NotUsable &&
                   ezren.find_item("scroll of force barrage") >= 0,
               "failed cast keeps the scroll");
    ezren_mock->succeed = true;
    check_that(ezren.use_item(scroll, {{&dummy}, 2}) == UseResult::UsedUp &&
                   ezren.find_item("scroll of force barrage") < 0 && ezren_mock->scroll_casts == 2,
               "successful cast uses up the scroll");
    valeros.add_item("scroll of force barrage");
    check_that(valeros.use_item(static_cast<std::size_t>(valeros.find_item("scroll of force barrage"))) ==
                   UseResult::NotUsable,
               "Valeros cannot read a scroll; it stays");

    section("Reactions through Player& (virtual dispatch)");
    ReactionEvent hit{ReactionTrigger::IncomingDamage, &dummy, 8, DamageType::Slashing};
    ReactionResult result = valeros.reaction(hit);
    check_that(!result.used && result.damage_to_take == 8, "shield not raised: no Shield Block");
    check_that(valeros.raise_shield() && valeros.armor_class() == 20, "Raise a Shield: AC 18 -> 20");
    result = valeros.reaction(hit);
    check_that(result.used && result.damage_blocked == 5 && result.damage_to_take == 3 && valeros.shield()->hp() == 17,
               "Shield Block on 8: blocks 5, 3 gets through, shield 20 -> 17 HP");
    std::cout << "  " << result.text << "\n";
    result = valeros.reaction(hit);
    check_that(!result.used && result.damage_to_take == 8, "only one reaction per round");
    valeros.start_turn();
    check_that(valeros.armor_class() == 18 && valeros.reaction_ready(), "start_turn lowers the shield, readies the reaction");
    valeros.raise_shield();
    result = valeros.reaction({ReactionTrigger::IncomingDamage, &dummy, 8, DamageType::Fire});
    check_that(!result.used, "Shield Block only blocks physical damage");
    valeros.start_turn();

    result = valeros.reaction({ReactionTrigger::EnemyRangedStrike, &dummy, 0, DamageType::Piercing});
    check_that(result.used && result.reactive_strike && result.strike_attack.name == "Longsword",
               "Reactive Strike on a ranged Strike, with the Longsword");
    valeros.start_turn();
    result = valeros.reaction({ReactionTrigger::EnemyQuickTrap, &dummy, 0, DamageType::Piercing});
    check_that(result.reactive_strike, "Reactive Strike on Quick Trap");

    const std::vector<Player*> players = party.players();
    int strikes = 0;
    for (Player* player : players) {
        player->start_turn();
        if (player->reaction({ReactionTrigger::EnemyRangedStrike, &dummy, 0, DamageType::Piercing}).reactive_strike) {
            ++strikes;
        }
    }
    check_that(strikes == 1, "of the four heroes, only the Fighter has Reactive Strike");
    kyra.start_turn();
    const std::size_t kyra_shield = static_cast<std::size_t>(kyra.find_item("shield"));
    check_that(kyra.use_item(kyra_shield) == UseResult::Used && kyra.armor_class() == 18,
               "Kyra raises her shield through the inventory: AC 16 -> 18");
    result = kyra.reaction({ReactionTrigger::IncomingDamage, &dummy, 4, DamageType::Bludgeoning});
    check_that(result.used && result.damage_to_take == 0, "Kyra blocks 4 bludgeoning completely");
    check_that(!merisiel.reaction(hit).used && !ezren.reaction(hit).used, "Merisiel and Ezren have no reaction");

    section("Sneak Attack and damage rolls");
    const Attack rapier = *merisiel.find_attack("Rapier");
    const Attack plain{"Club", 5, "1d6", DamageType::Bludgeoning, {}, false, 0, 0};
    check_that(merisiel.bonus_damage(dummy, rapier) == 0, "no Sneak Attack on a target that is not off-guard");
    dummy.add_condition(Condition::OffGuard);
    bool in_range = true;
    for (int i = 0; i < 50; ++i) {
        const int extra = merisiel.bonus_damage(dummy, rapier);
        if (extra < 1 || extra > 6) in_range = false;
    }
    check_that(in_range, "Sneak Attack 1d6 on an off-guard target (50 rolls in 1-6)");
    check_that(merisiel.bonus_damage(dummy, plain) == 0, "no Sneak Attack with a weapon that is not agile/finesse");
    check_that(valeros.bonus_damage(dummy, rapier) == 0, "Valeros has no Sneak Attack");
    dummy.remove_condition(Condition::OffGuard);
    merisiel.set_surprise_attack(true);
    check_that(merisiel.bonus_damage(dummy, rapier) >= 1, "Surprise Attack makes the target off-guard to her");
    merisiel.set_surprise_attack(false);

    const Attack longsword = *valeros.find_attack("Longsword");
    const Attack shortbow = *valeros.find_attack("Shortbow");
    bool hits_ok = true;
    bool crits_ok = true;
    bool deadly_ok = true;
    for (int i = 0; i < 200; ++i) {
        const int hit_damage = valeros.damage_roll(longsword, dummy, Degree::Success);
        const int crit_damage = valeros.damage_roll(longsword, dummy, Degree::CriticalSuccess);
        const int bow_crit = valeros.damage_roll(shortbow, dummy, Degree::CriticalSuccess);
        if (hit_damage < 5 || hit_damage > 12) hits_ok = false;
        if (crit_damage < 10 || crit_damage > 24 || crit_damage % 2 != 0) crits_ok = false;
        if (bow_crit < 3 || bow_crit > 22) deadly_ok = false;
    }
    check_that(hits_ok, "Longsword hit: 1d8+4 in 5-12");
    check_that(crits_ok, "Longsword critical: doubled, 10-24");
    check_that(deadly_ok, "Shortbow critical adds deadly d10: 3-22");
    check_that(valeros.damage_roll(longsword, dummy, Degree::Failure) == 0, "a miss deals no damage");
    StatusEffect runic;
    runic.name = "Runic Weapon";
    runic.type = BonusType::Item;
    runic.mods[Stat::Attack] = 1;
    runic.doubles_weapon_dice = true;
    valeros.add_effect(runic);
    bool runic_ok = true;
    for (int i = 0; i < 200; ++i) {
        const int damage = valeros.damage_roll(longsword, dummy, Degree::Success);
        if (damage < 6 || damage > 20) runic_ok = false;
    }
    check_that(runic_ok && valeros.attack_modifier(longsword) == 10, "Runic Weapon: +10 to hit, 2d8+4 damage");
    valeros.remove_effect("Runic Weapon");

    section("Spellcasting configuration (pregen sheets, p. 3)");
    const SpellcasterConfig kyra_config = Cleric::spell_config();
    const SpellcasterConfig ezren_config = Wizard::spell_config();
    check_that(kyra_config.spell_attack == 7 && kyra_config.spell_dc == 17 && kyra_config.cantrips.size() == 5 &&
                   kyra_config.prepared.size() == 2 && kyra_config.font_slots.at(spell_id::kHeal) == 4,
               "Kyra: +7 / DC 17, 5 cantrips, 2 prepared, 4 heal font slots");
    check_that(ezren_config.cantrips.size() == 6 && ezren_config.prepared.size() == 3 &&
                   ezren_config.school_spells.front() == spell_id::kForceBolt && ezren_config.focus_points == 1 &&
                   ezren_config.arcane_bond,
               "Ezren: 6 cantrips, 3 prepared (2 force barrage, mystic armor), force bolt, 1 focus, arcane bond");

    section("Party status (describe() through Hero*)");
    for (Hero* hero : heroes) std::cout << "  " << hero->describe() << "\n";
    std::cout << "  Valeros inventory:";
    for (const auto& item : valeros.inventory()) std::cout << " [" << item->describe() << "]";
    std::cout << "\n";

    std::cout << "\nResult: " << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
