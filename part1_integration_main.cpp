// Integration driver: the real Part 1 heroes inside Part 2's navigation (Room.cpp).
// Build: g++ -std=c++17 -Wall -Wextra -Iinclude Item.cpp Player.cpp Room.cpp part1_integration_main.cpp -o part1_integration
// Run:   ./part1_integration [seed] [rooms.txt path] < tests/part1_integration_input.txt
//
// Two stand-ins remain until the other parts are merged, both clearly marked:
// - start_combat: Part 3 has no combat entry point on the integration branch yet.
// - MockSpellCaster: libotari_spells is not in the repository; with it, use make_party().

#include <cstdlib>
#include <iostream>
#include <memory>

#include "Player.hpp"
#include "Room.hpp"

using namespace otari;

namespace {

    // TEST-ONLY stand-in for the Part 4 library: answers Detect Magic and scrolls.
    class MockSpellCaster : public SpellCaster {
        SpellcasterConfig m_config;

    public:
        explicit MockSpellCaster(SpellcasterConfig config) : m_config(std::move(config)) {}
        const SpellcasterConfig& config() const override { return m_config; }
        std::vector<CastOption> options() const override {
            return {CastOption{spell_id::kDetectMagic, 2, 2, SlotSource::Cantrip, -1}};
        }
        bool can_cast(const std::string& id, int) const override { return id == spell_id::kDetectMagic; }
        int slots_remaining(const std::string&) const override { return -1; }
        int focus_points() const override { return 0; }
        bool arcane_bond_available() const override { return false; }
        CastResult cast(const std::string& id, int actions, Character& caster, const std::vector<Character*>& targets,
                        const std::string& = "") override {
            CastResult result;
            result.spell_id = id;
            result.actions = actions;
            // Same rule as the official contract (spellcasting.h, test_contract.cpp):
            // force barrage needs 1-3 actions and at least one target.
            if (id == spell_id::kForceBarrage && (actions < 1 || actions > 3 || targets.empty())) {
                result.error = "force barrage needs 1-3 actions and a target";
                return result;
            }
            result.ok = true;
            result.lines = {caster.name() + " casts " + id + " (mock library)."};
            return result;
        }
        CastResult cast_from_scroll(const std::string& id, int actions, Character& caster,
                                    const std::vector<Character*>& targets, const std::string& option = "") override {
            return cast(id, actions, caster, targets, option);
        }
        CastResult cast_with_arcane_bond(const std::string&, int, Character&, const std::vector<Character*>&,
                                         const std::string& = "") override {
            return {};
        }
        void rest() override {}
    };

    // A plain target for the scroll test after the run.
    class Dummy : public Character {
    public:
        Dummy() : Character("Training Dummy", 20, 15, 0, 0, 0, 0) {}
    };

}

int main(int argc, char** argv) {
    const std::uint64_t seed = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1;
    const std::string rooms_path = argc > 2 ? argv[2] : "data/rooms.txt";
    dice().seed(seed);
    std::cout << "Part 1 + Part 2 integration, seed " << seed << "\n";

    Party party;
    party.valeros = std::make_unique<Fighter>();
    party.kyra = std::make_unique<Cleric>(std::make_unique<MockSpellCaster>(Cleric::spell_config()));
    party.merisiel = std::make_unique<Rogue>();
    party.ezren = std::make_unique<Wizard>(std::make_unique<MockSpellCaster>(Wizard::spell_config()));

    GameState state;
    state.party = party.heroes();
    for (Player* player : party.players()) state.coins_cp += player->take_coins();

    // Stand-in for Part 3: every fight is won; the web in Area 3 leaves the first hero stuck.
    state.start_combat = [](int room_id, GameState& game) {
        std::cout << "[combat stand-in] Area " << room_id << "\n";
        if (room_id == 3) game.party.front()->add_condition(Condition::Stuck);
        return true;
    };

    const auto rooms = load_rooms(rooms_path);
    const Ending ending = explore(rooms, state);

    std::cout << "\nEnding: " << (ending == Ending::Victory ? "Victory" : ending == Ending::Defeat ? "Defeat" : "Retreat")
              << "\nParty coins: " << state.coins_cp << " cp\nRooms cleared:";
    for (int room : state.cleared) std::cout << " " << room;
    std::cout << "\n";
    for (Player* player : party.players()) {
        std::cout << player->describe() << "  XP " << player->xp() << "\n  items:";
        for (const auto& item : player->inventory()) std::cout << " [" << item->describe() << "]";
        std::cout << "\n";
    }

    // Use the found treasure through the inventory (Part 1 behavior after Part 2 hands it over).
    Rogue& merisiel = *party.merisiel;
    const int sword = merisiel.find_item("+1 shortsword");
    if (sword >= 0) merisiel.use_item(static_cast<std::size_t>(sword));
    Wizard& ezren = *party.ezren;
    const int scroll = ezren.find_item("scroll of force barrage");
    Dummy dummy;
    if (scroll >= 0) ezren.use_item(static_cast<std::size_t>(scroll), {{&dummy}, 1});
    std::cout << "After using treasure: Merisiel Strikes " << merisiel.attacks().size() << ", Ezren scroll "
              << (ezren.find_item("scroll of force barrage") >= 0 ? "kept" : "used up") << "\n";
    return 0;
}
