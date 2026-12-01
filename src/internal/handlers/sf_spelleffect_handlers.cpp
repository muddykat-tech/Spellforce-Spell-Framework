#include "sf_spelleffect_handlers.h"
#include "../core/sf_wrappers.h"
#include "../registry/spell_data_registries/sf_spelleffect_registry.h"
#include <cstdio>
#include <vector>
#include <algorithm>

handler_ptr effect_ability_benefactions_handler;
handler_ptr effect_ability_berserk_handler;
handler_ptr effect_ability_boons_handler;
handler_ptr effect_ability_critical_hits_handler;
handler_ptr effect_ability_durability_handler;
handler_ptr effect_ability_endurance_handler;
handler_ptr effect_ability_patronize_handler;
handler_ptr effect_ability_riposte_handler;
handler_ptr effect_ability_salvo_handler;
handler_ptr effect_ability_shelter_handler;
handler_ptr effect_ability_shift_life_handler;
handler_ptr effect_ability_steelskin_handler;
handler_ptr effect_ability_trueshot_handler;
handler_ptr effect_ability_warcry_handler;
handler_ptr effect_acid_cloud_handler;
handler_ptr effect_almightiness_black_handler;
handler_ptr effect_almightiness_elemental_handler;
handler_ptr effect_almightiness_elemental2_handler;
handler_ptr effect_almightiness_mental_handler;
handler_ptr effect_almightiness_white_handler;
handler_ptr effect_amok_handler;
handler_ptr effect_tower_arrow_handler;
handler_ptr effect_assistance_handler;
handler_ptr effect_aura_handler;
handler_ptr effect_siege_aura_handler;
handler_ptr effect_befriend_handler;
handler_ptr effect_unknown1_handler;
handler_ptr effect_blizzard_handler;
handler_ptr effect_brilliance_handler;
handler_ptr effect_cannibalize_handler;
handler_ptr effect_chain_handler;
handler_ptr effect_charisma_handler;
handler_ptr effect_charm_handler;
handler_ptr effect_charm_animal_handler;
handler_ptr effect_chill_resistance_handler;
handler_ptr effect_confuse_handler;
handler_ptr effect_confuse_area_handler;
handler_ptr effect_conservation_handler;
handler_ptr effect_cure_disease_handler;
handler_ptr effect_cure_poison_handler;
handler_ptr effect_dark_banishing_handler;
handler_ptr effect_darkness_area_handler;
handler_ptr effect_death_handler;
handler_ptr effect_death_grasp_handler;
handler_ptr effect_decay_handler;
handler_ptr effect_demoralization_handler;
handler_ptr effect_detect_magic_handler;
handler_ptr effect_detect_metal_handler;
handler_ptr effect_dexterity_handler;
handler_ptr effect_disenchant_handler;
handler_ptr effect_dispel_black_aura_handler;
handler_ptr effect_dispel_white_aura_handler;
handler_ptr effect_disrupt_handler;
handler_ptr effect_distract_handler;
handler_ptr effect_dominate_break_handler;
handler_ptr effect_dominate_handler;
handler_ptr effect_dominate_animal_handler;
handler_ptr effect_dominate_undead_handler;
handler_ptr effect_endurance_handler;
handler_ptr effect_enlightement_handler;
handler_ptr effect_essence_black_handler;
handler_ptr effect_essence_elemental_handler;
handler_ptr effect_essence_elemental2_handler;
handler_ptr effect_essence_mental_handler;
handler_ptr effect_essence_white_handler;
handler_ptr effect_eternity_handler;
handler_ptr effect_extinct_handler;
handler_ptr effect_tower_extinct_handler;
handler_ptr effect_fake_spell_one_figure_handler;
handler_ptr effect_fast_fighting_handler;
handler_ptr effect_feet_of_clay_handler;
handler_ptr effect_feign_death_handler;
handler_ptr effect_fireball1_handler;
handler_ptr effect_fireball2_handler;
handler_ptr effect_firebullet_handler;
handler_ptr effect_fireburst_handler;
handler_ptr effect_fire_resistance_handler;
handler_ptr effect_fireshield1_handler;
handler_ptr effect_fireshield2_handler;
handler_ptr effect_flexibility_handler;
handler_ptr effect_fog_handler;
handler_ptr effect_forget_handler;
handler_ptr effect_freeze_handler;
handler_ptr effect_freeze_area_handler;
handler_ptr effect_hallow_handler;
handler_ptr effect_healing_handler;
handler_ptr effect_healing_area_handler;
handler_ptr effect_unknown2_handler;
handler_ptr effect_healing_aura_handler;
handler_ptr effect_holy_touch_handler;
handler_ptr effect_iceshield_handler;
handler_ptr effect_hypnotize_area_handler;
handler_ptr effect_hypnotize_handler;
handler_ptr effect_ice1_handler;
handler_ptr effect_ice2_handler;
handler_ptr effect_icestrike1_handler;
handler_ptr effect_iceshield2_handler;
handler_ptr effect_iceshield3_handler;
handler_ptr effect_icestrike2_handler;
handler_ptr effect_illuminate_handler;
handler_ptr effect_inability_handler;
handler_ptr effect_inflexibility_handler;
handler_ptr effect_invisibility_handler;
handler_ptr effect_invulnerability_handler;
handler_ptr effect_lifetap_handler;
handler_ptr effect_lifetap_aura_handler;
handler_ptr effect_manadrain_handler;
handler_ptr effect_manashield_handler;
handler_ptr effect_manatap_handler;
handler_ptr effect_manatap_aura_handler;
handler_ptr effect_meditation_handler;
handler_ptr effect_melt_resistance_handler;
handler_ptr effect_mirage_handler;
handler_ptr effect_mutation_handler;
handler_ptr effect_pain_handler;
handler_ptr effect_pain_area_handler;
handler_ptr effect_tower_pain_handler;
handler_ptr effect_pestilence_handler;
handler_ptr effect_petrify_handler;
handler_ptr effect_poison_handler;
handler_ptr effect_cloak_of_nor_handler;
handler_ptr effect_quickness_handler;
handler_ptr effect_rain_of_fire_handler;
handler_ptr effect_raise_dead_handler;
handler_ptr effect_regenerate_handler;
handler_ptr effect_reinforcement_handler;
handler_ptr effect_remediless_handler;
handler_ptr effect_remove_curse_handler;
handler_ptr effect_retention_handler;
handler_ptr effect_revenge_handler;
handler_ptr effect_rock_bullet_handler;
handler_ptr effect_roots_handler;
handler_ptr effect_roots_area_handler;
handler_ptr effect_sacrifice_mana_handler;
handler_ptr effect_self_illusion_handler;
handler_ptr effect_sentinel_healing_handler;
handler_ptr effect_shift_mana_handler;
handler_ptr effect_shock_handler;
handler_ptr effect_shockwave_handler;
handler_ptr effect_slow_fighting_handler;
handler_ptr effect_slowness_handler;
handler_ptr effect_spark_handler;
handler_ptr effect_stone_handler;
handler_ptr effect_rain_of_stone_handler;
handler_ptr effect_tower_stone_handler;
handler_ptr effect_strength_handler;
handler_ptr effect_suffocation_handler;
handler_ptr effect_suicide_death_handler;
handler_ptr effect_suicide_heal_handler;
handler_ptr effect_summon_handler;
handler_ptr effect_thornshield_handler;
handler_ptr effect_thorns_handler;
handler_ptr effect_torture_handler;
handler_ptr effect_feedback_handler;
handler_ptr effect_wave_handler;
handler_ptr effect_weaken_handler;
handler_ptr effect_weaken_area_handler;


extern SpellFunctions spellAPI;
extern EffectFunctions effectAPI;
extern FigureFunctions figureAPI;
extern ToolboxFunctions toolboxAPI;
extern IteratorFunctions iteratorAPI;
extern BuildingFunctions buildingAPI;
extern AiFunctions aiAPI;

typedef uint16_t (__thiscall *reserveFigure_ptr)(SF_CGdFigureToolbox *_this, uint16_t x, uint16_t y, uint16_t owner,
                                                 CGdResourceFigureStats *stats, CGdFigureTask task, uint16_t param6);
reserveFigure_ptr reserveFigure;

void __thiscall apply_aura_effect(SF_CGdSpell *_this, uint16_t spell_index, uint16_t sub_spell_index,
                                  uint16_t source_index,
                                  uint16_t target_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    SF_Rectangle rect;
    SF_Coord center = {0,0};
    spellAPI.getTargetsRectangle(_this, &rect, spell_index, 0, &center);
    SF_CGdTargetData target_data;
    target_data.entity_index = target_index;
    target_data.entity_type = 1;
    target_data.position = {0,0};

    SF_CGdTargetData source_data;
    source_data.entity_index = source_index;
    source_data.entity_type = 1;
    source_data.position = {0,0};
    SF_Coord caster_pos = _this->CGdFigure->figures[source_index].position;
    SF_Coord target_pos = _this->CGdFigure->figures[target_index].position;
    uint32_t distance = toolboxAPI.getDistance(&caster_pos, &target_pos);
    distance = (distance * 1400) / 4000;
    if (distance == 0)
    {
        distance = 1;
    }
    uint16_t effect_index = effectAPI.addEffect(_this->CGdEffect, kGdEffectAuraResolve,
                                                &source_data, &target_data,
                                                _this->OpaqueClass->current_step, distance,
                                                &rect);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_INDEX, spell_index);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_ID, spell->spell_id);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SUBSPELL_ID, sub_spell_index);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_TYPE, 1);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_INDEX, source_index);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_TYPE2, 1);
    effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_INDEX2, target_index);
}

void __thiscall effect_conservation(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
//  uint16_t source_index = spell->source.entity_index;
    uint16_t target_index = spell->target.entity_index;


    if ((_this->CGdFigure->figures[target_index].owner != (uint16_t)(-1)) &&
        ((_this->CGdFigure->figures[target_index].flags & (IS_DEAD|RESESRVED_ONLY)) == 0))
    {
        if (spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1) == 1)
        {
            if (spellAPI.checkCanApply(_this, spell_index))
            {
                SF_CGdResourceSpell spell_data;
                spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
                spellAPI.setXData(_this, spell_index, SPELL_CONSERVATION_SHIELD, spell_data.params[0]);
                _this->CGdFigure->figures[target_index].flags |= F_CHECK_SPELLS_BEFORE_CHECK_BATTLE;
                _this->CGdFigure->figures[target_index].flags |= F_CHECK_SPELLS_BEFORE_JOB;
                spell->flags |= CHECK_SPELLS_BEFORE_CHECK_BATTLE;
                spell->flags |= CHECK_SPELLS_BEFORE_JOB2;
                spell->to_do_count = 20;
                spellAPI.addSpellHitEffect(_this, spell_index, target_index, 0);
                return;
            }
        }
        else
        {
            uint32_t shield = spellAPI.getXData(_this, spell_index, SPELL_CONSERVATION_SHIELD);
            if (shield != 0)
            {
                SF_CGdResourceSpell spell_data;
                spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
                uint32_t total_ticks = (spell_data.params[1] * 10) / 20000 - 1;
                if (spellAPI.getXData(_this, spell_index, SPELL_TICK_COUNT_AUX) <= total_ticks)
                {
                    spell->to_do_count = 20;
                    return;
                }
            }
            sf_end_spell_now(_this, spell_index, false);
            return;
        }
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

void __thiscall effect_ability_warcry(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t source_index = spell->source.entity_index;

    if (spell->target.entity_type == 1)
    {
        uint32_t tick_count =  spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
        if (tick_count == 1)
        {
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);

            _this->active_spell_list[spell_index].to_do_count = (spell_data.params[0] * 10) / 1000;

            SF_Coord caster_pos = _this->CGdFigure->figures[source_index].position;
            //spellAPI.getTargetsRectangle(_this, &rect, spell_index, spell_data.params[3], &caster_pos);

            SF_CGdTargetData source_data;
            source_data.entity_index = source_index;
            source_data.entity_type = 1;
            source_data.position = {0,0};

            spellAPI.addSpellVisualEffect(_this, spell_index, kGdEffectSpellHitTarget, &source_data, 100, 0);

            _this->CGdFigure->figures[source_index].flags |=  F_CHECK_SPELLS_BEFORE_JOB;
            spell->flags |= CHECK_SPELLS_BEFORE_JOB2;

            CGdFigureIterator iter;
            iteratorAPI.setupFigureIterator(&iter, _this);
            iteratorAPI.iteratorSetArea(&iter,  &caster_pos, spell_data.params[3]);
            std::vector<uint16_t> targets;
            std::vector<uint16_t> meh_targets;
            uint16_t next_figure = iteratorAPI.getNextFigure(&iter);
            while (next_figure != 0)
            {
                if ((_this->CGdFigure->figures[next_figure].owner != (uint16_t)(-1)) &&
                    ((_this->CGdFigure->figures[next_figure].flags & (IS_DEAD|RESESRVED_ONLY)) == 0))
                {
                    if ((next_figure != source_index) &&
                        (toolboxAPI.figuresCheckFriendly(_this->CGdFigureToolBox, source_index, next_figure)) &&
                        (toolboxAPI.isTargetable(_this->CGdFigureToolBox, next_figure)) &&
                        (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, next_figure, kGdSpellLineAbilityWarCry)))
                    {
                        if (toolboxAPI.isUnitMelee(_this->CGdFigureToolBox, next_figure))
                        {
                            targets.push_back(next_figure);
                        }
                        else
                        {
                            meh_targets.push_back(next_figure);
                        }

                    }
                }
                if (targets.size() < spell_data.params[2])
                {
                    next_figure = iteratorAPI.getNextFigure(&iter);
                }
                else
                {
                    break;
                }
            }
            iteratorAPI.disposeFigureIterator(&iter);
            if (targets.size() < spell_data.params[2])
            {
                uint16_t count = spell_data.params[2] - targets.size();
                while (meh_targets.size() > 0 && count > 0)
                {
                    uint16_t add_target = meh_targets.back();
                    targets.push_back(add_target);
                    meh_targets.pop_back();
                    count--;
                }
            }
            while (targets.size() > 0)
            {
                uint16_t target_index = targets.back();

                _this->CGdFigure->figures[target_index].flags |=  F_CHECK_SPELLS_BEFORE_JOB;

                SF_CGdTargetData target_data;
                target_data.entity_index = target_index;
                target_data.entity_type = 1;
                target_data.position = {0,0};
                spellAPI.addSpellVisualEffect(_this, spell_index, kGdEffectSpellHitTarget, &target_data, 100, 0);
                toolboxAPI.attachSpellToFigure(_this->CGdFigureToolBox, target_index, spell_index);
                targets.pop_back();
            }
            return;
        }
        for (int i = 1; i <= _this->CGdFigure->max_used; i++)
        {
            if ((_this->CGdFigure->figures[i].owner != (uint16_t)(-1)) &&
                ((_this->CGdFigure->figures[i].flags & (IS_DEAD|RESESRVED_ONLY)) == 0))
            {
                if (toolboxAPI.removeSpellFromList(_this->CGdFigureToolBox, i, spell_index))
                {
                    spellAPI.figTryClrCHkSPlBfrJob2(_this, spell_index);
                }
            }
        }
        spellAPI.setEffectDone(_this, spell_index, 0);
    }

}

/**
 * aura_attach_first_tick - First-tick aura setup on the caster.
 * @_this: spell manager instance
 * @spell_index: index of the aura spell in the active spell list
 * @source_index: figure index of the aura caster
 *
 * Gate on the caster owner/flags, then on the first tick
 * (SPELL_TICK_COUNT_AUX reaches 1) mark the caster AURA_RUNNING,
 * create the visual effect on the caster and link it via xdata
 * (EFFECT_EFFECT_INDEX, EFFECT_SPELL_INDEX, EFFECT_SPELL_ID).
 *
 * Return: true when the first-tick attach path ran
 */
static bool aura_attach_first_tick(SF_CGdSpell *_this, uint16_t spell_index, uint16_t source_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    if ((_this->CGdFigure->figures[source_index].owner != (uint16_t)(-1)) &&
        ((*(uint8_t *)(&_this->CGdFigure->figures[source_index].flags) & 0xa) == 0))
    {
        uint32_t tick = spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
        if (tick == 1)
        {
            _this->CGdFigure->figures[source_index].flags |= AURA_RUNNING;
            SF_CGdTargetData source_data;
            source_data.entity_index = source_index;
            source_data.entity_type = 1;
            source_data.position = {0,0};
            SF_Rectangle rect = {0, 0};
            uint16_t effect_index = effectAPI.addEffect(_this->CGdEffect, kGdEffectSpellHitTarget, &source_data,
                                                        &source_data,
                                                        _this->OpaqueClass->current_step, 0, &rect);

            spellAPI.setXData(_this, spell_index, EFFECT_EFFECT_INDEX, effect_index);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_INDEX, spell_index);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_ID, spell->spell_id);
            return true;
        }
    }
    return false;
}

/**
 * aura_detach - Full aura teardown on the caster.
 * @_this: spell manager instance
 * @spell_index: index of the aura spell in the active spell list
 * @source_index: figure index of the aura caster
 *
 * Clear AURA_RUNNING on the living caster (owner gate), end the visual
 * effect referenced by EFFECT_EFFECT_INDEX and reset that xdata slot to 0.
 *
 * Not static: core call-sites live in two translation units
 * (sf_spelleffect_handlers.cpp and sf_spellend_handlers.cpp) --
 * same criterion as the spell-end helper in sf_wrappers.c.
 */
void aura_detach(SF_CGdSpell *_this, uint16_t spell_index, uint16_t source_index)
{
    if ((_this->CGdFigure->figures[source_index].owner != (uint16_t)(-1)) &&
        ((_this->CGdFigure->figures[source_index].flags & (IS_DEAD | RESESRVED_ONLY)) == 0))
    {
        _this->CGdFigure->figures[source_index].flags &= ~AURA_RUNNING;
    }
    uint16_t effect_index = spellAPI.getXData(_this, spell_index, EFFECT_EFFECT_INDEX);
    if (effect_index != 0)
    {
        effectAPI.tryEndEffect(_this->CGdEffect, effect_index);
    }
    spellAPI.setXData(_this, spell_index, EFFECT_EFFECT_INDEX, 0);
}

void __thiscall effect_aura (SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    SF_CGdResourceSpell spell_data;
    uint16_t source_index = spell->source.entity_index;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
    uint16_t sub_effect_id = spell_data.params[6];
    SF_CGdResourceSpell sub_spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &sub_spell_data, sub_effect_id);
    _this->active_spell_list[spell_index].to_do_count = (spell_data.params[0] * 10) / 1000;

    if (spell->source.entity_type == 1)
    {
        aura_attach_first_tick(_this, spell_index, source_index);

        uint16_t current_mp = figureAPI.getCurrentStat(_this->CGdFigure, source_index, MANA);
        uint16_t aura_target_type = spell_data.params[5];
        uint16_t manacost = spell_data.params[8];
        if (_this->CGdFigure->figures[source_index].set_type == 7)
        {
            manacost -= ((manacost * 33) / 100);
        }
        if (current_mp >= manacost)
        {
            SF_Coord caster_pos = _this->CGdFigure->figures[source_index].position;
            CGdFigureIterator iter;
            iteratorAPI.setupFigureIterator(&iter, _this);
            iteratorAPI.iteratorSetArea(&iter,  &caster_pos, spell_data.params[2]);
            std::vector<uint16_t> targets;
            /* AuraHealing tick selection: the
             * sub-spell heal volume params[0] is the candidate floor, the
             * effective deficits collected here choose the tick's target. */
            const uint32_t aura_healing_volume = sub_spell_data.params[0];
            std::vector<uint32_t> aura_healing_deficits;
            uint16_t target_index = iteratorAPI.getNextFigure(&iter);
            while (target_index != 0)
            {
                if ((_this->CGdFigure->figures[target_index].owner != (uint16_t)(-1)) &&
                    ((*(uint8_t *)(&_this->CGdFigure->figures[target_index].flags) & 0xa) == 0))
                {
                    //allied auras
                    if (aura_target_type == 1)
                    {
                        if (!toolboxAPI.figuresCheckHostile(_this->CGdFigureToolBox, source_index, target_index))
                        {
                            if (_this->CGdFigure->figures[target_index].owner ==
                                _this->CGdFigure->figures[source_index].owner)
                            {
                                //special logic here
                                if (spell->spell_line == kGdSpellLineAuraHealing)
                                {
                                    uint32_t missing_hp = _this->CGdFigure->figures[target_index].health.missing_val;
                                    uint32_t incoming_sum = sumIncomingHealFromList(_this->CGdFigure,
                                                                                    _this->CGdResource,
                                                                                    target_index) +
                                                            sumIncomingPendingHealsAllFigures(_this->CGdFigure,
                                                                                              _this->CGdResource,
                                                                                              _this->CGdFigureToolBox,
                                                                                              target_index);
                                    uint32_t effective_deficit =
                                        (missing_hp > incoming_sum) ? (missing_hp - incoming_sum) : 0u;
                                    if ((effective_deficit >= aura_healing_volume) &&
                                        (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                                                  kGdSpellLineRemediless)))
                                    {
                                        targets.push_back(target_index);
                                        aura_healing_deficits.push_back(effective_deficit);
                                    }
                                    target_index = iteratorAPI.getNextFigure(&iter);
                                    continue;
                                }

                                if (spell->spell_line == kGdSpellLineAuraRegeneration)
                                {
                                    uint16_t missing_hp = _this->CGdFigure->figures[target_index].health.missing_val;
                                    if ((missing_hp != 0) &&
                                        (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                                                  sub_spell_data.spell_line_id)))
                                    {
                                        targets.push_back(target_index);
                                    }
                                    target_index = iteratorAPI.getNextFigure(&iter);
                                    continue;
                                }

                                if (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                                             sub_spell_data.spell_line_id))
                                {
                                    if ((spell->spell_line == kGdSpellLineAuraFastWalking) ||
                                        figureAPI.isWarrior(_this->CGdFigure, target_index))
                                    {
                                        targets.push_back(target_index);
                                    }
                                }
                            }
                        }
                    }
                    //hostile auras
                    if (aura_target_type == 2)
                    {
                        if (toolboxAPI.figuresCheckHostile(_this->CGdFigureToolBox, source_index, target_index))
                        {
                            if (toolboxAPI.isTargetable(_this->CGdFigureToolBox, target_index))
                            {
                                if (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                                             sub_spell_data.spell_line_id))
                                {
                                    targets.push_back(target_index);
                                }
                            }
                        }
                    }

                }
                target_index = iteratorAPI.getNextFigure(&iter);
            }
            if (!targets.empty())
            {
                uint16_t aura_target = 0;
                if (spell->spell_line == kGdSpellLineAuraHealing)
                {
                    /* Best-by-effective-deficit selection (deliberate
                     * divergence from vanilla): the tick
                     * heals the candidate whose wound stays largest after all
                     * incoming healing (missing - list - scan, saturating),
                     * instead of the previous enemy-proximity x health-percent
                     * heuristic (vanilla picked the lowest health percent).
                     * One formula with healing_aura_ai_handler; deficits are
                     * carried from the collection loop - no re-measurement.
                     * First candidate wins ties. */
                    uint32_t best_deficit = 0;
                    for (uint32_t j = 0; j < targets.size(); j++)
                    {
                        if ((j == 0) || (aura_healing_deficits.at(j) > best_deficit))
                        {
                            best_deficit = aura_healing_deficits.at(j);
                            aura_target = targets.at(j);
                        }
                    }
                }
                if (spell->spell_line == kGdSpellLineAuraRegeneration)
                {
                    uint16_t sec_prio = 0;
                    uint16_t prio = 0;

                    for (uint32_t j = 0; j < targets.size(); j++)
                    {
                        target_index = targets.at(j);
                        sec_prio = (100 - figureAPI.getCurrentHealthPercent(_this->CGdFigure, target_index));
                        if (sec_prio > prio)
                        {
                            prio = sec_prio;
                            aura_target = target_index;
                        }
                    }
                }
                if (aura_target == 0)
                {
                    uint16_t value = spellAPI.getRandom(_this->OpaqueClass, targets.size()-1);
                    aura_target = targets.at(value);
                }
                apply_aura_effect(_this, spell_index, sub_effect_id, source_index, aura_target);
                figureAPI.subMana(_this->CGdFigure, source_index, manacost);
            }
            iteratorAPI.disposeFigureIterator(&iter);
            return;
        }
        else
        {
            return;
        }
        // Dead code carried over as-is from the pre-refactor detach block:
        // unreachable after the if/else above, do not "fix" - kept verbatim on purpose.
        aura_detach(_this, spell_index, source_index);
    }
    spellAPI.setXData(_this, spell_index, EFFECT_EFFECT_INDEX, 0);
    spellAPI.setEffectDone(_this, spell_index, 0);
    return;
}

//fix for aura set
void __thiscall effect_siege_aura (SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    SF_CGdResourceSpell spell_data;
    uint16_t source_index = spell->source.entity_index;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
    SF_CGdTargetData source_data;
    source_data.entity_index = source_index;
    source_data.entity_type = 1;
    source_data.position = {0,0};
    _this->active_spell_list[spell_index].to_do_count = (spell_data.params[0] * 10) / 1000;
    if (spell->source.entity_type == 1)
    {
        aura_attach_first_tick(_this, spell_index, source_index);
    }
    uint16_t current_mp = figureAPI.getCurrentStat(_this->CGdFigure, source_index, MANA);
    uint16_t aura_target_type = spell_data.params[5];
    //Aura target type is either 1 or 2 for valid auras! IDK wtf is 3, but that's valid too? ~UnSchtalch
    if ((aura_target_type > 0) && (aura_target_type <= 3) && (current_mp >= spell_data.params[8]))
    {
        SF_Coord caster_pos;
        caster_pos.X = _this->CGdFigure->figures[source_index].position.X;
        caster_pos.Y = _this->CGdFigure->figures[source_index].position.Y;
        CGdBuildingIterator iter;
        iteratorAPI.buildingIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
        iteratorAPI.buildingIteratorSetPointers(&iter, _this->CGdBuilding, _this->CGdTile, _this->CGdWorld);
        //Types are similar, to a point, but I do need to cast it

        iteratorAPI.iteratorSetArea((CGdFigureIterator *)&iter, &caster_pos, spell_data.params[2]+10);
        uint16_t building_index = iteratorAPI.getNextBuilding(&iter);
        uint16_t min_distance = 0xffff;
        uint16_t target_building = 0;
        while (building_index != 0)
        {
            //Since it's siege auras, they won't have allied buildings as targets. So I DO skip section with 1
            if (_this->CGdBuilding->buildings[building_index].owner !=
                _this->CGdFigure->figures[source_index].owner)
            {
                if (buildingAPI.buildingCheckHostile(_this->CGdBuildingToolbox, source_index, building_index))
                {
                    if (_this->CGdBuilding->buildings[building_index].health_current != 0)
                    {
                        SF_Rectangle building_rect;
                        buildingAPI.getBuildingClosestVertex(_this->CGdBuildingToolbox, (SF_Coord *) &building_rect,
                                                             building_index,
                                                             source_index, 1);
                        SF_Coord building_pos = *(SF_Coord *)&building_rect.partA;
                        uint16_t current_distance = toolboxAPI.getDistance(&caster_pos, &building_pos);
                        if ((current_distance < min_distance) && (current_distance <= spell_data.params[2]))
                        {
                            min_distance = current_distance;
                            target_building = building_index;
                        }
                    }
                }
            }
            building_index = iteratorAPI.getNextBuilding(&iter);
        }
        if (target_building != 0)
        {
            SF_CGdTargetData building_data;
            building_data.entity_index = target_building;
            building_data.entity_type = 2;
            building_data.position = {0,0};
            SF_Rectangle rect = {0,0};
            uint16_t effect_index = effectAPI.addEffect(_this->CGdEffect, kGdEffectSpellHitTarget,
                                                        &source_data, &building_data,
                                                        _this->OpaqueClass->current_step, 0x14, &rect);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_INDEX, spell_index);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_ID, spell->spell_id);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_PHYSICAL_DAMAGE,
                                     spell_data.params[7]);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ADD_SUBSPELL, 1);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_TYPE, 1);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_INDEX, source_index);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_TYPE2, 2);
            effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_ENTITY_INDEX2, target_building);
        }
        iteratorAPI.disposeFigureIterator((CGdFigureIterator *)&iter);
        return;
    }
    aura_detach(_this, spell_index, source_index);
    spellAPI.setEffectDone(_this, spell_index, 0);
    return;
}

void __thiscall setWeaponStats(SF_CGdFigure *_this, uint16_t figure_id, uint8_t slot, SF_CGdFigureWeaponStats *stats)
{
    if (slot < 2)
    {
        _this->figures[figure_id].weapon_stats[slot].max_dmg = stats->max_dmg;
        _this->figures[figure_id].weapon_stats[slot].min_dmg = stats->min_dmg;
        _this->figures[figure_id].weapon_stats[slot].max_rng = stats->max_rng;
        _this->figures[figure_id].weapon_stats[slot].min_rng = stats->min_rng;

        _this->figures[figure_id].weapon_stats[slot].wpn_mat = stats->wpn_mat;
        _this->figures[figure_id].weapon_stats[slot].wpn_spd = stats->wpn_spd;
        _this->figures[figure_id].weapon_stats[slot].wpn_type = stats->wpn_type;

    }
}

void __thiscall getWeaponStats(SF_CGdFigure *_this, uint16_t figure_id, uint8_t slot, SF_CGdFigureWeaponStats *stats)
{
    if (slot < 2)
    {
        stats->max_dmg = _this->figures[figure_id].weapon_stats[slot].max_dmg;
        stats->min_dmg = _this->figures[figure_id].weapon_stats[slot].min_dmg;
        stats->max_rng = _this->figures[figure_id].weapon_stats[slot].max_rng;
        stats->min_rng = _this->figures[figure_id].weapon_stats[slot].min_rng;
        stats->wpn_mat = _this->figures[figure_id].weapon_stats[slot].wpn_mat;
        stats->wpn_spd = _this->figures[figure_id].weapon_stats[slot].wpn_spd;
        stats->wpn_type = _this->figures[figure_id].weapon_stats[slot].wpn_type;

    }
}


void __thiscall effect_self_illusion(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    if (spell->target.entity_type == 1)
    {
        SF_CGdResourceSpell spell_data;
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);

        uint16_t source_index = spell->source.entity_index;

        uint16_t existing_clones = 0;
        for (int i = 1; i <= _this->CGdFigure->max_used; i++)
        {
            GdFigure *figure = &_this->CGdFigure->figures[i];
            if (((figure->flags & ILLUSION) != 0) &&
                (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, i, kGdSpellLineSelfIllusion)) &&
                (figure->master_figure == source_index))
            {
                existing_clones++;
            }
        }
        uint16_t current_tick = spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
        if (current_tick == 1)
        {
            CGdResourceFigureStats stats;
            memset(&stats, 0, sizeof(CGdResourceFigureStats));

            uint16_t scale_factor = spell_data.params[1];
            uint16_t summon_count = spell_data.params[0];

            stats.level = _this->CGdFigure->figures[source_index].level;
            stats.race = _this->CGdFigure->figures[source_index].race;
            stats.head = _this->CGdFigure->figures[source_index].head;

            for (int i = 0; i< 10; i++)
            {
                stats.abilities[i].id = 0xff;
                stats.abilities[i].spec = 0xff;
                stats.abilities[i].level = 0xff;
            }
            if ((_this->CGdFigure->figures[source_index].flags & FEMALE) != 0)
            {
                stats.unit_flags |= 1;
            }

            stats.agility = _this->CGdFigure->figures[source_index].agility.base_val;
            stats.dexterity = _this->CGdFigure->figures[source_index].dexterity.base_val;
            stats.charisma = _this->CGdFigure->figures[source_index].charisma.base_val;
            stats.strength = _this->CGdFigure->figures[source_index].strength.base_val;
            stats.stamina = (_this->CGdFigure->figures[source_index].stamina.base_val * scale_factor) / 100;
            stats.intelligence = _this->CGdFigure->figures[source_index].intelligence.base_val;
            stats.wisdom = _this->CGdFigure->figures[source_index].wisdom.base_val;

            stats.ires = _this->CGdFigure->figures[source_index].resistance_ice.base_val;
            stats.fres = _this->CGdFigure->figures[source_index].resistance_fire.base_val;
            stats.bres = _this->CGdFigure->figures[source_index].resistance_black.base_val;
            stats.mres = _this->CGdFigure->figures[source_index].resistance_mental.base_val;

            stats.fspeed = _this->CGdFigure->figures[source_index].fight_speed.base_val;
            stats.wspeed = _this->CGdFigure->figures[source_index].walk_speed.base_val;
            stats.cspeed = _this->CGdFigure->figures[source_index].cast_speed.base_val;
            stats.scaling = _this->CGdFigure->figures[source_index].scaling;

            /* Recast refresh: every living clone of this caster is healed back to full
             * (subHealth with a negative amount), the missing ones are spawned below.
             * Loop bound is inclusive: the newest figure carries the max_used index. */
            for (int i = 1; i <= _this->CGdFigure->max_used; i++)
            {
                GdFigure *figure = &_this->CGdFigure->figures[i];
                if (((figure->flags & ILLUSION) != 0) &&
                    (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, i, kGdSpellLineSelfIllusion)) &&
                    (figure->master_figure == source_index))
                {
                    uint16_t hp_current = figureAPI.getCurrentStat(_this->CGdFigure, i, HEALTH);
                    uint16_t hp_max = figureAPI.getMaxStat(_this->CGdFigure, i, HEALTH);
                    if (hp_current < hp_max)
                    {
                        figureAPI.subHealth(_this->CGdFigure, i, -(int32_t)(hp_max - hp_current));
                    }
                }
            }

            uint16_t to_spawn = 0;
            if (summon_count > existing_clones)
            {
                to_spawn = summon_count - existing_clones;
            }

            if (to_spawn == 0)
            {
                /* Clone cap reached: nothing left to do for this cast - terminate it
                 * instead of attaching a duplicate upkeep instance. */
                spellAPI.removeDLLNode(_this, spell_index);
                spellAPI.setEffectDone(_this, spell_index, 0);
                return;
            }

            for (int i = 0; i < to_spawn; i++)
                {
                    SF_Coord caster_pos = _this->CGdFigure->figures[source_index].position;
                    SF_Coord initial_offset = {1,10};
                    SF_Coord figure_pos = {0,0};
                    //uint16_t sector = _this->CGdWorld->cells[caster_pos.Y * 400 + caster_pos.X].sector;

                    if (toolboxAPI.findClosestFreePosition(_this->CGdWorldToolBox, &caster_pos, &initial_offset,
                                                           (uint16_t)(-1), &figure_pos))
                    {
                        uint16_t figure_index = reserveFigure(_this->CGdFigureToolBox, figure_pos.X, figure_pos.Y,
                                                              _this->CGdFigure->figures[source_index].owner, &stats,
                                                              TASK_NPC, 0x1c);
                        if (figure_index != 0)
                        {
                            GdFigure *figure = &_this->CGdFigure->figures[figure_index];
                            figure->flags |= ILLUSION;
                            figure->master_figure = source_index;
                            figureAPI.setJob(_this->CGdFigureJobs, figure_index, kGdJobPetIdle);
                            figureAPI.setTask(_this->CGdFigure, figure_index, TASK_PET);
                            SF_CGdFigureWeaponStats weapon_stats;

                            getWeaponStats(_this->CGdFigure, source_index, 0, &weapon_stats);
                            weapon_stats.min_dmg = 0;
                            weapon_stats.max_dmg = 0;
                            setWeaponStats(_this->CGdFigure, figure_index, 0, &weapon_stats);

                            getWeaponStats(_this->CGdFigure, source_index, 1, &weapon_stats);
                            weapon_stats.min_dmg = 0;
                            weapon_stats.max_dmg = 0;
                            setWeaponStats(_this->CGdFigure, figure_index, 1, &weapon_stats);

                            for (int j = 0; j < 15; j++)
                            {
                                SF_SGtFigureAction action;
                                aiAPI.getFigureAction(_this->CGdFigure, &action, source_index, j);
                                if ((action.type != 0xFFFF) && (action.type >= 10000))
                                {
                                    figureAPI.addAction(_this->CGdFigure, figure_index, &action);
                                }
                            }
                            for (int j = 0; j < 16; j++)
                            {
                                uint16_t eq_id = _this->CGdFigure->figures[source_index].equipment[j];
                                figure->equipment[j] = eq_id;
                            }
                            uint16_t armour = figureAPI.getCurrentStat(_this->CGdFigure, source_index, ARMOR);
                            figure->armor.base_val = (armour * scale_factor) / 100;

                            SF_CGdTargetData source;
                            source.entity_index = source_index;
                            source.entity_type = 1;
                            source.position = {0,0};

                            SF_CGdTargetData target;
                            target.entity_index = figure_index;
                            target.entity_type = 1;
                            target.position = {0,0};

                            SF_Rectangle rect = {0,0};

                            uint16_t effect_index = effectAPI.addEffect(_this->CGdEffect, kGdEffectSpellHitTarget,
                                                                        &source,
                                                                        &target, _this->OpaqueClass->current_step, 0,
                                                                        &rect);
                            if (effect_index !=0 )
                            {
                                effectAPI.setEffectXData(_this->CGdEffect, effect_index, EFFECT_SPELL_ID,
                                                         spell->spell_id);
                            }
                            toolboxAPI.attachSpellToFigure(_this->CGdFigureToolBox, figure_index, spell_index);
                        }
                    }
                }
                spell->to_do_count = (spell_data.params[2] * 10) / 1000;
                return;
        }
        if (existing_clones != 0)
        {
            uint16_t current_mana = figureAPI.getCurrentStat(_this->CGdFigure, source_index, MANA);
            if (current_mana < spell_data.params[3])
            {
                for (int i = 1; i <= _this->CGdFigure->max_used; i++)
                {
                    GdFigure *figure = &_this->CGdFigure->figures[i];
                    if (((figure->flags & ILLUSION) != 0) &&
                        (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, i, kGdSpellLineSelfIllusion)) &&
                        (figure->master_figure == source_index))
                    {


                        spellAPI.addSpellHitEffect(_this, spell_index, i, 0);
                        toolboxAPI.dealDamage(_this->CGdFigureToolBox, source_index, i, 0x7FFF, 1, 0, 0);
                    }

                }
            }
            else
            {
                figureAPI.subMana(_this->CGdFigure, source_index, spell_data.params[3]);
                spell->to_do_count = (spell_data.params[2] * 10) / 1000;
                return;
            }
        }
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

typedef struct
{
    uint16_t figure_id;
    uint32_t missing_hp;
} healing_entry;

void __thiscall effect_ability_benefactions(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t target_index = spell->target.entity_index;
    if ((spell->target.entity_type == 1) && (target_index != 0))
    {
        SF_CGdResourceSpell spell_data;
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
        uint16_t heal = spell_data.params[0];
        uint16_t unit_count = spell_data.params[1];
        uint16_t radius = spell_data.params[2];

        if (!toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, kGdSpellLineRemediless))
        {
            uint16_t current_hp = figureAPI.getCurrentStat(_this->CGdFigure, target_index, HEALTH);
            uint16_t max_hp = figureAPI.getMaxStat(_this->CGdFigure, target_index, HEALTH);

            if (current_hp <= max_hp)
            {
                int16_t heal_amount = (heal * max_hp) / 100;
                if (max_hp - current_hp < heal_amount)
                {
                    heal_amount = max_hp - current_hp;
                }
                spellAPI.addSpellHitEffect(_this, spell_index, target_index, 10);
                figureAPI.subHealth(_this->CGdFigure, target_index, -heal_amount);
            }
        }

        CGdFigureIterator iter;
        iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff,0x3ff );
        iteratorAPI.figureIteratorSetPointers(&iter, _this->CGdFigure, _this->CGdTile, _this->CGdWorld);

        iteratorAPI.iteratorSetArea(&iter, &_this->CGdFigure->figures[target_index].position, radius);

        std::vector<healing_entry> healing_targets;
        uint16_t next_figure = iteratorAPI.getNextFigure(&iter);
        while (next_figure != 0)
        {
            if ((figureAPI.isAlive(_this->CGdFigure, next_figure)) &&
                (toolboxAPI.figuresCheckFriendly(_this->CGdFigureToolBox, target_index, next_figure)))
            {
                uint16_t current_hp = figureAPI.getCurrentStat(_this->CGdFigure, next_figure, HEALTH);
                uint16_t max_hp = figureAPI.getMaxStat(_this->CGdFigure, next_figure, HEALTH);
                if (current_hp < max_hp)
                {
                    healing_entry entry = {next_figure, max_hp - current_hp};
                    healing_targets.push_back(entry);
                }
            }
            next_figure = iteratorAPI.getNextFigure(&iter);
        }
        std::sort(healing_targets.begin(), healing_targets.end(), [](const healing_entry& a, const healing_entry& b)
        {
            return a.missing_hp > b.missing_hp;
        });
        iteratorAPI.disposeFigureIterator(&iter);
        for (uint32_t i = 0; i < healing_targets.size(); i++)
        {
            if (i > unit_count)
            {
                break;
            }
            if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,  healing_targets[i].figure_id,
                                        kGdSpellLineRemediless))
            {
                continue;
            }
            uint16_t current_hp = figureAPI.getCurrentStat(_this->CGdFigure, healing_targets[i].figure_id, HEALTH);
            uint16_t max_hp = figureAPI.getMaxStat(_this->CGdFigure, healing_targets[i].figure_id, HEALTH);

            uint16_t heal_amount = (heal * max_hp) / 100;
            if (max_hp - current_hp < heal_amount)
            {
                heal_amount = max_hp - current_hp;
            }

            spellAPI.addSpellHitEffect(_this, spell_index, healing_targets[i].figure_id, 10);
            figureAPI.subHealth(_this->CGdFigure, healing_targets[i].figure_id, -heal_amount);
        }
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

//hotfix for firebane
//TODO: fix some stuff about hasSpellOnIt
void __thiscall effect_fire_resistance (SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
    uint16_t source_index = spell->source.entity_index;
    if (spell->target.entity_type == 5)
    {
        uint32_t tick = spellAPI.getXData(_this, spell_index, SPELL_TICK_COUNT_AUX);

        if (tick == 0)
        {
            _this->active_spell_list[spell_index].to_do_count = (spell_data.params[1] * 10) / 1000;
            spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
            int16_t multiplier = spell_data.params[0];
            (multiplier >= 127) ? (multiplier = 127) : (multiplier);
            for (int i = 1; i <= _this->CGdFigure->max_used; i++)
            {
                if ((_this->CGdFigure->figures[i].owner != (uint16_t)(-1)) &&
                    (_this->CGdFigure->figures[i].owner == _this->CGdFigure->figures[source_index].owner) &&
                    ((*(uint8_t *)(&_this->CGdFigure->figures[i].flags) & 0xa) == 0))
                {
                    figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_FIRE, i, multiplier);
                    spellAPI.addSpellHitEffect(_this, spell_index, i, 0x14);
                }
            }
            return;
        }
        else
        {
            int16_t multiplier = spell_data.params[0];
            (multiplier >= 127) ? (multiplier = 127) : (multiplier);
            for (int i = 1; i <= _this->CGdFigure->max_used; i++)
            {
                if ((_this->CGdFigure->figures[i].owner != (uint16_t)(-1)) &&
                    (_this->CGdFigure->figures[i].owner == _this->CGdFigure->figures[source_index].owner) &&
                    ((*(uint8_t *)(&_this->CGdFigure->figures[i].flags) & 0xa) == 0))
                {
                    figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_FIRE, i, -multiplier);
                }
            }
        }
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
    return;

}

void __thiscall effect_detect_metal(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t source_index = spell->source.entity_index;
    GdFigure *source_figure = &_this->CGdFigure->figures[source_index];
    if (spell->target.entity_type == 1)
    {
        SF_CGdResourceSpell spell_data;
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
        SF_Rectangle t_rect;
        SF_Coord center = {0,0};
        spellAPI.getTargetsRectangle(_this, &t_rect, spell_index, spell_data.params[0], &center);
        SF_CGdTargetData target_data;
        target_data.entity_type = 4;
        target_data.entity_index = 0;
        target_data.position = source_figure->position;
        spellAPI.addSpellVisualEffect(_this, spell_index, kGdEffectSpellHitTarget, &target_data, 20, &t_rect);
        CGdObjectIterator iter;
        iteratorAPI.objectIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
        iteratorAPI.objectIteratorSetPointers(&iter, _this->CGdObject, _this->CGdTile, _this->CGdWorld);
        iteratorAPI.iteratorSetArea((CGdFigureIterator *)&iter, &source_figure->position, spell_data.params[0]);
        for (uint16_t i = iteratorAPI.getNextObject(&iter); i != 0; i = iteratorAPI.getNextObject(&iter))
        {
            uint16_t data_id = _this->CGdObject->objects[i].object_data_id;
            uint16_t out_type = 0;
            if ((uint16_t)(data_id - 1536) < 128)
            {
                out_type = 41;
            }
            else
            {
                if ((uint16_t)(data_id - 1664) < 128)
                {
                    out_type = 42;
                }
            }
            if (out_type != 0)
            {
                uint16_t pos_x = _this->CGdObject->objects[i].pos.X;
                uint16_t pos_y = _this->CGdObject->objects[i].pos.Y;
                uint16_t owner = source_figure->owner;
                toolboxAPI.doMapOutCry(_this->CGdAutoClass30, out_type, owner, 4, 0, pos_x, pos_y);
            }
        }
        iteratorAPI.disposeFigureIterator((CGdFigureIterator *)&iter);
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

void __thiscall effect_assistance(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t target_index = spell->target.entity_index;
    GdFigure *target_figure = &_this->CGdFigure->figures[target_index];

    if (spell->target.entity_type == 1)
    {
        uint32_t tick = spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
        bool canApply = spellAPI.checkCanApply(_this, spell_index);
        if ((tick == 1) && (canApply))
        {
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
            if (((target_figure->flags & (IS_DEAD | RESESRVED_ONLY)) == 0) &&
                (target_figure->owner != (uint16_t)(-1)))
            {
                target_figure->flags |= F_CHECK_SPELLS_BEFORE_JOB;
                uint32_t tick_count = (spell_data.params[2] * 10) / 1000;
                spell->to_do_count = tick_count;
                spell->flags |= CHECK_SPELLS_BEFORE_JOB2;
                spellAPI.addSpellHitEffect(_this, spell_index, target_index, tick_count);
                return;
            }
        }
        spellAPI.figTryClrCHkSPlBfrJob2(_this, spell_index);
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
    return;
}

// Guard (54, job 0x2f) - C reimplementation, whole-function. Deviation from
// vanilla: apply-run gates on checkCanApply first (old instance killed via the
// refresh handler). Bonus follows the white-buff template (charisma scaling,
// hooked clamp_stat_bonus delta semantics). xdata
// stores the applied delta, so expiry/refresh/end undo exactly that value.
extern int32_t __thiscall clamp_stat_bonus(SF_CGdSpell *_this, int32_t current,
                                           int32_t required);

void __thiscall effect_guard(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t target_index = spell->target.entity_index;

    if ((spell->target.entity_type == 1) && (target_index != 0) &&
        (_this->CGdFigure->figures[target_index].owner != (uint16_t)(-1)) &&
        ((_this->CGdFigure->figures[target_index].flags & (IS_DEAD | RESESRVED_ONLY)) == 0))
    {
        uint32_t tick = spellAPI.addToXData(_this, spell_index, SPELL_TICK_COUNT_AUX, 1);
        if (tick == 1)
        {
            // apply-run: refresh-awareness gate before anything is applied
            if (!spellAPI.checkCanApply(_this, spell_index))
            {
                // refused -> terminate the instance without stat/visual
                spellAPI.setEffectDone(_this, spell_index, 0);
                return;
            }
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
            uint32_t tick_count = (spell_data.params[1] * 10) / 1000;
            // charisma scaling; the hooked clamp turns the request into the
            // delta actually applied.
            uint16_t source_index = spell->source.entity_index;
            uint32_t cha =
                figureAPI.getCurrentStat(_this->CGdFigure, source_index, CHARISMA);
            int32_t scaled = (int32_t)(((cha & 0xffff) + 15) *
                                       (int32_t)spell_data.params[0] * 2) /
                             100;
            int32_t current =
                (int32_t)_this->CGdFigure->figures[target_index].armor.bonus_multiplier;
            int8_t bonus = (int8_t)clamp_stat_bonus(_this, current, scaled);
            spell->to_do_count = tick_count;
            spellAPI.addSpellHitEffect(_this, spell_index, target_index, tick_count);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, target_index, bonus);
            // applied marker: expiry/refresh/end undo by this value
            spellAPI.setXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER, bonus);
            return;
        }
        // expiry-run: remove exactly the saved bonus, then reset the marker
        int8_t bonus = (int8_t)spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, target_index, (int8_t)(-bonus));
        spellAPI.setXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER, 0);
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

/* Mass-applicator core shared by the two area family jobs. One sweep over
 * the figures inside params[0] around the cast position; on every gated
 * figure (owner, alive, targetable) it starts the single-target pair spell
 * params[1] via addSpellToFigure, with the AoE caster as the source - the
 * spawned instance then runs its own effect path (stats, charisma scaling,
 * resist roll, aggro, refresh, end). Figures whose spell slots are exhausted
 * (addSpellToFigure == 0) are skipped with a log; the sweep continues. The
 * job holds no per-figure state and terminates itself with Done; no area
 * visual is attached (per-figure hit/resisted visuals belong to the spawned
 * singles). */
static void aoe_mass_applicator(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];

    if ((spell->target.entity_type != 4) && (spell->target.entity_type != 5))
    {
        spellAPI.setEffectDone(_this, spell_index, 0);
        return;
    }

    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
    uint16_t subspell_id = (uint16_t)spell_data.params[1];
    if (subspell_id == 0)
    {
        char message[256];
        sprintf(message,
                "aoe applicator: spell [%d] has no pair subspell (params[1] == 0)",
                spell->spell_id);
        log_warning(message);
        spellAPI.setEffectDone(_this, spell_index, 0);
        return;
    }

    uint16_t source_index = spell->source.entity_index;
    SF_Coord center = spell->target.position;
    CGdFigureIterator iter;
    iteratorAPI.setupFigureIterator(&iter, _this);
    iteratorAPI.iteratorSetArea(&iter, &center, spell_data.params[0]);
    uint16_t next_figure = iteratorAPI.getNextFigure(&iter);
    while (next_figure != 0)
    {
        if ((_this->CGdFigure->figures[next_figure].owner != (uint16_t)(-1)) &&
            ((_this->CGdFigure->figures[next_figure].flags &
              (IS_DEAD | RESESRVED_ONLY)) == 0) &&
            (toolboxAPI.isTargetable(_this->CGdFigureToolBox, next_figure)))
        {
            uint16_t spell_slot = spellAPI.addSpellToFigure(
                _this, subspell_id, source_index, next_figure);
            if (spell_slot == 0)
            {
                char message[256];
                sprintf(message,
                        "aoe applicator: figure [%d] has no free spell slot, "
                        "skipped",
                        next_figure);
                log_warning(message);
            }
        }
        next_figure = iteratorAPI.getNextFigure(&iter);
    }
    iteratorAPI.disposeFigureIterator(&iter);
    spellAPI.setEffectDone(_this, spell_index, 0);
}

// Debuff family job (0x21): SlownessArea (37), InflexibilityArea (38) and
// PlagueArea (40) start their single-target pair from params[1] on every
// gated figure in the radius, then the job terminates itself.
void __thiscall aoe_debuff_effect_handler(SF_CGdSpell *_this,
                                          uint16_t spell_index)
{
    aoe_mass_applicator(_this, spell_index);
}

// Buff family job (0x29): QuicknessArea (49), FlexibilityArea (51) and
// StrengthenArea (53) share the debuff job's mass-applicator contract.
void __thiscall aoe_buff_effect_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    aoe_mass_applicator(_this, spell_index);
}

/**
 * decay_area_sweep_attached_figures - undo a DecayArea (17) instance's AC
 * debuff on every figure still carrying it.
 * @toolbox: figure toolbox whose attachment lists are swept
 * @figures: figure table; the sweep bound is figures->max_used
 * @spell_index: instance whose attachment node is removed
 * @bonus: debuff magnitude to revert (positive ARMOR delta)
 *
 * Full vanilla-expiry sweep: each figure is gated like
 * vanilla BEFORE the removal - owner != 0xffff, flags&10 == 0
 * (IS_DEAD|RESESRVED_ONLY), GetSpellJobStartNode != 0 - then a successful removeSpellFromList ->
 * +bonus ARMOR; figures whose attachment is already gone are untouched
 * (idempotent). A figure failing a gate keeps its attachment node:
 * the vanilla figure-cleanup owns it. Shared by the expiry run,
 * the recast kill (refresh) and the force-end teardown (end).
 */
void decay_area_sweep_attached_figures(SF_CGdFigureToolbox *toolbox,
                                       SF_CGdFigure *figures,
                                       uint16_t spell_index, int8_t bonus)
{
    for (uint16_t figure = 1; figure <= figures->max_used; figure++)
    {
        // Vanilla: gate each figure BEFORE the removal -
        // unowned, dead/reserved or nodeless figures are skipped: their
        // attachment node stays (vanilla figure-cleanup) and the debuff is
        // not rolled back.
        if ((figures->figures[figure].owner == (uint16_t)(-1)) ||
            ((figures->figures[figure].flags & (IS_DEAD | RESESRVED_ONLY)) !=
             0) ||
            (figureAPI.getSpellJobStartNode(figures, figure) == 0))
            continue;
        if (toolboxAPI.removeSpellFromList(toolbox, figure, spell_index))
        {
            figureAPI.addBonusMultToStatistic(figures, ARMOR, figure, bonus);
        }
    }
}

// DecayArea (17, job 0x15) - C reimplementation, whole-function.
// Differences from vanilla effect_decay2:
// - the apply-run dispatches checkCanApply first (the refresh handler
//   kills live line-17 instances with per-figure undo, so a re-cast no
//   longer stacks area instances).
// Everything else is vanilla 1:1: the expiry sweep reproduces the vanilla
// per-figure gates owner/flags/job node.
// Vanilla behaviour kept: zone visual on the apply-run,
// double aggro on resisted figures, resisted -> resisted visual
// only, hit: visual + -(int8_t)params[1] ARMOR +
// attachSpellToFigure, to_do_count = params[2]*10/1000;
// params[0]=radius, params[1]=AC debuff, params[2]=duration ms; expiry
// self-limiting sweep, then Done.
void __thiscall effect_decay_area(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_GdSpell *spell = &_this->active_spell_list[spell_index];
    uint16_t source_index = spell->source.entity_index;

    // Vanilla gates on the TARGET entity type - a
    // point-targeted area spell (entity_type 4, or 5 on gamedata
    // TargetType=5 area lines). The source is not gated (aggro/resist only).
    if (spell->target.entity_type == 4 || spell->target.entity_type == 5)
    {
        SF_CGdResourceSpell spell_data;
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell->spell_id);
        uint32_t tick = spellAPI.addToXData(_this, spell_index,
                                            SPELL_TICK_COUNT_AUX, 1);
        if (tick == 1)
        {
            // apply-run: refresh-awareness gate before anything is applied
            // (refused -> terminate the instance without stat/visual)
            if (!spellAPI.checkCanApply(_this, spell_index))
            {
                spellAPI.setEffectDone(_this, spell_index, 0);
                return;
            }
            // The area center is the cast point
            // (spell->target.position), not the caster's
            // position - the iterator rectangle is built around the target.
            SF_Coord center = spell->target.position;
            // Vanilla spawns the zone visual on the
            // apply-run - kGdEffectSpellHitTarget centered on the cast point
            // (entity_type 4, index 0) for 0x19 ticks, rectangle for the
            // params[0] radius (framework precedent: effect_detect_metal).
            SF_Rectangle zone_rect;
            spellAPI.getTargetsRectangle(_this, &zone_rect, spell_index, spell_data.params[0], &center);
            SF_CGdTargetData zone_target;
            zone_target.entity_type = 4;
            zone_target.entity_index = 0;
            zone_target.position = center;
            spellAPI.addSpellVisualEffect(_this, spell_index, kGdEffectSpellHitTarget, &zone_target, 0x19, &zone_rect);
            uint16_t tick_count = (spell_data.params[2] * 10) / 1000;
            spell->to_do_count = tick_count;
            CGdFigureIterator iter;
            iteratorAPI.setupFigureIterator(&iter, _this);
            iteratorAPI.iteratorSetArea(&iter, &center, spell_data.params[0]);
            uint16_t next_figure = iteratorAPI.getNextFigure(&iter);
            while (next_figure != 0)
            {
                if ((_this->CGdFigure->figures[next_figure].owner !=
                     (uint16_t)(-1)) &&
                    ((_this->CGdFigure->figures[next_figure].flags &
                      (IS_DEAD | RESESRVED_ONLY)) == 0) &&
                    (toolboxAPI.isTargetable(_this->CGdFigureToolBox, next_figure)))
                {
                    spellAPI.figureAggro(_this, spell_index, next_figure);
                    uint16_t roll = spellAPI.getRandom(_this->OpaqueClass, 100);
                    uint32_t chance = spellAPI.getChanceToResistSpell(_this->CGdAutoClass34, source_index, next_figure,
                                                                     spell_index);
                    // Vanilla compares strictly -
                    // hit only when chance < roll, the tie (roll == chance) is
                    // resisted.
                    if (roll <= chance)
                    {
                        // Vanilla quirk kept 1:1 -
                        // a resisted figure is aggro'd a SECOND time here; the
                        // first aggro above covers every gated figure.
                        spellAPI.figureAggro(_this, spell_index, next_figure);
                        spellAPI.addSpellResistedEffect(_this, spell_index, next_figure, tick_count);
                    }
                    else
                    {
                        spellAPI.addSpellHitEffect(_this, spell_index, next_figure, tick_count);
                        figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, next_figure,
                                                          (int8_t)(-(int8_t)spell_data.params[1]));
                        toolboxAPI.attachSpellToFigure(_this->CGdFigureToolBox, next_figure, spell_index);

                        // The hit figure sheds any
                        // single Decay (16) instance - a single belongs to
                        // this figure alone, so the kill is FULL: undo
                        // +(int8_t)params[2] of the single's own spell_data
                        // (decay_refresh_handler/decay1_end precedent)
                        // strictly AFTER a successful removeSpellFromList
                        // (no attach -> the instance is not on this figure ->
                        // skip without undo), then removeDLLNode +
                        // setEffectDone. Identified by spell_line
                        // (kGdSpellLineDecay), not spell_job. Live in
                        // the HIT branch only: resisted figures keep their
                        // singles (resisted = not struck). Caster-
                        // neutral - the figure's own single is displaced the
                        // same way. The next node is cached before any
                        // teardown so the walk survives unlinking.
                        uint16_t node = figureAPI.getSpellJobStartNode(
                            _this->CGdFigure, next_figure);
                        while (node != 0)
                        {
                            uint16_t next_node = toolboxAPI.getNextNode(
                                (uint32_t *)_this->CGdDoubleLinkedList, node);
                            uint16_t single_idx = toolboxAPI.getSpellIndexFromDLL(
                                (uint32_t *)_this->CGdDoubleLinkedList, node);
                            if (_this->active_spell_list[single_idx]
                                    .spell_line == (uint16_t)kGdSpellLineDecay)
                            {
                                SF_CGdResourceSpell single_spell_data;
                                spellAPI.getResourceSpellData(
                                    _this->CGdResource, &single_spell_data,
                                    _this->active_spell_list[single_idx]
                                        .spell_id);
                                if (toolboxAPI.removeSpellFromList(
                                        _this->CGdFigureToolBox, next_figure,
                                        single_idx))
                                {
                                    figureAPI.addBonusMultToStatistic(
                                        _this->CGdFigure, ARMOR, next_figure,
                                        (int8_t)single_spell_data.params[2]);
                                    spellAPI.removeDLLNode(_this, single_idx);
                                    spellAPI.setEffectDone(_this, single_idx, 0);
                                }
                            }
                            node = next_node;
                        }
                    }
                }
                next_figure = iteratorAPI.getNextFigure(&iter);
            }
            iteratorAPI.disposeFigureIterator(&iter);
            return;
        }
        // expiry-run sweep: vanilla per-figure gates + self-limiting via
        // removal success (gates in the sweep helper)
        decay_area_sweep_attached_figures(_this->CGdFigureToolBox, _this->CGdFigure, spell_index,
                                         (int8_t)spell_data.params[1]);
    }
    spellAPI.setEffectDone(_this, spell_index, 0);
}

/**
 * Initializes all the vanilla effect handlers with their respective addresses.
 *
 * This function assigns the addresses of various effect handlers to their respective variables.
 * The addresses are obtained using Ghidra Reverse Engineering.
 */
void initialize_vanilla_effect_handler_hooks()
{
    reserveFigure = (reserveFigure_ptr)(ASI::AddrOf(0x2f6082));

    effect_ability_benefactions_handler = &effect_ability_benefactions;// (handler_ptr)(ASI::AddrOf(0x32c090));
    effect_ability_berserk_handler = (handler_ptr)(ASI::AddrOf(0x32c4a0));
    effect_ability_boons_handler = (handler_ptr)(ASI::AddrOf(0x32c670));
    effect_ability_critical_hits_handler = (handler_ptr)(ASI::AddrOf(0x32c810));
    effect_ability_durability_handler = (handler_ptr)(ASI::AddrOf(0x32c9c0));
    effect_ability_endurance_handler = (handler_ptr)(ASI::AddrOf(0x32cb90));
    effect_ability_patronize_handler = (handler_ptr)(ASI::AddrOf(0x32cf60));
    effect_ability_riposte_handler = (handler_ptr)(ASI::AddrOf(0x32d330));
    effect_ability_salvo_handler = (handler_ptr)(ASI::AddrOf(0x32d4e0));
    effect_ability_shelter_handler = (handler_ptr)(ASI::AddrOf(0x32d6b0));
    effect_ability_shift_life_handler = (handler_ptr)(ASI::AddrOf(0x32d880));
    effect_ability_steelskin_handler = (handler_ptr)(ASI::AddrOf(0x32dbf0));
    effect_ability_trueshot_handler = (handler_ptr)(ASI::AddrOf(0x32ddc0));
    effect_ability_warcry_handler = &effect_ability_warcry;// (handler_ptr)(ASI::AddrOf(0x32df90));
    effect_acid_cloud_handler = (handler_ptr)(ASI::AddrOf(0x32e370));
    effect_almightiness_black_handler = (handler_ptr)(ASI::AddrOf(0x32e730));
    effect_almightiness_elemental_handler = (handler_ptr)(ASI::AddrOf(0x32e9d0));
    effect_almightiness_elemental2_handler = (handler_ptr)(ASI::AddrOf(0x32eca0));
    effect_almightiness_mental_handler = (handler_ptr)(ASI::AddrOf(0x32f050));
    effect_almightiness_white_handler = (handler_ptr)(ASI::AddrOf(0x32f330));
    effect_amok_handler = (handler_ptr)(ASI::AddrOf(0x32f590));
    effect_tower_arrow_handler = (handler_ptr)(ASI::AddrOf(0x32f840));
    effect_assistance_handler = &effect_assistance; //(handler_ptr)(ASI::AddrOf(0x32fbc0));
    //effect_aura_handler = (handler_ptr)(ASI::AddrOf(0x32fd40));
    effect_aura_handler = &effect_aura; // hotfix lives here
    effect_siege_aura_handler = &effect_siege_aura;
    effect_befriend_handler = (handler_ptr)(ASI::AddrOf(0x3309b0));
    effect_unknown1_handler = (handler_ptr)(ASI::AddrOf(0x330bc0));
    effect_blizzard_handler = (handler_ptr)(ASI::AddrOf(0x330e00));
    effect_brilliance_handler = (handler_ptr)(ASI::AddrOf(0x331190));
    effect_cannibalize_handler = (handler_ptr)(ASI::AddrOf(0x3313a0));
    effect_chain_handler = (handler_ptr)(ASI::AddrOf(0x331510));
    effect_charisma_handler = (handler_ptr)(ASI::AddrOf(0x331bf0));
    effect_charm_handler = (handler_ptr)(ASI::AddrOf(0x331dc0));
    effect_charm_animal_handler = (handler_ptr)(ASI::AddrOf(0x332280));
    effect_chill_resistance_handler = (handler_ptr)(ASI::AddrOf(0x332750));
    effect_confuse_handler = (handler_ptr)(ASI::AddrOf(0x3329a0));
    effect_confuse_area_handler = (handler_ptr)(ASI::AddrOf(0x332c30));
    effect_conservation_handler = &effect_conservation;// (handler_ptr)(ASI::AddrOf(0x333130));
    effect_cure_disease_handler = (handler_ptr)(ASI::AddrOf(0x333360));
    effect_cure_poison_handler = (handler_ptr)(ASI::AddrOf(0x333560));
    effect_dark_banishing_handler = (handler_ptr)(ASI::AddrOf(0x333760));
    effect_darkness_area_handler = (handler_ptr)(ASI::AddrOf(0x3339b0));
    effect_death_handler = (handler_ptr)(ASI::AddrOf(0x333db0));
    effect_death_grasp_handler = (handler_ptr)(ASI::AddrOf(0x333fc0));
    effect_decay_handler = (handler_ptr)(ASI::AddrOf(0x334150));
    // Vanilla effect_decay2 (VA 0x734390) pointer removed; job 0x15
    // is served by effect_decay_area (see registry 0x15).
    effect_demoralization_handler = (handler_ptr)(ASI::AddrOf(0x334760));
    effect_detect_magic_handler = (handler_ptr)(ASI::AddrOf(0x334a20));
    effect_detect_metal_handler = effect_detect_metal;//(handler_ptr)(ASI::AddrOf(0x334cb0));
    effect_dexterity_handler = (handler_ptr)(ASI::AddrOf(0x334f30));
    effect_disenchant_handler = (handler_ptr)(ASI::AddrOf(0x335180));
    effect_dispel_black_aura_handler = (handler_ptr)(ASI::AddrOf(0x3353d0));
    effect_dispel_white_aura_handler = (handler_ptr)(ASI::AddrOf(0x335680));
    effect_disrupt_handler = (handler_ptr)(ASI::AddrOf(0x335930));
    effect_distract_handler = (handler_ptr)(ASI::AddrOf(0x335c30));
    effect_dominate_break_handler = (handler_ptr)(ASI::AddrOf(0x335f40));
    effect_dominate_handler = (handler_ptr)(ASI::AddrOf(0x336060));
    effect_dominate_animal_handler = (handler_ptr)(ASI::AddrOf(0x336500));
    effect_dominate_undead_handler = (handler_ptr)(ASI::AddrOf(0x336a10));
    effect_endurance_handler = (handler_ptr)(ASI::AddrOf(0x336e40));
    effect_enlightement_handler = (handler_ptr)(ASI::AddrOf(0x3370f0));
    effect_essence_black_handler = (handler_ptr)(ASI::AddrOf(0x337450));
    effect_essence_elemental_handler = (handler_ptr)(ASI::AddrOf(0x3376f0));
    effect_essence_elemental2_handler = (handler_ptr)(ASI::AddrOf(0x3379c0));
    effect_essence_mental_handler = (handler_ptr)(ASI::AddrOf(0x337d20));
    effect_essence_white_handler = (handler_ptr)(ASI::AddrOf(0x338000));
    effect_eternity_handler = (handler_ptr)(ASI::AddrOf(0x338260));
    effect_extinct_handler = (handler_ptr)(ASI::AddrOf(0x338670));
    effect_tower_extinct_handler = (handler_ptr)(ASI::AddrOf(0x338a50));
    effect_fake_spell_one_figure_handler = (handler_ptr)(ASI::AddrOf(0x338e00));
    effect_fast_fighting_handler = (handler_ptr)(ASI::AddrOf(0x338e90));
    effect_feet_of_clay_handler = (handler_ptr)(ASI::AddrOf(0x3390e0));
    effect_feign_death_handler = (handler_ptr)(ASI::AddrOf(0x339590));
    effect_fireball1_handler = (handler_ptr)(ASI::AddrOf(0x339750));
    effect_fireball2_handler = (handler_ptr)(ASI::AddrOf(0x339a20));
    effect_firebullet_handler = (handler_ptr)(ASI::AddrOf(0x339e00));
    effect_fireburst_handler = (handler_ptr)(ASI::AddrOf(0x339fc0));
    effect_fire_resistance_handler = &effect_fire_resistance;
    effect_fireshield1_handler = (handler_ptr)(ASI::AddrOf(0x33a610));
    effect_fireshield2_handler = (handler_ptr)(ASI::AddrOf(0x33a7b0));
    effect_flexibility_handler = (handler_ptr)(ASI::AddrOf(0x33a970));
    effect_fog_handler = (handler_ptr)(ASI::AddrOf(0x33aef0));
    effect_forget_handler = (handler_ptr)(ASI::AddrOf(0x33b240));
    effect_freeze_handler = (handler_ptr)(ASI::AddrOf(0x33b4b0));
    effect_freeze_area_handler = (handler_ptr)(ASI::AddrOf(0x33b740));
    effect_hallow_handler = (handler_ptr)(ASI::AddrOf(0x33bc60));
    effect_healing_handler = (handler_ptr)(ASI::AddrOf(0x33c070));
    effect_healing_area_handler = (handler_ptr)(ASI::AddrOf(0x33c250));
    effect_unknown2_handler = (handler_ptr)(ASI::AddrOf(0x33c5f0));
    effect_healing_aura_handler = (handler_ptr)(ASI::AddrOf(0x33c770));
    effect_holy_touch_handler = (handler_ptr)(ASI::AddrOf(0x33c8c0));
    effect_iceshield_handler = (handler_ptr)(ASI::AddrOf(0x33c980));
    effect_hypnotize_area_handler = (handler_ptr)(ASI::AddrOf(0x33cd90));
    effect_hypnotize_handler = (handler_ptr)(ASI::AddrOf(0x33d3f0));
    effect_ice1_handler = (handler_ptr)(ASI::AddrOf(0x33d7d0));
    effect_ice2_handler = (handler_ptr)(ASI::AddrOf(0x33da90));
    effect_icestrike1_handler = (handler_ptr)(ASI::AddrOf(0x33dd50));
    effect_iceshield2_handler = (handler_ptr)(ASI::AddrOf(0x33e210));
    effect_iceshield3_handler = (handler_ptr)(ASI::AddrOf(0x33e3b0));
    effect_icestrike2_handler = (handler_ptr)(ASI::AddrOf(0x33e620));
    effect_illuminate_handler = (handler_ptr)(ASI::AddrOf(0x33ea50));
    effect_inability_handler = (handler_ptr)(ASI::AddrOf(0x33ed50));
    effect_inflexibility_handler = (handler_ptr)(ASI::AddrOf(0x33ef50));
    effect_invisibility_handler = (handler_ptr)(ASI::AddrOf(0x33f530));
    effect_invulnerability_handler = (handler_ptr)(ASI::AddrOf(0x33f7d0));
    effect_lifetap_handler = (handler_ptr)(ASI::AddrOf(0x33f990));
    effect_lifetap_aura_handler = (handler_ptr)(ASI::AddrOf(0x33fbf0));
    effect_manadrain_handler = (handler_ptr)(ASI::AddrOf(0x33fdf0));
    effect_manashield_handler = (handler_ptr)(ASI::AddrOf(0x340000));
    effect_manatap_handler = (handler_ptr)(ASI::AddrOf(0x3401a0));
    effect_manatap_aura_handler = (handler_ptr)(ASI::AddrOf(0x3403d0));
    effect_meditation_handler = (handler_ptr)(ASI::AddrOf(0x340600));
    effect_melt_resistance_handler = (handler_ptr)(ASI::AddrOf(0x3406d0));
    effect_mirage_handler = (handler_ptr)(ASI::AddrOf(0x340920));
    effect_mutation_handler = (handler_ptr)(ASI::AddrOf(0x340e60));
    effect_pain_handler = (handler_ptr)(ASI::AddrOf(0x3418c0));
    effect_pain_area_handler = (handler_ptr)(ASI::AddrOf(0x341af0));
    effect_tower_pain_handler = (handler_ptr)(ASI::AddrOf(0x341e90));
    effect_pestilence_handler = (handler_ptr)(ASI::AddrOf(0x342060));
    effect_petrify_handler = (handler_ptr)(ASI::AddrOf(0x342440));
    effect_poison_handler = (handler_ptr)(ASI::AddrOf(0x342be0));
    effect_cloak_of_nor_handler = (handler_ptr)(ASI::AddrOf(0x343020));
    effect_quickness_handler = (handler_ptr)(ASI::AddrOf(0x3431b0));
    effect_rain_of_fire_handler = (handler_ptr)(ASI::AddrOf(0x343730));
    effect_raise_dead_handler = (handler_ptr)(ASI::AddrOf(0x343ac0));
    effect_regenerate_handler = (handler_ptr)(ASI::AddrOf(0x343f60));
    effect_reinforcement_handler = (handler_ptr)(ASI::AddrOf(0x344170));
    effect_remediless_handler = (handler_ptr)(ASI::AddrOf(0x344750));
    effect_remove_curse_handler = (handler_ptr)(ASI::AddrOf(0x3449a0));
    effect_retention_handler = (handler_ptr)(ASI::AddrOf(0x344bb0));
    effect_revenge_handler = (handler_ptr)(ASI::AddrOf(0x344dc0));
    effect_rock_bullet_handler = (handler_ptr)(ASI::AddrOf(0x3453f0));
    effect_roots_handler = (handler_ptr)(ASI::AddrOf(0x345880));
    effect_roots_area_handler = (handler_ptr)(ASI::AddrOf(0x345c60));
    effect_sacrifice_mana_handler = (handler_ptr)(ASI::AddrOf(0x346240));
    effect_self_illusion_handler = &effect_self_illusion;// (handler_ptr)(ASI::AddrOf(0x3463c0));
    effect_sentinel_healing_handler = (handler_ptr)(ASI::AddrOf(0x346ab0));
    effect_shift_mana_handler = (handler_ptr)(ASI::AddrOf(0x346f70));
    effect_shock_handler = (handler_ptr)(ASI::AddrOf(0x347310));
    effect_shockwave_handler = (handler_ptr)(ASI::AddrOf(0x347580));
    effect_slow_fighting_handler = (handler_ptr)(ASI::AddrOf(0x347980));
    effect_slowness_handler = (handler_ptr)(ASI::AddrOf(0x347b80));
    effect_spark_handler = (handler_ptr)(ASI::AddrOf(0x3481a0));
    effect_stone_handler = (handler_ptr)(ASI::AddrOf(0x348530));
    effect_rain_of_stone_handler = (handler_ptr)(ASI::AddrOf(0x348640));
    effect_tower_stone_handler = (handler_ptr)(ASI::AddrOf(0x3489d0));
    effect_strength_handler = (handler_ptr)(ASI::AddrOf(0x348db0));
    effect_suffocation_handler = (handler_ptr)(ASI::AddrOf(0x349330));
    effect_suicide_death_handler = (handler_ptr)(ASI::AddrOf(0x349570));
    effect_suicide_heal_handler = (handler_ptr)(ASI::AddrOf(0x3497a0));
    effect_summon_handler = (handler_ptr)(ASI::AddrOf(0x3499b0));
    effect_thornshield_handler = (handler_ptr)(ASI::AddrOf(0x349bb0));
    effect_thorns_handler = (handler_ptr)(ASI::AddrOf(0x349d70));
    effect_torture_handler = (handler_ptr)(ASI::AddrOf(0x349f40));
    effect_feedback_handler = (handler_ptr)(ASI::AddrOf(0x34a3f0));
    effect_wave_handler = (handler_ptr)(ASI::AddrOf(0x34a5a0));
    effect_weaken_handler = (handler_ptr)(ASI::AddrOf(0x34aa10));
    effect_weaken_area_handler = (handler_ptr)(ASI::AddrOf(0x34ac60));
}
