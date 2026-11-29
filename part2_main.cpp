// Standalone driver for Part 2, with stand-ins for Part 1 heroes, Part 3 combat and the spell library.
// Build: g++ -std=c++17 -Wall -Wextra -Iproject_resources/project-supplied-code/include Room.cpp part2_main.cpp -o part2_test
// Run:   ./part2_test [seed] [rooms.txt path] [room id where the stand-in combat is lost]

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <map>

#include "Room.hpp"

using namespace otari;

// Answers Detect Magic only.
class TestCaster : public SpellCaster {
    SpellcasterConfig cfg;

public:
    const SpellcasterConfig& config() const override { return cfg; }
    std::vector<CastOption> options() const override {
        return {CastOption{spell_id::kDetectMagic, 2, 2, SlotSource::Cantrip, -1}};
    }
    bool can_cast(const std::string& id, int) const override { return id == spell_id::kDetectMagic; }
    int slots_remaining(const std::string&) const override { return -1; }
    int focus_points() const override { return 0; }
    bool arcane_bond_available() const override { return false; }
    CastResult cast(const std::string& id, int actions, Character& caster, const std::vector<Character*>&,
                    const std::string& = "") override {
        CastResult result;
        result.ok = true;
        result.spell_id = id;
        result.actions = actions;
        result.lines = {caster.name() + " casts Detect Magic."};
        return result;
    }
    CastResult cast_from_scroll(const std::string&, int, Character&, const std::vector<Character*>&,
                                const std::string& = "") override {
        return {};
    }
    CastResult cast_with_arcane_bond(const std::string&, int, Character&, const std::vector<Character*>&,
                                     const std::string& = "") override {
        return {};
    }
    void rest() override {}
};

// A hero with the numbers from a pregen sheet.
class TestHero : public Hero {
public:
    std::map<std::string, int> skills;
    std::string assurance_skill;
    int trap{0};
    SpellCaster* caster{nullptr};
    std::vector<std::string> items;
    int xp{0};

    TestHero(std::string name, int hp, int ac, int perception, int fort, int ref, int will,
             std::map<std::string, int> skills)
        : Hero(std::move(name), hp, ac, perception, fort, ref, will), skills(std::move(skills)) {}

    int skill_modifier(const std::string& skill) const override {
        const auto found = skills.find(skill);
        return (found == skills.end() ? 0 : found->second) +
               modifier(skill == "athletics" ? Stat::Athletics : Stat::Skills);
    }
    int assurance(const std::string& skill) const override { return skill == assurance_skill ? 13 : 0; }
    int trap_bonus() const override { return trap; }
    SpellCaster* magic() override { return caster; }
    void add_item(const std::string& item) override { items.push_back(item); }
    void add_xp(int amount) override { xp += amount; }
};

class TestKobold : public Character {
public:
    explicit TestKobold(std::string name) : Character(std::move(name), 7, 16, 3, 3, 7, 3) {}
};

int main(int argc, char** argv) {
    const std::uint64_t seed = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1;
    const std::string rooms_path = argc > 2 ? argv[2] : "project_resources/rooms.txt";
    const int losing_room = argc > 3 ? std::atoi(argv[3]) : 0;

    // The shared check routine: Assurance, degrees and basic saves.
    assert(check(0, 10, 13).degree == Degree::Success);
    assert(check(0, 3, 13).degree == Degree::CriticalSuccess);
    assert(check(0, 15, 13).degree == Degree::Failure);
    assert(check(0, 23, 13).degree == Degree::CriticalFailure);
    assert(basic_save_damage(Degree::Success, 9) == 4 && basic_save_damage(Degree::CriticalFailure, 9) == 18);

    dice().seed(seed);
    std::cout << "Seed " << seed << "\n";

    TestCaster ezren_magic;
    TestHero valeros("Valeros", 24, 18, 5, 7, 7, 3,
                     {{"acrobatics", 5}, {"athletics", 7}, {"crafting", 4}, {"religion", 0}, {"thievery", 2}});
    TestHero kyra("Kyra", 21, 16, 7, 6, 4, 9,
                  {{"acrobatics", 1}, {"athletics", 1}, {"crafting", 0}, {"religion", 7}, {"thievery", 1}});
    TestHero merisiel("Merisiel", 15, 18, 7, 4, 9, 7,
                      {{"acrobatics", 7}, {"athletics", 4}, {"crafting", 4}, {"religion", 2}, {"thievery", 7}});
    TestHero ezren("Ezren", 16, 15, 4, 5, 5, 6,
                   {{"acrobatics", 5}, {"athletics", 0}, {"crafting", 7}, {"religion", 4}, {"thievery", 5}});
    valeros.assurance_skill = "athletics";
    merisiel.trap = 1; // Trap Spotter
    ezren.caster = &ezren_magic;

    GameState state;
    state.party = {&valeros, &kyra, &merisiel, &ezren};
    state.start_combat = [losing_room](int room_id, GameState& game) {
        std::cout << "[combat stand-in] Area " << room_id;
        if (room_id == 5) std::cout << (game.barricade_noisy ? ", undead already standing" : ", undead must Stand");
        std::cout << "\n";
        if (room_id == losing_room) {
            for (Hero* hero : game.party) hero->set_hp(0);
            return false;
        }
        if (room_id == 3) game.party.front()->add_condition(Condition::Stuck);
        if (room_id == 11) {
            TestKobold first("Kobold Warrior 1"), second("Kobold Warrior 2");
            fire_central_spears(game, {&first, &second});
        }
        return true;
    };

    const auto rooms = load_rooms(rooms_path);
    const Ending ending = explore(rooms, state);

    std::cout << "\nEnding: ";
    if (ending == Ending::Victory) {
        std::cout << "Victory\n";
    } else if (ending == Ending::Defeat) {
        std::cout << "Defeat\n";
    } else {
        std::cout << "Retreat\n";
    }
    std::cout << "Party coins: " << state.coins_cp << " cp\n";
    for (const TestHero* hero : {&valeros, &kyra, &merisiel, &ezren}) {
        std::cout << hero->describe() << "  XP " << hero->xp << "  items:";
        for (const std::string& item : hero->items) std::cout << " [" << item << "]";
        std::cout << "\n";
    }
    return 0;
}
