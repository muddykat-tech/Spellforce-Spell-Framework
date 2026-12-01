
#include "sf_spellend_registry.h"
#include "../../core/sf_wrappers.h"
#include "../../handlers/sf_spellend_handlers.h"
#include "../../core/sf_modloader.h"

#include <iostream>
#include <map>
#include <cstdint>

static std::map<uint16_t, handler_ptr> s_spellend_handler_map;

void registerSpellEndHandler(uint16_t spell_line, handler_ptr handler)
{
    auto check = s_spellend_handler_map.find(spell_line);
    if (check != s_spellend_handler_map.end())
    {
        char message[256];
        sprintf(message,
                "%s (v%s) has replaced an End Handler [%d] (Was this on purpose?)",
                g_current_mod->mod_id, g_current_mod->mod_version, spell_line);
        log_warning_level(DEBUG_LOW, message);
    }

    s_spellend_handler_map[spell_line] = handler;
}

handler_ptr get_spell_end(uint16_t spell_line)
{
    auto it = s_spellend_handler_map.find(spell_line);
    if (it == s_spellend_handler_map.end())
    {
        // Element doesn't exist, insert the default value
        /* char message[256];
           sprintf(message, "Unknown Spell Line [%d] for Spell End Effect, Assigning a default handler.", spell_line);
           log_warning(message);*/
        it = s_spellend_handler_map.emplace(spell_line, &default_end_handler).first;
    }
    return it->second;
}

void register_vanilla_spell_end_handlers()
{
    // As we define ALL of the end handlers ourself inside sf_spellend_handlers.cpp, we do NOT need to initialize them
    // here. (unlike sf_spelleffect_registry.cpp)

    // Basic Spells that use OnSpellRemove and the default handlers
    registerSpellEndHandler(kGdSpellLineSlowness, &slowness_end_handler);
    registerSpellEndHandler(kGdSpellLineDecay, &decay1_end_handler);
    registerSpellEndHandler(kGdSpellLineInflexibility, &inflexibility_end_handler);
    registerSpellEndHandler(kGdSpellLineWeaken, &weaken_end_handler);
    registerSpellEndHandler(kGdSpellLineQuickness, &quickness_end_handler);
    registerSpellEndHandler(kGdSpellLineGuard, &guard_end_handler); // Guard (54)
    registerSpellEndHandler(kGdSpellLineFlexibility, &flexibility_end_handler);
    registerSpellEndHandler(kGdSpellLineStrengthen, &strength_end_handler);
    registerSpellEndHandler(kGdSpellLineRetention, &brilliance_end_handler);
    registerSpellEndHandler(kGdSpellLineBrilliance, &brilliance_end_handler);
    registerSpellEndHandler(kGdSpellLineSuffocation, &suffocation_end_handler); // 99 and 100 in ghidra switch case respectivly
    registerSpellEndHandler(kGdSpellLineInability, &inablility_end_handler);  // ^
    registerSpellEndHandler(kGdSpellLineSlowFighting, &slow_fighting_end_handler);
    registerSpellEndHandler(kGdSpellLineDexterity, &dexterity_end_handler);
    registerSpellEndHandler(kGdSpellLineEndurance, &edurance_end_handler);
    registerSpellEndHandler(kGdSpellLineFastFighting, &fast_fighting_end_handler);
    registerSpellEndHandler(kGdSpellLineCharisma, &charisma_end_handler);
    registerSpellEndHandler(kGdSpellLineEnlightenment, &enlightenment_end_handler);
    registerSpellEndHandler(kGdSpellLineMeltResistance, &melt_resistance_end_handler);
    registerSpellEndHandler(kGdSpellLineChillResistance, &chill_resistance_end_handler);
    registerSpellEndHandler(kGdSpellLineEssenceBlack, &black_almightness_end_handler);
    registerSpellEndHandler(kGdSpellLineEssenceWhite, &white_almightness_end_handler);
    registerSpellEndHandler(kGdSpellLineAlmightinessWhite, &white_almightness_end_handler);
    registerSpellEndHandler(kGdSpellLineAlmightinessBlack, &black_almightness_end_handler);
    registerSpellEndHandler(kGdSpellLineMutation, &mutation_end_handler); // 199 in ghidra switch case
    registerSpellEndHandler(kGdSpellLineEternity, &eternity_end_handler);
    registerSpellEndHandler(kGdSpellLineMutationChained, &mutation_end_handler);
    registerSpellEndHandler(kGdSpellLineFeetClay, &clay_feet_end_handler);

    // invulnerability, illuminate, remediless, unkn (85) and demoralization
    registerSpellEndHandler(kGdSpellLineInvulnerability, &common_handler_check_battle);
    registerSpellEndHandler(kGdSpellLineIlluminate, &common_handler_check_battle);
    registerSpellEndHandler(kGdSpellLineRemediless, &common_handler_check_battle);
    registerSpellEndHandler(kGdSpellLineBerserk, &common_handler_check_battle);
    registerSpellEndHandler(kGdSpellLineDemoralization, &common_handler_check_battle);

    // Freeze, Petrify
    registerSpellEndHandler(kGdSpellLineFreeze, &common_handler_check_unfreeze);
    registerSpellEndHandler(kGdSpellLinePetrify, &common_handler_check_unfreeze);

    registerSpellEndHandler(kGdSpellLineFog, &fog_end_handler);

    // Fireshield, Fiegn Death and Manashield
    registerSpellEndHandler(kGdSpellLineFireShield, &common_handler_job_battle_check);
    registerSpellEndHandler(kGdSpellLineFeignDeath, &common_handler_job_battle_check);
    registerSpellEndHandler(kGdSpellLineManaShield, &common_handler_job_battle_check);

    // Next block in switch
    registerSpellEndHandler(kGdSpellLineIceBurst, &common_handler_unfreeze);
    registerSpellEndHandler(kGdSpellLineIceShieldStun, &common_handler_unfreeze);
    registerSpellEndHandler(kGdSpellLineIceburstTower, &common_handler_unfreeze);
    registerSpellEndHandler(kGdSpellLineIceArrowEffect, &common_handler_unfreeze);
    registerSpellEndHandler(kGdSpellLineIceBlockEffect, &common_handler_unfreeze);
    registerSpellEndHandler(kGdSpellLineIceBurstChained, &common_handler_unfreeze);

    registerSpellEndHandler(kGdSpellLineIceShield, &common_handler_job_battle_check2);
    registerSpellEndHandler(kGdSpellLineThornShield, &common_handler_job_battle_check2);
    registerSpellEndHandler(kGdSpellLineInvisibility, &common_handler_job_battle_check2);

    // Goto section in switch
    // DecayArea (17) (was common_handler_done: vanilla AOE-group leak)
    registerSpellEndHandler(kGdSpellLineDecayArea, &decay_area_end_handler);
    // Area lines 37/38/40/49/51/53 are not stamped on figures anymore
    // (mass-applicator jobs spawn the single-target pair instead); with no
    // registration an empty job falls back to default_end_handler
    // (removeDLLNode + Done(0)), which is harmless.
    registerSpellEndHandler(kGdSpellLineWeakenArea, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineRainOfFire, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineBlizzard, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineAcidCloud, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineStoneRain, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineFireResistance, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainHallow, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainPain, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainLifetap, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineDarknessArea, &common_handler_done); // 200 in ghidra switch case
    registerSpellEndHandler(kGdSpellLineChainMutation, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainFireburst, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainFireball, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainIceburst, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineFreezeArea, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainRockBullet, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainCharm, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainShock, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineHypnotizeArea, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineConfuseArea, &common_handler_done);
    registerSpellEndHandler(kGdSpellLineChainManatap, &common_handler_done);

    registerSpellEndHandler(kGdSpellLineHypnotize, &common_handler_check_unfreeze2);
    registerSpellEndHandler(kGdSpellLineHypnotizeTower, &common_handler_check_unfreeze2);
    registerSpellEndHandler(kGdSpellLineHypnotizeTwo, &common_handler_check_unfreeze2);

    // Case 0x48 (FUN_007b410) -> break;
    // Case 0x4f (FUN_007b360) -> break;
}
