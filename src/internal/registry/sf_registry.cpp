/**
 * @file sf_registry.cpp
 * @brief Initializes and configures the Spellforce Spell Framework (SFSF).
 *
 * This file handles the initialization of various systems required by the
 * Spellforce Spell Framework (SFSF), including setting up low-level hooks,
 * linking APIs, and loading and registering mods. It serves as the core point
 * for the framework to interact with the game, ensuring compatibility and
 * enabling various mod functionalities.
 *
 * @details
 * The initialization process includes several phases:
 * - **Framework Configuration**: Includes setting up API structures and initializing vanilla spells and handlers.
 * - **Mod Loading**: Loads all compatible mods into the framework.
 * - **Mod Registration**: Registers spells and functions from the loaded mods.
 *
 * @note Ensure that mods are compliant with the framework's API for compatibility.
 */

#include "../core/sf_modloader.h"
#include "../core/sf_wrappers.h"
#include "../core/sf_hooks.h"
#include "../core/sf_campaign_module.h"
#include "../core/sf_screens_module.h"
#include "../core/sf_ability_module.h"
#include "../core/sf_weapon_type_module.h"
#include "../core/sf_subspecs_module.h"
#include "../core/sf_animset_module.h"
#include "../core/sf_hero_module.h"

#include "sf_registry.h"
#include "sf_vanilla_registry.h"
#include "sf_mod_registry.h"
#include "sf_error_registry.h"

#include "spell_data_registries/sf_spelltype_registry.h"
#include "spell_data_registries/sf_spelleffect_registry.h"
#include "spell_data_registries/sf_spellend_registry.h"
#include "spell_data_registries/sf_spellrefresh_registry.h"
#include "spell_data_registries/sf_subeffect_registry.h"
#include "spell_data_registries/sf_spelldamage_registry.h"
#include "spell_data_registries/sf_enchant_registry.h"


#include <windows.h>
#include <iostream>

// Exposed in sfsf.h
SpellforceSpellFramework frameworkAPI;
SFMod *g_current_mod;
SFMod *g_framework_mod;

/**
 * @brief Registers the framework API addresses.
 *
 * This function loads the framework's API structure and assigns function pointers
 * for various subsystems, including the figure, spell, toolbox, iterator, registration,
 * and effect APIs. It also sets up logging functionality.
 *
 * @see figureAPI, spellAPI, toolboxAPI, iteratorAPI, registrationAPI, effectAPI
 */
void registerFrameworkAPI()
{
    log_info("| - Loading framework with API Addresses");
    frameworkAPI.figureAPI = &figureAPI;
    frameworkAPI.spellAPI = &spellAPI;
    frameworkAPI.uiAPI = &uiAPI;
    frameworkAPI.toolboxAPI = &toolboxAPI;
    frameworkAPI.iteratorAPI = &iteratorAPI;
    frameworkAPI.registrationAPI = &registrationAPI;
    frameworkAPI.logAPI = setup_logger();
    frameworkAPI.effectAPI = &effectAPI;
    frameworkAPI.aiAPI = &aiAPI;
    frameworkAPI.buildingAPI = &buildingAPI;
    log_info("| - Loading framework with create_mod_info Address");
    frameworkAPI.createModInfo = &createModInfo;


    log_info("| - Loading Default Mod Information");
    char version_tag_buffer[128];
    sprintf_s(version_tag_buffer, sizeof(version_tag_buffer), "%d.%d.%d-%s", SPELLFRAMEWORK_VERSION_MAJOR,
              SPELLFRAMEWORK_VERSION_MINOR, SPELLFRAMEWORK_VERSION_PATCH, SPELLFRAMEWORK_TAG);

    g_framework_mod = createModInfo("Spellforce Spell Framework", version_tag_buffer,
                                    "Muddykat, UnSchtalch and shovel_knight",
                                    "A Modding Framework to ease the creation of new Spells in the game Spellforce Platinum Edition.");
    g_current_mod = g_framework_mod;
    register_mod_for_listing(g_framework_mod, MOD_TYPE_FRAMEWORK);
}

/**
 * @brief Initializes the Spellforce Spell Framework (SFSF).
 *
 * This function initializes the Spellforce Spell Framework (SFSF), setting up hooks, APIs,
 * vanilla spells, and loading/registering mods.
 *
 * @details
 * The initialization process includes the following phases:
 *
 * - **Framework Configuration Phase**:
 *   - **Data Hook Initialization**: Sets up low-level hooks to the game's memory and functions.
 *   - **API Function Linking**: Links framework API structures.
 *   - **Vanilla Spell Initialization**: Registers vanilla spell types and effect handlers.
 *
 * - **Mod Loading Phase**:
 *   - Loads all mods compatible with the framework.
 *
 * - **Mod Registration Phase**:
 *   - Registers spells and functions from loaded mods.
 * @warning
 * Incorrect setup of hooks or APIs can lead to crashes.
 * Mods must adhere to the framework's API for compatibility.
 * @see registerFrameworkAPI(), initialize_data_hooks(), initialize_vanilla_spells(),
 * register_vanilla_effect_handlers(), register_vanilla_spell_end_handlers(),
 * register_vanilla_sub_effect_handlers(), register_vanilla_spell_refresh_handlers(),
 * register_vanilla_spell_damage_handlers(), initialize_mods(), register_mod_spells()
 */
void initialize_framework()
{

    log_info(
        "|=====| Spellforce Spell Framework Configuration Phase Start |=====|");

    log_info("| - Initializing Data Hooks");

    initialize_data_hooks();

    log_info("| - Linking API functions");

    registerFrameworkAPI();

    log_info("| - Initialization of Vanilla Spells");

    initialize_vanilla_spells();

    log_info("| - Effect Handlers");

    register_vanilla_effect_handlers();

    log_info("| - Registration of Vanilla Spell End Handlers");

    register_vanilla_spell_end_handlers();

    log_info("| - Registration of Vanilla Sub Effect Handlers");

    register_vanilla_sub_effect_handlers();
    log_info("| - Registration of Vanilla Enchantnments Chance Handlers");
    register_vanilla_enchants_handlers();

    log_info("| - Registration of Vanilla Spell Refresh Handlers");

    register_vanilla_spell_refresh_handlers();

    log_info("| - Registration of Vanilla Spell Deal Damage Handlers");
    register_vanilla_spell_damage_handlers();

    log_info("| - Registration of Vanilla Building Done Handlers");
    initialize_vanilla_buildings();

    log_info("| - Registration of Vanilla custom heroes");
    initialize_vanilla_heroes();

    log_info("| - Registration of Vanilla on Level Up Abilities");
    initialize_vanilla_level_up_abilities();


    log_info(
        "|======| Spellforce Spell Framework Configuration Phase End |======|");
    log_info(
        "|+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.|");
    log_info(
        "|===== ===== ======| Core Module Phase Start |===== ===== ======-|");

    initialize_screens_module();
    initialize_campaign_module();
    initialize_ability_module();
    initialize_weapon_type_module();
    initialize_subspecs_module();
    initialize_animset_module();
    initialize_hero_module();

    log_info(
        "|====== ===== =====| Core Module Phase End |===== ===== ======--|");
    log_info(
        "|+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.|");
    log_info(
        "|====== ====== ======| Mod Loading Phase Start |====== ====== =====|");

    initialize_mods();

    log_info(
        "|====== ====== ======| Mod Loading Phase End |====== ====== ======-|");
    log_info(
        "|+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.|");
    log_info(
        "|====== === ======| Mod Registration Phase Start |====== === ======|");

    register_mod_spells();
    register_mod_buildings();

    log_info(
        "|====== ==== ======| Mod Registration Phase End |====== ==== ======|");
    log_info(
        "|+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.+.|");
    log_info(
        "|=== === ===| Spellforce Spell Framework Working (^_^) |=== === ===|");
    log_info(
        "|======================| Injecting Assembly |======================|");
}
