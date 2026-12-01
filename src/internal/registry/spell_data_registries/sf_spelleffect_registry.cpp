#include "sf_spelleffect_registry.h"
#include "../../core/sf_wrappers.h"
#include "../../core/sf_modloader.h"
#include "../../handlers/sf_spelleffect_handlers.h"

#include <iostream>
#include <map>
#include <cstdint>

static std::map<uint16_t, handler_ptr> s_effect_handler_map;

void registerEffectHandler(uint16_t spell_job, handler_ptr handler)
{
    auto check = s_effect_handler_map.find(spell_job);
    if (check != s_effect_handler_map.end())
    {
        char message[256];
        sprintf(message,
                "%s (v%s) has replaced an Effect Handler [%d] (Was this on purpose?)",
                g_current_mod->mod_id, g_current_mod->mod_version, spell_job);
        log_warning_level(DEBUG_LOW, message);
    }
    s_effect_handler_map[spell_job] = handler;
}

handler_ptr get_spell_effect(uint16_t spell_job)
{
    auto it = s_effect_handler_map.find(spell_job);
    if (it == s_effect_handler_map.end())
    {
        char message[256];
        sprintf(message,
                "%s Unknown Job ID [%d], No effect handler registered.",
                g_current_mod->mod_id, spell_job);
        log_warning(message);
        return NULL;
    }
    return it->second;
}

void register_vanilla_effect_handlers()
{
    // initialize the functions see sf_spelleffect_handlers

    registerEffectHandler(kGdSpellJobFireburst, effect_fireburst_handler);
    registerEffectHandler(kGdSpellJobHealing, effect_healing_handler);
    registerEffectHandler(kGdSpellJobDeath, effect_death_handler);
    registerEffectHandler(kGdSpellJobPoison, effect_poison_handler);
    registerEffectHandler(kGdSpellJobCurePoison, effect_cure_poison_handler);
    registerEffectHandler(kGdSpellJobInvulerability, effect_invulnerability_handler);
    registerEffectHandler(kGdSpellJobUnknown1, effect_unknown1_handler);
    registerEffectHandler(kGdSpellJobIcestrike1, effect_icestrike1_handler);
    registerEffectHandler(kGdSpellJobFog, effect_fog_handler);
    registerEffectHandler(kGdSpellJobStone, effect_stone_handler);
    registerEffectHandler(kGdSpellJobSlowness, effect_slowness_handler);
    registerEffectHandler(kGdSpellJobFreeze, effect_freeze_handler);
    registerEffectHandler(kGdSpellJobDecay, effect_decay_handler);
    registerEffectHandler(kGdSpellJobPain, effect_pain_handler);
    registerEffectHandler(kGdSpellJobIceShield, effect_iceshield_handler);
    registerEffectHandler(kGdSpellJobIlluminate, effect_illuminate_handler);
    registerEffectHandler(kGdSpellJobFireBall1, effect_fireball1_handler);
    registerEffectHandler(kGdSpellJobFireShield1, effect_fireshield1_handler);
    registerEffectHandler(kGdSpellJobIceShield2, effect_iceshield2_handler);
    registerEffectHandler(kGdSpellJobLifetap, effect_lifetap_handler);
    // DecayArea (17) (vanilla pointer effect_decay2_handler removed)
    registerEffectHandler(kGdSpellJobDecay2, &effect_decay_area);
    registerEffectHandler(kGdSpellJobIceshield3, effect_iceshield3_handler);
    registerEffectHandler(kGdSpellJobSummon, effect_summon_handler);
    registerEffectHandler(kGdSpellJobPetrify, effect_petrify_handler);
    registerEffectHandler(kGdSpellJobPestilence, effect_pestilence_handler);
    registerEffectHandler(kGdSpellJobCureDisease, effect_cure_disease_handler);
    registerEffectHandler(kGdSpellJobPainArea, effect_pain_area_handler);
    registerEffectHandler(kGdSpellJobDeathGrasp, effect_death_grasp_handler);
    registerEffectHandler(kGdSpellJobInflexibility, effect_inflexibility_handler);
    registerEffectHandler(kGdSpellJobDetectMagic, effect_detect_magic_handler);
    registerEffectHandler(kGdSpellJobWeaken, effect_weaken_handler);
    registerEffectHandler(kGdSpellJobDarkBanishing, effect_dark_banishing_handler);
    // Area lines 37/38/40/49/51/53 share the two mass-applicator jobs:
    // 0x21 debuff family, 0x29 buff family (jobs are mutually exclusive).
    registerEffectHandler(kGdSpellJobSlownessArea, &aoe_debuff_effect_handler);
    registerEffectHandler(kGdSpellJobWeakenArea, effect_weaken_area_handler);
    registerEffectHandler(kGdSpellJobRemediless, effect_remediless_handler);
    registerEffectHandler(kGdSpellJobHealingArea, effect_healing_area_handler);
    registerEffectHandler(kGdSpellJobSentinelHealing, effect_sentinel_healing_handler);
    registerEffectHandler(kGdSpellJobQuickness, effect_quickness_handler);
    registerEffectHandler(kGdSpellJobQuicknessArea, &aoe_buff_effect_handler);
    registerEffectHandler(kGdSpellJobThornshield, effect_thornshield_handler);
    registerEffectHandler(kGdSpellJobFlexibility, effect_flexibility_handler);
    registerEffectHandler(kGdSpellJobStrength, effect_strength_handler);
    registerEffectHandler(kGdSpellJobGuard, &effect_guard);
    registerEffectHandler(kGdSpellJobRegenerate, effect_regenerate_handler);
    registerEffectHandler(kGdSpellJobHallow, effect_hallow_handler);
    registerEffectHandler(kGdSpellJobFireshield2, effect_fireshield2_handler);
    registerEffectHandler(kGdSpellJobThorns, effect_thorns_handler);
    registerEffectHandler(kGdSpellJobRaiseDead, effect_raise_dead_handler);
    registerEffectHandler(kGdSpellJobForget, effect_forget_handler);
    registerEffectHandler(kGdSpellJobRetention, effect_retention_handler);
    registerEffectHandler(kGdSpellJobBrilliance, effect_brilliance_handler);
    registerEffectHandler(kGdSpellJobSacrificeMana, effect_sacrifice_mana_handler);
    registerEffectHandler(kGdSpellJobManaTap, effect_manatap_handler);
    registerEffectHandler(kGdSpellJobManaDrain, effect_manadrain_handler);
    registerEffectHandler(kGdSpellJobAmok, effect_amok_handler);
    registerEffectHandler(kGdSpellJobConfuse, effect_confuse_handler);
    registerEffectHandler(kGdSpellJobDisrupt, effect_disrupt_handler);
    registerEffectHandler(kGdSpellJobAcidCloud, effect_acid_cloud_handler);
    registerEffectHandler(kGdSpellJobRainOfFire, effect_rain_of_fire_handler);
    registerEffectHandler(kGdSpellJobShock, effect_shock_handler);
    registerEffectHandler(kGdSpellJobBlizzard, effect_blizzard_handler);
    registerEffectHandler(kGdSpellJobRainOfStone, effect_rain_of_stone_handler);
    registerEffectHandler(kGdSpellJobCharmAnimal, effect_charm_animal_handler);
    registerEffectHandler(kGdSpellJobInvisibility, effect_invisibility_handler);
    registerEffectHandler(kGdSpellJobExtinct, effect_extinct_handler);
    registerEffectHandler(kGdSpellJobRemoveCurse, effect_remove_curse_handler);
    registerEffectHandler(kGdSpellJobAura, effect_aura_handler);
    registerEffectHandler(kGdSpellJobSuffocation, effect_suffocation_handler);
    registerEffectHandler(kGdSpellJobSlowFighting, effect_slow_fighting_handler);
    registerEffectHandler(kGdSpellJobInability, effect_inability_handler);
    registerEffectHandler(kGdSpellJobSuicideDeath, effect_suicide_death_handler);
    registerEffectHandler(kGdSpellJobEndurance, effect_endurance_handler);
    registerEffectHandler(kGdSpellJobFastFighting, effect_fast_fighting_handler);
    registerEffectHandler(kGdSpellJobDexterity, effect_dexterity_handler);
    registerEffectHandler(kGdSpellJobSuicideHeal, effect_suicide_heal_handler);
    registerEffectHandler(kGdSpellJobDispelWhiteAura, effect_dispel_white_aura_handler);
    registerEffectHandler(kGdSpellJobDispelBlackAura, effect_dispel_black_aura_handler);
    registerEffectHandler(kGdSpellJobDominateAnimal, effect_dominate_animal_handler);
    registerEffectHandler(kGdSpellJobWave, effect_wave_handler);
    registerEffectHandler(kGdSpellJobRockBullet, effect_rock_bullet_handler);
    registerEffectHandler(kGdSpellJobMeltResistance, effect_melt_resistance_handler);
    registerEffectHandler(kGdSpellJobChillResistance, effect_chill_resistance_handler);
    registerEffectHandler(kGdSpellJobCharisma, effect_charisma_handler);
    registerEffectHandler(kGdSpellJobEnlightement, effect_enlightement_handler);
    registerEffectHandler(kGdSpellJobMeditation, effect_meditation_handler);
    registerEffectHandler(kGdSpellJobShockwave, effect_shockwave_handler);
    registerEffectHandler(kGdSpellJobBefriend, effect_befriend_handler);
    registerEffectHandler(kGdSpellJobDominate, effect_dominate_handler);
    registerEffectHandler(kGdSpellJobCharm, effect_charm_handler);
    registerEffectHandler(kGdSpellJobTowerArrow, effect_tower_arrow_handler);
    registerEffectHandler(kGdSpellJobHealingAura, effect_healing_aura_handler);
    registerEffectHandler(kGdSpellJobIceStrike2, effect_icestrike2_handler);
    registerEffectHandler(kGdSpellJobDistract, effect_distract_handler);
    registerEffectHandler(kGdSpellJobDetectMetal, effect_detect_metal_handler);
    registerEffectHandler(kGdSpellJobConservation, effect_conservation_handler);
    registerEffectHandler(kGdSpellJobLifeTapAura, effect_lifetap_aura_handler);
    registerEffectHandler(kGdSpellJobFireball2, effect_fireball2_handler);
    registerEffectHandler(kGdSpellJobSelfIllusion, effect_self_illusion_handler);
    registerEffectHandler(kGdSpellJobAbilityWarCry, effect_ability_warcry_handler);
    registerEffectHandler(kGdSpellJobAbilityBenefactions, effect_ability_benefactions_handler);
    registerEffectHandler(kGdSpellJobAbilityPatronize, effect_ability_patronize_handler);
    registerEffectHandler(kGdSpellJobAbilityEndurance, effect_ability_endurance_handler);
    registerEffectHandler(kGdSpellJobAbilityBerserk, effect_ability_berserk_handler);
    registerEffectHandler(kGdSpellJobAbilityBoons, effect_ability_boons_handler);
    registerEffectHandler(kGdSpellJobAbilityShelter, effect_ability_shelter_handler);
    registerEffectHandler(kGdSpellJobAbilityDurability, effect_ability_durability_handler);
    registerEffectHandler(kGdSpellJobAbilityTrueShot, effect_ability_trueshot_handler);
    registerEffectHandler(kGdSpellJobAbilitySteelskin, effect_ability_steelskin_handler);
    registerEffectHandler(kGdSpellJobAbilitySalvo, effect_ability_salvo_handler);
    registerEffectHandler(kGdSpellJobSpark, effect_spark_handler);
    registerEffectHandler(kGdSpellJobDemoralization, effect_demoralization_handler);
    registerEffectHandler(kGdSpellJobHypnotize, effect_hypnotize_handler);
    registerEffectHandler(kGdSpellJobTowerPain, effect_tower_pain_handler);
    registerEffectHandler(kGdSpellJobTowerStone, effect_tower_stone_handler);
    registerEffectHandler(kGdSpellJobCloakOfNor, effect_cloak_of_nor_handler);
    registerEffectHandler(kGdSpellJobFeignDeath, effect_feign_death_handler);
    registerEffectHandler(kGdSpellJobDominateBreak, effect_dominate_break_handler);
    registerEffectHandler(kGdSpellJobDisenchant, effect_disenchant_handler);
    registerEffectHandler(Unknown2_0x7d, effect_unknown2_handler);
    registerEffectHandler(kGdSpellJobIce1, effect_ice1_handler);
    registerEffectHandler(kGdSpellJobIce2, effect_ice2_handler);
    registerEffectHandler(kGdSpellJobFireBullet, effect_firebullet_handler);
    registerEffectHandler(kGdSpellJobTowerExtinct, effect_tower_extinct_handler);
    registerEffectHandler(kGdSpellJobManaTapAura, effect_manatap_aura_handler);
    registerEffectHandler(kGdSpellJobFireResistance, effect_fire_resistance_handler);
    registerEffectHandler(kGdSpellJobEssenceBlack, effect_essence_black_handler);
    registerEffectHandler(kGdSpellJobAlmightinessBlack, effect_almightiness_black_handler);
    registerEffectHandler(kGdSpellJobEssenceWhite, effect_essence_white_handler);
    registerEffectHandler(kGdSpellJobAlmightinessWhite, effect_almightiness_white_handler);
    registerEffectHandler(kGdSpellJobEssenceElemental, effect_essence_elemental_handler);
    registerEffectHandler(kGdSpellJobAlmightinessElemental, effect_almightiness_elemental_handler);
    registerEffectHandler(kGdSpellJobEssenceMental, effect_essence_mental_handler);
    registerEffectHandler(kGdSpellJobAlmightinessMental, effect_almightiness_mental_handler);
    registerEffectHandler(kGdSpellJobEssenceElemental2, effect_essence_elemental2_handler);
    registerEffectHandler(kGdSpellJobAlmightinessMental2, effect_almightiness_elemental2_handler);
    registerEffectHandler(kGdSpellJobAssistance, effect_assistance_handler);
    registerEffectHandler(kGdSpellJobHolyTouch, effect_holy_touch_handler);
    registerEffectHandler(kGdSpellJobRootsArea, effect_roots_area_handler);
    registerEffectHandler(kGdSpellJobEternity, effect_eternity_handler);
    registerEffectHandler(kGdSpellJobCannibalize, effect_cannibalize_handler);
    registerEffectHandler(kGdSpellJobDominateUndead, effect_dominate_undead_handler);
    registerEffectHandler(kGdSpellJobDarknessArea, effect_darkness_area_handler);
    registerEffectHandler(kGdSpellJobFreezeArea, effect_freeze_area_handler);
    registerEffectHandler(kGdSpellJobShiftMana, effect_shift_mana_handler);
    registerEffectHandler(kGdSpellJobRevenge, effect_revenge_handler);
    registerEffectHandler(kGdSpellJobTorture, effect_torture_handler);
    registerEffectHandler(kGdSpellJobReinforcement, effect_reinforcement_handler);
    registerEffectHandler(kGdSpellJobHypnotizeArea, effect_hypnotize_area_handler);
    registerEffectHandler(kGdSpellJobFeetOfClay, effect_feet_of_clay_handler);
    registerEffectHandler(kGdSpellJobConfuseArea, effect_confuse_area_handler);
    registerEffectHandler(kGdSpellJobMutation, effect_mutation_handler);
    registerEffectHandler(kGdSpellJobAbilityShiftLife, effect_ability_shift_life_handler);
    registerEffectHandler(kGdSpellJobAbilityRiposte, effect_ability_riposte_handler);
    registerEffectHandler(kGdSpellJobAbilityCriticalHits, effect_ability_critical_hits_handler);
    registerEffectHandler(kGdSpellJobAbilityManashield, effect_manashield_handler);
    registerEffectHandler(kGdSpellJobChain, effect_chain_handler);
    registerEffectHandler(kGdSpellJobRoots, effect_roots_handler);
    registerEffectHandler(kGdSpellJobMirage, effect_mirage_handler);
    registerEffectHandler(kGdSpellJobFakeSpellOneFigure, effect_fake_spell_one_figure_handler);
    registerEffectHandler(kGdSpellJobFeedback, effect_feedback_handler);
    registerEffectHandler(kGdSpellJobSiegeAura, effect_siege_aura_handler);

}
