/**
 * @defgroup ScreensLoader Loading Screen JSON Loader
 * @ingroup Core
 * @brief Parses screens.json into ScreenEntry records.
 *
 * Parsing only - discovery, validation and lookup belong to the Loading Screen
 * Module (sf_screens_module.h), which owns the entries this fills in.
 *
 * @addtogroup ScreensLoader
 * @{
 */

#ifndef SCREENS_LOADER_H
#define SCREENS_LOADER_H

#include <stdbool.h>
#include <stdint.h>

#define SCREEN_MAP_NAME_LEN 128
#define SCREEN_MSB_NAME_LEN 128

#define SCREEN_PARSE_ERROR_LEN 128
#define SCREEN_MAX_DESCRIPTION_COUNT 16
/* Engine ceiling: CGdResource::GetTextString copies at most 512 bytes per record. */
#define SCREEN_TEXT_RECORD_MAX 512

/** @brief One "map name -> loading screen" record (string or object form). */
typedef struct
{
    char map_name[SCREEN_MAP_NAME_LEN];     /**< Lower-cased map name, no path or extension. */
    char msb_file[SCREEN_MSB_NAME_LEN];     /**< Mesh file to show while that map loads. */
    uint16_t title_id;                      /**< Strings record id for the map title; 0 = no title. */
    uint16_t description_id;                /**< First Strings record of the description; 0 = no description. */
    uint8_t description_count;              /**< Consecutive description records, 1..16 when description_id != 0; 0 otherwise. */
    char parse_error[SCREEN_PARSE_ERROR_LEN]; /**< Non-empty: structurally invalid entry; reason for the module error. */
} ScreenEntry;

/**
 * @brief Reads a screens.json: a single object of map_name : msb pairs.
 *
 * A pair value is either a plain mesh string (legacy form) or an object with
 * a "mesh" key plus optional text record ids. Structurally invalid object
 * entries are still emitted with parse_error filled in; the module owns the
 * rejection report.
 *
 * @param path        Full path to the file.
 * @param out_entries Caller owned array, filled up to @p max_entries.
 * @param max_entries Capacity of @p out_entries.
 * @param out_count   Number of entries written.
 * @return false when the file is unreadable or is not a flat JSON object.
 */
bool parse_screens_json_file(const char *path, ScreenEntry *out_entries,
                             int max_entries, int *out_count);

/** @} */
#endif // SCREENS_LOADER_H
