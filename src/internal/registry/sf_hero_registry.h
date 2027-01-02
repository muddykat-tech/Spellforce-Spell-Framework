#pragma once
#include "../core/sf_hero_loader.h"

/**
 * Registry of custom hero gear and voice applied by createHeroFromRuneHook
 * and the voice selectors.
 *
 * Lifecycle mirrors the ability registry: population
 * (registerHeroGear*, duplicate creo_id entries are replaced with a logged
 * conflict, the last registration wins - an empty gear list from a file clears
 * the gear of a vanilla hero; the voice value follows the same policy) ->
 * reads (getHeroGear, getHeroVoice, for_each_voice_entry). The registry needs
 * no finalize step, std::map is ordered.
 */
void registerHeroGear(uint16_t creo_id, HeroGearEntry *gear_list, uint8_t list_len);
void registerHeroGearFromSource(uint16_t creo_id, HeroGearEntry *gear_list, uint8_t list_len,
                                uint16_t voice, const char *source);
bool getHeroGear(uint16_t creo_id, HeroGearEntry *out_gear_list);

typedef void (*HeroVoiceCallback)(uint16_t creo_id, uint16_t voice);

/**
 * @brief Returns the custom voice_set id of a hero, 0 when absent or vanilla.
 */
uint16_t getHeroVoice(uint16_t creo_id);

/**
 * @brief Enumerates every registry entry, passing (creo_id, voice) to the
 *        callback; entries with voice 0 are included, callers filter.
 */
void for_each_voice_entry(HeroVoiceCallback callback);
