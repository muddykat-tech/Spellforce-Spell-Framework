#include "../sf_wrappers.h"
#include "../../../asi/sf_asi.h"
#include "sf_splash_screen_hook.h"
#include "../sf_screens_module.h"
#include "../sf_screens_loader.h"
#include "sf_menu_hook.h"
#include "sf_campaign_hook.h"
#include "../sf_ui_wrappers.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern UiFunctions uiAPI;

typedef void (__thiscall *GetTextById_ptr)(void *_this, uint16_t text_id, SF_String *out_string);
extern GetTextById_ptr GetTextById; /* defined in sf_vanilla_fix_hook.c */
extern uint32_t g_UiDbProxy;        /* captured by sf_menu_hook.c */

/* Engine marks a failed Strings lookup with this substring. */
static const char SC_TEXT_MISS_MARKER[] = "<has no entry>";

/* Returns 1 when the text carries the engine miss marker. NULL/empty input
 * returns 0 (no marker). */
int sc_text_lookup_failed(const char *text)
{
    if (text == NULL || text[0] == '\0')
    {
        return 0;
    }
    return strstr(text, SC_TEXT_MISS_MARKER) != NULL;
}

/* Joins paragraphs with blank lines between them ("\n\n"). Writes at most
 * out_size bytes including the terminator. Returns 0 when count <= 0 (nothing
 * written), 1 when the result fits, 2 when truncated (defensive branch; with
 * the sized buffers of the render path status 2 is unreachable). */
int sc_join_paragraphs(char *out, size_t out_size, const char *const *paragraphs, int count)
{
    if (count <= 0)
    {
        return 0;
    }

    size_t used = 0;
    for (int i = 0; i < count; i++)
    {
        const char *paragraph =
            (paragraphs != NULL && paragraphs[i] != NULL) ? paragraphs[i] : "";
        size_t length = strlen(paragraph);
        size_t separator_length = (i > 0) ? 2 : 0;
        if (used + separator_length + length >= out_size)
        {
            /* Caller buffers are sized for the record caps, so truncation is
             * a defensive branch only. */
            if (out_size > 0)
            {
                out[out_size - 1] = '\0';
            }
            return 2;
        }
        if (separator_length > 0)
        {
            out[used++] = '\n';
            out[used++] = '\n';
        }
        memcpy(out + used, paragraph, length);
        used += length;
    }
    out[used] = '\0';
    return 1;
}

/* Fetches one Strings record through the UI DB proxy into out (NUL-terminated,
 * truncated to out_size). Returns 0 when no proxy is captured, the record is
 * empty or missing (engine marker). */
static int sc_fetch_text(uint16_t text_id, char *out, size_t out_size)
{
    SF_String text;
    if (g_UiDbProxy == 0)
    {
        return 0;
    }

    uiAPI.SFStringConstructor(&text);
    GetTextById((void *)g_UiDbProxy, text_id, &text);

    int ok = (text.str_length != 0);
    char *raw = ok ? uiAPI.SFStringCMbStr(&text) : NULL;
    ok = (raw != NULL) && !sc_text_lookup_failed(raw);
    if (ok)
    {
        size_t length = strlen(raw);
        if (length > out_size - 1)
        {
            length = out_size - 1;
        }
        memcpy(out, raw, length);
        out[length] = '\0';
    }
    uiAPI.SFStringDestructor(&text);
    return ok;
}

/* Nameless value constants: geometry is calibrated by smoke, not configurable. */
static const int TEXT_TITLE_FONT = 7;    /* neg group: dark text on gold */
static const int TEXT_DESC_FONT = 8;     /* base+outline: "Click to continue" look */
static const int TEXT_TITLE_ALIGN = 0xa; /* centered text block (attachLabel override) */
static const int TEXT_DESC_ALIGN = 7;    /* left-aligned: attachLabel default flag */
static const uint16_t LABEL_WRAP_BY_WIDTH = 0x4; /* CMnuLabel state-word bit */

/* Engine UI rect space, resolution-independent - the engine scales it to
 * the actual screen. */
static const int UI_SPACE_W = 1024;
static const int UI_SPACE_H = 768;

/* Art template ratios, measured 2027-01-02; each rect is the basis times its
 * ratio, rounded to the calibrated pixel. */
static const float TEXT_TITLE_X_RATIO = 0.0352f;     /* 36 / 1024 */
static const float TEXT_TITLE_Y_RATIO = 0.0755f;     /* 58 / 768 */
static const float TEXT_TITLE_W_RATIO = 0.9375f;     /* 960 / 1024 */
static const float TEXT_TITLE_H_RATIO = 0.0625f;     /* 48 / 768 */
static const float TEXT_DESC_LEFT_RATIO = 0.09375f;  /* 96 / 1024 */
static const float TEXT_DESC_Y_RATIO = 0.7161f;      /* 550 / 768 */
static const float TEXT_DESC_WIDTH_RATIO = 0.8447f;  /* 865 / 1024 */
static const float TEXT_DESC_H_RATIO = 0.2552f;      /* 196 / 768 */

/* Renders the GameData map title and description on the splash background;
 * both labels die with the splash tree (no manual cleanup). */
static void sc_render_map_text_labels(CMnuContainer *bg_container, const ScreenEntry *entry)
{
    char title_buffer[SCREEN_TEXT_RECORD_MAX + 1];
    char description_buffer[SCREEN_MAX_DESCRIPTION_COUNT * SCREEN_TEXT_RECORD_MAX +
                            (SCREEN_MAX_DESCRIPTION_COUNT - 1) * 2 + 1];

    /* Vanilla map (no match) or no parent: no labels at all. */
    if (bg_container == NULL || entry == NULL)
    {
        return;
    }
    /* Both lookups need the UI DB proxy; without it the labels are skipped. */
    if (g_UiDbProxy == 0)
    {
        log_warning("loading screen text: UI DB proxy not captured, labels skipped");
        return;
    }

    char empty_text[1] = "";

    if (entry->title_id != 0)
    {
        if (sc_fetch_text(entry->title_id, title_buffer, sizeof(title_buffer)))
        {
            CMnuLabel *label = uiAPI.attachLabel(NULL, bg_container, empty_text, TEXT_TITLE_FONT,
                                                 (int)(UI_SPACE_W * TEXT_TITLE_X_RATIO + 0.5f),
                                                 (int)(UI_SPACE_H * TEXT_TITLE_Y_RATIO + 0.5f),
                                                 (int)(UI_SPACE_W * TEXT_TITLE_W_RATIO + 0.5f),
                                                 (int)(UI_SPACE_H * TEXT_TITLE_H_RATIO + 0.5f));
            g_set_label_flags(label, TEXT_TITLE_ALIGN); /* centered text block */
            label->CMnuLabel_data.label_state_flags |= LABEL_WRAP_BY_WIDTH;
            uiAPI.vfunction12((CMnuBase *)label, (int)(UI_SPACE_H * TEXT_TITLE_Y_RATIO + 0.5f), 1);
            /* No tint: the neg font renders dark glyphs under the label
             * default white tint (vanilla splash label pattern); a black tint
             * blends to no-op and hides the text. */
            uiAPI.updateLabelText(label, title_buffer);
        }
        else
        {
            log_warning("loading screen text: record %u not found (title, entry \"%s\")",
                        (unsigned)entry->title_id, entry->map_name);
        }
    }

    if (entry->description_id != 0)
    {
        char paragraphs_text[SCREEN_MAX_DESCRIPTION_COUNT][SCREEN_TEXT_RECORD_MAX + 1];
        const char *paragraphs[SCREEN_MAX_DESCRIPTION_COUNT];
        int count = entry->description_count;
        int found = 0;
        for (int i = 0; i < count; i++)
        {
            /* Render until the first missing record: paragraphs found before
             * it are joined and shown. */
            if (!sc_fetch_text((uint16_t)(entry->description_id + i),
                               paragraphs_text[found], sizeof(paragraphs_text[found])))
            {
                log_warning("loading screen text: record %u not found (description, entry \"%s\")",
                            (unsigned)(entry->description_id + i), entry->map_name);
                break;
            }
            paragraphs[found] = paragraphs_text[found];
            found++;
        }
        if (found > 0 && sc_join_paragraphs(description_buffer, sizeof(description_buffer),
                                            paragraphs, found) != 0)
        {
            CMnuLabel *label = uiAPI.attachLabel(NULL, bg_container, empty_text, TEXT_DESC_FONT,
                                                 (int)(UI_SPACE_W * TEXT_DESC_LEFT_RATIO + 0.5f),
                                                 (int)(UI_SPACE_H * TEXT_DESC_Y_RATIO + 0.5f),
                                                 (int)(UI_SPACE_W * TEXT_DESC_WIDTH_RATIO + 0.5f),
                                                 (int)(UI_SPACE_H * TEXT_DESC_H_RATIO + 0.5f));
            g_set_label_flags(label, TEXT_DESC_ALIGN); /* left-aligned text block */
            uiAPI.vfunction12((CMnuBase *)label, (int)(UI_SPACE_H * TEXT_DESC_Y_RATIO + 0.5f), 1);
            /* Native word-wrap by label width; OR keeps engine-set state bits. */
            label->CMnuLabel_data.label_state_flags |= LABEL_WRAP_BY_WIDTH;
            apply_label_colour(label, 1.0f, 0.882f, 0.592f);
            uiAPI.updateLabelText(label, description_buffer);
        }
    }
}

/* Splash contour relocated from sf_vanilla_fix_hook.c; function bodies are
 * kept verbatim apart from the static storage class. */

typedef struct __attribute__((packed))
{
    wchar_t *filename;
    uint32_t length;
    uint32_t ukn1;
    uint32_t ukn2;
} D_String;

typedef struct __attribute__((packed))
{
    void *FILE;
    void *MOS_FILE;
} FileWrapper;

typedef void (__thiscall *createSplashScreen_ptr)(CAppMenu *_this, CMnuContainer **param_1, SF_String *param_2);
typedef void *(__thiscall *AC57_Init_ptr)(void *_this, FileWrapper *fileWrapper);
typedef void (__thiscall *AC57_Dispose_ptr)(void *_this);
typedef D_String *(__thiscall *DStringConstructor_char_ptr)(D_String *_this, char *source);
typedef int (__thiscall *FileWrapperOpen_ptr)(FileWrapper *_this, D_String *path, int param_2);
typedef void (__thiscall *FileWrapperClose_ptr)(FileWrapper *_this);
typedef void (__thiscall *readMapNameFromSave_ptr)(SF_CGdWorld *_this, void *AC57);

static readMapNameFromSave_ptr readMapNameFromSave;

static FileWrapperOpen_ptr FileWrapperOpen;
static FileWrapperClose_ptr FileWrapperClose;
static DStringConstructor_char_ptr DStringConstructor_char;
static AC57_Init_ptr AC57_Init;
static AC57_Dispose_ptr AC57_Dispose;
static FileWrapperClose_ptr FileWrapperInit;

static createSplashScreen_ptr createSplashScreen;

/* Continue-after-load feature state; game main-loop thread only. */
static CAppMenu *sc_menu;              /* saved at arm time */
static CAppSession *sc_session;        /* refreshed on every predicate tick */
static CMnuContainer *sc_saved_root;   /* splash root captured at arm time */
static CMnuSmpButton *sc_button;       /* wait-mode button (NULL until shown) */
static int sc_armed;                   /* custom screen + SP, waiting for load end */
static int sc_waiting;                 /* button shown, pause engaged */
static int sc_prev_waiting;            /* edge latch for the hold-release probe */
static bool sc_first_load;             /* last armed splash came from the explicit first-load path */
static DWORD sc_prompt_since;          /* tick stamp taken when the continue button was shown */
static int sc_last_busy = -1;          /* busy-edge diagnostics latch; -1 = nothing seen yet */

typedef void (__thiscall *set_pause_mode_ptr)(CAppSession *_this, int pause_mode);
typedef int (__thiscall *net_query_ptr)(void *net_main);

static set_pause_mode_ptr sc_set_pause;  /* CAppSession::SetPauseMode (VA 0x5bb4f0) */
static net_query_ptr sc_mp_mode_fn;      /* CNetMain::get_multiplayer_mode_maybe (VA 0x5f8ed0) */
static net_query_ptr sc_mp_gate_fn;      /* CNetMain::FUN_005f9650 (VA 0x5f9650) */

/* Drops the armed/waiting state; the session pointer and the hold-release
 * latch stay with their owners (refreshed/synced by the caller). */
static void sc_disarm(void)
{
    sc_armed = 0;
    sc_waiting = 0;
    sc_button = NULL;
    sc_menu = NULL;
    sc_saved_root = NULL;
}

/* Full state clear at the start of every load attempt. */
static void sc_reset_for_new_load(void)
{
    sc_armed = 0;
    sc_waiting = 0;
    sc_prev_waiting = 0;
    sc_button = NULL;
    sc_menu = NULL;
    sc_saved_root = NULL;
    sc_session = NULL;
}

/* Releases the wait pause before the state clear; the session pointer must
 * be captured before sc_reset_for_new_load() nulls it. */
static void sc_unpause_if_waiting(void)
{
    if (sc_waiting && sc_session != NULL)
    {
        sc_set_pause(sc_session, 0);
        log_debug(DEBUG_LOW, "[splash-continue] wait pause released before reset");
    }
}

/* Arms the wait-for-click machinery for a freshly created custom splash. */
static void sc_arm_for_splash(CAppMenu *menu, CMnuContainer *root, const char *matched_msb)
{
    sc_menu = menu;
    sc_saved_root = root;
    sc_session = NULL;
    sc_button = NULL;
    sc_waiting = 0;
    sc_prev_waiting = 0;
    sc_armed = 1;
    log_debug(DEBUG_MED, "[splash-continue] L1 armed: msb='%s', first=%d, mode=%d", matched_msb,
              (int)sc_first_load, (int)menu->CAppMenu_data.game_info.start_mode);
}

sc_tick_out sc_tick(const sc_tick_in *in)
{
    sc_tick_out out = {in->busy_original, 0, 0, 0};
    if (!in->armed)
    {
        return out;
    }
    if (in->splash_flag == 0 || in->root_now == NULL || in->root_now != in->root_saved)
    {
        out.unpause = in->waiting;
        out.disarm = 1;
        return out;
    }
    if (in->busy_original)
    {
        out.ret = 1;
        return out;
    }
    if (!in->waiting)
    {
        out.ret = 1;
        out.show_button = 1;
        return out;
    }
    out.ret = 1;
    return out;
}

sc_click_out sc_on_click(const sc_click_in *in)
{
    sc_click_out out = {0, 0, 0};
    if (!in->waiting)
    {
        return out;
    }
    out.hide_button = 1;
    out.unpause = 1;
    out.disarm = 1;
    return out;
}

int sc_should_arm(int matched, int start_mode, int is_coop)
{
    int is_multiplayer = (start_mode == 2) || (start_mode == 1 && is_coop != 0);
    return matched != 0 && !is_multiplayer;
}

/* A direct campaign start without the tutorial also uses mode 2; only the
 * explicit first-load path may arm through it. */
static int sc_should_arm_for_load(int matched, int start_mode, int is_coop,
                                  bool explicit_campaign_start)
{
    if (explicit_campaign_start && start_mode == 2)
    {
        return matched && !is_coop;
    }
    return sc_should_arm(matched, start_mode, is_coop);
}

int sc_vanilla_busy(uint32_t session_state, int mp_mode, int mp_gate_zero)
{
    int busy = (session_state == 1) || (session_state == 2);
    if (mp_mode == 1 && mp_gate_zero == 0 && session_state == 3)
    {
        busy = 1;
    }
    return busy;
}

/* Reuses the campaign registry: a path is a campaign start only when it is
 * exactly map\<campaign_folder>\<start_map>.map of a registered custom campaign. */
static bool is_campaign_start_map(uint32_t campaign_type, const char *path)
{
    if (path == NULL || campaign_type < SFSF_CAMPAIGN_TYPE_BASE)
    {
        return false;
    }
    int32_t custom_idx = (int32_t)campaign_type - SFSF_CAMPAIGN_TYPE_BASE;
    if (custom_idx < 0 || custom_idx >= (int32_t)g_campaign_count)
    {
        return false;
    }
    char expected[160];   /* map\ + folder(63) + \ + map(63) + .map + NUL */
    snprintf(expected, sizeof(expected), "map\\%s\\%s.map",
             g_campaigns[custom_idx].campaign_folder,
             g_campaigns[custom_idx].start_map);
    return _stricmp(path, expected) == 0;
}

/* Defensive barrier for the art fallback: never reinterpret a path that is
 * not a map file (a save filename never carries this extension). */
static bool sfi_ends_with_map_ext(const char *path)
{
    const size_t MAP_EXT_LEN = 4; /* strlen(".map") */
    if (path == NULL)
    {
        return false;
    }
    size_t len = strlen(path);
    if (len < MAP_EXT_LEN)
    {
        return false;
    }
    return _stricmp(path + len - MAP_EXT_LEN, ".map") == 0;
}

/* Buffer size covering the map-name slot the engine writes into a save
 * world; the whole world object is not hydrated for a single name. */
static size_t sc_mapname_holder_size(void)
{
    return offsetof(SF_CGdWorld, map_name) + sizeof(SF_String);
}

/* A live armed splash may be reused only when the same menu still owns the
 * same root container and the engine splash flag is active. */
static bool sc_splash_reused(int armed, int menu_matches, const CMnuContainer *saved_root,
                             const CMnuContainer *current_root, int splash_flag)
{
    return armed && menu_matches && saved_root != NULL &&
           saved_root == current_root && splash_flag != 0;
}

static void CreateSplashScreenHelper (CAppMenu *_this, CMnuContainer **param_1, SF_String *param_2,
                                      SF_String *map_name, bool explicit_campaign_start)
{
    SF_String screen_name;
    uiAPI.SFStringConstructor_char(&screen_name, "<Cont>Splash");
    uiAPI.SFStringDeepCopy(param_2, &screen_name);
    uiAPI.SFStringDestructor(&screen_name);

    //187 is likely polymorphed version of setControllerName for different class (screen?)
    uint32_t vfun187_result = uiAPI.setScreenName(_this->CAppMenu_data.splash_screen, param_2);
    if (vfun187_result)
    {
        if (sc_splash_reused(sc_armed, sc_menu == _this, sc_saved_root,
                             _this->CAppMenu_data.someContainer_0xcc,
                             _this->CAppMenu_data.more_data2[0x70]))
        {
            log_debug(DEBUG_LOW, "[splash-continue] Existing splash reused, keeping wait");
            return;
        }
        sc_unpause_if_waiting();
        sc_reset_for_new_load();
        return;
    }
    if (sc_armed)
    {
        log_debug(DEBUG_MED, "[splash-continue] A new splash replaced the previous wait");
    }
    sc_unpause_if_waiting();
    sc_reset_for_new_load();
    sc_first_load = false;
    sc_last_busy = -1;

    CMnuContainer *some_container = (CMnuContainer *)uiAPI.newOperator(0x340);
    if (some_container != NULL)
    {
        uiAPI.initializeMenuContainer(some_container);
    }
    uiAPI.CMnuBaseSetName((CMnuBase *)some_container, param_2);

    SF_String c_bgr;
    SF_String c_brdr;
    uiAPI.SFStringConstructor_char(&c_bgr, "");
    uiAPI.SFStringConstructor_char(&c_brdr, "");
    uiAPI.setupMenuContainerData(some_container, 0.0, 0.0, 0.0, 0.0, &c_bgr, &c_brdr);
    uiAPI.SFStringDestructor(&c_brdr);
    uiAPI.SFStringDestructor(&c_bgr);

    uiAPI.setCanFocus((CMnuBase *)some_container, 0);
    //black magic, vfunction 182 equivalent pass through using 0x512ef0
    *(uint32_t *)(&some_container->CMnuContainer_data[0x78]) = 1;
    //CMnuScreen::AttachControl
    uiAPI.attachControlToScreen(_this->CAppMenu_data.splash_screen, (CMnuBase *)some_container, 0);
    *param_1 = some_container;

    CMnuContainer *another_container = (CMnuContainer *)uiAPI.newOperator(0x340);
    if (another_container != NULL)
    {
        uiAPI.initializeMenuContainer(another_container);
    }
    SF_String another_cont_name;
    uiAPI.SFStringConstructor_char(&another_cont_name,"<Cont>IndDisp");
    uiAPI.CMnuBaseSetName((CMnuBase *)another_container, &another_cont_name);
    uiAPI.SFStringDestructor(&another_cont_name);

    uint32_t campaign_type = _this->CAppMenu_data.campaign_type;

    char *loading_name = uiAPI.SFStringCMbStr(map_name);
    const ScreenEntry *matched_entry = find_screen_entry_for_map(loading_name);
    const char *matched_msb = (matched_entry != NULL) ? matched_entry->msb_file : NULL;

    if (matched_msb == NULL && campaign_type >= SFSF_CAMPAIGN_TYPE_BASE)
    {
        const char *path = uiAPI.SFStringCMbStr(&_this->CAppMenu_data.game_info.filename);
        if (path != NULL && is_campaign_start_map((uint32_t)campaign_type, path) &&
            sfi_ends_with_map_ext(path))
        {
            matched_entry = find_screen_entry_for_map(path);
            matched_msb = (matched_entry != NULL) ? matched_entry->msb_file : NULL;
        }
    }
    if (campaign_type >= SFSF_CAMPAIGN_TYPE_BASE)
    {
        log_debug(DEBUG_MED, "[campaign-start] Selected screen: %s",
                  matched_msb ? matched_msb : "default");
    }

    uiAPI.SFStringConstructor_char(&c_brdr, "");
    if (matched_msb != NULL)
    {
        uiAPI.SFStringConstructor_char(&c_bgr, matched_msb);
    }
    else
    {
        switch (campaign_type)
        {
            case 0: uiAPI.SFStringConstructor_char(&c_bgr, "ui_mainmenu_bg_loading_sf1.msb"); break;
            case 1: uiAPI.SFStringConstructor_char(&c_bgr, "ui_mainmenu_bg_loading_sf1addon01.msb"); break;
            case 2: uiAPI.SFStringConstructor_char(&c_bgr, "ui_mainmenu_bg_loading_sf1addon02.msb"); break;
            default: uiAPI.SFStringConstructor_char(&c_bgr, "ui_mainmenu_bg_loading_sf1.msb"); break;
        }
    }
    uiAPI.setupMenuContainerData(another_container, 0.0, 0.0, 0.0, 0.0, &c_bgr, &c_brdr);
    uiAPI.SFStringDestructor(&c_brdr);
    uiAPI.SFStringDestructor(&c_bgr);

    uiAPI.setCanFocus((CMnuBase *)another_container, 0);
    //black magic, vfunction 182 equivalent 0x512ef0
    *(uint32_t *)(&another_container->CMnuContainer_data[0x78]) = 1;
    uiAPI.containerAddControl(some_container, (CMnuBase *)another_container, 0, 1, 0);

    CMnuLabel *progress_label = (CMnuLabel *)uiAPI.newOperator(0x368);
    if (progress_label != NULL)
    {
        uiAPI.menuLabelConstructor(progress_label);
    }
    _this->CAppMenu_data.progress_label = progress_label;
    SF_String label_name;
    uiAPI.SFStringConstructor_char(&label_name, "<Ctrl>lbSplash");
    uiAPI.CMnuBaseSetName((CMnuBase *)_this->CAppMenu_data.progress_label, &label_name);
    uiAPI.SFStringDestructor(&label_name);

    SF_String label_data;
    uiAPI.SFStringConstructor_char(&label_data, "");
    uiAPI.initMenuElement(_this->CAppMenu_data.progress_label, 308.0, 0.0, 0.0, 0.0, &label_data);
    uiAPI.SFStringDestructor(&label_data);

    SF_FontStruct *fonts = uiAPI.getFonts();
    SF_Font *font = uiAPI.getFont(fonts, 7);
    uiAPI.menuLabelSetFont(_this->CAppMenu_data.progress_label, font);
    uiAPI.vfunction175(_this->CAppMenu_data.progress_label,1);

    uiAPI.containerAddControl(another_container, (CMnuBase *)_this->CAppMenu_data.progress_label, 0, 1, 0);
    uiAPI.vfunction12((CMnuBase *)_this->CAppMenu_data.progress_label, 761.0, 1);

    sc_render_map_text_labels(another_container, matched_entry);

    uiAPI.bringToFront(some_container, 0);
    uiAPI.vfunction163(some_container, 0);
    //some container vfun163

    //offset 0x148 =1
    _this->CAppMenu_data.more_data2[0x70] = 1;

    if (sc_should_arm_for_load(matched_msb != NULL, _this->CAppMenu_data.game_info.start_mode,
                               _this->CAppMenu_data.game_info.is_coop, explicit_campaign_start))
    {
        sc_first_load = explicit_campaign_start;
        sc_arm_for_splash(_this, some_container, matched_msb);
    }
}


static SF_String * getMapFromSave(CAppSession *_this,  char *param_1, int campaign_type)
{
    FileWrapper Wrapper;
    D_String filename;
    SF_String base_name;

    uiAPI.SFStringConstructor_char(&base_name, param_1);
    //getSavePath(_this,&save_path,campaign_type);
    //uiAPI.SFStringConcat(&save_path, &base_name);
    //uiAPI.SFStringDestructor(&base_name);
    char *path = uiAPI.SFStringCMbStr(&base_name);

    DStringConstructor_char (&filename, path);

    uiAPI.SFStringDestructor(&base_name);
    FileWrapperInit(&Wrapper);

    if (FileWrapperOpen(&Wrapper, &filename, 0) != 0)
    {
        uint8_t AC57[0x2803c];
        AC57_Init(AC57, &Wrapper);
        SF_CGdWorld *temp_world = (SF_CGdWorld *)calloc(sc_mapname_holder_size(), 1);
        SF_String *output = (SF_String *)calloc(0x10, 1);
        uiAPI.SFStringConstructor(output);
        readMapNameFromSave(temp_world, AC57);
        uiAPI.SFStringCopy(output, &temp_world->map_name);
        free(temp_world);
        FileWrapperClose(&Wrapper);
        AC57_Dispose(AC57);
        return output;
    }

    return NULL;
}


static void __thiscall CreateSplashScreen(CAppMenu *_this, CMnuContainer **param_1, SF_String *param_2)
{
    CAppSession *session = _this->CAppMenu_data.CAppSession;
    char *save_path = uiAPI.SFStringCMbStr(&_this->CAppMenu_data.game_info.filename);
    int campaign_type = _this->CAppMenu_data.campaign_type;
    wchar_t *test_var = (wchar_t *)(*(uint32_t *)(&session->data.unknwn_data[0xa0]));
    const bool initial = is_campaign_start_map((uint32_t)campaign_type, save_path);
    if (initial && (test_var == NULL || *test_var == 0) && find_screen_for_map(save_path))
    {
        log_debug(DEBUG_LOW, "[campaign-start] Loading screen from campaign start path");
        CreateSplashScreenHelper(_this, param_1, param_2,
                                 &_this->CAppMenu_data.game_info.filename, true);
        return;
    }
    if (test_var != NULL)
    {
        SF_String map_name;
        uiAPI.SFStringConstructor_wchar(&map_name, test_var);
        CreateSplashScreenHelper(_this, param_1, param_2, &map_name, false);
        uiAPI.SFStringDestructor(&map_name);
    }
    else
    {
        SF_String *map_name = getMapFromSave(session, save_path, campaign_type);
        if (map_name != NULL)
        {
            CreateSplashScreenHelper(_this, param_1, param_2, map_name, false);
            uiAPI.SFStringDestructor(map_name);
            free(map_name);
        }
    }

    //createSplashScreen(_this, param_1, param_2);

}

static void splash_screen_hook()
{
    ASI::MemoryRegion mreg(ASI::AddrOf(0x18359f), 5);
    ASI::BeginRewrite(mreg);
    *(unsigned char *)(ASI::AddrOf(0x18359f)) = 0xE8;
    *(int *)(ASI::AddrOf(0x1835a0)) = (int)(&CreateSplashScreen)- ASI::AddrOf((0x1835a4));
    ASI::EndRewrite(mreg);

    ASI::MemoryRegion mreg2(ASI::AddrOf(0x1856fe), 5);
    ASI::BeginRewrite(mreg2);
    *(unsigned char *)(ASI::AddrOf(0x1856fe)) = 0xE8;
    *(int *)(ASI::AddrOf(0x1856ff)) = (int)(&CreateSplashScreen)- ASI::AddrOf((0x185703));
    ASI::EndRewrite(mreg2);

}

/* Grace window absorbing mouse input carried over from the intro click. */
static const DWORD SC_FIRST_INPUT_GRACE_MS = 400;

/* Guards against carried-over input on the explicit first load; not a timed
 * auto-continue. */
static bool sc_accept_input(bool initial, DWORD elapsed)
{
    return !initial || elapsed >= SC_FIRST_INPUT_GRACE_MS;
}

static void __thiscall sc_on_continue_clicked(CMnuSmpButton *button)
{
    (void)button;
    if (sc_waiting && !sc_accept_input(sc_first_load, GetTickCount() - sc_prompt_since))
    {
        log_debug(DEBUG_LOW, "[campaign-start] Ignored input during first 400 ms");
        return;
    }
    sc_click_in click_in = { sc_waiting };
    sc_click_out out = sc_on_click(&click_in);
    /* No explicit Hide: the button is a child of the splash root and goes
     * away with the whole tree when the engine deletes the controls. */
    if (out.unpause)
    {
        sc_set_pause(sc_session, 0);
    }
    if (out.disarm)
    {
        sc_disarm();
        log_debug(DEBUG_MED, "[splash-continue] L3 clicked -> unpause + disarm");
    }
}

/* Creates the borderless continue button on the current splash root, clears
 * the button caption and styles btnLabel0 in both state sets. Returns 1 on
 * success. */
static int sc_show_continue_button(void)
{
    const int BUTTON_FONT_INDEX = 7;   /* menu button font (quest book tabs) */
    static const int LABEL_FONT_INDEX = 8; /* quest-list label font (owner reference) */
    const int BUTTON_X = 764;          /* 1024 - 240 - 20 */
    const int BUTTON_Y = 712;          /* 768 - 36 - 20 */
    const int BUTTON_WIDTH = 240;
    const int BUTTON_HEIGHT = 36;
    const int BUTTON_INDEX = 30;
    const float LABEL_COLOR_R = 1.0f;  /* active quest list label color */
    const float LABEL_COLOR_G = 0.882f;
    const float LABEL_COLOR_B = 0.592f;
    char mesh_none[1] = "";
    char button_label[32] = "Click here to continue";

    sc_button = uiAPI.attachNewButton(sc_menu->CAppMenu_data.someContainer_0xcc,
                                      mesh_none, mesh_none, mesh_none, mesh_none,
                                      button_label,
                                      BUTTON_FONT_INDEX,
                                      BUTTON_X,
                                      BUTTON_Y,
                                      BUTTON_WIDTH,
                                      BUTTON_HEIGHT,
                                      BUTTON_INDEX,
                                      (uint32_t)&sc_on_continue_clicked);

    if (sc_button == NULL)
    {
        return 0;
    }

    /* attachNewButton always fills the button caption (drawn black under the
     * labels); clear it so only the label text is visible */
    SF_String empty_caption;
    SF_String *empty_caption_string = g_create_sf_string(&empty_caption, "");
    uiAPI.setButtonName(sc_button, empty_caption_string);
    g_destroy_sf_string(empty_caption_string);

    /* attachNewButton with all-null meshes leaves btnLabel0 on a non-button
     * font and without text; btnLabel1 stays empty and is not drawn */
    SF_FontStruct *fonts = uiAPI.getFonts();
    SF_Font *label_font = uiAPI.getFont(fonts, LABEL_FONT_INDEX);
    CMnuLabel *btn_label0 = sc_button->CMnuButton_data.internal_labels[0];
    uiAPI.menuLabelSetFont(btn_label0, label_font);
    uiAPI.updateLabelText(btn_label0, "Click here to continue");
    uiAPI.setLabelColour(btn_label0, LABEL_COLOR_R, LABEL_COLOR_G, LABEL_COLOR_B, '\0');
    uiAPI.setLabelColour(btn_label0, LABEL_COLOR_R, LABEL_COLOR_G, LABEL_COLOR_B, '\x01');
    return 1;
}

/* Busy predicate replacement: faithful vanilla busy logic plus the
 * wait/defensive machinery while the module is armed. */
static bool __thiscall sc_busy_predicate(CAppSession *session)
{
    sc_session = session;
    int mp_mode = sc_mp_mode_fn(session->data.CNetMain);
    int mp_gate = (mp_mode == 1) ? sc_mp_gate_fn(session->data.CNetMain) : 1;
    int busy = sc_vanilla_busy(session->data.session_state, mp_mode, mp_gate);

    if (!sc_armed || sc_menu == NULL)
    {
        if (sc_prev_waiting)
        {
            sc_prev_waiting = 0;
            log_debug(DEBUG_MED, "[splash-continue] L4 hold released -> vanilla busy");
        }
        return busy ? true : false;
    }

    if (sc_last_busy != busy)
    {
        sc_last_busy = busy;
        log_debug(DEBUG_MED, "[splash-continue] busy=%d state=%d active=%d rootMatches=%d", busy,
                  (int)session->data.session_state,
                  (int)sc_menu->CAppMenu_data.more_data2[0x70],
                  (int)(sc_saved_root == sc_menu->CAppMenu_data.someContainer_0xcc));
    }

    sc_tick_in in = { busy, sc_armed, sc_waiting,
                      (int)sc_menu->CAppMenu_data.more_data2[0x70],
                      sc_menu->CAppMenu_data.someContainer_0xcc, sc_saved_root };
    sc_tick_out out = sc_tick(&in);

    if (out.unpause)
    {
        sc_set_pause(session, 0);
    }
    if (out.show_button)
    {
        if (sc_show_continue_button())
        {
            sc_prompt_since = GetTickCount();
            sc_waiting = 1;
            sc_set_pause(session, 1);
            log_debug(DEBUG_MED, "[splash-continue] L2 button shown, pause on");
        }
        else
        {
            log_error("splash continue: button creation failed");
            sc_disarm();
        }
    }
    if (out.disarm)
    {
        sc_disarm();
        log_info("[splash-continue] L5 screen gone without click -> unpause-if-ours + disarm");
    }
    sc_prev_waiting = sc_waiting;

    return out.ret ? true : false;
}

static void splash_continue_hook()
{
    /* entry of the vanilla busy predicate CAppSession::FUN_005b8c70 (VA 0x5b8c70):
     * jmp opcode, rel32 operand at +1, next instruction at +5 */
    ASI::MemoryRegion mreg(ASI::AddrOf(0x1b8c70), 5);
    ASI::BeginRewrite(mreg);
    *(unsigned char *)(ASI::AddrOf(0x1b8c70)) = 0xE9;
    *(int *)(ASI::AddrOf(0x1b8c71)) = (int)(&sc_busy_predicate) - ASI::AddrOf(0x1b8c75);
    ASI::EndRewrite(mreg);
}

void initialize_splash_screen_hook()
{
    createSplashScreen = (createSplashScreen_ptr)(ASI::AddrOf(0x18e440));
    DStringConstructor_char = (DStringConstructor_char_ptr)(ASI::AddrOf(0x176920));
    FileWrapperOpen = (FileWrapperOpen_ptr)(ASI::AddrOf(0x1e3920));
    FileWrapperClose = (FileWrapperClose_ptr)(ASI::AddrOf(0x1e2dc0));
    FileWrapperInit = (FileWrapperClose_ptr)(ASI::AddrOf(0x1e2990));
    AC57_Init = (AC57_Init_ptr)(ASI::AddrOf(0x386460));
    AC57_Dispose = (AC57_Dispose_ptr)(ASI::AddrOf(0x3865b0));

    readMapNameFromSave = (readMapNameFromSave_ptr)(ASI::AddrOf(0x2c1f10));

    sc_set_pause = (set_pause_mode_ptr)(ASI::AddrOf(0x1bb4f0));  /* CAppSession::SetPauseMode (VA 0x5bb4f0) */
    sc_mp_mode_fn = (net_query_ptr)(ASI::AddrOf(0x1f8ed0));      /* CNetMain::get_multiplayer_mode_maybe (VA 0x5f8ed0) */
    sc_mp_gate_fn = (net_query_ptr)(ASI::AddrOf(0x1f9650));      /* CNetMain::FUN_005f9650 (VA 0x5f9650) */

    splash_continue_hook();
    splash_screen_hook();

    log_info("| - Splash Screen Hook (loading screen continue)");
}
