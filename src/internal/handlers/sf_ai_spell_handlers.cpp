#include "sf_ai_spell_handlers.h"
#include "../core/sf_wrappers.h"

#include <stdio.h>

uint32_t __thiscall cure_poison_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (!toolboxAPI.hasSpellOnIt((_this->battleData).CGdFigureToolBox,
                                 target_index, kGdSpellLinePoison))
    {
        rank = 0;
    }
    return rank;
}

// Ice, Fire, Thorn shield, Conservation, Dexterity
uint32_t __thiscall shields_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (_this->battleData.enemy_figures.entityCount == 0)
    {
        rank = 0;
    }
    else
    {
        if (toolboxAPI.isUnitMelee(_this->battleData.CGdFigureToolBox, target_index))
        {
            rank = rank << 2;
        }
        else
        {
            rank = rank << 1;
        }

        if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, HEALTH) <
            figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, HEALTH))
        {
            rank = rank << 1;
        }
    }
    return rank;
}

uint32_t __thiscall cure_disease_ai_handler(SF_CGdBattleDevelopment *_this,
                                            uint16_t target_index,
                                            uint16_t spell_line,
                                            SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (!toolboxAPI.hasSpellOnIt((_this->battleData).CGdFigureToolBox, target_index, kGdSpellLinePestilence))
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall death_grasp_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index) < 50)
    {
        rank = rank * 10;
    }
    else
    {
        rank = 0;
    }

    return rank;
}

// weakness, suffocation, lifetap
// slow fighting, inflexibility, slow walking
// inability, hypnotization, manatap
uint32_t __thiscall offensive_aura_ai_handler(SF_CGdBattleDevelopment *_this,
                                              uint16_t target_index,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (_this->battleData.current_figure == target_index)
    {
        if (_this->battleData.enemy_figures.entityCount == 0)
        {
            rank = 0;
        }
        else
        {
            uint16_t manacost = (spell_data->mana_cost * 7) / 2;
            if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA) < manacost)
            {
                rank = 0;
            }
            if ((spellAPI.hasSpellTag(spell_line, SpellTag::BLACK_AURA_SPELL)) &&
                (toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, target_index,
                                         kGdSpellLineDispelBlackAura)))
            {
                rank = 0;
            }
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall illusion_ai_handler(SF_CGdBattleDevelopment *_this,
                                        uint16_t target_index,
                                        uint16_t spell_line,
                                        SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 4;
    if (_this->battleData.current_figure != target_index)
    {
        rank = 0;
    }
    if (_this->battleData.enemy_figures.entityCount == 0)
    {
        rank = 0;
    }
    SF_Coord caster_pos = _this->battleData.CGdFigure->figures[target_index].position;
    SF_Coord initial_offset = {1,10};
    SF_Coord figure_pos = {0,0};
    uint16_t sector = _this->battleData.CGdWorld->cells[caster_pos.Y * 400 + caster_pos.X].sector;

    if (!toolboxAPI.findClosestFreePosition(_this->battleData.CGdWorldToolBox, &caster_pos, &initial_offset, sector,
                                            &figure_pos))
    {
        rank = 0;
    }
    return rank;
}

// kGdSpellLineAuraStrength
// kGdSpellLineAuraEndurance
// kGdSpellLineAuraFastFighting
// kGdSpellLineAuraFlexibility
// kGdSpellLineAuraFastWalking
// kGdSpellLineAuraDexterity
// kGdSpellLineAuraBrilliance
uint32_t __thiscall defensive_aura_ai_handler(SF_CGdBattleDevelopment *_this,
                                              uint16_t target_index,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (_this->battleData.current_figure == target_index)
    {
        if ((_this->battleData.enemy_figures.entityCount == 0) ||
            (_this->battleData.ally_figures.entityCount == 0))
        {
            rank = 0;
        }
        else
        {
            uint16_t manacost = (spell_data->mana_cost * 7) / 2;
            if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA) < manacost)
            {
                rank = 0;
            }
            if ((spellAPI.hasSpellTag(spell_line, SpellTag::WHITE_AURA_SPELL)) &&
                (toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, target_index,
                                         kGdSpellLineDispelWhiteAura)))
            {
                rank = 0;
            }
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

/* healing_aura_ai_handler - AI rank for the healing auras (Regeneration and
 * Healing lines). Vanilla gates kept in order: caster-only, non-empty battle,
 * aggregate figures_missing_hp, mana (cost*7/2). Candidate selection:
 * rank 2 only when some ally's effective deficit -
 * missing HP minus all incoming healing (in-flight tagged list snapshot via
 * sumIncomingHealFromList plus walk-phase scan via
 * sumIncomingPendingHealsAllFigures, saturating subtraction) - reaches the
 * sub-spell volume params[0]; among such candidates the largest effective
 * deficit wins. The selected figure itself is not returned here - the aura
 * tick re-selects with the same formula (effect_aura AuraHealing branch).
 * Cost note: every ally costs one list snapshot plus one all-figures walk
 * scan (O(ally x (snapshot + max_used)) field reads) - acceptable on the AI
 * phase, which runs per planning step, not per game tick. */
uint32_t __thiscall healing_aura_ai_handler(SF_CGdBattleDevelopment *_this,
                                            uint16_t target_index,
                                            uint16_t spell_line,
                                            SF_CGdResourceSpell *spell_data)
{
    /* rank 2 unblocks the sticky selection floor (contest needs rank
     * composite above the persisted ranking); vanilla value is 1 */
    uint32_t rank = 2;
    if (_this->battleData.current_figure == target_index)
    {
        if ((_this->battleData.enemy_figures.entityCount == 0) &&
            (_this->battleData.ally_figures.entityCount == 0))
        {
            rank = 0;
        }
        else
        {
            if (_this->battleData.figures_missing_hp == 0)
            {
                rank = 0;
            }
            else
            {
                uint16_t manacost = (spell_data->mana_cost * 7) / 2;
                uint16_t mana_cur = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA);
                if (mana_cur < manacost)
                {
                    rank = 0;
                }
                uint16_t subspell_id = spell_data->params[6];
                SF_CGdResourceSpell sub_spell_data;
                spellAPI.getResourceSpellData(_this->battleData.CGdResource, &sub_spell_data, subspell_id);
                uint32_t healing_volume = sub_spell_data.params[0];
                uint32_t best_deficit = 0;
                int best_found = 0;
                for (int i = 0; i < _this->battleData.ally_figures.entityCount; i++)
                {
                    uint16_t figure_id = _this->battleData.ally_figures.data[i].entity_index;
                    uint32_t missing = _this->battleData.CGdFigure->figures[figure_id].health.missing_val;
                    uint32_t incoming = sumIncomingHealFromList(_this->battleData.CGdFigure,
                                                                _this->battleData.CGdResource,
                                                                figure_id) +
                                        sumIncomingPendingHealsAllFigures(_this->battleData.CGdFigure,
                                                                          _this->battleData.CGdResource,
                                                                          _this->battleData.CGdFigureToolBox,
                                                                          figure_id);
                    uint32_t effective_deficit = (missing > incoming) ? (missing - incoming) : 0u;
                    if ((effective_deficit >= healing_volume) &&
                        (!best_found || (effective_deficit > best_deficit)))
                    {
                        best_found = 1;
                        best_deficit = effective_deficit;
                    }
                }
                if (!best_found)
                {
                    rank = 0;
                }
            }
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall aura_light_ai_handler(SF_CGdBattleDevelopment *_this,
                                          uint16_t target_index,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (_this->battleData.current_figure == target_index)
    {
        if (_this->battleData.enemy_figures.entityCount == 0)
        {
            rank = 0;
        }
        else
        {
            rank = 0;
            // Vanilla Bug Fix
            for (uint16_t i =  0; i < _this->battleData.enemy_figures.entityCount; i++)
            {
                uint16_t enemy_index = _this->battleData.enemy_figures.data[i].entity_index;
                if (_this->battleData.CGdFigure->figures[enemy_index].flags & UNDEAD)
                {
                    rank = 1;
                    break;
                }
            }
            if (rank)
            {
                uint16_t manacost = (spell_data->mana_cost * 7) / 2;
                if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA) < manacost)
                {
                    rank = 0;
                }
            }
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

// kGdSpellLineAbilityWarCry
// kGdSpellLineAbilityPatronize
// kGdSpellLineAbilityEndurance
uint32_t __thiscall HCA_ability_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.ally_figures.entityCount < 4) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        uint8_t figure_count = 0;
        for (uint16_t i = 0; i < _this->battleData.ally_figures.entityCount;
             i++)
        {
            uint16_t ally_index =
                _this->battleData.ally_figures.data[i].entity_index;
            if ((figureAPI.isAlive(_this->battleData.CGdFigure, ally_index)) &&
                (figureAPI.isWarrior(_this->battleData.CGdFigure, ally_index)) &&
                (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, ally_index, spell_line)))
            {
                figure_count++;
            }
            if (figure_count > 3)
            {
                break;
            }
        }
        if (figure_count < 3)
        {
            rank = 0;
        }
    }
    return rank;
}

// kGdSpellLineAbilityShelter
// kGdSpellLineAbilityTrueShot
// kGdSpellLineAbilitySteelSkin
// kGdSpellLineAbilitySalvo
uint32_t __thiscall RCA_ability_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    return rank;
}

// kGdSpellLineAbilityDurability
// kGdSpellLineAbilityRiposte
uint32_t __thiscall riposte_ability_ai_handler(SF_CGdBattleDevelopment *_this,
                                               uint16_t target_index,
                                               uint16_t spell_line,
                                               SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index) > 80)
        {
            rank = 0;
        }
    }
    return rank;
}

// kGdSpellLineSummonGoblin
// kGdSpellLineSummonSkeleton
// kGdSpellLineSummonDemon
// kGdSpellLineSummonChanneler
// kGdSpellLineSummonSpectre
// kGdSpellLineSummonWolf
// kGdSpellLineSummonBear
// kGdSpellLineFireElemental
// kGdSpellLineIceElemental
// kGdSpellLineEarthElemental
// kGdSpellLineSummonTreeWraith
// kGdSpellLineSummonBlade
// kGdSpellLineSummonFireGolem
// kGdSpellLineSummonIceGolem
// kGdSpellLineSummonEarthGolem
// kGdSpellLineMirrorImage
uint32_t __thiscall summon_ai_handler(SF_CGdBattleDevelopment *_this,
                                      uint16_t target_index,
                                      uint16_t spell_line,
                                      SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        uint16_t manacost = (spell_data->mana_cost * 3) / 2;
        if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA) < manacost)
        {
            rank = 0;
        }
    }
    return rank;
}

// kGdSpellLineDistract
// kGdSpellLineShockwave
// kGdSpellLineWaveOfFire
// kGdSpellLineWaveOfIce
// kGdSpellLineWaveOfRocks
uint32_t __thiscall wave_ai_handler(SF_CGdBattleDevelopment *_this,
                                    uint16_t target_index, uint16_t spell_line,
                                    SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        uint8_t figure_count = 0;
        for (uint16_t i = 0; i < _this->battleData.enemy_figures.entityCount; i++)
        {
            uint16_t enemy_index = _this->battleData.enemy_figures.data[i].entity_index;
            if (figureAPI.isAlive(_this->battleData.CGdFigure, enemy_index))
            {
                SF_Coord enemy_pos = _this->battleData.CGdFigure->figures[enemy_index].position;
                SF_Coord caster_pos = _this->battleData.current_figure_pos;
                if (getDistance(&enemy_pos, &caster_pos) < 10)
                {
                    figure_count++;
                }
            }
            if (figure_count > 2)
            {
                break;
            }
        }
        if (figure_count < 2)
        {
            rank = 0;
        }
    }
    return rank;
}

uint32_t __thiscall berserk_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        // Berserk level 101 is special case for trolls
        if (spell_data->skill_requirements[2] > 100)
        {
            if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index) > 25)
            {
                rank = 0;
            }
        }
    }
    return rank;
}

uint32_t __thiscall blessing_ai_handler(SF_CGdBattleDevelopment *_this,
                                        uint16_t target_index,
                                        uint16_t spell_line,
                                        SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure,
                                              target_index) > (100 - spell_data->params[0]))
        {
            rank = 0;
        }
    }
    return rank;
}

uint32_t __thiscall benefactions_ai_handler(SF_CGdBattleDevelopment *_this,
                                            uint16_t target_index,
                                            uint16_t spell_line,
                                            SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0) ||
        (_this->battleData.ally_figures.entityCount < 4) ||
        (_this->battleData.figures_missing_hp == 0))
    {
        rank = 0;
    }
    else
    {
        uint16_t figures_count = 0;
        for (uint16_t i = 0; i < _this->battleData.ally_figures.entityCount;
             i++)
        {
            uint16_t ally_index =
                _this->battleData.ally_figures.data[i].entity_index;
            if (figureAPI.isAlive(_this->battleData.CGdFigure, ally_index))
            {
                if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, ally_index, spell_line))
                {
                    if (figureAPI.isWarrior(_this->battleData.CGdFigure, ally_index))
                    {
                        if (figureAPI.getCurrentHealthPercent(
                                _this->battleData.CGdFigure, ally_index) < (100 - spell_data->params[0]))
                        {
                            figures_count++;
                        }
                    }
                }
                else
                {
                    rank = 0;
                    break;
                }
            }
        }
        if (figures_count < 3)
        {
            rank = 0;
        }
    }
    return rank;
}

uint32_t __thiscall shift_life_ai_handler(SF_CGdBattleDevelopment *_this,
                                          uint16_t target_index,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0) ||
        (_this->battleData.ally_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        uint16_t percent = figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index);
        // hardcode value is 75% gamedata value is 50%, i go with gamedata value
        if (percent > (100 - spell_data->params[1]))
        {
            rank = 0;
        }
    }
    return rank;
}

uint32_t __thiscall critical_hits_ai_handler(SF_CGdBattleDevelopment *_this,
                                             uint16_t target_index,
                                             uint16_t spell_line,
                                             SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if ((_this->battleData.current_figure != target_index) ||
        (_this->battleData.enemy_figures.entityCount == 0))
    {
        rank = 0;
    }
    else
    {
        CGdFigureIterator iter;
        SF_Coord pos;
        iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
        iteratorAPI.figureIteratorSetPointers(&iter,
                                              _this->battleData.CGdFigure,
                                              _this->battleData.autoclass22,
                                              _this->battleData.CGdWorld);
        figureAPI.getPosition(_this->battleData.CGdFigure, &pos, target_index);
        if (toolboxAPI.isUnitMelee(_this->battleData.CGdFigureToolBox, target_index))
        {
            iteratorAPI.iteratorSetArea(&iter, &pos, 2);
        }
        else
        {
            iteratorAPI.iteratorSetArea(&iter, &pos, 8);
        }
        bool should_use = false;
        uint16_t figure_id = iteratorAPI.getNextFigure(&iter);
        while (figure_id != 0)
        {
            if (_this->battleData.CGdFigure->figures[figure_id].owner != (uint16_t)-1)
            {
                if (toolboxAPI.figuresCheckHostile( _this->battleData.CGdFigureToolBox, target_index, figure_id))
                {
                    if (figureAPI.isAlive(_this->battleData.CGdFigure, figure_id))
                    {
                        if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, figure_id) < 50)
                        {
                            should_use = true;
                            break;
                        }
                    }
                }
            }
            figure_id = iteratorAPI.getNextFigure(&iter);
        }
        if (!should_use)
        {
            rank = 0;
        }
        iteratorAPI.disposeFigureIterator(&iter);
    }
    return rank;
}

// kGdSpellLineProtectionBlack
// kGdSpellLineFakeSpellOneFigure
uint32_t __thiscall do_not_cast_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    return 0;
}

uint32_t __thiscall default_support_ai_handler(SF_CGdBattleDevelopment *_this,
                                               uint16_t target_index,
                                               uint16_t spell_line,
                                               SF_CGdResourceSpell *spell_data)
{
    return 2;
}

// Guard (54) rank table: no enemies -> 0; melee target 2, others 4,
// wounded x0.5. The consumer prefers the SMALLER positive rank; the presence
// gate for a target already carrying line 54 lives in rank_support_spell_hook.
uint32_t __thiscall guard_ai_handler(SF_CGdBattleDevelopment *_this,
                                     uint16_t target_index,
                                     uint16_t spell_line,
                                     SF_CGdResourceSpell *spell_data)
{
    (void)spell_line;
    (void)spell_data;
    uint32_t rank = 1;
    if (_this->battleData.enemy_figures.entityCount == 0)
    {
        rank = 0;
    }
    else
    {
        if (toolboxAPI.isUnitMelee(_this->battleData.CGdFigureToolBox, target_index))
        {
            rank = rank << 1;
        }
        else
        {
            rank = rank << 2;
        }
        if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, HEALTH) <
            figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, HEALTH))
        {
            rank = rank >> 1;
        }
    }
    return rank;
}

// Charisma (125) - strictly a self buff (engine 0x731BF0 enforces
// target == source), AI casts whenever it can.
uint32_t __thiscall default_self_ai_handler(SF_CGdBattleDevelopment *_this,
                                            uint16_t target_index,
                                            uint16_t spell_line,
                                            SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (_this->battleData.current_figure != target_index)
    {
        rank = 0;
    }
    return rank;
}

// SuicideHeal (105): heal = ((caster CHA + 15) * params[0] * 2) / 100
// (engine effect 0x7497A0; crit branch ignored here,
// AI plans for the base volume), self damage to the caster = params[1].
// Gates: allied live target other than the caster; Remediless on target
// blocks (mirrors healing_ai_handler); caster HP% strictly above target HP%;
// caster survives the self damage (cur_hp > params[1]); anti-overheal
// - target HP deficit must cover the base heal volume. Success rank 4
// (intentional) - high priority, the spell trades caster HP
// for an ally heal and should win contested slots.
uint32_t __thiscall suicide_heal_ai_handler(SF_CGdBattleDevelopment *_this,
                                            uint16_t target_index,
                                            uint16_t spell_line,
                                            SF_CGdResourceSpell *spell_data)
{
    uint16_t caster = _this->battleData.current_figure;
    if ((caster == target_index) ||
        (!figureAPI.isAlive(_this->battleData.CGdFigure, target_index)) ||
        (!toolboxAPI.figuresCheckFriendly(_this->battleData.CGdFigureToolBox, caster, target_index)))
    {
        return 0;
    }
    if (toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, target_index, kGdSpellLineRemediless))
    {
        return 0;
    }
    if (figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, caster) <=
        figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index))
    {
        return 0;
    }
    if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, caster, HEALTH) <=
        spell_data->params[1])
    {
        return 0;
    }
    uint32_t heal_amount = ((uint32_t)(figureAPI.getCurrentStat(_this->battleData.CGdFigure, caster, CHARISMA) +
                                       15) * spell_data->params[0] * 2) / 100;
    uint32_t target_deficit = (uint32_t)figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, HEALTH) -
                               figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, HEALTH);
    if (target_deficit < heal_amount)
    {
        return 0;
    }
    return 4;
}

// SacrificeMana (66) (engine VA 0x746240):
// transfer volume = ((caster CHA + 15) * params[0] * 2) / 100, the cast also
// costs mana_cost. Gates: caster affords cost + volume; target mana deficit
// covers the volume (no overfill); effective fill - the volume must exceed
// the cast cost. Rank 2, doubled when the target deficit is at least half of
// its max mana (deep-drained targets first). Replaces the old HP-based
// formula (underflow-prone).
uint32_t __thiscall sacrifice_mana_ai_handler(SF_CGdBattleDevelopment *_this,
                                              uint16_t target_index,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    uint16_t caster = _this->battleData.current_figure;
    uint32_t amount = ((uint32_t)(figureAPI.getCurrentStat(_this->battleData.CGdFigure, caster, CHARISMA) +
                                  15) * spell_data->params[0] * 2) / 100;
    uint32_t caster_mana = figureAPI.getCurrentStat(_this->battleData.CGdFigure, caster, MANA);
    uint32_t target_mana = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA);
    uint32_t target_max_mana = figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, MANA);
    uint32_t target_deficit = (target_max_mana > target_mana)
                                  ? (target_max_mana - target_mana)
                                  : 0u;
    if ((caster_mana < (uint32_t)spell_data->mana_cost + amount) ||
        (target_deficit < amount) ||
        (amount <= (uint32_t)spell_data->mana_cost))
    {
        return 0;
    }
    if (target_deficit * 2 >= target_max_mana)
    {
        rank = rank << 1;
    }
    return rank;
}

uint32_t __thiscall tower_extinct_ai_handler(SF_CGdBattleDevelopment *_this,
                                             uint16_t target_index,
                                             uint16_t spell_line,
                                             SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    ushort_list_node node = _this->battleData.another_figure_list[_this->battleData.current_figure];
    uint16_t list_length = ((uint32_t)node.data - (uint32_t)node.first) >> 1;
    if ((_this->battleData.enemy_figures.entityCount == 0) ||
        (list_length == 0))
    {
        rank = 0;
    }
    else
    {
        _this->battleData.current_source_maybe.entity_index = _this->battleData.current_figure;
        _this->battleData.current_source_maybe.entity_type = 1;
        _this->battleData.current_source_maybe.position.X = _this->battleData.current_figure_pos.X;
        _this->battleData.current_source_maybe.position.Y = _this->battleData.current_figure_pos.Y;
    }
    return rank;
}

uint32_t __thiscall extinct_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (target_index == _this->battleData.current_figure)
    {
        uint16_t threshold = spell_data->params[0];
        uint16_t count = 0;
        for (int i = 0; i < _this->battleData.enemy_figures.entityCount; i++)
        {
            uint16_t figure_index = _this->battleData.enemy_figures.data[i].entity_index;
            if (figureAPI.isAlive(_this->battleData.CGdFigure, figure_index))
            {
                if (figureAPI.getCurrentStat(_this->battleData.CGdFigure, figure_index, HEALTH) < threshold)
                {
                    SF_Coord position;
                    figureAPI.getPosition(_this->battleData.CGdFigure, &position, figure_index);
                    uint16_t distance = getDistance(&position, &(_this->battleData.current_figure_pos));
                    if (distance < 10)
                    {
                        count++;
                        break;
                    }
                }
            }
        }
        if (!count)
        {
            rank = 0;
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall meditation_ai_handler(SF_CGdBattleDevelopment *_this,
                                          uint16_t target_index,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    if (target_index != _this->battleData.current_figure)
    {
        return 0;
    }
    uint32_t max_mana = figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, MANA);
    uint32_t current_mana = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA);
    if (current_mana * 100 >= max_mana * 30)
    {
        return 0;
    }
    return 2;
}


uint32_t __thiscall enlightment_ai_handler(SF_CGdBattleDevelopment *_this,
                                           uint16_t target_index,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    if (target_index != _this->battleData.current_figure)
    {
        return 0;
    }
    return 2;
}
uint32_t __thiscall healing_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t current_health = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, HEALTH);
    uint16_t max_health = figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, HEALTH);
    if (toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, target_index, kGdSpellLineRemediless))
    {
        return 0;
    }
    /* list (tagged, exact volumes) + walk-phase scan */
    uint32_t healing_amount = sumIncomingPendingHeals(_this->battleData.CGdFigure,
                                                      _this->battleData.CGdResource,
                                                      &_this->battleData.ally_figures,
                                                      target_index);
    /* Usefulness gate - deliberate divergence from vanilla:
     * refuse the cast (rank 0) while the wound is below the smaller of the two
     * floors: max health / 10 and this spell's heal volume / 2 (both integer
     * division, HP units; equality still triggers). The gate is additional to
     * the vanilla full-health check below; the rank 1/2 logic is untouched.
     * A heal volume of params[0] <= 1 HP zeroes the half-heal floor, so the
     * gate stays passive (vanilla behaviour). */
    const uint32_t gate_max_health_share = 10; /* wound floor divisor of max health (HP) */
    const uint32_t gate_heal_volume_share = 2; /* wound floor divisor of heal volume (HP) */
    uint32_t missing_health = (uint32_t)max_health - (uint32_t)current_health; /* HP */
    uint32_t heal_volume = spell_data->params[0];                              /* HP */
    uint32_t max_share_floor = max_health / gate_max_health_share;             /* HP */
    uint32_t half_heal_floor = heal_volume / gate_heal_volume_share;           /* HP */
    uint32_t usefulness_threshold = (max_share_floor < half_heal_floor) ? max_share_floor
                                                                        : half_heal_floor; /* HP */
    if (missing_health < usefulness_threshold)
    {
        rank = 0;
        return rank;
    }
    if (current_health + healing_amount < max_health)
    {
        if (current_health == 0)
        {
            rank = 0;
            return rank;
        }
        if (((max_health * 9) / 10 < current_health + healing_amount) ||
            (current_health + healing_amount < max_health / 10))
        {
            rank = rank << 1;
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall amok_ai_handler(SF_CGdBattleDevelopment *_this,
                                    uint16_t target_index, uint16_t spell_line,
                                    SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((_this->battleData.enemy_figures.entityCount < 2) ||
        (spell_data->params[1] < _this->battleData.current_target_level_possibly))
    {
        rank = 0;
    }
    return rank;
}

// kGdSpellLineHypnotizeTower
// kGdSpellLineHypnotizeTwo
// kGdSpellLineHypnotizeArea
// kGdSpellLineHypnotize
uint32_t __thiscall hypnotize_ai_handler(SF_CGdBattleDevelopment *_this,
                                         uint16_t target_index,
                                         uint16_t spell_line,
                                         SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;

    if (spell_data->params[2] < _this->battleData.current_target_level_possibly)
    {
        rank = 0;
    }
    else
    {
        if (toolboxAPI.isUnitMelee(_this->battleData.CGdFigureToolBox, target_index))
        {
            rank = 4;
        }
    }
    return rank;
}

uint32_t __thiscall freeze_ai_handler(SF_CGdBattleDevelopment *_this,
                                      uint16_t target_index,
                                      uint16_t spell_line,
                                      SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    uint16_t max_health = figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, HEALTH);
    uint16_t current_health = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, HEALTH);
    if (current_health < max_health)
    {
        rank = 4;
    }
    return rank;
}

// Stackable:
//  kGdSpellLineFireBurst
//  Icestrike
// Non-stackable:
//  kGdSpellLinePoison
//  kGdSpellLinePestilence
uint32_t __thiscall fireburst_ai_handler(SF_CGdBattleDevelopment *_this,
                                         uint16_t target_index,
                                         uint16_t spell_line,
                                         SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (_this->battleData.current_target_level_possibly < 3)
    {
        rank = 4;
    }
    return rank;
}

// Death and Pain
uint32_t __thiscall death_ai_handler(SF_CGdBattleDevelopment *_this,
                                     uint16_t target_index, uint16_t spell_line,
                                     SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (_this->battleData.current_target_level_possibly != 0)
    {
        rank = ((uint16_t)_this->battleData.current_target_level_possibly / 5 +
                1) * 2;
    }
    return rank;
}

uint32_t __thiscall lifetap_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    uint16_t percent = figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, _this->battleData.current_figure);
    if (percent > 95)
    {
        rank = 0;
    }
    percent = figureAPI.getCurrentHealthPercent(_this->battleData.CGdFigure, target_index);
    if (percent < 10)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall petrify_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;

    if (spell_data->params[2] < _this->battleData.current_target_level_possibly)
    {
        rank = 0;
    }
    return rank;
}

// charm
// charm animal
uint32_t __thiscall charm_ai_handler(SF_CGdBattleDevelopment *_this,
                                     uint16_t target_index, uint16_t spell_line,
                                     SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((figureAPI.isFlagSet(_this->battleData.CGdFigure, target_index, UNKILLABLE)) ||
        (spell_data->params[6] < _this->battleData.current_target_level_possibly))
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall hallow_ai_handler(SF_CGdBattleDevelopment *_this,
                                      uint16_t target_index,
                                      uint16_t spell_line,
                                      SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((_this->battleData.CGdFigure->figures[target_index].flags & GdFigureFlags::UNDEAD) == 0)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall manatap_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    uint16_t current_mp = figureAPI.getCurrentStat(_this->battleData.CGdFigure, _this->battleData.current_figure, MANA);
    uint16_t max_mana = figureAPI.getMaxStat(_this->battleData.CGdFigure, _this->battleData.current_figure, MANA);

    if (current_mp <= (uint16_t)((max_mana * 95) / 100))
    {
        uint16_t target_mana = figureAPI.getCurrentStat(_this->battleData.CGdFigure, target_index, MANA);
        uint16_t target_max_mana = figureAPI.getMaxStat(_this->battleData.CGdFigure, target_index, MANA);
        if ((target_max_mana / 10) > target_mana)
        {
            rank = 0;
        }
    }
    else
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall confuse_ai_handler(SF_CGdBattleDevelopment *_this,
                                       uint16_t target_index,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (toolboxAPI.isUnitMelee(_this->battleData.CGdFigureToolBox, target_index))
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall demoralization_ai_handler(SF_CGdBattleDevelopment *_this,
                                              uint16_t target_index,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (spell_data->params[1] < _this->battleData.current_target_level_possibly)
    {
        rank = 0;
    }
    return rank;
}

// befriend
// disenchant
uint32_t __thiscall befriend_ai_handler(SF_CGdBattleDevelopment *_this,
                                        uint16_t target_index,
                                        uint16_t spell_line,
                                        SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (spell_data->params[0] < _this->battleData.current_target_level_possibly)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall disenchant_ai_handler(SF_CGdBattleDevelopment *_this,
                                          uint16_t target_index,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if (spell_data->params[0] < _this->battleData.current_target_level_possibly)
    {
        rank = 0;
    }
    if (_this->battleData.CGdFigure->figures[target_index].current_job.task != TASK_PET)
    {
        rank = 0;
    }
    return rank;
}
uint32_t __thiscall dispel_white_aura_ai_handler(SF_CGdBattleDevelopment *_this,
                                                 uint16_t target_index,
                                                 uint16_t spell_line,
                                                 SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    bool hasAura = false;
    if (toolboxAPI.hasAuraActive(_this->battleData.CGdFigureToolBox, target_index))
    {
        for (uint16_t node_id = figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure, target_index);
             node_id != 0;
             node_id = toolboxAPI.getNextNode((uint32_t *)_this->battleData.CGdDoubleLinkList, node_id))
        {
            uint16_t spell_index = toolboxAPI.getSpellIndexFromDLL((uint32_t *) _this->battleData.CGdDoubleLinkList,
                                                                   node_id);
            uint16_t spell_line = spellAPI.getSpellLine(_this->battleData.CGdSpell, spell_index);
            if (spellAPI.hasSpellTag(spell_line, SpellTag::WHITE_AURA_SPELL))
            {
                hasAura = true;
                break;
            }
        }
    }
    if (!hasAura)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall dispel_black_aura_ai_handler(SF_CGdBattleDevelopment *_this,
                                                 uint16_t target_index,
                                                 uint16_t spell_line,
                                                 SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    bool hasAura = false;
    if (toolboxAPI.hasAuraActive(_this->battleData.CGdFigureToolBox,
                                 target_index))
    {
        for (uint16_t node_id = figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure, target_index);
             node_id != 0;
             node_id = toolboxAPI.getNextNode((uint32_t *) _this->battleData.CGdDoubleLinkList, node_id))
        {
            uint16_t spell_index = toolboxAPI.getSpellIndexFromDLL((uint32_t *) _this->battleData.CGdDoubleLinkList,
                                                                   node_id);
            uint16_t spell_line = spellAPI.getSpellLine(_this->battleData.CGdSpell, spell_index);
            if (spellAPI.hasSpellTag(spell_line, SpellTag::BLACK_AURA_SPELL))
            {
                hasAura = true;
                break;
            }
        }
    }
    if (!hasAura)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall default_offensive_ai_handler(SF_CGdBattleDevelopment *_this,
                                                 uint16_t target_index,
                                                 uint16_t spell_line,
                                                 SF_CGdResourceSpell *spell_data)
{
    return 4;
}

uint32_t __thiscall dominate_ai_handler(SF_CGdBattleDevelopment *_this,
                                        uint16_t target_index,
                                        uint16_t spell_line,
                                        SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((spell_data->params[2] < _this->battleData.current_target_level_possibly) ||
        (figureAPI.isFlagSet(_this->battleData.CGdFigure, target_index, UNKILLABLE)))
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall dominate_animal_ai_handler(SF_CGdBattleDevelopment *_this,
                                               uint16_t target_index,
                                               uint16_t spell_line,
                                               SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((spell_data->params[2] < _this->battleData.current_target_level_possibly) ||
        (figureAPI.isFlagSet(_this->battleData.CGdFigure, target_index, UNKILLABLE)))
    {
        rank = 0;
    }
    // Vanilla 0x736500 (gate order - race check before resist roll):
    // engine GetRace (0x69B230) resolves summon race inheritance via the
    // FOLLOW_MODE flag, checkRaceIsAnimal (0x66DA20) reads the animal bit of
    // the runtime race map - no hardcoded race id list needed.
    if (!spellAPI.checkRaceIsAnimal(_this->battleData.CGdResource,
                                   figureAPI.getRace(_this->battleData.CGdFigure, target_index)))
    {
        rank = 0;
    }
    return rank;
}


uint32_t __thiscall dominate_undead_ai_handler(SF_CGdBattleDevelopment *_this,
                                               uint16_t target_index,
                                               uint16_t spell_line,
                                               SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 2;
    if ((spell_data->params[2] < _this->battleData.current_target_level_possibly) ||
        (figureAPI.isFlagSet(_this->battleData.CGdFigure, target_index, UNKILLABLE)))
    {
        rank = 0;
    }
    if (!figureAPI.isFlagSet(_this->battleData.CGdFigure, target_index, UNDEAD))
    {
        rank = 0;
    }
    return rank;
}
