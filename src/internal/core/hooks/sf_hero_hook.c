
#include "sf_hero_hook.h"
#include "../../../asi/sf_asi.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include "../../registry/sf_hero_registry.h"
#include "../sf_wrappers.h"
#include "../sf_hooks.h"

getItemGeneral_ptr getItemGeneral;      //0x2494e0
getUnitStats_ptr getUnitStats;          //0x244720
getUnitSkills_ptr getUnitSkills;        //0x2446b0
getText_ptr getText;                    //0x252800
setHeroRecord_ptr setHeroRecord;        //0x245580
getUnitSpells_ptr getUnitSpells;        //0x244820
getSpellSlotItem_ptr getSpellSlotItem;  //0x252530
setSlot_ptr setSlot;                    //0x248dd0
setCharSlotData_ptr setCharSlotData;    //0x2509f0

invVectorPushBack_ptr invVectorPushBack;//0x233080
invVectorAssign_ptr invVectorAssign;    //0x222e10

initInvContainerUpdateMsg_ptr initInvContainerUpdateMsg; //0x216c30
serializeInvContainerUpdateMsg_ptr serializeInvContainerUpdateMsg; //0x219630
disposeInvContainerUpdateMsg_ptr disposeInvContainerUpdateMsg; //0x222950

sendToPlayer_ptr sendToPlayer; //0x2613d0

dispose_ushort_vector_ptr dispose_ushort_vector;
dispose_UpdatesVector_ptr dispose_UpdatesVector;

void init_hero_functions()
{
    getItemGeneral = (getItemGeneral_ptr)(ASI::AddrOf(0x2494e0));
    getUnitStats = (getUnitStats_ptr)(ASI::AddrOf(0x244720));
    getUnitSkills = (getUnitSkills_ptr)(ASI::AddrOf(0x2446b0));
    getText = (getText_ptr)(ASI::AddrOf(0x252800));
    setHeroRecord = (setHeroRecord_ptr)(ASI::AddrOf(0x245580));
    getUnitSpells = (getUnitSpells_ptr)(ASI::AddrOf(0x244820));
    getSpellSlotItem = (getSpellSlotItem_ptr)(ASI::AddrOf(0x252530));
    setSlot = (setSlot_ptr)(ASI::AddrOf(0x248dd0));
    setCharSlotData = (setCharSlotData_ptr)(ASI::AddrOf(0x2509f0));

    invVectorPushBack = (invVectorPushBack_ptr)(ASI::AddrOf(0x233080));
    invVectorAssign = (invVectorAssign_ptr)(ASI::AddrOf(0x222e10));

    initInvContainerUpdateMsg = (initInvContainerUpdateMsg_ptr)(ASI::AddrOf(0x216c30));
    serializeInvContainerUpdateMsg = (serializeInvContainerUpdateMsg_ptr)(ASI::AddrOf(0x219630));
    disposeInvContainerUpdateMsg = (disposeInvContainerUpdateMsg_ptr)(ASI::AddrOf(0x222950));

    sendToPlayer = (sendToPlayer_ptr)(ASI::AddrOf(0x2613d0));

    dispose_ushort_vector = (dispose_ushort_vector_ptr)(ASI::AddrOf(0x220ed0));
    dispose_UpdatesVector = (dispose_UpdatesVector_ptr)(ASI::AddrOf(0x221170));
}

uint8_t InvSlotToCharIndex(uint8_t invSlot)
{
    switch(invSlot)
    {
        case 2:
        case 10:
            return 0;
        case 3:
        case 11:
            return 1;
        case 4:
        case 12:
            return 2;
        case 5:
        case 13:
            return 3;
        case 6:
        case 14:
            return 4;
        case 7:
        case 15:
            return 5;
        default:
            return 0xff;
    }
}

void copyCreoStats(CDbHeroRecord *hero, CGdResourceUnitStats *stats)
{
    hero->creo = stats->creo;
    hero->level = stats->level;
    hero->agility = stats->agility;
    hero->dexterity = stats->dexterity;
    hero->charisma = stats->charisma;
    hero->intelligence = stats->intelligence;
    hero->stamina = stats->stamina;
    hero->strength = stats->strength;
    hero->wisdom = stats->wisdom;
    hero->res_black = stats->res_black;
    hero->res_fire = stats->res_fire;
    hero->res_ice = stats->res_ice;
    hero->res_mind = stats->res_mind;
    hero->cast_speed = stats->cast_speed;
    hero->fight_speed = stats->fight_speed;
    hero->walk_speed = stats->walk_speed;
    hero->scaling = stats->scaling;
    hero->head = stats->head;
    hero->is_female = stats->unit_flags & 1;
}

void initSlotUpdate(InvSlotUpdate *slot_update, uint16_t item_id, uint8_t slot)
{
    slot_update->entry.count = 1;
    slot_update->entry.flags = 0;
    slot_update->entry.item_id = item_id;
    slot_update->slot = slot;
}

void initSlotEntry(InvSlotEntry *slot_entry, uint16_t item_id)
{
    slot_entry->count = 1;
    slot_entry->flags = 0;
    slot_entry->item_id = item_id;
}


void __thiscall createHeroFromRuneHook(AutoClass6 *_this, uint32_t player_id, uint16_t hero_slot,
                                       uint16_t container_id, uint16_t rune_item_id, uint32_t no_notify)
{
    UnitSkills unit_skills;
    CDbHeroRecord hero;
    ItemGeneralData rune_item;
    CGdResourceUnitStats unit_stats;
    ushort_list_node unit_spells;
    char hero_name[40];

    GameVector<InvSlotUpdate> spell_updates;

    unit_spells.first = 0;
    unit_spells.data = 0;
    unit_spells.post_last = 0;

    spell_updates.begin = 0;
    spell_updates.end = 0;
    spell_updates.capacity_end = 0;

    for (int i = 0; i < 10; i++)
    {
        unit_skills.skills[i].id = 0xff;
        unit_skills.skills[i].spec = 0xff;
        unit_skills.skills[i].level = 0xff;
    }
    memset(&hero, 0, 0x95);

    rune_item.item_type = 0;
    rune_item.item_subtype = 0;

    if ((!getItemGeneral(_this->db, rune_item_id, &rune_item)) ||
        (!rune_item.unit_stats_id) ||
        (!getUnitStats(_this->db, rune_item.unit_stats_id, &unit_stats)))
    {
        return;
    }

    getUnitSkills(_this->db, unit_stats.creo, &unit_skills);
    copyCreoStats(&hero, &unit_stats);
    getText(_this->db, rune_item.name_text_id, hero_name, 40);
    mbstowcs(hero.name, hero_name, 40);
    for (int i = 0; i< 10; i++)
    {
        hero.skills[i].id = unit_skills.skills[i].id;
        hero.skills[i].level = unit_skills.skills[i].level;
        hero.skills[i].spec = unit_skills.skills[i].spec;
    }
    setHeroRecord(_this->db, player_id, &hero, hero_slot & 0xff);

    getUnitSpells(_this->db, hero.creo, &unit_spells);
    uint8_t total_unit_spells = ((uint32_t)unit_spells.data - (uint32_t)unit_spells.first) >> 1;
    if (total_unit_spells > 0)
    {
        uint32_t spell_count = 0;
        for (int index = 0; index < total_unit_spells; index++)
        {
            uint16_t spell_item_id = 0;
            InvSlotEntry slot_entry;
            if(getSpellSlotItem(_this->db, unit_spells.first[index], &spell_item_id))
            {
                slot_entry.count = 1;
                slot_entry.item_id = spell_item_id;
                slot_entry.flags = 0;
                setSlot(_this->db, player_id, (uint8_t)hero_slot + kGtInvSlotSpellMemoryChar1, index, &slot_entry);

                uint32_t slot_data_zero[2];
                slot_data_zero[0] = 0;
                slot_data_zero[1] = 0;

                uint8_t char_index = InvSlotToCharIndex(container_id);
                setCharSlotData(_this->db, player_id, char_index, hero_slot, &slot_data_zero);

                InvSlotUpdate slot_update;
                slot_update.entry.item_id = spell_item_id;
                slot_update.slot = index;
                slot_update.entry.count = 1;
                slot_update.entry.flags = 0;
                invVectorPushBack(&spell_updates, &slot_update);
            }
            spell_count++;
        }
        if ((spell_count != 0) && (no_notify == 0))
        {
            InvContainerUpdateMsg update_msg;
            initInvContainerUpdateMsg(&update_msg);
            update_msg.container = hero_slot + kGtInvSlotSpellMemoryChar1;
            update_msg.first_slot = 0;
            update_msg.slot_count = spell_count;
            invVectorAssign(&update_msg.updates, &spell_updates);
            update_msg.is_slot_list = 1;
            uint32_t msg_size = serializeInvContainerUpdateMsg(&update_msg, _this->send_buffer,
                                                               _this->send_buffer_size);
            sendToPlayer(_this->net, player_id, 0x1f49, _this->send_buffer, msg_size);
            disposeInvContainerUpdateMsg(&update_msg);
        }
    }

    InvContainerUpdateMsg update_msg;
    initInvContainerUpdateMsg(&update_msg);
    uint8_t slot_index = hero_slot + kGtInvSlotEquipmentChar1;
    update_msg.container = slot_index;
    update_msg.first_slot = 0;
    update_msg.slot_count = 0;
    update_msg.is_slot_list = 1;
    bool has_update = false;

    HeroGearEntry custom_gear[7];
    for (int i = 0; i < 7; i++)
    {
        custom_gear[i].slot = 0xff;
        custom_gear[i].item_id = 0;
    }
    if (getHeroGear(hero.creo, custom_gear))
    {
        has_update = true;
        for (int i = 0; i < 7; i++)
        {
            if (custom_gear[i].slot == 0xff)
            {
                break;
            }
            InvSlotEntry slot_entry;
            InvSlotUpdate slot_update;

            initSlotEntry(&slot_entry, custom_gear[i].item_id);
            setSlot(_this->db, player_id, slot_index, custom_gear[i].slot, &slot_entry);

            initSlotUpdate(&slot_update,  custom_gear[i].item_id, custom_gear[i].slot);
            invVectorPushBack(&update_msg.updates, &slot_update);
        }
    }

    if ((has_update) && (no_notify == 0))
    {
        uint32_t msg_size = serializeInvContainerUpdateMsg(&update_msg, _this->send_buffer, _this->send_buffer_size);
        sendToPlayer(_this->net, player_id, 0x1f49, _this->send_buffer, msg_size);
    }
    disposeInvContainerUpdateMsg(&update_msg);

    if (unit_spells.first !=0)
    {
        dispose_ushort_vector(unit_spells.first, ((uint32_t)unit_spells.post_last - (uint32_t)unit_spells.first) >> 1);
    }
    if (spell_updates.begin != 0)
    {
        dispose_UpdatesVector(spell_updates.begin,
                              ((uint32_t)spell_updates.capacity_end - (uint32_t)spell_updates.begin) / 7);
    }
}

// Hero voice: voice_set / class selectors and lazy registration of mod voice
// sets (whole re-implementations of vanilla FUN_005c09c0 / FUN_005c0c70).

/* Engine voice name map singleton layout: the map<string> object is embedded
 * at +0x08 (singleton size 0x14) and the insert callee expects the map's
 * ADDRESS, not a pointer stored here. */
typedef struct __attribute__((packed))
{
    uint8_t unknown_0x00[8];
    uint8_t name_map_bytes[0xC]; // +0x08: embedded map<string> object
} VoiceNameRegistryBlock;

/* Voice name map node: the registrar writes the marker and the variant count
 * right after the insert call, the player reads the count at +0x1C. */
typedef struct __attribute__((packed))
{
    uint8_t unknown_0x00[0x18];
    uint32_t registered_marker; // +0x18: vanilla registrar writes 1
    uint32_t variant_count;     // +0x1C: registered NN variant count
} VoiceNameMapNode;

/* Insert-or-find result: node pointer plus the callee's byte flag. */
typedef struct __attribute__((packed))
{
    VoiceNameMapNode *node; // +0x00
    uint8_t inserted_flag;  // +0x04: 1 = a new node was inserted
    uint8_t pad_05[3];
} VoiceNameLookupResult;

typedef uint16_t (__thiscall *getCreoOfFigure_ptr)(SF_CGdFigure *_this, uint16_t figure_id);
typedef uint32_t (__thiscall *getRaceOfBuilding_ptr)(SF_CGdBuilding *_this, uint16_t building_id);
typedef uint8_t (__thiscall *getHeroArrayPos_ptr)(SF_CGdPlayer *_this, uint16_t player_id,
                                                  uint16_t figure_id);
typedef uint32_t (__thiscall *getGroupOfPlayer_ptr)(SF_CGdPlayer *_this, uint16_t player_id);
typedef uint32_t (__cdecl *checkFileExist_ptr)(const wchar_t *path);
typedef void *(__cdecl *getVoiceNameRegistry_ptr)(void);
typedef void (__thiscall *insertVoiceName_ptr)(void *name_map, void *out_pair, SF_String *name);

getCreoOfFigure_ptr getCreoOfFigure;            //0x2b25a0
getRaceOfBuilding_ptr getRaceOfBuilding;        //0x2c6820
getHeroArrayPos_ptr getHeroArrayPos;            //0x1c1220
getGroupOfPlayer_ptr getGroupOfPlayer;          //0x2a2710
checkFileExist_ptr checkFileExist;              //0x1e3090
getVoiceNameRegistry_ptr getVoiceNameRegistry;  //0x1c24c0
insertVoiceName_ptr insertVoiceName;            //0x1c22b0

/* Engine manager list globals, read at call time like the vanilla selectors. */
SF_CGdFigure **figureListSlot;               //0x9274ac
SF_CGdBuilding **buildingListSlot;           //0x9274b4
SF_CGdPlayer **playerListSlot;               //0x9274b8
CGdControllerClient **controllerClientSlot;  //0x9274bc

/* Registration guard: set once when mod voice sets are registered. */
static int sf_voice_sets_registered = 0;

#define SF_VOICE_VARIANT_SCAN_MAX 9 // vanilla scans NN 01..09
#define SF_VOICE_NAME_CAP 64
#define SF_VOICE_UNIQUE_MAX 230     // hero catalog bound, one entry per unique voice

/* Vanilla story hero creo set (per-hero block of the vanilla registrar). */
static const uint16_t s_story_creo[11] = {0x6ad, 0x6ae, 0x6bf, 0x6c0, 0x6c1, 0x6c2, 0x6c3,
                                          0x90f, 0x910, 0x911, 0x912};

/* Events requested at runtime for class 8 files. */
static const uint16_t s_voice_events[5] = {101, 102, 104, 105, 106};

void init_hero_voice_functions()
{
    getCreoOfFigure = (getCreoOfFigure_ptr)(ASI::AddrOf(0x2b25a0));            // CGdFigure::GetCreo (VA 0x6B25A0)
    getRaceOfBuilding = (getRaceOfBuilding_ptr)(ASI::AddrOf(0x2c6820));        // CGdBuilding::GetRace (VA 0x6C6820)
    getHeroArrayPos = (getHeroArrayPos_ptr)(ASI::AddrOf(0x1c1220));            // CGdPlayer::GetHeroArrayPos (VA 0x5C1220)
    getGroupOfPlayer = (getGroupOfPlayer_ptr)(ASI::AddrOf(0x2a2710));          // CGdPlayer::GetGroup (VA 0x6A2710)
    checkFileExist = (checkFileExist_ptr)(ASI::AddrOf(0x1e3090));              // check_file_exist (VA 0x5E3090)
    getVoiceNameRegistry = (getVoiceNameRegistry_ptr)(ASI::AddrOf(0x1c24c0));  // voice name map singleton (VA 0x5C24C0)
    insertVoiceName = (insertVoiceName_ptr)(ASI::AddrOf(0x1c22b0));            // map insert-or-find (VA 0x5C22B0)

    figureListSlot = (SF_CGdFigure **)(ASI::AddrOf(0x9274ac));                 // figure manager list (VA 0xD274AC)
    buildingListSlot = (SF_CGdBuilding **)(ASI::AddrOf(0x9274b4));             // building manager list (VA 0xD274B4)
    playerListSlot = (SF_CGdPlayer **)(ASI::AddrOf(0x9274b8));                 // player manager list (VA 0xD274B8)
    controllerClientSlot = (CGdControllerClient **)(ASI::AddrOf(0x9274bc));    // controller client (VA 0xD274BC)
}

static bool sf_is_story_creo(uint16_t creo)
{
    for (size_t i = 0; i < sizeof(s_story_creo) / sizeof(s_story_creo[0]); i++)
    {
        if (s_story_creo[i] == creo)
        {
            return true;
        }
    }
    return false;
}

static uint8_t sf_get_figure_race(uint16_t figure_id)
{
    return (*figureListSlot)->figures[figure_id].race;
}

static uint8_t sf_get_figure_task(uint16_t figure_id)
{
    return (*figureListSlot)->figures[figure_id].current_job.task;
}

static uint16_t sf_get_figure_creo(uint16_t figure_id)
{
    return getCreoOfFigure(*figureListSlot, figure_id);
}

static uint32_t sf_get_building_race(uint16_t building_id)
{
    return getRaceOfBuilding(*buildingListSlot, building_id);
}

static uint16_t sf_current_player(void)
{
    return (*controllerClientSlot)->data.current_player;
}

static uint8_t sf_get_hero_array_pos(uint16_t player_id, uint16_t figure_id)
{
    return getHeroArrayPos(*playerListSlot, player_id, figure_id);
}

static uint32_t sf_get_player_group(uint16_t player_id)
{
    return getGroupOfPlayer(*playerListSlot, player_id);
}

/* Builds the voice file name core "<event>_<voice>_<gender>_8" - no NN, no
 * A_ prefix, no extension; this exact string is the engine map key. */
wchar_t *sf_build_voice_core_name(uint16_t event_id, uint16_t voice, uint16_t gender,
                                  wchar_t *out, uint32_t out_cap)
{
    _snwprintf(out, out_cap, L"%04d_%02d_%u_8", (int)event_id, (int)voice, (unsigned)gender);
    out[out_cap - 1] = 0;
    return out;
}

/* Checks the full vanilla speech message path for one NN variant. */
static bool sf_voice_variant_exists(uint16_t event_id, uint16_t voice, uint16_t gender, uint32_t nn)
{
    wchar_t core[SF_VOICE_NAME_CAP];
    wchar_t check_name[SF_VOICE_NAME_CAP];
    sf_build_voice_core_name(event_id, voice, gender, core, SF_VOICE_NAME_CAP);
    _snwprintf(check_name, SF_VOICE_NAME_CAP, L"sound\\speech\\messages\\A_%ls_%02u.mp3", core, nn);
    check_name[SF_VOICE_NAME_CAP - 1] = 0;
    return checkFileExist(check_name) != 0;
}

static uint16_t s_unique_voices[SF_VOICE_UNIQUE_MAX];
static uint32_t s_unique_voice_count = 0;
static bool s_unique_voice_overflow = false;

static void collect_voice_entry(uint16_t creo_id, uint16_t voice)
{
    (void)creo_id;
    if (voice == 0)
    {
        return;
    }
    for (uint32_t i = 0; i < s_unique_voice_count; i++)
    {
        if (s_unique_voices[i] == voice)
        {
            return;
        }
    }
    if (s_unique_voice_count >= SF_VOICE_UNIQUE_MAX)
    {
        s_unique_voice_overflow = true;
        return;
    }
    s_unique_voices[s_unique_voice_count++] = voice;
}

/* Inserts one voice name core and replicates the vanilla node protocol: the
 * marker and the variant count are written only into a freshly inserted node. */
static void sf_register_voice_set_core(uint16_t event_id, uint16_t voice, uint16_t gender,
                                       uint32_t variant_count)
{
    wchar_t core[SF_VOICE_NAME_CAP];
    sf_build_voice_core_name(event_id, voice, gender, core, SF_VOICE_NAME_CAP);

    VoiceNameRegistryBlock *registry = (VoiceNameRegistryBlock *)getVoiceNameRegistry();
    if (registry == NULL)
    {
        return;
    }

    SF_String core_string;
    VoiceNameLookupResult lookup;
    memset(&lookup, 0, sizeof(lookup));
    uiAPI.SFStringConstructor_wchar(&core_string, core);
    insertVoiceName(&registry->name_map_bytes[0], &lookup, &core_string);
    uiAPI.SFStringDestructor(&core_string);

    if (lookup.inserted_flag != 0)
    {
        lookup.node->registered_marker = 1;
        lookup.node->variant_count = variant_count;
    }
}

/* Registers one custom voice set: counts the consecutive existing files from
 * NN 01 and inserts every (event, gender) core with at least one file. */
static void sf_register_mod_voice_set(uint16_t voice)
{
    for (size_t e = 0; e < sizeof(s_voice_events) / sizeof(s_voice_events[0]); e++)
    {
        uint16_t event_id = s_voice_events[e];
        for (uint16_t gender = 1; gender <= 2; gender++)
        {
            uint32_t variant_count = 0;
            while (variant_count < SF_VOICE_VARIANT_SCAN_MAX &&
                   sf_voice_variant_exists(event_id, voice, gender, variant_count + 1))
            {
                variant_count++;
            }
            if (variant_count == 0)
            {
                continue; // no files for this core - silent skip
            }
            sf_register_voice_set_core(event_id, voice, gender, variant_count);
        }
    }
}

void sf_ensure_mod_voice_sets_registered()
{
    if (sf_voice_sets_registered != 0)
    {
        return;
    }
    sf_voice_sets_registered = 1;

    s_unique_voice_count = 0;
    s_unique_voice_overflow = false;
    for_each_voice_entry(collect_voice_entry);
    if (s_unique_voice_overflow)
    {
        log_warning("Hero voice: unique voice set cap %d reached, extra sets ignored",
                    SF_VOICE_UNIQUE_MAX);
    }

    for (uint32_t v = 0; v < s_unique_voice_count; v++)
    {
        uint16_t voice = s_unique_voices[v];
        if (voice <= 6 || sf_is_story_creo(voice))
        {
            continue; // the vanilla registrar already inserted these cores
        }
        sf_register_mod_voice_set(voice);
    }
}

/* Hero figure part of the voice_set selector: registry voice, story creo
 * passthrough or the player hero slot. */
static uint32_t sf_voice_set_for_hero(uint16_t figure_id)
{
    uint16_t figure_creo = sf_get_figure_creo(figure_id);
    uint16_t custom_voice = getHeroVoice(figure_creo);
    if (custom_voice != 0)
    {
        return custom_voice;
    }
    if (sf_is_story_creo(figure_creo))
    {
        return figure_creo;
    }
    uint8_t hero_slot = sf_get_hero_array_pos(sf_current_player(), figure_id);
    return hero_slot != 0xff ? (uint32_t)hero_slot + 1 : 0;
}

/* Voice set component of the speech message name (vanilla FUN_005c09c0):
 * __thiscall - out buffer in ECX, packed_ref on the stack (callee pops it),
 * returns the same buffer in EAX, result dword at out+0.
 * packed_ref {id, type}: object -> 0, building -> building race, figure ->
 * non-hero race (0..6), hero -> sf_voice_set_for_hero. */
void *__attribute__((thiscall)) sf_get_voice_set(void *out, const uint32_t *packed_ref)
{
    sf_ensure_mod_voice_sets_registered();

    uint32_t ref_id = packed_ref[0];
    uint32_t ref_type = packed_ref[1];
    uint32_t voice_set = 0;

    if (ref_type == 1)
    {
        uint16_t figure_id = (uint16_t)ref_id;
        uint8_t figure_race = sf_get_figure_race(figure_id);
        if (sf_get_figure_task(figure_id) != TASK_HERO)
        {
            voice_set = (figure_race <= 6) ? figure_race : 0;
        }
        else
        {
            voice_set = sf_voice_set_for_hero(figure_id);
        }
    }
    else if (ref_type == 2)
    {
        voice_set = sf_get_building_race((uint16_t)ref_id);
    }
    // type 3 (object) and unknown types keep 0, as in vanilla

    *(uint32_t *)out = voice_set;
    return out;
}

/* Warrior part of the class selector: unit_data id -> class 7 / 11 / 4. */
static uint32_t sf_warrior_class_from_unit_data(uint16_t unit_data_id)
{
    if (unit_data_id < 0x44e &&
        (unit_data_id > 0x449 || unit_data_id == 0x417 || unit_data_id == 0x437))
    {
        return 7;
    }
    if (unit_data_id >= 0x8ac && unit_data_id <= 0x8b1)
    {
        return 11;
    }
    if (unit_data_id >= 0x8e9 && unit_data_id <= 0x8ee)
    {
        return 7;
    }
    return 4;
}

/* Class component of the speech message name (vanilla FUN_005c0c70), same
 * __thiscall contract as sf_get_voice_set. Branches: building -> 5; special
 * objects -> 1 (vanilla skips 0x302); MAINCHAR by owner group (group 4 -> 9,
 * group 7 -> 10, else 1); HERO -> story creo or voiced hero -> 8, generic
 * -> 2; worker or non-warrior -> 3; warrior by unit_data id -> 7 / 11 / 4. */
void *__attribute__((thiscall)) sf_get_figure_class(void *out, const uint32_t *packed_ref)
{
    sf_ensure_mod_voice_sets_registered();

    uint32_t ref_id = packed_ref[0];
    uint32_t ref_type = packed_ref[1];
    uint32_t figure_class = 0;

    if (ref_type == 2)
    {
        figure_class = 5;
    }
    else if (ref_type == 3)
    {
        uint32_t object_data_id = ref_id;
        if (object_data_id == 0x301 || (object_data_id >= 0x303 && object_data_id <= 0x309))
        {
            figure_class = 1;
        }
    }
    else if (ref_type == 1)
    {
        uint16_t figure_id = (uint16_t)ref_id;
        uint8_t task = sf_get_figure_task(figure_id);
        if (task == TASK_MAINCHAR)
        {
            uint32_t group = sf_get_player_group((*figureListSlot)->figures[figure_id].owner);
            if (group == 4)
            {
                figure_class = 9;
            }
            else if (group == 7)
            {
                figure_class = 10;
            }
            else
            {
                figure_class = 1;
            }
        }
        else if (task == TASK_HERO)
        {
            uint16_t figure_creo = sf_get_figure_creo(figure_id);
            if (getHeroVoice(figure_creo) != 0 || sf_is_story_creo(figure_creo))
            {
                figure_class = 8;
            }
            else
            {
                figure_class = 2;
            }
        }
        else if (task == TASK_WORKER || !figureAPI.isWarrior(*figureListSlot, figure_id))
        {
            figure_class = 3;
        }
        else
        {
            figure_class = sf_warrior_class_from_unit_data(
                (*figureListSlot)->figures[figure_id].unit_data_id);
        }
    }
    // unknown types keep 0, as in vanilla

    *(uint32_t *)out = figure_class;
    return out;
}
