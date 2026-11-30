#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Check.hpp"
#include "GameState.hpp"

namespace otari {

    // One line of rooms.txt.
    struct RoomInfo {
        int id{0};
        std::string name;
        std::vector<int> exits;
        std::string description;
        std::string trigger_text;
    };

    struct SkillDc {
        std::string skill;
        int dc{0};
    };

    // Treasure found in a room; with checks, one of them must succeed first.
    struct Loot {
        std::vector<SkillDc> checks;
        std::vector<std::string> items;
        int coins_cp{0};
    };

    // A trap that makes ranged Strikes.
    class Hazard {
        std::string name;
        int attack_bonus;
        std::string damage;
        DamageType type;

    public:
        Hazard(std::string name, int attack_bonus, std::string damage, DamageType type);

        // One Strike against the target; returns the HP lost.
        int strike(Character& target, int ac_bonus = 0) const;
    };

    inline const Hazard falling_ceiling{"falling block", 8, "1d8", DamageType::Bludgeoning}; // GM Guide p. 12
    inline const Hazard central_spears{"spear", 10, "1d8+4", DamageType::Piercing}; // GM Guide p. 14

    // If the lever was set to active, makes one Strike against each kobold warrior.
    // Part 3 calls this once, at the start of the kobold warriors' first turn.
    void fire_central_spears(GameState& state, const std::vector<Character*>& kobold_warriors);

    class Room {
        RoomInfo info;

    protected:
        // Sends the party back to the room it came from.
        void turn_back(GameState& state, const std::string& reason) const;

    public:
        explicit Room(RoomInfo info);
        virtual ~Room() = default;

        virtual void on_enter(GameState& state) = 0;

        int id() const;
        const std::string& name() const;
        const std::vector<int>& exits() const;
        const std::string& description() const;
        const std::string& trigger_text() const;
    };

    // Areas 1, 3, 5, 7 and 11
    class CombatRoom : public Room {
        int xp;
        Loot loot;
        SkillDc avoid;     // a check every hero must pass to slip by without a fight
        int requires_room; // room that must be cleared before this one can be entered
        bool loot_taken{false};
        bool xp_awarded{false};

    public:
        CombatRoom(RoomInfo info, int xp, Loot loot = {}, SkillDc avoid = {}, int requires_room = 0);
        void on_enter(GameState& state) override;
    };

    // Areas 2 and 4
    class SkillChallengeRoom : public Room {
    protected:
        int dc;
        int xp;

    public:
        SkillChallengeRoom(RoomInfo info, int dc, int xp);
    };

    class CliffRoom : public SkillChallengeRoom {
    public:
        using SkillChallengeRoom::SkillChallengeRoom;
        void on_enter(GameState& state) override;
    };

    class BarricadeRoom : public SkillChallengeRoom {
    public:
        using SkillChallengeRoom::SkillChallengeRoom;
        void on_enter(GameState& state) override;
    };

    // Area 8
    class HazardRoom : public Room {
        const Hazard& hazard;
        int notice_dc;
        int disable_dc;
        int xp;

    public:
        HazardRoom(RoomInfo info, const Hazard& hazard, int notice_dc, int disable_dc, int xp);
        void on_enter(GameState& state) override;
    };

    // Area 9
    class PuzzleRoom : public Room {
    public:
        using Room::Room;
        void on_enter(GameState& state) override;
    };

    // Area 6
    class ShrineRoom : public Room {
    public:
        using Room::Room;
        void on_enter(GameState& state) override;
    };

    // Area 10
    class VaultRoom : public Room {
        bool lever_pulled{false};

    public:
        using Room::Room;
        void on_enter(GameState& state) override;
    };

    enum class Ending { Victory, Defeat, Retreat };

    // Reads rooms.txt and builds one Room per line, keyed by room id.
    std::map<int, std::unique_ptr<Room>> load_rooms(const std::string& path);

    // The main game loop: enters rooms and follows the player's exits until the game ends.
    Ending explore(const std::map<int, std::unique_ptr<Room>>& rooms, GameState& state);

}
