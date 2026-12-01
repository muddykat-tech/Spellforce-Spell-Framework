#include "sf_ai_aoe_handlers.h"
#include "../core/sf_wrappers.h"


uint32_t __thiscall raise_dead_ai_handler(SF_CGdBattleDevelopment *_this,
                                          SF_Coord *cast_position,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    CGdFigureIterator iter;
    iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
    iteratorAPI.figureIteratorSetPointers(&iter, _this->battleData.CGdFigure,
                                          _this->battleData.autoclass22,
                                          _this->battleData.CGdWorld);

    iteratorAPI.iteratorSetArea(&iter, cast_position, spell_data->params[2]);
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    SF_CGdFigure *sf_figures = _this->battleData.CGdFigure;

    uint16_t figure_index = iteratorAPI.getNextFigure(&iter);
    while (figure_index != 0)
    {
        if (sf_figures->figures[figure_index].owner != (uint16_t)(-1))
        {
            if (sf_figures->figures[figure_index].owner ==
                sf_figures->figures[_this->battleData.current_figure].owner)
            {
                if ((sf_figures->figures[figure_index].flags &
                     GdFigureFlags::IS_DEAD) != 0)
                {
                    if ((sf_figures->figures[figure_index].debug_flags & 0x2) ==
                        0)
                    {
                        x_sum += sf_figures->figures[figure_index].position.X;
                        y_sum += sf_figures->figures[figure_index].position.Y;
                        count++;
                    }
                }
            }
        }
        figure_index = iteratorAPI.getNextFigure(&iter);
    }

    if (count < 3)
    {
        rank = 0;
    }
    else
    {
        x_sum = x_sum / count;
        y_sum = y_sum / count;
        cast_position->X = x_sum;
        cast_position->Y = y_sum;
    }
    iteratorAPI.disposeFigureIterator(&iter);
    return rank;
}

/* Wounded = alive ally whose missing HP reaches the utility gate:
 * min(figure max HP / share, heal volume / share), both in HP. A figure
 * counts only with a real deficit (cur < max). Deviation from vanilla:
 * the vanilla ranker checks the army aggregate only. */
static bool is_wounded_enough(SF_CGdFigure *sf_figures,
                              uint16_t figure_index,
                              SF_CGdResourceSpell *spell_data)
{
    uint32_t fig_max = figureAPI.getMaxStat(sf_figures, figure_index,
                                            HEALTH);
    uint32_t cur = figureAPI.getCurrentStat(sf_figures, figure_index,
                                            HEALTH);
    if (cur >= fig_max)
    {
        return false;
    }
    uint32_t threshold = spell_data->params[1] / 2;
    uint32_t by_max = fig_max / 10;
    if (by_max < threshold)
    {
        threshold = by_max;
    }
    return (fig_max - cur) >= threshold;
}

uint32_t __thiscall area_heal_ai_handler(SF_CGdBattleDevelopment *_this,
                                         SF_Coord *cast_position,
                                         uint16_t spell_line,
                                         SF_CGdResourceSpell *spell_data)
{
    uint32_t max_hp = _this->battleData.figures_max_hp;
    if (max_hp == 0)
    {
        return 0; /* guards division by zero, vanilla divides unguarded */
    }
    if (((_this->battleData.figures_missing_hp * 100) / max_hp) <= 4)
    {
        return 0; /* vanilla 0x7612F8: rank 1 only above 4 percent */
    }

    CGdFigureIterator iter;
    iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
    iteratorAPI.figureIteratorSetPointers(&iter, _this->battleData.CGdFigure,
                                          _this->battleData.autoclass22,
                                          _this->battleData.CGdWorld);
    iteratorAPI.iteratorSetArea(&iter, cast_position, spell_data->params[0]);
    uint16_t wounded_count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    SF_CGdFigure *sf_figures = _this->battleData.CGdFigure;

    uint16_t figure_index = iteratorAPI.getNextFigure(&iter);
    while (figure_index != 0)
    {
        if (sf_figures->figures[figure_index].owner != (uint16_t)(-1))
        {
            if (sf_figures->figures[figure_index].owner ==
                sf_figures->figures[_this->battleData.current_figure].owner)
            {
                if ((sf_figures->figures[figure_index].flags &
                     GdFigureFlags::IS_DEAD) == 0)
                {
                    if (is_wounded_enough(sf_figures, figure_index,
                                          spell_data))
                    {
                        x_sum += sf_figures->figures[figure_index].position.X;
                        y_sum += sf_figures->figures[figure_index].position.Y;
                        wounded_count++;
                    }
                }
            }
        }
        figure_index = iteratorAPI.getNextFigure(&iter);
    }
    iteratorAPI.disposeFigureIterator(&iter);

    if (wounded_count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / wounded_count;
    cast_position->Y = y_sum / wounded_count;
    return 1;
}

uint32_t __thiscall revenge_ai_handler(SF_CGdBattleDevelopment *_this,
                                       SF_Coord *cast_position,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    if (((_this->battleData.figures_missing_hp * 100) /
         _this->battleData.figures_max_hp) < 5)
    {
        return 0;
    }
    CGdFigureIterator iter;
    iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
    iteratorAPI.figureIteratorSetPointers(&iter, _this->battleData.CGdFigure,
                                          _this->battleData.autoclass22,
                                          _this->battleData.CGdWorld);

    iteratorAPI.iteratorSetArea(&iter, cast_position, spell_data->params[2]);
    uint16_t count = 0;
    SF_CGdFigure *sf_figures = _this->battleData.CGdFigure;
    uint16_t figure_index = iteratorAPI.getNextFigure(&iter);
    while (figure_index != 0)
    {
        if (sf_figures->figures[figure_index].owner != (uint16_t)(-1))
        {
            if (sf_figures->figures[figure_index].owner ==
                sf_figures->figures[_this->battleData.current_figure].owner)
            {
                if ((sf_figures->figures[figure_index].flags &
                     GdFigureFlags::IS_DEAD) != 0)
                {
                    if ((sf_figures->figures[figure_index].flags &
                         GdFigureFlags::USED_FOR_REVENGE) != 0)
                    {
                        count++;
                    }
                }
            }
            if (count >= 5)
            {
                break;
            }
        }
        figure_index = iteratorAPI.getNextFigure(&iter);
    }

    if (count < 5)
    {
        rank = 0;
    }
    iteratorAPI.disposeFigureIterator(&iter);
    return rank;
}

uint32_t __thiscall torture_ai_handler(SF_CGdBattleDevelopment *_this,
                                       SF_Coord *cast_position,
                                       uint16_t spell_line,
                                       SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    CGdFigureIterator iter;
    iteratorAPI.figureIteratorInit(&iter, 0, 0, 0x3ff, 0x3ff);
    iteratorAPI.figureIteratorSetPointers(&iter, _this->battleData.CGdFigure,
                                          _this->battleData.autoclass22,
                                          _this->battleData.CGdWorld);
    iteratorAPI.iteratorSetArea(&iter, cast_position, spell_data->params[2]);
    uint16_t count = 0;
    SF_CGdFigure *sf_figures = _this->battleData.CGdFigure;
    uint16_t figure_index = iteratorAPI.getNextFigure(&iter);
    while (figure_index != 0)
    {
        if (sf_figures->figures[figure_index].owner != (uint16_t)(-1))
        {
            if (sf_figures->figures[figure_index].owner !=
                sf_figures->figures[_this->battleData.current_figure].owner)
            {
                if ((sf_figures->figures[figure_index].flags &
                     GdFigureFlags::IS_DEAD) != 0)
                {
                    if ((sf_figures->figures[figure_index].flags &
                         GdFigureFlags::USED_FOR_REVENGE) != 0)
                    {
                        count++;
                    }
                }
            }
            if (count >= 5)
            {
                break;
            }
        }
        figure_index = iteratorAPI.getNextFigure(&iter);
    }

    if (count < 5)
    {
        rank = 0;
    }
    iteratorAPI.disposeFigureIterator(&iter);
    return rank;
}

uint32_t __thiscall fog_ai_handler(SF_CGdBattleDevelopment *_this,
                                   SF_Coord *cast_position, uint16_t spell_line,
                                   SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;

    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure,
                                           target_index))
        {
            if (spell_data->params[0] >= distance)
            {
                count++;
            }
        }
        else
        {
            if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                         target_index, spell_line))
            {
                if (spell_data->params[0] >= distance)
                {
                    count++;
                }
            }
        }
        if (count > 2)
        {
            break;
        }
    }

    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}

/* illuminate_ai_handler - mirror of fog_ai_handler on the allied side
 * (engine VA 0x73EA50): counts the caster's living allies within
 * spell_data->params[2] of the cast position; >= 3 -> rank 1, else 0.
 * Known side effect: the vanilla effect has NO owner filter - enemies inside
 * the same radius also get the sight buff (sight 256 via GetSightRange
 * 0x6FE2F4). Unfixable at effect level; this handler only ranks the allied
 * centroid as the intended target. */
uint32_t __thiscall illuminate_ai_handler(SF_CGdBattleDevelopment *_this,
                                          SF_Coord *cast_position,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    for (uint16_t i = 0; i < _this->battleData.ally_figures.entityCount; i++)
    {
        uint16_t ally_index = _this->battleData.ally_figures.data[i].entity_index;
        if (figureAPI.isAlive(_this->battleData.CGdFigure, ally_index))
        {
            SF_Coord ally_pos =
                _this->battleData.CGdFigure->figures[ally_index].position;
            if (spell_data->params[2] >= getDistance(cast_position, &ally_pos))
            {
                count++;
            }
        }
        if (count > 2)
        {
            break;
        }
    }
    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}

/* Per-line area crowd handlers. Each spell line below is self-contained:
 * it picks its crowd by side (allied/enemy list), gates every figure on
 * aliveness and - for the six family lines - on carrying no pair single
 * (an explicit kGdSpellLine constant), reads its radius from the gamedata
 * params slot of its line (params[0] for the six, params[2] for
 * DarknessArea / FeetClay), returns 0 below 3 counted figures and rank 1
 * with cast_position written back as the centroid of the counted figures
 * (pattern: area_heal_ai_handler). */

/* SlownessArea (37): enemy crowd, pair Slowness (4), radius params[0]. */
uint32_t __thiscall slowness_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                             SF_Coord *cast_position,
                                             uint16_t spell_line,
                                             SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.enemy_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineSlowness))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* InflexibilityArea (38): enemy crowd, pair Inflexibility (34), radius
 * params[0]. */
uint32_t __thiscall inflexibility_area_ai_handler(
    SF_CGdBattleDevelopment *_this, SF_Coord *cast_position,
    uint16_t spell_line, SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.enemy_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineInflexibility))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* PlagueArea (40): enemy crowd, pair Mutation (199), radius params[0];
 * Pestilence (23) carriers still count. */
uint32_t __thiscall plague_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                           SF_Coord *cast_position,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.enemy_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineMutation))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* QuicknessArea (49): allied crowd, pair Quickness (48), radius params[0]. */
uint32_t __thiscall quickness_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                              SF_Coord *cast_position,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.ally_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineQuickness))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* FlexibilityArea (51): allied crowd, pair Flexibility (50), radius
 * params[0]. */
uint32_t __thiscall flexibility_area_ai_handler(
    SF_CGdBattleDevelopment *_this, SF_Coord *cast_position,
    uint16_t spell_line, SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.ally_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineFlexibility))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* StrengthenArea (53): allied crowd, pair Strengthen (52), radius
 * params[0]. */
uint32_t __thiscall strengthen_area_ai_handler(
    SF_CGdBattleDevelopment *_this, SF_Coord *cast_position,
    uint16_t spell_line, SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.ally_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineStrengthen))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[0] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* DarknessArea (200): enemy crowd, skip figures already carrying the line,
 * radius params[2]. */
uint32_t __thiscall darkness_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                             SF_Coord *cast_position,
                                             uint16_t spell_line,
                                             SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.enemy_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineDarknessArea))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[2] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}

/* FeetClay (210): enemy crowd, skip figures already carrying the line,
 * radius params[2].
 * radius slot params[2] per gamedata; engine effect not disassembled (open point). */
uint32_t __thiscall feet_clay_ai_handler(SF_CGdBattleDevelopment *_this,
                                         SF_Coord *cast_position,
                                         uint16_t spell_line,
                                         SF_CGdResourceSpell *spell_data)
{
    const EntityPriorityList *crowd = &_this->battleData.enemy_figures;
    uint16_t count = 0;
    uint32_t x_sum = 0;
    uint32_t y_sum = 0;
    for (uint16_t i = 0; i < crowd->entityCount; i++)
    {
        uint16_t figure_index = crowd->data[i].entity_index;
        if (!figureAPI.isAlive(_this->battleData.CGdFigure, figure_index) ||
            toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                    figure_index, kGdSpellLineFeetClay))
        {
            continue;
        }
        SF_Coord figure_pos =
            _this->battleData.CGdFigure->figures[figure_index].position;
        if (spell_data->params[2] < getDistance(cast_position, &figure_pos))
        {
            continue;
        }
        x_sum += figure_pos.X;
        y_sum += figure_pos.Y;
        count++;
    }
    if (count < 3)
    {
        return 0;
    }
    cast_position->X = x_sum / count;
    cast_position->Y = y_sum / count;
    return 1;
}
uint32_t __thiscall area_pain_ai_handler(SF_CGdBattleDevelopment *_this,
                                         SF_Coord *cast_position,
                                         uint16_t spell_line,
                                         SF_CGdResourceSpell *spell_data)
{
    return 1;
}

uint32_t __thiscall rain_ai_handler(SF_CGdBattleDevelopment *_this,
                                    SF_Coord *cast_position,
                                    uint16_t spell_line,
                                    SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;
    uint16_t limit = (length + 2) / 3;
    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (spell_data->params[2] >= distance)
        {
            count++;
        }
        if (count >= limit)
        {
            break;
        }
    }
    if (count < limit)
    {
        rank = 0;
    }
    return rank;
}

uint32_t __thiscall area_freeze_ai_handler(SF_CGdBattleDevelopment *_this,
                                           SF_Coord *cast_position,
                                           uint16_t spell_line,
                                           SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;

    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure,
                                           target_index))
        {
            if (spell_data->params[1] >= distance)
            {
                count++;
            }
        }
        else
        {
            if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                         target_index, spell_line))
            {
                if (spell_data->params[1] >= distance)
                {
                    count++;
                }
            }
        }
        if (count > 2)
        {
            break;
        }
    }

    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}

uint32_t __thiscall hypnotize_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                              SF_Coord *cast_position,
                                              uint16_t spell_line,
                                              SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;

    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure,
                                           target_index))
        {
            if (spell_data->params[3] >= distance)
            {
                count++;
            }
        }
        else
        {
            if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                         target_index, spell_line))
            {
                if (spell_data->params[3] >= distance)
                {
                    count++;
                }
            }
        }
        if (count > 2)
        {
            break;
        }
    }

    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}

uint32_t __thiscall default_aoe_offensive_ai_handler(
    SF_CGdBattleDevelopment *_this, SF_Coord *cast_position,
    uint16_t spell_line, SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;

    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure,
                                           target_index))
        {
            if (spell_data->params[2] >= distance)
            {
                count++;
            }
        }
        else
        {
            if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox,
                                         target_index, spell_line))
            {
                if (spell_data->params[2] >= distance)
                {
                    count++;
                }
            }
        }
        if (count > 2)
        {
            break;
        }
    }

    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}

// DecayArea (17) - copy of default_aoe_offensive_ai_handler with the radius
// source switched to params[0] (params[2] is the duration in ms -> a
// screen-wide "radius bag"); the sample's count<3 -> 0 threshold kept as-is.
uint32_t __thiscall decay_area_ai_handler(SF_CGdBattleDevelopment *_this,
                                          SF_Coord *cast_position,
                                          uint16_t spell_line,
                                          SF_CGdResourceSpell *spell_data)
{
    uint32_t rank = 1;
    uint16_t count = 0;
    ushort_list_node *enemy_list =
        &(_this->battleData.another_figure_list[_this->battleData.current_figure]);
    uint16_t length = ((uint32_t)enemy_list->data -
                       (uint32_t)(enemy_list->first)) >> 1;

    for (uint16_t i = 0; i < length; i++)
    {
        uint16_t target_index = enemy_list->first[i];
        SF_Coord target_pos;
        target_pos.X =
            _this->battleData.CGdFigure->figures[target_index].position.X;
        target_pos.Y =
            _this->battleData.CGdFigure->figures[target_index].position.Y;
        uint16_t distance = getDistance(cast_position, &target_pos);
        if (figureAPI.getSpellJobStartNode(_this->battleData.CGdFigure, target_index))
        {
            if (spell_data->params[0] >= distance)
            {
                count++;
            }
        }
        else
        {
            if (!toolboxAPI.hasSpellOnIt(_this->battleData.CGdFigureToolBox, target_index, spell_line))
            {
                if (spell_data->params[0] >= distance)
                {
                    count++;
                }
            }
        }
        if (count > 2)
        {
            break;
        }
    }

    if (count < 3)
    {
        rank = 0;
    }

    return rank;
}
