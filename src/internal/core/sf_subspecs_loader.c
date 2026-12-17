/**
 * @addtogroup SubspecsLoader
 * @{
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "sf_subspecs_loader.h"

#define JSMN_STATIC
#define JSMN_PARENT_LINKS
#include "jsmn.h"

/* The loader is deliberately framework-free (no logging, no engine headers):
 * missing catalog is a normal case and the module owns every log line.
 * Per-record defects are reported via the record status field, so broken
 * records are skipped while the remaining records are still parsed. */

static bool json_token_streq(const char *json, const jsmntok_t *token, const char *s)
{
    return token->type == JSMN_STRING &&
           (int)strlen(s) == token->end - token->start &&
           strncmp(json + token->start, s, token->end - token->start) == 0;
}

/**
 * @brief Returns the index just past @p index and everything nested under it.
 *
 * The walk is depth-capped with SFSF_SUBSPEC_MAX_JSON_DEPTH: the catalog is
 * flat (root array -> record objects -> primitive values), legitimate depth
 * stays below 10. Hitting the cap returns -1 and the caller rejects the
 * file - a deeper structure is adversarial input, and recursing into it
 * crashed the whole game start with a stack overflow.
 */
static int skip_token_tree(const jsmntok_t *tokens, int token_count, int index, int depth)
{
    if (index >= token_count)
    {
        return index;
    }

    if (depth >= SFSF_SUBSPEC_MAX_JSON_DEPTH)
    {
        return -1;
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
                next_index = skip_token_tree(tokens, token_count, next_index, depth + 1); // key
                if (next_index < 0)
                {
                    return -1;
                }
                next_index = skip_token_tree(tokens, token_count, next_index, depth + 1); // value
            }
            else
            {
                next_index = skip_token_tree(tokens, token_count, next_index, depth + 1);
            }
            if (next_index < 0)
            {
                return -1;
            }
        }
        return next_index;
    }

    return index + 1;
}

/**
 * @brief Reads a JSON integer (optional minus, digits only - "3.5", "true"
 * or a quoted string are rejected, the catalog takes integers only).
 */
static bool json_primitive_int(const char *json, const jsmntok_t *token, int32_t *out_value)
{
    if (token->type != JSMN_PRIMITIVE)
    {
        return false;
    }

    int length = token->end - token->start;
    if (length < 1 || length >= 16)
    {
        return false;
    }

    int start = token->start;
    if (json[start] == '-')
    {
        start++;
    }
    if (start == token->end)
    {
        return false;
    }
    for (int i = start; i < token->end; i++)
    {
        if (json[i] < '0' || json[i] > '9')
        {
            return false;
        }
    }

    char temp[16];
    strncpy(temp, json + token->start, (size_t)length);
    temp[length] = '\0';
    *out_value = atoi(temp);
    return true;
}

/** @brief Reads the whole catalog file; a missing file is reported as its own status. */
static char *read_subspecs_file(const char *path, SubspecParseStatus *out_status)
{
    errno = 0;
    FILE *file = fopen(path, "rb");
    if (file == NULL)
    {
        *out_status = (errno == ENOENT) ? SUBSPEC_PARSE_FILE_MISSING : SUBSPEC_PARSE_READ_ERROR;
        return NULL;
    }

    *out_status = SUBSPEC_PARSE_READ_ERROR;
    if (fseek(file, 0, SEEK_END) != 0)
    {
        fclose(file);
        return NULL;
    }
    long length = ftell(file);
    if (length <= 0 || fseek(file, 0, SEEK_SET) != 0)
    {
        fclose(file);
        return NULL;
    }

    /* To ensure C++ doesn't warn us here */
    char *buffer = (char *)malloc((size_t)length + 1);
    if (buffer == NULL)
    {
        *out_status = SUBSPEC_PARSE_ALLOC_FAIL;
        fclose(file);
        return NULL;
    }

    size_t read_length = fread(buffer, 1, (size_t)length, file);
    fclose(file);
    if (read_length != (size_t)length)
    {
        free(buffer);
        return NULL;
    }

    buffer[read_length] = '\0';
    *out_status = SUBSPEC_PARSE_OK;
    return buffer;
}

/**
 * @brief Parses one record object into @p out_record; known keys fill the
 * raw fields, unknown keys are skipped silently (backwards compatibility).
 */
static void parse_subspec_record(const char *json, const jsmntok_t *tokens, int token_count,
                                 int record_token_index, SubspecJsonRecord *out_record)
{
    bool ability_non_number = false;
    bool schools_non_number = false;

    int pairs_to_process = tokens[record_token_index].size;
    int pair_index = record_token_index + 1;

    for (int j = 0; j < pairs_to_process; j++)
    {
        if (pair_index + 1 >= token_count)
        {
            break;
        }

        const jsmntok_t *key_token = &tokens[pair_index];
        const jsmntok_t *value_token = &tokens[pair_index + 1];
        int32_t value = 0;

        if (json_token_streq(json, key_token, "ability"))
        {
            if (json_primitive_int(json, value_token, &value))
            {
                out_record->ability = value;
                out_record->found_ability = true;
            }
            else
            {
                ability_non_number = true;
            }
        }
        else if (json_token_streq(json, key_token, "schools"))
        {
            if (json_primitive_int(json, value_token, &value))
            {
                out_record->schools = value;
                out_record->found_schools = true;
            }
            else
            {
                schools_non_number = true;
            }
        }
        /* Unknown keys are skipped silently so future fields stay backwards compatible. */

        pair_index = skip_token_tree(tokens, token_count, pair_index, 0); // key
        if (pair_index < 0)
        {
            break;
        }
        pair_index = skip_token_tree(tokens, token_count, pair_index, 0); // value
        if (pair_index < 0)
        {
            /* The depth cap tripped inside this record's values; the whole
             * record walk from the parse loop trips on the same structure,
             * so the file is rejected there - stop scanning this record. */
            break;
        }
    }

    if (!out_record->found_ability)
    {
        out_record->status = ability_non_number ? SUBSPEC_RECORD_ABILITY_NOT_NUMBER
                                                : SUBSPEC_RECORD_ABILITY_MISSING;
    }
    else if (!out_record->found_schools)
    {
        out_record->status = schools_non_number ? SUBSPEC_RECORD_SCHOOLS_NOT_NUMBER
                                                : SUBSPEC_RECORD_SCHOOLS_MISSING;
    }
    else
    {
        out_record->status = SUBSPEC_RECORD_OK;
    }
}

SubspecParseStatus parse_subspecs_json_file(const char *path, SubspecJsonRecord *out_records,
                                            int max_records, int *out_count)
{
    *out_count = 0;

    SubspecParseStatus status;
    char *json_string = read_subspecs_file(path, &status);
    if (json_string == NULL)
    {
        return status;
    }

    jsmn_parser parser;
    jsmn_init(&parser);
    size_t json_length = strlen(json_string);
    int token_count = jsmn_parse(&parser, json_string, json_length, NULL, 0);
    if (token_count < 1)
    {
        free(json_string);
        return SUBSPEC_PARSE_NOT_JSON;
    }

    jsmntok_t *tokens = (jsmntok_t *)calloc((size_t)token_count, sizeof(jsmntok_t));
    if (tokens == NULL)
    {
        free(json_string);
        return SUBSPEC_PARSE_ALLOC_FAIL;
    }

    jsmn_init(&parser);
    token_count = jsmn_parse(&parser, json_string, json_length, tokens, (size_t)token_count);

    SubspecParseStatus result = SUBSPEC_PARSE_OK;
    if (token_count < 1)
    {
        result = SUBSPEC_PARSE_NOT_JSON;
    }
    else if (tokens[0].type != JSMN_ARRAY)
    {
        result = SUBSPEC_PARSE_NOT_ARRAY;
    }
    else if (tokens[0].size > max_records)
    {
        result = SUBSPEC_PARSE_TOO_MANY_RECORDS;
    }
    else
    {
        int record_count = tokens[0].size;
        int current_token_index = 1;

        for (int i = 0; i < record_count; i++)
        {
            if (current_token_index >= token_count)
            {
                break;
            }

            SubspecJsonRecord *record = &out_records[*out_count];
            memset(record, 0, sizeof(*record));

            if (tokens[current_token_index].type != JSMN_OBJECT)
            {
                record->status = SUBSPEC_RECORD_NOT_OBJECT;
            }
            else
            {
                parse_subspec_record(json_string, tokens, token_count, current_token_index, record);
            }
            (*out_count)++;

            current_token_index = skip_token_tree(tokens, token_count, current_token_index, 0);
            if (current_token_index < 0)
            {
                /* Adversarial nesting above the depth cap: the file is
                 * rejected whole, no record of it is applied. */
                *out_count = 0;
                result = SUBSPEC_PARSE_TOO_DEEP;
                break;
            }
        }
    }

    free(tokens);
    free(json_string);
    return result;
}

int subspec_find_duplicate_ability(const SubspecJsonRecord *records, int count)
{
    for (int i = 1; i < count; i++)
    {
        if (!records[i].found_ability)
        {
            continue;
        }
        for (int j = 0; j < i; j++)
        {
            if (records[j].found_ability && records[j].ability == records[i].ability)
            {
                return i;
            }
        }
    }
    return -1;
}

SubspecVerdict subspec_validate_record(const SubspecJsonRecord *record,
                                       unsigned char current_schools)
{
    if (record->ability < 1 || record->ability > 7)
    {
        return SUBSPEC_SKIP_ABILITY_RANGE;
    }
    if (record->schools > SFSF_SUBSPEC_MAX_SCHOOLS)
    {
        return SUBSPEC_SKIP_SCHOOLS_ABOVE_LIMIT;
    }
    /* Raising only: a count below the current byte is a skip, an equal
     * count is a valid (no-op) write, never a downgrade. */
    if (record->schools < (int32_t)current_schools)
    {
        return SUBSPEC_SKIP_SCHOOLS_BELOW_CURRENT;
    }
    return SUBSPEC_ACCEPT_OK;
}

unsigned int subspec_table_rva(int32_t ability)
{
    /* aAbilityDef[7][2] school-count table in .rdata, base RVA 0x7FFD30
     * (VA 0xBFFD30 = 0x400000 + 0x7FFD30), stride 2 bytes: [i][0] school
     * count, [i][1] vestigial flag - never written. Vanilla: 4/4/2/3/3/3/3. */
    return 0x7FFD30u + (unsigned int)(ability - 1) * 2u;
}

/** @} */
