#include "../core/sf_hooks.h"
#include "../core/sf_wrappers.h"

#include "../registry/sf_mod_registry.h"

#include "sf_spellend_handlers.h"
#include "sf_spelleffect_handlers.h"
#include "sf_spellrefresh_handlers.h"

// default case for spells with duration refresh
int __thiscall first_block_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}
// case 0x04
int __thiscall slowness_refresh_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =_this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index,
                                              spell_data.params[0]);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x10
int __thiscall decay_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR,
                                              target_index,
                                              spell_data.params[2]);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }

    // Family displacement - a cast of the single line
    // (16) sheds the family's area debuff (17) FROM THIS FIGURE. The scan of
    // the TARGET's spell-job list runs on EVERY call, independently of the
    // same-line branch above (the CheckCanApply dispatch fires this handler
    // on the first cast too). Instances are identified by
    // spell_line (kGdSpellLineDecayArea), not spell_job. Per-figure
    // DETACH only: undo +(int8_t)params[1] of the area instance's own
    // spell_data (old generation) strictly AFTER a successful
    // removeSpellFromList (no attach -> no undo); the shared area job
    // node is NOT killed (no removeDLLNode/setEffectDone) - other attached
    // figures keep the debuff, the orphan lives until its self-limiting
    // expiry sweep finds no attachment. Scanning the target's job
    // list (not the global active_spell_list, unlike the DecayArea (17)
    // refresh) means a figure
    // detached here is not found again - a repeated re-cast gives no second
    // undo. Caster-neutral: the target's own area debuff is displaced the
    // same way. The next node is cached before any teardown so the
    // walk survives unlinking.
    uint16_t node = figureAPI.getSpellJobStartNode(_this->CGdFigure,
                                                   target_index);
    while (node != 0)
    {
        uint16_t next_node = toolboxAPI.getNextNode(
            (uint32_t *)_this->CGdDoubleLinkedList, node);
        uint16_t area_idx = toolboxAPI.getSpellIndexFromDLL(
            (uint32_t *)_this->CGdDoubleLinkedList, node);
        if (_this->active_spell_list[area_idx].spell_line ==
            (uint16_t)kGdSpellLineDecayArea)
        {
            SF_CGdResourceSpell area_spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &area_spell_data,
                                          _this->active_spell_list[
                                              area_idx].spell_id);
            if (toolboxAPI.removeSpellFromList(_this->CGdFigureToolBox,
                                               target_index, area_idx))
            {
                figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR,
                                                  target_index,
                                                  (int8_t)area_spell_data
                                                      .params[1]);
            }
        }
        node = next_node;
    }
    return 1;
}

// case 0x22
int __thiscall inflexibility_refresh_handler(SF_CGdSpell *_this,
                                             uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY,
                                              target_index,
                                              spell_data.params[0]);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x23
int __thiscall weaken_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STRENGTH,
                                              target_index,
                                              spell_data.params[0]);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x30
int __thiscall quickness_refresh_handler(SF_CGdSpell *_this,
                                         uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            int8_t bonus = (int8_t)(-spellAPI.getXData(_this,
                                                       old_index,
                                                       SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED,
                                              target_index, bonus);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x36 - "newest instance wins": old instance undone strictly by its
// xdata marker (0 -> no-op); no spell_data.params[0] fallback on refresh.
int __thiscall guard_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line, spell_index);
        if (old_index)
        {
            int8_t applied = (int8_t)spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER);
            if (applied != 0)
            {
                figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, target_index, (int8_t)(-applied));
                spellAPI.setXData(_this, old_index, SPELL_STAT_MUL_MODIFIER, 0);
            }
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x11 - "newest instance wins" for the area line: instances attach to
// many figures, so the old-instance scan walks the whole active_spell_list;
// each old line-17 instance is undone by its OWN spell_data.params[1] via the
// shared self-limiting sweep, then removed. Always returns 1.
int __thiscall decay_area_refresh_handler(SF_CGdSpell *_this,
                                          uint16_t spell_index)
{
    for (uint16_t i = 1; i <= _this->max_used; i++)
    {
        if (i == spell_index)
            continue;
        SF_GdSpell *old_spell = &_this->active_spell_list[i];
        if ((old_spell->spell_id == 0) ||
            (old_spell->spell_line != (uint16_t)kGdSpellLineDecayArea))
            continue;

        SF_CGdResourceSpell old_spell_data;
        spellAPI.getResourceSpellData(_this->CGdResource, &old_spell_data, old_spell->spell_id);
        decay_area_sweep_attached_figures(_this->CGdFigureToolBox, _this->CGdFigure, i,
                                         (int8_t)old_spell_data.params[1]);
        spellAPI.removeDLLNode(_this, i);
        spellAPI.setEffectDone(_this, i, 0);
    }
    return 1;
}

// case 0x32
int __thiscall flexibility_refresh_handler(SF_CGdSpell *_this,
                                           uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            int8_t bonus = (int8_t)(-spellAPI.getXData(_this,
                                                       old_index,
                                                       SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY,
                                              target_index, bonus);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x34
int __thiscall strength_refresh_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            int8_t bonus = (int8_t)(-spellAPI.getXData(_this,
                                                       old_index,
                                                       SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STRENGTH,
                                              target_index, bonus);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}
// case 0x40, 0x41
int __thiscall brilliance_refresh_handler(SF_CGdSpell *_this,
                                          uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            uint16_t max_mana = figureAPI.getMaxStat(_this->CGdFigure, target_index, MANA);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WISDOM,
                                              target_index,
                                              -spell_data.params[0]);
            toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox,
                                         target_index);
            figureAPI.rescaleMana(_this->CGdFigure, target_index,
                                  max_mana);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 99 (0x63)
int __thiscall suffocation_refresh_handler(SF_CGdSpell *_this,
                                           uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            uint16_t max_health = figureAPI.getMaxStat(_this->CGdFigure, target_index, HEALTH);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STAMINA,
                                              target_index,
                                              spell_data.params[0]);
            toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox,
                                         target_index);
            figureAPI.rescaleHealth(_this->CGdFigure, target_index,
                                    max_health);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

// case 0x64 (100)
int __thiscall inablility_refresh_handler(SF_CGdSpell *_this,
                                          uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY,
                                              target_index,
                                              spell_data.params[0]);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall slow_fighting_refresh_handler(SF_CGdSpell *_this,
                                             uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index =
            toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                           target_index, spell_line,
                                           spell_index);
        if (old_index)
        {
            spellAPI.removeDLLNode(_this, old_index);

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[
                                              old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED,
                                              target_index,
                                              spell_data.params[0]);

            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall dexterity_refresh_handler(SF_CGdSpell *_this,
                                         uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);
    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            int8_t bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, bonus);
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall endurance_refresh_handler(SF_CGdSpell *_this,
                                         uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            uint16_t max_health = figureAPI.getMaxStat(_this->CGdFigure, target_index, HEALTH);
            int8_t bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STAMINA, target_index, bonus);
            toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
            figureAPI.rescaleHealth(_this->CGdFigure, target_index, max_health);
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall fast_fighting_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =_this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t spell_index2 = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                                               target_index, spell_line, spell_index);
        if (spell_index2)
        {
            int8_t bonus = spellAPI.getXData(_this, spell_index2, SPELL_STAT_MUL_MODIFIER);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, bonus);
            spellAPI.removeDLLNode(_this, spell_index2);
            spellAPI.setEffectDone(_this, spell_index2, 0);
        }
    }
    return 1;
}

int __thiscall charisma_refresh_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, CHARISMA, target_index, -spell_data.params[0]);
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall enlightenment_refresh_handler(SF_CGdSpell *_this,
                                             uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            uint16_t max_mana = figureAPI.getMaxStat(_this->CGdFigure, target_index, MANA);
            int8_t bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, INTELLIGENCE, target_index, bonus);
            bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER2));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WISDOM, target_index, bonus);
            toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
            figureAPI.rescaleMana(_this->CGdFigure, target_index, max_mana);

            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall melt_resistance_refresh_handler(SF_CGdSpell *_this,
                                               uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);
    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index,
                                                            spell_line, spell_index);
        if (old_index)
        {
            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_ICE, target_index, spell_data.params[0]);

            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall chill_resistance_refresh_handler(SF_CGdSpell *_this,
                                                uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);
    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line,
                                                            spell_index);
        if (old_index)
        {

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_FIRE, target_index, spell_data.params[0]);

            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall white_almightness_refresh_handler(SF_CGdSpell *_this,
                                                 uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line,
                                                            spell_index);
        if (old_index)
        {

            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, -spell_data.params[3]);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index,-spell_data.params[2]);

            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall black_almightness_refresh_handler(SF_CGdSpell *_this,
                                                 uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index =_this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);
    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line,
                                                            spell_index);
        if (old_index)
        {


            SF_CGdResourceSpell spell_data;
            spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                          _this->active_spell_list[old_index].spell_id);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, spell_data.params[3]);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, spell_data.params[2]);
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall mutation_refresh_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);

    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line,
                                                            spell_index);
        if (old_index)
        {
            int8_t bonus = spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER);

            uint16_t stat_value = _this->CGdFigure->figures[target_index].resistance_fire.base_val;
            int8_t recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_FIRE, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].fight_speed.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].intelligence.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, INTELLIGENCE, target_index, recalc_value);

            stat_value =_this->CGdFigure->figures[target_index].stamina.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STAMINA, target_index, recalc_value);

            bonus = spellAPI.getXData(_this, old_index,SPELL_STAT_MUL_MODIFIER2);

            stat_value = _this->CGdFigure->figures[target_index].resistance_ice.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure,RESISTANCE_ICE, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].cast_speed.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, CAST_SPEED,target_index, recalc_value);

            stat_value =_this->CGdFigure->figures[target_index].wisdom.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WISDOM, target_index, recalc_value);

            bonus = spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER3);

            stat_value = _this->CGdFigure->figures[target_index].resistance_black.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_BLACK, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].walk_speed.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].charisma.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, CHARISMA, target_index, recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].dexterity.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, recalc_value);

            bonus = spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER4);

            stat_value = _this->CGdFigure->figures[target_index].resistance_mental.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_MENTAL, target_index, recalc_value);

            stat_value =_this->CGdFigure->figures[target_index].strength.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, STRENGTH,target_index,recalc_value);

            stat_value = _this->CGdFigure->figures[target_index].agility.base_val;
            recalc_value = stat_value - ((bonus * stat_value) / 100);
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, recalc_value);

            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall eternity_refresh_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line);
    if (hasSpell)
    {
        uint16_t old_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_line,
                                                            spell_index);
        if (old_index)
        {
            int8_t bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, bonus);
            bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER2));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, bonus);
            bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER3));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, bonus);
            bonus = (int8_t)(-spellAPI.getXData(_this, old_index, SPELL_STAT_MUL_MODIFIER4));
            figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index, bonus);
            spellAPI.removeDLLNode(_this, old_index);
            spellAPI.setEffectDone(_this, old_index, 0);
        }
    }
    return 1;
}

int __thiscall warcry_berserk_refresh_handler(SF_CGdSpell *_this,
                                              uint16_t spell_index)
{
    uint16_t spell_id = _this->active_spell_list[spell_index].spell_id;

    SF_CGdResourceSpell spell_data;
    SF_CGdResourceSpell *ref =
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                      spell_id);

    uint16_t spell_line_id = ref->spell_line_id;
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;

    // We need the prelog, not sure if 100% required, but following vanilla logic is best.
    bool returnValue = first_block_refresh_handler(_this, spell_index);

    if (spell_line_id == 0x94)
    {
        spell_line_id = 0x98;
    }
    else
    {
        spell_line_id = 0x94;
    }

    // we check if it has the incompatible spell on the target
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line_id);
    if (!hasSpell)
        return returnValue;

    // If it does, we need to double check if the entity has the spell properly
    spell_line_id = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                                   target_index,
                                                   spell_line_id, spell_index);

    if (!spell_line_id)
        return returnValue;

    // In Ghidra, we'd break out of the main switch here, but in our handler we just directly call these functions
    spellAPI.removeDLLNode(_this, spell_line_id);
    spellAPI.setEffectDone(_this, spell_line_id, 0);

    return returnValue;
}

int __thiscall patronize_shelter_refresh_handler(SF_CGdSpell *_this,
                                                 uint16_t spell_index)
{
    uint16_t spell_id = _this->active_spell_list[spell_index].spell_id;

    SF_CGdResourceSpell spell_data;
    SF_CGdResourceSpell *ref = spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell_id);

    uint16_t spell_line_id = ref->spell_line_id;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;

    // We need the prelog, not sure if 100% required, but following vanilla logic is best.
    bool returnValue = first_block_refresh_handler(_this, spell_index);

    if (spell_line_id == 0x96)
    {
        spell_line_id = 0x9a;
    }
    else
    {
        spell_line_id = 0x96;
    }

    // we check if it has the incompatible spell on the target
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line_id);
    if (!hasSpell)
        return returnValue;

    // If it does, we need to double check if the entity has the spell properly
    spell_line_id = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                                   target_index,
                                                   spell_line_id, spell_index);

    if (!spell_line_id)
        return returnValue;

    // In Ghidra, we'd break out of the main switch here, but in our handler we just directly call these functions
    spellAPI.removeDLLNode(_this, spell_line_id);
    spellAPI.setEffectDone(_this, spell_line_id, 0);

    return returnValue;
}

int __thiscall endurance_durability_refresh_handler(SF_CGdSpell *_this,
                                                    uint16_t spell_index)
{
    // Essentially, prevents warcry from being used if Berserk is active.
    uint16_t spell_id = _this->active_spell_list[spell_index].spell_id;

    SF_CGdResourceSpell spell_data;
    SF_CGdResourceSpell *ref = spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, spell_id);

    uint16_t spell_line_id = ref->spell_line_id;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;

    // We need the prelog, not sure if 100% required, but following vanilla logic is best.
    bool returnValue = first_block_refresh_handler(_this, spell_index);

    if (spell_line_id == 0x97)
    {
        spell_line_id = 0x9b;
    }
    else
    {
        spell_line_id = 0x97;
    }

    // we check if it has the incompatible spell on the target
    bool hasSpell = toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox,
                                            target_index, spell_line_id);
    if (!hasSpell)
        return returnValue;

    // If it does, we need to double check if the entity has the spell properly
    spell_line_id = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                                   target_index,
                                                   spell_line_id, spell_index);

    if (!spell_line_id)
        return returnValue;

    // In Ghidra, we'd break out of the main switch here, but in our handler we just directly call these functions
    spellAPI.removeDLLNode(_this, spell_line_id);
    spellAPI.setEffectDone(_this, spell_line_id, 0);
    return returnValue;
}

// case 17
int __thiscall pestilence_refresh_handler(SF_CGdSpell *_this,
                                          uint16_t spell_index)
{
    uint16_t spell_id = _this->active_spell_list[spell_index].spell_id;

    SF_CGdResourceSpell spell_data;
    SF_CGdResourceSpell *ref =
        spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                      spell_id);

    uint16_t spell_line_id = ref->spell_line_id;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;

    bool does_figure_have_spell_on_it =
        toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                spell_line_id);

    if (does_figure_have_spell_on_it == 0)
        return 1;

    // Ghidra LAB GOTO LABEL
    spell_line_id = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox,
                                                   target_index,
                                                   spell_line_id, spell_index);
    if (!spell_line_id)
        return 1;

    return 0;
}

int __thiscall domination_spell_refresh_handler(SF_CGdSpell *_this,
                                                uint16_t spell_index)
{
#if _DEBUG_
    log_info("Domination Spell Refresh Handler Called");
#endif

    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    // This is quite literially, just so domination spells do not stack
    // if any of these spells are on the target, we return 0

    // we need to get the spell lines of all spells with the internal tag 'DOMINATION'
    std::list<uint16_t> domination_spell_ids;
    for (SFSpell *spell : g_internal_spell_list)
    {
        if (spell->spell_tags & SpellTag::DOMINATION_SPELL)
        {
            // SFSpell carries no line field, so resolve the line through the
            // spell's resource data (spell_id != spell_line_id for mods).
            SF_CGdResourceSpell tagged_data;
            SF_CGdResourceSpell *tagged_ref = spellAPI.getResourceSpellData(
                _this->CGdResource, &tagged_data, spell->spell_id);
            if (tagged_ref->spell_line_id != 0)
            {
                domination_spell_ids.push_back(tagged_ref->spell_line_id);
            }
        }
    }
#if _DEBUG_
    log_info("Check 1");
#endif
    // Now we check if the target has any of these spells
    bool hasDominationSpell = false;
    for (uint16_t spell_id : domination_spell_ids)
    {
        if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_id) != 0)
        {
            if (toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, target_index, spell_id,
                                               spell_index) != 0)
            {
                hasDominationSpell = true;
            }
        }
    }

    return hasDominationSpell ? 0 : 1;
}

int __thiscall case_da_refresh_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
#if _DEBUG_
    log_info("case 0xda block refresh handler called");
#endif

    uint16_t spell_id = _this->active_spell_list[spell_index].spell_id;

    SF_CGdResourceSpell new_spell_data;
    SF_CGdResourceSpell *new_ref =
        spellAPI.getResourceSpellData(_this->CGdResource, &new_spell_data, spell_id);
    if (new_ref->spell_id == 0)
        return 1;

    uint16_t spell_line = new_ref->spell_line_id;
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;

    // No old shield on the target - the cast simply goes through.
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line) == 0)
        return 1;

    uint16_t old_index = toolboxAPI.getSpellIndexOfType(
        _this->CGdFigureToolBox, target_index, spell_line, spell_index);
    if (!old_index)
        return 1;

    // Resource data of the OLD instance (not the one being cast).
    SF_CGdResourceSpell old_spell_data;
    SF_CGdResourceSpell *old_ref = spellAPI.getResourceSpellData(
        _this->CGdResource, &old_spell_data,
        _this->active_spell_list[old_index].spell_id);

    // Intentional divergence from vanilla, where
    // only a strictly higher level replaces): level gate is skill_requirements[2];
    // NEW >= OLD (equal included) replaces, NEW < OLD denies, missing OLD data
    // counts as level 0 and allows the replacement.
    uint16_t old_level = 0;
    if (old_ref->spell_id != 0)
        old_level = old_ref->skill_requirements[2];

    if (new_ref->skill_requirements[2] < old_level)
        return 0;

    // Repo-convention removal tail; vanilla OnSpellRemove has no 0xDA branch,
    // so skipping it is equivalent here.
    spellAPI.removeDLLNode(_this, old_index);
    spellAPI.setEffectDone(_this, old_index, 0);

    return 1;
}
