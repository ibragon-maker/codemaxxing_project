#include "Room.hpp"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace otari {

    namespace {

        const int stairs_room = 1;
        const int final_room = 11;
        const int web_escape_dc = 17; // GM Guide p. 8

        // Reads a whole number between low and high from the player.
        int ask(const std::string& prompt, int low, int high) {
            for (;;) {
                std::cout << prompt << " ";
                std::string line;
                if (!std::getline(std::cin, line)) {
                    std::cout << "\nInput closed.\n";
                    std::exit(1);
                }
                try {
                    const int value = std::stoi(line);
                    if (value >= low && value <= high) return value;
                } catch (const std::exception&) {
                }
            }
        }

        Hero* choose_hero(const std::vector<Hero*>& heroes, const std::string& prompt) {
            std::cout << prompt << "\n";
            for (std::size_t i = 0; i < heroes.size(); ++i) {
                std::cout << "  " << i + 1 << ") " << heroes[i]->name() << "\n";
            }
            return heroes[ask(">", 1, static_cast<int>(heroes.size())) - 1];
        }

        Degree skill_check(const Hero& hero, const std::string& skill, int dc, int bonus = 0) {
            const int modifier =
                (skill == "perception" ? hero.perception_modifier() : hero.skill_modifier(skill)) + bonus;
            const int fixed = hero.assurance(skill);
            const CheckResult result = check(modifier, dc, fixed >= dc ? fixed : 0);
            std::cout << "  " << hero.name() << " rolls " << skill << ": " << result.total << " vs DC " << dc
                      << ", " << to_string(result.degree) << "\n";
            return result.degree;
        }

        std::string better_skill(const Hero& hero, const std::string& first, const std::string& second) {
            return hero.skill_modifier(first) >= hero.skill_modifier(second) ? first : second;
        }

        void give_item(const std::vector<Hero*>& heroes, const std::string& item) {
            Hero& hero = *choose_hero(heroes, "Who takes the " + item + "?");
            hero.add_item(item);
        }

        void award_xp(GameState& state, int amount) {
            for (Hero* hero : state.party) hero->add_xp(amount);
            std::cout << "Each hero gains " << amount << " XP.\n";
        }

        // Value of the coins placed in one of the statue's hands; the fake is worth less.
        int hand_value(const std::set<int>& coins, int fake) {
            int value = 0;
            for (int coin : coins) value += (coin == fake) ? 1 : 2;
            return value;
        }

        std::set<int> ask_coins(const std::string& prompt, const std::set<int>& used) {
            for (;;) {
                std::cout << prompt << " ";
                std::string line;
                if (!std::getline(std::cin, line)) {
                    std::cout << "\nInput closed.\n";
                    std::exit(1);
                }
                std::set<int> hand;
                bool valid = true;
                for (char ch : line) {
                    if (ch == ' ' || ch == '\t' || ch == '\r') continue;
                    if (ch < '1' || ch > '9') {
                        valid = false;
                        break;
                    }
                    const int coin = ch - '0';
                    if (used.count(coin) != 0 || !hand.insert(coin).second) {
                        valid = false;
                        break;
                    }
                }
                if (valid) return hand;
                std::cout << "Use distinct coins 1-9 that are not in the other hand.\n";
            }
        }

        std::unique_ptr<Room> make_room(RoomInfo info) {
            switch (info.id) {
            case 1: // GM Guide p. 4
                return std::make_unique<CombatRoom>(info, 80);
            case 2: // p. 6
                return std::make_unique<CliffRoom>(info, 15, 10);
            case 3: // pp. 7-8
                return std::make_unique<CombatRoom>(
                    info, 40,
                    Loot{{{"perception", 15}}, {"shortsword with an emerald pommel (5 gp)", "healing potion"}, 0},
                    SkillDc{"acrobatics", 15});
            case 4: // p. 8
                return std::make_unique<BarricadeRoom>(info, 15, 10);
            case 5: // p. 9
                return std::make_unique<CombatRoom>(
                    info, 100, Loot{{}, {"everlight crystal", "lion shield (5 gp)"}, 0}, SkillDc{}, 4);
            case 6: // p. 10
                return std::make_unique<ShrineRoom>(info);
            case 7: // p. 11
                return std::make_unique<CombatRoom>(
                    info, 80, Loot{{{"thievery", 15}, {"athletics", 25}}, {"gold ring (5 gp)", "+1 shortsword"}, 2000});
            case 8: // p. 12
                return std::make_unique<HazardRoom>(info, falling_ceiling, 20, 18, 8);
            case 9: // pp. 12-13
                return std::make_unique<PuzzleRoom>(info);
            case 10: // p. 13
                return std::make_unique<VaultRoom>(info);
            case 11: // pp. 14-15
                return std::make_unique<CombatRoom>(info, 136, Loot{{}, {"eggshell necklace"}, 0});
            default:
                throw std::runtime_error("rooms.txt: unknown room id " + std::to_string(info.id));
            }
        }

    }

    Hazard::Hazard(std::string name, int attack_bonus, std::string damage, DamageType type)
        : name(std::move(name)), attack_bonus(attack_bonus), damage(std::move(damage)), type(type) {}

    int Hazard::strike(Character& target, int ac_bonus) const {
        const CheckResult result = check(attack_bonus, target.armor_class() + ac_bonus);
        int lost = 0;
        if (passed(result.degree)) {
            int amount = dice().roll_expression(damage);
            if (result.degree == Degree::CriticalSuccess) amount *= 2;
            lost = target.take_damage(amount, type);
        }
        std::cout << "  A " << name << " strikes at " << target.name() << ": " << result.total << " vs AC "
                  << target.armor_class() + ac_bonus << ", " << to_string(result.degree) << ", " << lost << " "
                  << to_string(type) << " damage\n";
        return lost;
    }

    void fire_central_spears(GameState& state, const std::vector<Character*>& kobold_warriors) {
        if (!state.central_spears_active) return;
        state.central_spears_active = false;
        std::cout << "Spears shoot out of the western wall!\n";
        for (Character* warrior : kobold_warriors) central_spears.strike(*warrior);
    }

    Room::Room(RoomInfo info) : info(std::move(info)) {}

    int Room::id() const { return info.id; }
    const std::string& Room::name() const { return info.name; }
    const std::vector<int>& Room::exits() const { return info.exits; }
    const std::string& Room::description() const { return info.description; }
    const std::string& Room::trigger_text() const { return info.trigger_text; }

    void Room::turn_back(GameState& state, const std::string& reason) const {
        std::cout << reason << "\n";
        state.current_room = state.previous_room;
        state.previous_room = id();
    }

    CombatRoom::CombatRoom(RoomInfo info, int xp, Loot loot, SkillDc avoid, int requires_room)
        : Room(std::move(info)), xp(xp), loot(std::move(loot)), avoid(std::move(avoid)),
          requires_room(requires_room) {}

    void CombatRoom::on_enter(GameState& state) {
        if (requires_room != 0 && state.cleared.count(requires_room) == 0) {
            turn_back(state, "The way is still blocked.");
            return;
        }
        if (state.cleared.count(id()) == 0) {
            bool fight = true;
            if (!avoid.skill.empty()) {
                fight = false;
                for (Hero* hero : state.conscious()) {
                    if (!passed(skill_check(*hero, avoid.skill, avoid.dc))) fight = true;
                }
            }
            if (!fight) {
                std::cout << "The party slips past without a fight.\n";
                if (!xp_awarded) award_xp(state, xp);
                xp_awarded = true;
                return;
            }
            if (!trigger_text().empty()) std::cout << trigger_text() << "\n";
            if (!state.start_combat(id(), state)) return;
            state.cleared.insert(id());
            if (!xp_awarded) award_xp(state, xp);
            xp_awarded = true;
        }
        for (Hero* hero : state.conscious()) {
            while (hero->has_condition(Condition::Stuck)) {
                const std::string skill = better_skill(*hero, "acrobatics", "athletics");
                if (passed(skill_check(*hero, skill, web_escape_dc))) hero->remove_condition(Condition::Stuck);
            }
        }
        if (loot_taken) return;
        bool found = loot.checks.empty();
        for (const SkillDc& attempt : loot.checks) {
            for (Hero* hero : state.conscious()) {
                if (!found && passed(skill_check(*hero, attempt.skill, attempt.dc))) found = true;
            }
        }
        if (!found) return;
        loot_taken = true;
        for (const std::string& item : loot.items) give_item(state.party, item);
        state.coins_cp += loot.coins_cp;
        if (loot.coins_cp > 0) std::cout << "The party gains " << loot.coins_cp << " cp.\n";
    }

    SkillChallengeRoom::SkillChallengeRoom(RoomInfo info, int dc, int xp) : Room(std::move(info)), dc(dc), xp(xp) {}

    void CliffRoom::on_enter(GameState& state) {
        const int top = exits().front();
        const int bottom = exits().back();
        const bool going_up = state.previous_room == bottom;
        int choice = ask(state.rope_set ? "The cliff (a rope is tied): 1 climb, 0 turn back"
                                        : "The cliff: 1 climb, 2 tie a rope first, 0 turn back",
                         0, state.rope_set ? 1 : 2);
        if (choice == 0) {
            turn_back(state, "The party turns back.");
            return;
        }
        if (choice == 2) state.rope_set = true;
        const int climb_dc = state.rope_set ? 10 : dc;
        for (Hero* hero : state.conscious()) {
            int climbed = 0; // 5-foot steps of the 10-foot cliff
            while (climbed < 2 && !hero->is_unconscious()) {
                switch (skill_check(*hero, "athletics", climb_dc)) {
                case Degree::CriticalSuccess:
                    climbed = 2;
                    break;
                case Degree::Success:
                    ++climbed;
                    break;
                case Degree::Failure:
                    break;
                case Degree::CriticalFailure: {
                    const int height = going_up ? climbed : 2 - climbed;
                    int fall_damage = 0;
                    if (height == 2) {
                        fall_damage = 5;
                    } else if (height == 1) {
                        fall_damage = 2;
                    }
                    hero->take_damage(fall_damage, DamageType::Bludgeoning);
                    if (fall_damage == 0) {
                        std::cout << "  " << hero->name() << " falls prone and takes no damage.\n";
                    } else {
                        std::cout << "  " << hero->name() << " falls and takes " << fall_damage << " damage.\n";
                    }
                    climbed = going_up ? 0 : 2;
                    break;
                }
                }
            }
        }
        if (!going_up && !state.party_defeated() && state.cleared.insert(id()).second) award_xp(state, xp);
        state.previous_room = id();
        state.current_room = going_up ? top : bottom;
    }

    void BarricadeRoom::on_enter(GameState& state) {
        if (state.cleared.count(id()) != 0) return;
        bool noisy = false;
        for (;;) {
            const int choice =
                ask("The barricade: 1 examine it, 2 smash it, 3 take it apart quietly, 0 leave it", 0, 3);
            if (choice == 0) return;
            if (choice == 1) {
                bool heard = false;
                for (Hero* hero : state.conscious()) {
                    if (passed(skill_check(*hero, "perception", dc))) heard = true;
                }
                if (heard) std::cout << "A faint clattering comes from somewhere beyond the barricade.\n";
                continue;
            }
            if (choice == 2) {
                noisy = true;
            } else {
                const Hero& hero = *choose_hero(state.conscious(), "Who takes the barricade apart?");
                noisy = !passed(skill_check(hero, better_skill(hero, "crafting", "thievery"), dc));
            }
            break;
        }
        state.barricade_noisy = noisy;
        state.cleared.insert(id());
        std::cout << (noisy ? "The barricade comes down with a crash that echoes down the side tunnel.\n"
                            : "The barricade comes apart without a sound.\n");
        if (!noisy) award_xp(state, xp);
    }

    HazardRoom::HazardRoom(RoomInfo info, const Hazard& hazard, int notice_dc, int disable_dc, int xp)
        : Room(std::move(info)), hazard(hazard), notice_dc(notice_dc), disable_dc(disable_dc), xp(xp) {}

    void HazardRoom::on_enter(GameState& state) {
        if (state.cleared.count(id()) != 0) return;
        bool noticed = false;
        for (Hero* hero : state.conscious()) {
            if (passed(skill_check(*hero, "perception", notice_dc, hero->trap_bonus()))) noticed = true;
        }
        bool triggered = !noticed;
        if (noticed) {
            std::cout << "The floor tile nearest the far door is loose: a trap.\n";
            const Hero& hero = *choose_hero(state.conscious(), "Who disables the trap?");
            for (;;) {
                const Degree degree = skill_check(hero, "thievery", disable_dc);
                if (passed(degree)) break;
                if (degree == Degree::CriticalFailure) {
                    triggered = true;
                    break;
                }
            }
        }
        if (triggered) {
            std::cout << "Stone blocks drop from the ceiling all along the hallway!\n";
            for (Hero* hero : state.party) hazard.strike(*hero, hero->trap_bonus());
        } else {
            std::cout << "The trap is disarmed.\n";
        }
        state.cleared.insert(id());
        award_xp(state, xp);
    }

    void PuzzleRoom::on_enter(GameState& state) {
        const int recall_dc = 10;
        const int coins_cp = 800; // eight real coins, 1 gp each
        const int xp = 80;
        if (state.puzzle_solved) return;
        for (Hero* hero : state.conscious()) {
            if (passed(skill_check(*hero, "religion", recall_dc))) {
                std::cout << "The statue depicts Abadar, the god of wealth and civilization.\n";
                break;
            }
        }
        while (ask("Weigh the coins? 1 yes, 0 leave them", 0, 1) == 1) {
            const int fake = dice().roll(9);
            for (int weighing = 1; weighing <= 2; ++weighing) {
                const std::set<int> left_coins = ask_coins("Coins for the left hand (for example 123):", {});
                const std::set<int> right_coins = ask_coins("Coins for the right hand:", left_coins);
                const int left = hand_value(left_coins, fake);
                const int right = hand_value(right_coins, fake);
                if (left > right) {
                    std::cout << "The left hand rises.\n";
                } else if (right > left) {
                    std::cout << "The right hand rises.\n";
                } else {
                    std::cout << "Neither hand rises.\n";
                }
            }
            if (ask("Which coin is the fake? (1-9)", 1, 9) == fake) {
                std::cout << "The real coins fall to the floor and the fake turns to lead. "
                             "The door to Area 10 swings open.\n";
                state.puzzle_solved = true;
                state.cleared.insert(id());
                state.coins_cp += coins_cp;
                std::cout << "The party gains " << coins_cp << " cp.\n";
                award_xp(state, xp);
                return;
            }
            std::cout << "Wrong. The coins vanish and reappear on the altar in a new order.\n";
        }
    }

    void ShrineRoom::on_enter(GameState& state) {
        const int ledge_dc = 10;
        const int recall_dc = 15;
        const int bowl_dc = 20;
        std::vector<Hero*> inside;
        for (Hero* hero : state.conscious()) {
            if (passed(skill_check(*hero, "athletics", ledge_dc))) inside.push_back(hero);
        }
        if (inside.empty()) {
            turn_back(state, "No one manages to climb up to the ledge.");
            return;
        }
        for (;;) {
            const int choice = ask(
                "The shrine: 1 study it, 2 cast Detect Magic, 3 drink from the bowl, 4 take the bowl, 0 done", 0, 4);
            if (choice == 0) return;
            if (choice == 1) {
                const Hero& hero = *choose_hero(inside, "Who studies the shrine?");
                if (passed(skill_check(hero, "religion", recall_dc))) {
                    std::cout << "It is a shrine to Gozreh, the god of nature and the fury of the ocean.\n";
                }
            } else if (choice == 2) {
                bool cast = false;
                for (Hero* hero : inside) {
                    if (cast || hero->magic() == nullptr) continue;
                    for (const CastOption& option : hero->magic()->options()) {
                        if (option.spell_id != spell_id::kDetectMagic) continue;
                        const CastResult result =
                            hero->magic()->cast(option.spell_id, option.min_actions, *hero, {});
                        std::cout << result.text() << "\n";
                        if (result.ok) std::cout << hero->name() << " senses the presence of magic.\n";
                        cast = true;
                    }
                }
                if (!cast) std::cout << "No one here can cast Detect Magic.\n";
            } else if (state.cleared.count(id()) != 0) {
                std::cout << "The bowl is gone.\n";
            } else if (choice == 3) {
                Hero& hero = *choose_hero(inside, "Who drinks?");
                if (!state.bowl_used.insert(hero.name()).second) {
                    std::cout << "Drinking a second time has no effect.\n";
                    continue;
                }
                std::cout << hero.name() << " regains " << hero.heal(dice().roll(8)) << " HP.\n";
                const CheckResult save = check(hero.save_modifier(SaveType::Fortitude), bowl_dc);
                std::cout << "  " << hero.name() << " rolls a Fortitude save: " << save.total << " vs DC " << bowl_dc
                          << ", " << to_string(save.degree) << "\n";
                if (passed(save.degree)) {
                    StatusEffect blessing;
                    blessing.name = "Gozreh's Blessing";
                    hero.add_effect(blessing);
                    std::cout << "The power of the ocean surges through " << hero.name()
                              << ": one critical hit can be turned into a normal hit.\n";
                } else {
                    hero.add_condition(Condition::Sickened, 1);
                    std::cout << "Waves crash through " << hero.name() << "'s stomach: sickened 1.\n";
                }
            } else {
                give_item(inside, "silver bowl (5 gp)");
                state.cleared.insert(id());
                std::cout << "Away from the altar the bowl loses its magic.\n";
            }
        }
    }

    void VaultRoom::on_enter(GameState& state) {
        const int lever_dc = 15;
        const int coins_cp = 734; // 214 cp, 22 sp and 3 gp
        const int xp = 30;
        if (!state.puzzle_solved) {
            turn_back(state, "The stone door is shut and cannot be forced.");
            return;
        }
        if (state.cleared.insert(id()).second) {
            std::cout << "The chest is unlocked.\n";
            state.coins_cp += coins_cp;
            std::cout << "The party gains " << coins_cp << " cp.\n";
            give_item(state.party, "scroll of force barrage");
            give_item(state.party, "emerald (20 gp)");
        }
        if (lever_pulled) return;
        std::cout << "A lever sticks out of the back of the chest, set to \"disarmed\".\n";
        const Hero& hero = *choose_hero(state.conscious(), "Who examines the lever?");
        if (passed(skill_check(hero, "crafting", lever_dc))) {
            std::cout << "The mechanism controls a trap hidden in Area 11.\n";
        }
        if (ask("Set the lever to \"active\"? 1 yes, 0 no", 0, 1) == 1) {
            lever_pulled = true;
            state.central_spears_active = true;
            award_xp(state, xp);
        }
    }

    std::map<int, std::unique_ptr<Room>> load_rooms(const std::string& path) {
        std::ifstream file(path);
        if (!file) throw std::runtime_error("cannot open " + path);
        std::map<int, std::unique_ptr<Room>> rooms;
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            std::istringstream fields(line);
            std::string id, level, exits, exit;
            RoomInfo info;
            std::getline(fields, id, '|');
            std::getline(fields, level, '|');
            std::getline(fields, info.name, '|');
            std::getline(fields, exits, '|');
            std::getline(fields, info.description, '|');
            std::getline(fields, info.trigger_text, '|');
            info.id = std::stoi(id);
            std::istringstream exit_list(exits);
            while (std::getline(exit_list, exit, ';')) info.exits.push_back(std::stoi(exit));
            rooms[info.id] = make_room(std::move(info));
        }
        return rooms;
    }

    Ending explore(const std::map<int, std::unique_ptr<Room>>& rooms, GameState& state) {
        for (;;) {
            Room& room = *rooms.at(state.current_room);
            std::cout << "\n== Area " << room.id() << ": " << room.name() << " ==\n" << room.description() << "\n";
            room.on_enter(state);
            if (state.party_defeated()) return Ending::Defeat;
            if (state.cleared.count(final_room) != 0) return Ending::Victory;
            if (state.current_room != room.id()) continue; // the room moved the party on or back

            std::cout << "Exits:";
            for (int exit : room.exits()) std::cout << "  " << exit << ") " << rooms.at(exit)->name();
            if (room.id() == stairs_room) std::cout << "  0) the stairs up to Otari";
            std::cout << "\n";
            int next = -1;
            while (next != 0 && std::find(room.exits().begin(), room.exits().end(), next) == room.exits().end()) {
                next = ask(">", room.id() == stairs_room ? 0 : 1, final_room);
            }
            if (next == 0) return Ending::Retreat;
            state.previous_room = room.id();
            state.current_room = next;
        }
    }

}
