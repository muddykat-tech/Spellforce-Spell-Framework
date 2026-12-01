#include "../../../api/sf_effect_functions.h"
#include "../../handlers/sf_sub_effect_handlers.h"
#include "../../core/sf_hooks.h"
#include "../../core/sf_wrappers.h"
#include "../../core/sf_modloader.h"

#include "../sf_registry.h"
#include <map>
#include <cstdio>

static std::map<uint16_t, sub_effect_handler_ptr> s_sub_effect_handler_map;

void registerSubEffectHandler(uint16_t spell_line,
                              sub_effect_handler_ptr handler)
{
    auto check = s_sub_effect_handler_map.find(spell_line);
    if (check != s_sub_effect_handler_map.end())
    {
        char message[256];
        sprintf(message,
                "%s (v%s) has replaced a Subeffect Handler [%d] (Was this on purpose?)",
                g_current_mod->mod_id, g_current_mod->mod_version, spell_line);
        log_warning(message);
    }

    s_sub_effect_handler_map[spell_line] = handler;
}

sub_effect_handler_ptr get_sub_effect_handler(uint16_t spell_line)
{
    auto it = s_sub_effect_handler_map.find(spell_line);
    if (it == s_sub_effect_handler_map.end())
    {
        // Element doesn't exist, insert the default value
        log_warning("Unknown Job ID for Spell End Effect, Assigning a default handler.");
        it = s_sub_effect_handler_map.emplace(spell_line, &default_sub_effect_handler).first;
    }
    return it->second;
}

void register_vanilla_sub_effect_handlers()
{
    registerSubEffectHandler(kGdSpellLineFireBurst, &fire_burst_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineIceBurst, &ice_burst_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineAlmightinessElementalEffect, &almightiness_elemental_effect_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineEssenceElementalEffect, &essence_elemental_effect_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFireBurstChained, &fire_burst_chained_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineIceBurstChained, &ice_burst_chained_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFireBallChained, &fire_ball_chained_sub_effect_handler);

    registerSubEffectHandler(kGdSpellLineRockBulletChained, &rock_bullet_chained_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineRockBullet, &rock_bullet_sub_effect_handler);

    registerSubEffectHandler(kGdSpellLineHealing, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineSlowness, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineLifeTap, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHypnotize, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineInflexibility, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineWeaken, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineQuickness, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFlexibility, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineStrengthen, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineRegenerate, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHallow, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineBrilliance, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineManaTap, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineSuffocation, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineInability, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineSlowFighting, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineDexterity, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineEndurance, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFastFighting, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineLifeTapAura, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFireBallEffect, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHypnotizeTower, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHealingAura, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHypnotizeTwo, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineIceArrowEffect, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineIceBlockEffect, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineFireBlockEffect, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineManaTapAura, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineEternity, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineHallowChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineLifeTapChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineManaTapChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineMutationChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineCharmChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLineShockChained, &common_sub_effect_handler);
    registerSubEffectHandler(kGdSpellLinePainChained, &common_sub_effect_handler);
}
