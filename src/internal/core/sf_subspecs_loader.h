/**
 * @addtogroup SubspecsLoader
 * @{
 */

#pragma once
#include <stdint.h>
#include <stdbool.h>

/** Maximum number of records in sfsf\subspecs.json (one per direction, 1-7). */
#define SFSF_MAX_SUBSPEC_RECORDS 7

/** Upper school limit of v1: the training panel renders exactly 4 slots. */
#define SFSF_SUBSPEC_MAX_SCHOOLS 4

/**
 * Depth cap of the JSON token walk. The catalog is flat (root array ->
 * record objects -> primitive values), legitimate depth stays below 10;
 * 64 mirrors the record/section limits of the animset loader
 * (SFSF_ANIMSET_MAX_*). Anything deeper is adversarial input: the file
 * is rejected instead of risking a stack overflow of the recursive walk.
 */
#define SFSF_SUBSPEC_MAX_JSON_DEPTH 64

/**
 * Whole-file parse verdict. Everything except SUBSPEC_PARSE_OK and
 * SUBSPEC_PARSE_FILE_MISSING rejects the WHOLE file (vanilla behavior);
 * SUBSPEC_PARSE_FILE_MISSING is the normal no-catalog case.
 */
typedef enum
{
    SUBSPEC_PARSE_OK = 0,
    SUBSPEC_PARSE_FILE_MISSING,      /**< sfsf\subspecs.json not present (norm) */
    SUBSPEC_PARSE_READ_ERROR,        /**< present but unreadable/empty */
    SUBSPEC_PARSE_NOT_JSON,          /**< broken JSON: file rejected whole */
    SUBSPEC_PARSE_NOT_ARRAY,         /**< root is not an array: file rejected whole */
    SUBSPEC_PARSE_TOO_MANY_RECORDS,  /**< more than 7 records: file rejected whole */
    SUBSPEC_PARSE_TOO_DEEP,          /**< nesting above the depth cap: file rejected whole */
    SUBSPEC_PARSE_ALLOC_FAIL
} SubspecParseStatus;

/** Per-record parse verdict; broken records are skipped, the rest is applied. */
typedef enum
{
    SUBSPEC_RECORD_OK = 0,
    SUBSPEC_RECORD_NOT_OBJECT,          /**< element is not an object */
    SUBSPEC_RECORD_ABILITY_MISSING,     /**< no "ability" key */
    SUBSPEC_RECORD_ABILITY_NOT_NUMBER,  /**< "ability" is not an integer */
    SUBSPEC_RECORD_SCHOOLS_MISSING,     /**< no "schools" key */
    SUBSPEC_RECORD_SCHOOLS_NOT_NUMBER   /**< "schools" is not an integer */
} SubspecRecordStatus;

/**
 * Raw fields of one record of the sfsf\subspecs.json catalog (root array of
 * {ability, schools}). Unknown keys are ignored for backwards compatibility.
 */
typedef struct
{
    int32_t ability;               /**< direction number (1-7) */
    int32_t schools;               /**< desired school count of the direction */
    bool found_ability;            /**< "ability" present as an integer */
    bool found_schools;            /**< "schools" present as an integer */
    SubspecRecordStatus status;    /**< per-record parse verdict */
} SubspecJsonRecord;

/** Validation verdict of one parsed record against the current table byte. */
typedef enum
{
    SUBSPEC_ACCEPT_OK = 0,
    SUBSPEC_SKIP_ABILITY_RANGE,        /**< ability outside 1-7 */
    SUBSPEC_SKIP_SCHOOLS_ABOVE_LIMIT,  /**< schools above the v1 UI limit (4) */
    SUBSPEC_SKIP_SCHOOLS_BELOW_CURRENT /**< schools below current count (raise only) */
} SubspecVerdict;

/**
 * @brief Parses the sfsf\subspecs.json catalog into plain records.
 *
 * The loader itself performs no logging; the module turns statuses and
 * record statuses into log lines (identification by ability, or by record
 * index when the ability is unreadable). Broken records are reported in
 * their status field, the remaining records are parsed; file-level defects
 * reject the whole file.
 *
 * @param path          absolute path of the catalog file
 * @param out_records   caller-provided buffer (at least max_records entries)
 * @param max_records   capacity of out_records
 * @param out_count     number of records written to out_records
 * @return whole-file verdict
 */
SubspecParseStatus parse_subspecs_json_file(const char *path, SubspecJsonRecord *out_records,
                                            int max_records, int *out_count);

/**
 * @brief Finds the second occurrence of an already used ability.
 * @return index of the duplicated record, or -1 when every ability is unique.
 */
int subspec_find_duplicate_ability(const SubspecJsonRecord *records, int count);

/**
 * @brief Validates one parsed record against the current school count byte.
 * @pre record->status is SUBSPEC_RECORD_OK.
 */
SubspecVerdict subspec_validate_record(const SubspecJsonRecord *record,
                                       unsigned char current_schools);

/**
 * @brief RVA of the aAbilityDef[ability][0] school-count byte.
 *
 * The table aAbilityDef[7][2] lives in .rdata at base RVA 0x7FFD30
 * (VA 0xBFFD30 = 0x400000 + 0x7FFD30), stride 2 bytes: [i][0] is the school
 * count, [i][1] is the vestigial flag byte that is never written.
 * Vanilla counts: 4/4/2/3/3/3/3.
 */
unsigned int subspec_table_rva(int32_t ability);

/** @} */
