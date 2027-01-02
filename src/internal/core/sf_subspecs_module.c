/**
 * @addtogroup SubspecsModule
 * @{
 */

#include <windows.h>
#include <stdio.h>
#include <stdint.h>

#include "sf_subspecs_module.h"
#include "sf_subspecs_loader.h"
#include "sf_hooks.h"
#include "sf_wrappers.h"

#include "../registry/sf_error_registry.h"
#include "../registry/sf_registry.h"

SFMod *g_subspecs_mod = NULL;

/**
 * @brief Maps a per-record parse status to its log fragment.
 */
static const char *subspec_record_problem(SubspecRecordStatus status)
{
    switch (status)
    {
        case SUBSPEC_RECORD_NOT_OBJECT:
            return "record is not an object";
        case SUBSPEC_RECORD_ABILITY_MISSING:
            return "\"ability\" is missing";
        case SUBSPEC_RECORD_ABILITY_NOT_NUMBER:
            return "\"ability\" is not an integer";
        case SUBSPEC_RECORD_SCHOOLS_MISSING:
            return "\"schools\" is missing";
        case SUBSPEC_RECORD_SCHOOLS_NOT_NUMBER:
            return "\"schools\" is not an integer";
        case SUBSPEC_RECORD_OK:
            return "ok";
    }
    return "unknown problem";
}

/**
 * @brief Logs a whole-file reject reason (catalog stays inactive, game vanilla).
 */
static void log_whole_file_reject(const char *path, SubspecParseStatus status)
{
    switch (status)
    {
        case SUBSPEC_PARSE_READ_ERROR:
            log_error("Subspecs JSON could not be read, the whole file is rejected: %s", path);
            break;
        case SUBSPEC_PARSE_NOT_JSON:
            log_error("Subspecs JSON is not valid JSON, the whole file is rejected: %s", path);
            break;
        case SUBSPEC_PARSE_NOT_ARRAY:
            log_error("Subspecs JSON must be a root array of records, the whole file is rejected: %s",
                      path);
            break;
        case SUBSPEC_PARSE_TOO_MANY_RECORDS:
            log_error("Subspecs JSON has more than %d records, the whole file is rejected: %s",
                      SFSF_MAX_SUBSPEC_RECORDS, path);
            break;
        case SUBSPEC_PARSE_TOO_DEEP:
            log_error("Subspecs JSON nesting is deeper than %d levels, the whole file is rejected: %s",
                      SFSF_SUBSPEC_MAX_JSON_DEPTH, path);
            break;
        case SUBSPEC_PARSE_ALLOC_FAIL:
            log_error("Subspecs JSON: out of memory, the whole file is rejected: %s", path);
            break;
        default:
            break;
    }
}

/**
 * @brief Validates one parsed record; a broken or out-of-range record is
 * logged (identified by its direction number, by the record index when the
 * ability is unreadable) and skipped, the remaining records still apply.
 * @return true when the record may be written to the table.
 */
static bool accept_subspec_record(const SubspecJsonRecord *record, int index)
{
    if (record->status != SUBSPEC_RECORD_OK)
    {
        if (record->status == SUBSPEC_RECORD_SCHOOLS_MISSING ||
            record->status == SUBSPEC_RECORD_SCHOOLS_NOT_NUMBER)
        {
            log_error("Subspecs record for direction %d: %s, record skipped", record->ability,
                      subspec_record_problem(record->status));
        }
        else
        {
            log_error("Subspecs record #%d: %s, record skipped", index,
                      subspec_record_problem(record->status));
        }
        return false;
    }

    if (record->ability < 1 || record->ability > 7)
    {
        log_error("Subspecs record for direction %d: direction number is outside 1-7, record skipped",
                  record->ability);
        return false;
    }

    unsigned char current_schools =
        *(unsigned char *)ASI::AddrOf((int)subspec_table_rva(record->ability));

    switch (subspec_validate_record(record, current_schools))
    {
        case SUBSPEC_ACCEPT_OK:
            return true;
        case SUBSPEC_SKIP_SCHOOLS_ABOVE_LIMIT:
            log_error("Subspecs record for direction %d: schools %d is above the v1 limit of 4, record skipped",
                      record->ability, record->schools);
            return false;
        case SUBSPEC_SKIP_SCHOOLS_BELOW_CURRENT:
            log_error("Subspecs record for direction %d: schools %d is below the current count %u, raising only, record skipped",
                      record->ability, record->schools, current_schools);
            return false;
        case SUBSPEC_SKIP_ABILITY_RANGE:
        default:
            /* Defensive: the explicit range check above makes this branch
             * unreachable, but a skip here must never pass silently. */
            log_error("Subspecs record for direction %d: record rejected, skipped", record->ability);
            return false;
    }
}

/**
 * @brief Writes one school-count byte of aAbilityDef[ability][0] and verifies
 * it by reading back from the actual (runtime) address. The flag byte
 * [i][1] of the pair is never touched.
 * @return true when the write was verified.
 */
static bool write_school_count(int32_t ability, unsigned char schools, bool *out_raised)
{
    int rva = (int)subspec_table_rva(ability);
    unsigned char *target = (unsigned char *)ASI::AddrOf(rva);
    unsigned char before = *target;

    ASI::MemoryRegion table_mreg(ASI::AddrOf(rva), 1);
    ASI::BeginRewrite(table_mreg);
    *target = schools;
    ASI::EndRewrite(table_mreg);

    unsigned char readback = *target;
    if (readback != schools)
    {
        log_error("Subspecs direction %d: readback mismatch, wrote %u read %u, record not applied",
                  ability, schools, readback);
        return false;
    }

    log_info("Направление %d: %u -> %u", ability, before, readback);
    *out_raised = readback > before;
    return true;
}

/**
 * @brief Applies every valid catalog record and reports the summary.
 */
static void apply_subspecs_catalog(const SubspecJsonRecord *records, int record_count)
{
    uint32_t applied = 0;
    uint32_t skipped = 0;
    bool raised_any = false;

    for (int i = 0; i < record_count; i++)
    {
        const SubspecJsonRecord *record = &records[i];

        if (!accept_subspec_record(record, i))
        {
            skipped++;
            continue;
        }

        bool raised = false;
        if (write_school_count(record->ability, (unsigned char)record->schools, &raised))
        {
            applied++;
            raised_any = raised_any || raised;
        }
        else
        {
            skipped++;
        }
    }

    log_info("%u subspec record(s) applied, %u skipped", applied, skipped);
    if (raised_any)
    {
        log_warning("Avatar skill table capacity is 10 records total (direction, school, level); "
                    "schools beyond this capacity will not fit");
    }
}

void initialize_subspecs_module()
{
    char version_tag_buffer[128];
    snprintf(version_tag_buffer, sizeof(version_tag_buffer), "%d.%d.%d-%s",
             SPELLFRAMEWORK_VERSION_MAJOR, SPELLFRAMEWORK_VERSION_MINOR,
             SPELLFRAMEWORK_VERSION_PATCH, SPELLFRAMEWORK_TAG);

    g_subspecs_mod = createModInfo("Subspecs Module", version_tag_buffer, "Muddykat, UnSchtalch",
                                   "Raises the school count of directions declared by the single sfsf\\subspecs.json file.");
    register_mod_for_listing(g_subspecs_mod, MOD_TYPE_CORE);

    char currentDir[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, currentDir);

    char subspecsPath[MAX_PATH];
    snprintf(subspecsPath, sizeof(subspecsPath), "%s\\sfsf\\subspecs.json", currentDir);

    SubspecJsonRecord records[SFSF_MAX_SUBSPEC_RECORDS];
    int record_count = 0;
    SubspecParseStatus status = parse_subspecs_json_file(subspecsPath, records,
                                                         SFSF_MAX_SUBSPEC_RECORDS, &record_count);

    if (status == SUBSPEC_PARSE_FILE_MISSING)
    {
        /* No catalog is a normal install: the game stays vanilla. */
        log_info("subspecs disabled");
        return;
    }
    if (status != SUBSPEC_PARSE_OK)
    {
        log_whole_file_reject(subspecsPath, status);
        log_info("0 subspec record(s) applied, 0 skipped");
        return;
    }

    /* Strict conflict policy: one direction may appear once and the catalog
     * is bounded by 7 directions - any conflict deactivates the whole file. */
    int duplicate = subspec_find_duplicate_ability(records, record_count);
    if (duplicate >= 0)
    {
        log_error("Subspecs JSON: duplicate direction %d, the whole file is rejected: %s",
                  records[duplicate].ability, subspecsPath);
        log_info("0 subspec record(s) applied, 0 skipped");
        return;
    }

    apply_subspecs_catalog(records, record_count);
}

/** @} */
