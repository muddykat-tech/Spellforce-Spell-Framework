/**
 * @addtogroup ScreensLoader
 * @{
 */

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sf_screens_loader.h"
#include "sf_building_loader.h" /* readfile() */
#include "sf_wrappers.h"

#define JSMN_STATIC
#define JSMN_PARENT_LINKS
#include "jsmn.h"

static void str_to_lower(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

/** @brief Returns the index just past @p index and everything nested under it. */
static int skip_token_tree(const jsmntok_t *tokens, int token_count, int index)
{
    if (index >= token_count)
    {
        return index;
    }

    if (tokens[index].type == JSMN_OBJECT || tokens[index].type == JSMN_ARRAY)
    {
        int children_count = tokens[index].size;
        int next_index = index + 1;
        for (int i = 0; i < children_count; i++)
        {
            if (next_index >= token_count)
            {
                return token_count;
            }
            if (tokens[index].type == JSMN_OBJECT)
            {
                next_index = skip_token_tree(tokens, token_count, next_index); // key
                next_index = skip_token_tree(tokens, token_count, next_index); // value
            }
            else
            {
                next_index = skip_token_tree(tokens, token_count, next_index);
            }
        }
        return next_index;
    }

    return index + 1;
}

// Copies a JSON string token's contents into a bounded buffer.
static void json_str(const char *json, const jsmntok_t *token, char *out, size_t out_size)
{
    int len = token->end - token->start;
    if (len >= (int)out_size)
    {
        len = (int)out_size - 1;
    }
    strncpy(out, json + token->start, len);
    out[len] = '\0';
}

/** @brief True when the token is a JSON string equal to @p key. */
static bool json_key_is(const char *json, const jsmntok_t *token, const char *key)
{
    size_t length = strlen(key);
    return token->type == JSMN_STRING &&
           (size_t)(token->end - token->start) == length &&
           memcmp(json + token->start, key, length) == 0;
}

/** @brief Parses a JSON primitive token as an integer inside 0..65535. */
static bool json_u16(const char *json, const jsmntok_t *token, uint16_t *out)
{
    char buffer[16];
    json_str(json, token, buffer, sizeof(buffer));

    char *parse_end = NULL;
    long value = strtol(buffer, &parse_end, 10);
    if (parse_end == buffer || *parse_end != '\0' || value < 0 || value > UINT16_MAX)
    {
        return false;
    }
    *out = (uint16_t)value;
    return true;
}

/** @brief Records the first structural defect of an entry; later ones are secondary. */
static void record_entry_error(char *error, size_t error_size, const char *format, ...)
{
    if (error[0] != '\0')
    {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(error, error_size, format, args);
    va_end(args);
}

/**
 * @brief Fills one entry from an object-form value: "mesh" plus optional text
 *        record ids.
 *
 * Structural defects are recorded in the entry's parse_error and the entry is
 * still emitted - the owning module turns them into mod errors. Numeric
 * fields that fail their range check are zeroed so the "0 = absent" meaning
 * guarantees the rejection.
 */
static void parse_screen_object(const char *json, const jsmntok_t *tokens, int token_count,
                                int object_index, ScreenEntry *entry)
{
    char mesh[SCREEN_MSB_NAME_LEN] = "";
    char error[SCREEN_PARSE_ERROR_LEN] = "";
    uint16_t title_id = 0;
    uint16_t description_id = 0;
    uint16_t description_count = 0;
    bool has_description_id = false;
    bool has_description_count = false;

    int current = object_index + 1;
    for (int i = 0; i < tokens[object_index].size; i++)
    {
        if (current + 1 >= token_count)
        {
            break;
        }
        const jsmntok_t *key = &tokens[current];
        const jsmntok_t *value = &tokens[current + 1];

        if (json_key_is(json, key, "mesh"))
        {
            if (value->type == JSMN_STRING)
            {
                json_str(json, value, mesh, sizeof(mesh));
            }
            else
            {
                record_entry_error(error, sizeof(error), "mesh must be a string");
            }
        }
        else if (json_key_is(json, key, "title_id"))
        {
            bool parsed = (value->type == JSMN_PRIMITIVE) && json_u16(json, value, &title_id);
            if (!parsed)
            {
                record_entry_error(error, sizeof(error),
                                   "title_id must be an integer in 0..65535");
            }
        }
        else if (json_key_is(json, key, "description_id"))
        {
            bool parsed = (value->type == JSMN_PRIMITIVE) && json_u16(json, value, &description_id);
            if (parsed)
            {
                has_description_id = true;
            }
            else
            {
                record_entry_error(error, sizeof(error),
                                   "description_id must be an integer in 0..65535");
            }
        }
        else if (json_key_is(json, key, "description_count"))
        {
            bool parsed =
                (value->type == JSMN_PRIMITIVE) && json_u16(json, value, &description_count);
            if (parsed)
            {
                has_description_count = true;
            }
            else
            {
                record_entry_error(error, sizeof(error),
                                   "description_count must be an integer in 1..16");
            }
        }
        else
        {
            char key_name[64];
            json_str(json, key, key_name, sizeof(key_name));
            record_entry_error(error, sizeof(error), "unknown key \"%s\"", key_name);
        }

        /* Using skip_token_tree for safer json parsing. */
        current = skip_token_tree(tokens, token_count, current); // key
        current = skip_token_tree(tokens, token_count, current); // value
    }

    if (error[0] == '\0' && mesh[0] == '\0')
    {
        record_entry_error(error, sizeof(error), "mesh is missing");
    }
    if (error[0] == '\0' && has_description_count && !has_description_id)
    {
        record_entry_error(error, sizeof(error),
                           "description_count given without description_id");
    }
    if (error[0] == '\0' && has_description_count &&
        (description_count < 1 || description_count > SCREEN_MAX_DESCRIPTION_COUNT))
    {
        record_entry_error(error, sizeof(error), "description_count out of range 1..16");
        description_count = 0;
    }
    if (error[0] == '\0')
    {
        description_count = has_description_id
                                ? (has_description_count ? description_count : 1)
                                : 0;
        if (has_description_id &&
            (uint32_t)description_id + (uint32_t)description_count - 1u > UINT16_MAX)
        {
            record_entry_error(error, sizeof(error),
                               "description record range leaves the 16-bit id space");
            description_id = 0;
            description_count = 0;
        }
    }

    memcpy(entry->msb_file, mesh, sizeof(mesh));
    entry->title_id = title_id;
    entry->description_id = description_id;
    entry->description_count = (uint8_t)description_count;
    memcpy(entry->parse_error, error, sizeof(error));
}

bool parse_screens_json_file(const char *path, ScreenEntry *out_entries,
                             int max_entries, int *out_count)
{
    *out_count = 0;

    char *json_string = readfile(path);
    if (json_string == NULL)
    {
        // readfile has already logged the reason.
        return false;
    }

    jsmn_parser parser;
    jsmn_init(&parser);

    size_t json_length = strlen(json_string);
    int token_count = jsmn_parse(&parser, json_string, json_length, NULL, 0);
    if (token_count < 1)
    {
        log_error("screens.json is not valid JSON: %s", path);
        log_debug(DEBUG_HIGH, json_string);
        free(json_string);
        return false;
    }

    jsmntok_t *tokens = (jsmntok_t *)calloc(token_count, sizeof(jsmntok_t));
    if (tokens == NULL)
    {
        log_error("Unable to allocate %d JSON tokens for: %s", token_count, path);
        free(json_string);
        return false;
    }

    jsmn_init(&parser);
    token_count = jsmn_parse(&parser, json_string, json_length, tokens, token_count);

    bool success = false;
    if (token_count < 1)
    {
        log_error("screens.json failed to tokenize: %s", path);
        log_debug(DEBUG_HIGH, json_string);
    }
    else if (tokens[0].type != JSMN_OBJECT)
    {
        log_error("screens.json must be a single JSON object of map_name : msb_file pairs");
    }
    else
    {
        int pairs_to_process = tokens[0].size;
        int current_token_index = 1;

        for (int i = 0; i < pairs_to_process; i++)
        {
            if (current_token_index + 1 >= token_count)
            {
                break;
            }

            if (*out_count >= max_entries)
            {
                log_error("screens.json has more than %d entries, ignoring the rest", max_entries);
                break;
            }

            const jsmntok_t *key_token = &tokens[current_token_index];
            const jsmntok_t *value_token = &tokens[current_token_index + 1];

            if (key_token->type != JSMN_STRING ||
                (value_token->type != JSMN_STRING && value_token->type != JSMN_OBJECT))
            {
                log_error("screens.json entry %d is not a string:string pair, skipping", i);
            }
            else
            {
                ScreenEntry *entry = &out_entries[*out_count];
                json_str(json_string, key_token, entry->map_name, sizeof(entry->map_name));
                str_to_lower(entry->map_name);

                if (value_token->type == JSMN_STRING)
                {
                    /* Legacy string form: mesh only, no text records. */
                    json_str(json_string, value_token, entry->msb_file, sizeof(entry->msb_file));
                    entry->title_id = 0;
                    entry->description_id = 0;
                    entry->description_count = 0;
                    entry->parse_error[0] = '\0';
                }
                else
                {
                    parse_screen_object(json_string, tokens, token_count,
                                        current_token_index + 1, entry);
                }
                (*out_count)++;
            }

            /* Using skip_token_tree for safer json parsing. */
            current_token_index = skip_token_tree(tokens, token_count, current_token_index); // key
            current_token_index = skip_token_tree(tokens, token_count, current_token_index); // value
        }

        success = true;
    }

    free(tokens);
    free(json_string);
    return success;
}

/** @} */
