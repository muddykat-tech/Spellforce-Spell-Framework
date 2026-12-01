#include "sf_sub_effect_handlers.h"
#include "../core/sf_hooks.h"
#include "../core/sf_wrappers.h"
#include <cstdio>

/**
 * elemental_scatter_area - AoE branch of the elemental subspell relay:
 * scatter the subspell over the 9-tile delta table around the effect
 * position and cast it on every alive, targetable, hostile figure.
 */
static void elemental_scatter_area(SF_CGdEffect *_this, uint16_t effect_index,
                                   uint16_t spell_id, uint16_t source_index)
{
    uint16_t map_size = _this->CGdWorld->map_size;
    for (uint16_t i = 0; i < 9; i++)
    {
        uint16_t cell_x = _this->CGdWorld->unknown1[i].uknwn1 + _this->effects[effect_index].position.X;
        uint16_t cell_y = _this->CGdWorld->unknown1[i].uknwn2 + _this->effects[effect_index].position.Y;
        if ((cell_x < map_size) && (cell_y < map_size))
        {
            if ((_this->CGdWorld->cells[cell_y * 0x400 + cell_x].world_cell_flags & 0x10) != 0)
            {
                uint16_t target_index =
                    toolboxAPI.getFigureFromWorld(_this->CGdWorldToolBox, cell_x, cell_y, 0);
                if ((figureAPI.isAlive(_this->CGdFigure, target_index) &&
                     toolboxAPI.isTargetable(_this->CGdFigureToolBox, target_index)) &&
                    (((!toolboxAPI.figuresCheckFriendly(_this->CGdFigureToolBox, source_index, target_index)) &&
                      (!toolboxAPI.figuresCheckNeutral( _this->CGdFigureToolBox, source_index, target_index))) ||
                     (_this->CGdFigure->figures[target_index].owner != 0)))
                {
                    addSpellToFigure(_this->CGdSpell, spell_id,
                                     source_index, target_index);
                }
            }
        }
    }
}

/**
 * elemental_relay_direct - point relay of the elemental subspell through
 * addSpellToFigure (entity_type 1, zero position) after the INDEX2/TYPE2 guard.
 */
static void elemental_relay_direct(SF_CGdEffect *_this, uint16_t effect_index,
                                   uint16_t spell_id, uint16_t source_index)
{
    uint16_t figure_index2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX2);
    uint8_t figure_type2 = 0;
    if (figure_index2)
    {
        figure_type2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_TYPE2);
    }
    if (!figure_type2 || !figure_index2)
    {
        return;
    }
    addSpellToFigure(_this->CGdSpell, spell_id, source_index, figure_index2);
}

/**
 * rock_bullet_relay_direct - point relay for the rock bullet pair: passes
 * EFFECT_ENTITY_INDEX3 as the 6th addSpell argument (chain anchor read only
 * by the rock bullet branch) and guards the target, not the source.
 */
static void rock_bullet_relay_direct(SF_CGdEffect *_this, uint16_t effect_index,
                                     uint16_t spell_id, uint16_t source_index)
{
    uint8_t figure_type1 = 0;
    if (source_index)
    {
        figure_type1 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_TYPE);
    }
    uint16_t figure_index2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX2);
    uint16_t figure_index3 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX3);
    uint8_t figure_type2 = 0;
    if (figure_index2)
    {
        figure_type2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_TYPE2);
    }
    if (!figure_type2 || !figure_index2)
    {
        return;
    }
    SF_CGdTargetData source = {figure_type1, source_index, {0, 0}};
    SF_CGdTargetData target = {figure_type2, figure_index2, {0, 0}};
    spellAPI.addSpell(_this->CGdSpell, spell_id, _this->OpaqueClass->current_step, &source, &target, figure_index3);
}

void __thiscall fire_burst_sub_effect_handler(SF_CGdEffect *_this, uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall ice_burst_sub_effect_handler(SF_CGdEffect *_this, uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall almightiness_elemental_effect_sub_effect_handler(SF_CGdEffect *_this,
                                                                 uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall essence_elemental_effect_sub_effect_handler(SF_CGdEffect *_this,
                                                            uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall fire_burst_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                      uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall ice_burst_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                     uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall fire_ball_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                     uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        elemental_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall rock_bullet_sub_effect_handler(SF_CGdEffect *_this, uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        rock_bullet_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall rock_bullet_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                       uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint16_t sub_spell_flag = effectAPI.getEffectXData(_this, effect_index, EFFECT_ADD_SUBSPELL);
    if (sub_spell_flag != 1)
    {
        elemental_scatter_area(_this, effect_index, spell_id, source_index);
    }
    else
    {
        rock_bullet_relay_direct(_this, effect_index, spell_id, source_index);
    }
}

void __thiscall common_sub_effect_handler(SF_CGdEffect *_this, uint16_t effect_index)
{
    uint16_t spell_id = effectAPI.getEffectXData(_this, effect_index, EFFECT_SUBSPELL_ID);
    uint16_t source_index = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX);
    uint8_t figure_type1 = 0;
    if (source_index)
    {
        figure_type1 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_TYPE);
    }
    uint16_t figure_index2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_INDEX2);
    uint8_t figure_type2 = 0;
    if (figure_index2)
    {
        figure_type2 = effectAPI.getEffectXData(_this, effect_index, EFFECT_ENTITY_TYPE2);
    }
    if (!figure_type2 || !figure_index2)
    {
        return;
    }
    if (!figure_type1 || !source_index)
    {
        return;
    }
    SF_CGdTargetData source = {figure_type1, source_index, {0, 0}};
    SF_CGdTargetData target = {figure_type2, figure_index2, {0, 0}};
    spellAPI.addSpell(_this->CGdSpell, spell_id, _this->OpaqueClass->current_step, &source, &target, 0);
}

void __thiscall default_sub_effect_handler(SF_CGdEffect *_this,
                                           uint16_t effect_index)
{
    return;
}
