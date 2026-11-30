#pragma once

#include <functional>
#include <set>
#include <string>
#include <vector>

#include "otari/character.h"
#include "otari/spellcasting.h"

namespace otari {

    // What Part 2 needs from a Part 1 hero.
    class Hero : public Character {
    public:
        using Character::Character;

        virtual int skill_modifier(const std::string& skill) const = 0;
        virtual int assurance(const std::string&) const { return 0; } // fixed result, 0 = none
        virtual int trap_bonus() const { return 0; }
        virtual SpellCaster* magic() { return nullptr; }
        virtual void add_item(const std::string& item) = 0;
        virtual void add_xp(int amount) = 0;
    };

    // Choices and progress carried from room to room.
    struct GameState {
        std::vector<Hero*> party;
        // Part 3 entry point: runs the fight in a room, returns true when the monsters are defeated.
        std::function<bool(int room_id, GameState& state)> start_combat;

        int current_room{1};
        int previous_room{0};
        int coins_cp{0};

        bool barricade_noisy{false};
        bool rope_set{false};
        bool puzzle_solved{false};
        bool central_spears_active{false};
        std::set<std::string> bowl_used; // hero names
        std::set<int> cleared; // room ids

        std::vector<Hero*> conscious() const {
            std::vector<Hero*> awake;
            for (Hero* hero : party) {
                if (!hero->is_unconscious()) awake.push_back(hero);
            }
            return awake;
        }
        bool party_defeated() const { return conscious().empty(); }
    };

}
