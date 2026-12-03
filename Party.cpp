// make_party() is kept apart from Player.cpp because it calls make_spellcaster(),
// which lives in the provided libotari_spells library. Link that library with this file.

#include "Player.hpp"

namespace otari {

    Party make_party() {
        Party party;
        party.valeros = std::make_unique<Fighter>();
        party.kyra = std::make_unique<Cleric>(make_spellcaster(Cleric::spell_config()));
        party.merisiel = std::make_unique<Rogue>();
        party.ezren = std::make_unique<Wizard>(make_spellcaster(Wizard::spell_config()));
        return party;
    }

}
