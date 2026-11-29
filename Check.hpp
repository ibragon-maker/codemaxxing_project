#pragma once

#include "otari/character.h"

namespace otari {

    struct CheckResult {
        Degree degree;
        int natural; // the d20; 0 when Assurance replaced the roll
        int total;
    };

    // The one shared check routine: skill checks against a DC, attack rolls against AC, saving throws.
    // A fixed_result above 0 is Assurance and replaces the roll.
    inline CheckResult check(int modifier, int dc, int fixed_result = 0) {
        const int natural = fixed_result > 0 ? 0 : dice().d20();
        const int total = fixed_result > 0 ? fixed_result : natural + modifier;
        int degree = 0;
        if (total >= dc + 10) {
            degree = 3;
        } else if (total >= dc) {
            degree = 2;
        } else if (total > dc - 10) {
            degree = 1;
        }
        if (natural == 20 && degree < 3) ++degree;
        if (natural == 1 && degree > 0) --degree;
        return {static_cast<Degree>(degree), natural, total};
    }

    inline bool passed(Degree degree) { return degree >= Degree::Success; }

    // Basic save: none / half / full / double.
    inline int basic_save_damage(Degree save, int damage) {
        switch (save) {
        case Degree::CriticalSuccess: return 0;
        case Degree::Success: return damage / 2;
        case Degree::Failure: return damage;
        case Degree::CriticalFailure: return damage * 2;
        }
        return damage;
    }

}
