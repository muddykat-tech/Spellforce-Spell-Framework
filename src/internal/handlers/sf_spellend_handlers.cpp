#include "sf_spellend_handlers.h"
#include "sf_spelleffect_handlers.h"
#include "../core/sf_hooks.h"
#include "../core/sf_wrappers.h"

// default case
void __thiscall default_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellAPI.removeDLLNode(_this, spell_index);
    spellAPI.setEffectDone(_this, spell_index, 0);
}

// Stat changing handlers
void __thiscall slowness_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index, spell_data.params[0]);
    }
    // just don't wanna to repeat it every time
    default_end_handler(_this, spell_index);
}
void __thiscall decay1_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, target_index, spell_data.params[2]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall inflexibility_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall weaken_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index =_this->active_spell_list[spell_index].target.entity_index;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, STRENGTH, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall quickness_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

// Guard (54) - force-end teardown: undo by the xdata marker only
// (non-zero -> undo the saved value and reset, idempotent), then default teardown.
void __thiscall guard_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    int8_t applied = (int8_t)spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER);
    if (applied != 0)
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, ARMOR, target_index, (int8_t)(-applied));
        spellAPI.setXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER, 0);
    }
    default_end_handler(_this, spell_index);
}

// DecayArea (17) - force-end teardown, fixes the vanilla leak (EndSpell puts
// 0x11 into the AOE group -> Done(spell,1) with no per-figure cleanup): same
// self-limiting sweep as the expiry-run, undo by the instance's own
// spell_data.params[1], then the default slot teardown.
void __thiscall decay_area_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    decay_area_sweep_attached_figures(_this->CGdFigureToolBox, _this->CGdFigure, spell_index,
                                     (int8_t)spell_data.params[1]);
    default_end_handler(_this, spell_index);
}

void __thiscall flexibility_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{

    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;

    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall strength_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, STRENGTH, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

// same handler for both brilliance and retention
void __thiscall brilliance_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        uint16_t max_mana = figureAPI.getMaxStat(_this->CGdFigure, target_index, MANA);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, WISDOM, target_index, -spell_data.params[0]);
        toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
        figureAPI.rescaleMana(_this->CGdFigure, target_index, max_mana);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall suffocation_end_handler(SF_CGdSpell *_this,
                                        uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        uint16_t max_health = figureAPI.getMaxStat(_this->CGdFigure, target_index, HEALTH);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, STAMINA, target_index, spell_data.params[0]);
        toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
        figureAPI.rescaleHealth(_this->CGdFigure, target_index, max_health);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall inablility_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall slow_fighting_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall dexterity_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall edurance_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{

    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        uint16_t max_health = figureAPI.getMaxStat(_this->CGdFigure, target_index, HEALTH);
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));

        figureAPI.addBonusMultToStatistic(_this->CGdFigure, STAMINA, target_index, bonus);
        toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
        figureAPI.rescaleHealth(_this->CGdFigure, target_index, max_health);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall fast_fighting_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall charisma_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, CHARISMA, target_index, -spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall enlightenment_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        uint16_t max_mana = figureAPI.getMaxStat(_this->CGdFigure, target_index, MANA);

        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, INTELLIGENCE, target_index, bonus);
        bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER2));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, WISDOM, target_index, bonus);
        toolboxAPI.rescaleLevelStats(_this->CGdFigureToolBox, target_index);
        figureAPI.rescaleMana(_this->CGdFigure, target_index, max_mana);
    }
    default_end_handler(_this, spell_index);
}
void __thiscall melt_resistance_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_ICE, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall chill_resistance_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, RESISTANCE_FIRE, target_index, spell_data.params[0]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall black_almightness_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, spell_data.params[3]);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, spell_data.params[2]);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall white_almightness_end_handler(SF_CGdSpell *_this,
                                              uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, -spell_data.params[3]);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, -spell_data.params[2]);
    }
    default_end_handler(_this, spell_index);
}

/**
 * mutation_revert_percentage - Revert a percentage stat bonus to the base value.
 * @base_val: base statistic value of the figure
 * @bonus: percentage bonus that was applied when the spell started
 *
 * Return: recalculated value, engine uint16 wrap semantics preserved
 */
static uint16_t mutation_revert_percentage(uint16_t base_val, int8_t bonus)
{
    return base_val - ((bonus * base_val) / 100);
}

/**
 * mutation_restore_stat - Restore one mutation-affected statistic of the target.
 * @figure: figure table of the engine
 * @target_index: figure whose statistic is restored
 * @stat_key: statistic to restore
 * @base_val: base statistic value read from the figure table
 * @bonus: percentage bonus that was applied when the spell started
 */
static void mutation_restore_stat(SF_CGdFigure *figure, uint16_t target_index,
                                  uint16_t stat_key, uint16_t base_val, int8_t bonus)
{
    /* built as C++: uint16_t to StatisticDataKey needs an explicit cast */
    figureAPI.addBonusMultToStatistic(figure, (StatisticDataKey)stat_key, target_index,
                                      mutation_revert_percentage(base_val, bonus));
}

void __thiscall mutation_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data,
                                  _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index =
        _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index,
                                spell_data.spell_line_id))
    {
        int8_t bonus = spellAPI.getXData(_this, spell_index,
                                         SPELL_STAT_MUL_MODIFIER);
        mutation_restore_stat(_this->CGdFigure, target_index, RESISTANCE_FIRE,
                              _this->CGdFigure->figures[target_index].resistance_fire.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, FIGHT_SPEED,
                              _this->CGdFigure->figures[target_index].fight_speed.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, INTELLIGENCE,
                              _this->CGdFigure->figures[target_index].intelligence.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, STAMINA,
                              _this->CGdFigure->figures[target_index].stamina.base_val,
                              bonus);

        bonus = spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER2);
        mutation_restore_stat(_this->CGdFigure, target_index, RESISTANCE_ICE,
                              _this->CGdFigure->figures[target_index].resistance_ice.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, CAST_SPEED,
                              _this->CGdFigure->figures[target_index].cast_speed.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, WISDOM,
                              _this->CGdFigure->figures[target_index].wisdom.base_val,
                              bonus);

        bonus = spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER3);
        mutation_restore_stat(_this->CGdFigure, target_index, RESISTANCE_BLACK,
                              _this->CGdFigure->figures[target_index].resistance_black.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, WALK_SPEED,
                              _this->CGdFigure->figures[target_index].walk_speed.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, CHARISMA,
                              _this->CGdFigure->figures[target_index].charisma.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, DEXTERITY,
                              _this->CGdFigure->figures[target_index].dexterity.base_val,
                              bonus);

        bonus = spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER4);
        mutation_restore_stat(_this->CGdFigure, target_index, RESISTANCE_MENTAL,
                              _this->CGdFigure->figures[target_index].resistance_mental.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, STRENGTH,
                              _this->CGdFigure->figures[target_index].strength.base_val,
                              bonus);
        mutation_restore_stat(_this->CGdFigure, target_index, AGILITY,
                              _this->CGdFigure->figures[target_index].agility.base_val,
                              bonus);
    }
    default_end_handler(_this, spell_index);
}

void __thiscall eternity_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    uint16_t spell_line = _this->active_spell_list[spell_index].spell_line;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_line))
    {
        int8_t bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, DEXTERITY, target_index, bonus);
        bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER2));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, AGILITY, target_index, bonus);
        bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER3));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, bonus);
        bonus = (int8_t)(-spellAPI.getXData(_this, spell_index, SPELL_STAT_MUL_MODIFIER4));
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, WALK_SPEED, target_index, bonus);
    }
    default_end_handler(_this, spell_index);
}

// Muddykat Section:

// FIRST BLOCK (has a goto, to FigureClearCheckSpellsBeforeCheckBattle; -> break;)
void __thiscall common_handler_check_battle(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    default_end_handler(_this, spell_index);
}

void __thiscall common_handler_unfreeze(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, UNFREEZE);
    default_end_handler(_this, spell_index);
}

// Freeze, Petrify
void __thiscall common_handler_check_unfreeze(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    spellClearFigureFlag(_this, spell_index, UNFREEZE);
    default_end_handler(_this, spell_index);
}

void __thiscall common_handler_check_unfreeze2(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, UNFREEZE);
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    default_end_handler(_this, spell_index);
}

// THIRD BLOCK FigureClearCheckSpellsBeforeCheckBattle -> Done -> Return;
void __thiscall fog_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    spellAPI.setEffectDone(_this, spell_index, 0);
};

// FOURTH BLOCK FigureTryClearCheckSpellsBeforeJob2 -> goto -> FigureClearCheckSpellsBeforeCheckBattle -> break;
void __thiscall common_handler_job_battle_check(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_JOB2);
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    default_end_handler(_this, spell_index);
}

void __thiscall common_handler_done(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellAPI.setEffectDone(_this, spell_index, 1);
}

// Not 100% sure if this is neccessary, however the order of operations may be important
void __thiscall common_handler_job_battle_check2(SF_CGdSpell *_this, uint16_t spell_index)
{
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_JOB2);
    default_end_handler(_this, spell_index);
}

void __thiscall clay_feet_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    SF_CGdResourceSpell spell_data;
    spellAPI.getResourceSpellData(_this->CGdResource, &spell_data, _this->active_spell_list[spell_index].spell_id);
    uint16_t target_index = _this->active_spell_list[spell_index].target.entity_index;
    if (toolboxAPI.hasSpellOnIt(_this->CGdFigureToolBox, target_index, spell_data.spell_line_id))
    {
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, FIGHT_SPEED, target_index, spell_data.params[1]);
        figureAPI.addBonusMultToStatistic(_this->CGdFigure, CAST_SPEED, target_index, spell_data.params[1]);
    }
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_JOB2);
    spellClearFigureFlag(_this, spell_index, CHECK_SPELLS_BEFORE_CHECK_BATTLE);
    spellAPI.setEffectDone(_this, spell_index, 0);
}

/* defined in sf_spelleffect_handlers.cpp; shared by aura end path across TUs */
void aura_detach(SF_CGdSpell *_this, uint16_t spell_index, uint16_t source_index);

void __thiscall aura_end_handler(SF_CGdSpell *_this, uint16_t spell_index)
{
    uint16_t source_index = _this->active_spell_list[spell_index].source.entity_index;
    aura_detach(_this, spell_index, source_index);
    default_end_handler(_this, spell_index);
}
