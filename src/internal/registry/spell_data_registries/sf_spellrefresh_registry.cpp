#include "../../core/sf_hooks.h"
#include "../../core/sf_wrappers.h"
#include "../../core/sf_modloader.h"
#include "../../handlers/sf_spellrefresh_handlers.h"

#include "sf_spellrefresh_registry.h"
#include "sf_spelltype_registry.h"
#include "../sf_registry.h"
#include <map>
#include <cstdio>

static std::map<uint16_t, refresh_handler_ptr> s_spellrefresh_handler_map;

void registerSpellRefreshHandler(uint16_t spell_line, refresh_handler_ptr handler)
{
    auto check = s_spellrefresh_handler_map.find(spell_line);
    if (check != s_spellrefresh_handler_map.end())
    {
        log_debug(DEBUG_HIGH, "%s (v%s) has replaced an Spell Refresh Handler [%d] (Was this on purpose?)",
                  g_current_mod->mod_id, g_current_mod->mod_version, spell_line);
    }
    s_spellrefresh_handler_map[spell_line] = handler;
}

refresh_handler_ptr get_spell_refresh(uint16_t spell_line)
{
    auto it = s_spellrefresh_handler_map.find(spell_line);
    if (it == s_spellrefresh_handler_map.end())
    {
        log_debug(DEBUG_HIGH, "Unknown Spell Line ID [%d] for Spell Refresh Handler", spell_line);
        it = s_spellrefresh_handler_map.emplace(spell_line, &first_block_refresh_handler).first;
    }
    return it->second;
}

void register_vanilla_spell_refresh_handlers()
{
    // Vanilla spell refresh handlers
    int firstblock_cases[] = {
        kGdSpellLineInvulnerability,
        kGdSpellLineFireShield,
        kGdSpellLineIceShield,
        kGdSpellLineHypnotize,
        kGdSpellLinePetrify,
        kGdSpellLineDeathGrasp,
        kGdSpellLineDarkBanishing,
        kGdSpellLineRemediless,
        kGdSpellLineThornShield,
        kGdSpellLineRegenerate,
        kGdSpellLineConfuse,
        kGdSpellLineAmok,
        kGdSpellLineConservation,
        kGdSpellLineAbilityBenefactions,
        kGdSpellLineAbilityBlessing,
        kGdSpellLineAbilityTrueShot,
        kGdSpellLineAbilitySteelSkin,
        kGdSpellLineAbilitySalvo,
        kGdSpellLineHypnotizeTower,
        kGdSpellLineProtectionBlack,
        kGdSpellLineHypnotizeTwo,
        kGdSpellLineRoots,
        kGdSpellLineVoodoo,
        kGdSpellLineAbilityRiposte,
        kGdSpellLineAbilityCriticalHits,
    };

    int vanilla_domination_cases[] = {kGdSpellLineCharmAnimal, kGdSpellLineDominateAnimal, kGdSpellLineDominate, kGdSpellLineCharm, kGdSpellLineDominateUndead, kGdSpellLineCharmChained};

    for (uint32_t i = 0; i < sizeof(firstblock_cases) / sizeof(firstblock_cases[0]); i++)
    {
        registerSpellRefreshHandler(firstblock_cases[i], &first_block_refresh_handler);
    }

    registerSpellRefreshHandler(kGdSpellLineSlowness, &slowness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineDecay, &decay_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineInflexibility, &inflexibility_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineWeaken, &weaken_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineQuickness, &quickness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineGuard, &guard_refresh_handler); // Guard (54)
    registerSpellRefreshHandler(kGdSpellLineDecayArea, &decay_area_refresh_handler); // DecayArea (17)
    registerSpellRefreshHandler(kGdSpellLineFlexibility, &flexibility_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineStrengthen, &strength_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineRetention, &brilliance_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineBrilliance, &brilliance_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineSuffocation, &suffocation_refresh_handler); // 99 and 100 in ghidra switch case respectivly
    registerSpellRefreshHandler(kGdSpellLineInability, &inablility_refresh_handler);  // ^
    registerSpellRefreshHandler(kGdSpellLineSlowFighting, &slow_fighting_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineDexterity, &dexterity_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineEndurance, &endurance_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineFastFighting, &fast_fighting_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineCharisma, &charisma_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineEnlightenment, &enlightenment_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineMeltResistance, &melt_resistance_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineChillResistance, &chill_resistance_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineEssenceBlack, &black_almightness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineEssenceWhite, &white_almightness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineAlmightinessBlack, &black_almightness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineAlmightinessWhite, &white_almightness_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineMutation, &mutation_refresh_handler); // 199 in ghidra switch case
    registerSpellRefreshHandler(kGdSpellLineEternity, &eternity_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineMutationChained, &mutation_refresh_handler);

    registerSpellRefreshHandler(kGdSpellLineAbilityWarCry, &warcry_berserk_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineAbilityBerserk, &warcry_berserk_refresh_handler);

    registerSpellRefreshHandler(kGdSpellLineAbilityPatronize, &patronize_shelter_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineAbilityShelter, &patronize_shelter_refresh_handler);

    registerSpellRefreshHandler(kGdSpellLineAbilityEndurance, &endurance_durability_refresh_handler);
    registerSpellRefreshHandler(kGdSpellLineAbilityDurability, &endurance_durability_refresh_handler);

    registerSpellRefreshHandler(kGdSpellLinePestilence, &pestilence_refresh_handler);

    for (uint32_t i = 0; i < sizeof(vanilla_domination_cases) / sizeof(vanilla_domination_cases[0]); i++)
    {
        registerSpellRefreshHandler(vanilla_domination_cases[i],
                                    &domination_spell_refresh_handler);
    }

    registerSpellRefreshHandler(kGdSpellLineManaShield, &case_da_refresh_handler);
}
