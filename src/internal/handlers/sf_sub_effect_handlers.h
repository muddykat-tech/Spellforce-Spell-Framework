#pragma once
#include "../../api/sf_effect_functions.h"

void __thiscall fire_burst_sub_effect_handler(SF_CGdEffect *_this,
                                              uint16_t effect_index);
void __thiscall ice_burst_sub_effect_handler(SF_CGdEffect *_this,
                                             uint16_t effect_index);
void __thiscall almightiness_elemental_effect_sub_effect_handler(
    SF_CGdEffect *_this, uint16_t effect_index);
void __thiscall essence_elemental_effect_sub_effect_handler(
    SF_CGdEffect *_this, uint16_t effect_index);
void __thiscall fire_burst_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                      uint16_t effect_index);
void __thiscall ice_burst_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                     uint16_t effect_index);
void __thiscall fire_ball_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                     uint16_t effect_index);
void __thiscall rock_bullet_sub_effect_handler(SF_CGdEffect *_this,
                                               uint16_t effect_index);
void __thiscall rock_bullet_chained_sub_effect_handler(SF_CGdEffect *_this,
                                                       uint16_t effect_index);
void __thiscall common_sub_effect_handler (SF_CGdEffect *_this,
                                           uint16_t effect_index);
void __thiscall default_sub_effect_handler(SF_CGdEffect *_this,
                                           uint16_t effect_index);
