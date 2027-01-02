# Changelog

## Unreleased

### Breaking

- Toolbox API function `addSpellToFigure` renamed to `attachSpellToFigure`: mods must update their `toolboxAPI->addSpellToFigure(...)` calls. The freed name `addSpellToFigure` is now a SpellFunctions wrapper that starts a spell between two figures from a pair of figure indices; entity types are always 1 (figure, implied by the name), positional entity types (4/5) need `addSpell` directly. The wrapper takes no start tick - the spell always starts at the current game tick (built-in signature `(SF_CGdSpell *, spell_id, source_index, target_index)`); future starts are only possible through `addSpell` directly.
- Figure API list accessors `getHealersList` / `disposeHealerList` renamed to `getIncomingSpellList` / `releaseIncomingSpellList`: mods must update their `figureAPI` calls. The list itself carries the in-flight spell casts (any spell line) against a figure as {caster figure id, spell id} pairs; the snapshot ownership and release semantics are unchanged, only the names.
- `CAppMenu_data.Unknown3` pointer field renamed to `intro_video_ptr` (raw 0x28 - the slot `PlayCampaignIntroVideo` writes and `OnIntroVideoFinished` reads/clears, holding the current campaign intro video container): mods referencing the old name need to rebuild; the layout is unchanged.

### Fixed

- Aura of Regeneration (spell line 107) no longer loops cast/end after a battle ends (external user report): the battle-mode teardown gate applied its conditional teardown only to the AuraHealing wrapper line 103, so ending the Regeneration aura at battle end re-triggered an immediate re-cast on still-wounded allies. The conditional teardown now covers both healing-aura lines (103 AuraHealing, 107 AuraRegeneration) - the aura is ended only when no enemies remain AND no ally is missing HP; all other aura/siege-aura lines keep the vanilla cleanup semantics.
- SFSF failed to load on Windows 7 (external user report): the attach path relied on a filename-based module lookup (`GetModuleHandleA("spellforce.exe")`), an unconditional `DisableThreadLibraryCalls` gate (it legitimately fails for a static-TLS DLL, producing a silent load refusal) and a direct memory dereference of the version signature during `DLL_PROCESS_ATTACH`. Attach is now safe (PR #17, cb654ccb2): the image base comes from the process itself (`GetModuleHandleW(NULL)`), the TLS gate is dropped, and the signature is read via `ReadProcessMemory` instead of a raw dereference.
- The `GdPlayer` API-mirror field `monument_list` is corrected from `uint_list_node` (`uint32_t *first/data/post_last`) to `ushort_list_node` (`uint16_t *`).
- The pending-heal walk-phase scan counts healers walking to ground-cast healing spells (area/sentinel healing) again: for those casts the walk job carries a world point (entity types 4/5, entity index 0) instead of the patient figure, so the walker is matched by its healing job action alone; a figure target that is not the scanned patient and building/object targets (entity types 2/3) stay excluded.
- Aura of Fast Walking (spell line 113) applies to non-warrior allies again, vanilla parity; all other allied auras remain warriors-only.
- The incoming spell list snapshot is owned inside the wrappers: `sumIncomingHealFromList` takes the snapshot internally and releases it exactly once on its single return path, so no caller can leak it (`healing_ai_handler` leaked the snapshot on 2 of 3 paths before the wrappers took over the ownership).

### Changed

- The area buff/debuff families (SlownessArea 37, InflexibilityArea 38, PlagueArea 40, QuicknessArea 49, FlexibilityArea 51, StrengthenArea 53) are reworked from per-figure area sweeps into two mass-applicator jobs: the type handlers put the spells into the debuff job 0x21 / buff job 0x29, whose effect handlers run one radius sweep (`params[0]`) and start the family single-target spell taken from `params[1]` on every gated figure with the AoE caster as the source - the spawned singles apply the stats themselves, so the white buffs get per-target charisma scaling and the debuffs get their own resist roll and aggro; the job self-terminates after the sweep (Done) and never stamps an area instance on figures. Alongside: the whole-function area effects, their bindings and the W12 InflexibilityArea refresh handler (0x26) are removed, the six area end-registrations are dropped (the unregistered fallback is harmless for an empty job), and the crowd AI handlers resolve their pair gate dynamically from `params[1]` (subspell id -> spell line) instead of the hardcoded family pairs - a figure carrying only its own area line is counted again since that line is no longer stamped.
- The healing aura (AuraHealing line 103) survives the battle-mode teardown while it is still needed: the `figureTurnOffBattleMode` vanilla-fix hook collects line 103 for ending only when no enemies remain AND no ally is missing HP (the AI battle-data aggregate) - so after a battle with wounded allies the aura keeps ticking and heals the crowd, and once everyone is healthy it is torn down and cannot be re-cast (the AI aggregate gate sees zero missing HP). This replaces the previous unconditional skip of line 103 and breaks the original "end-aura -> reset `hasSpellOnIt` -> AI re-rank -> re-cast" loop in both states. This is a deliberate divergence from vanilla - vanilla `figure_turn_off_battle_mode` ended every aura on the figure once no enemies remain (the gate lives as a static helper inside the `figureTurnOffBattleMode` hook TU); every other aura-tagged and siege-aura-tagged line keeps the vanilla cleanup semantics unchanged, and the condition is deterministic (spell line is a static gamedata constant; enemy count and the missing-HP aggregate are lockstep sim state, MP-safe).
- Healing Aura (AuraHealing line 103) picks its heal target by the largest effective deficit - missing HP minus all incoming healing (the in-flight tagged list snapshot plus the pending walking-casts scan, saturating subtraction) - among candidates whose effective deficit reaches the sub-spell heal volume (`params[0]` of the line 166 sub-spell). This replaces the AI handler's first-found candidate loop (raw missing only) and the tick's enemy-proximity x health-percent pick with one formula shared by both points (a deliberate divergence from vanilla's lowest-health-percent tick pick); the AI rank is 0 when no ally clears the floor, the aura tick still applies the sub-spell to exactly one target per tick, and the per-tick mana charge is unchanged. The temporary `SF_OVERHEAL_DEBUG` diagnostic logging used to smoke-test these gates was removed after the battle smoke, so the shipped build carries no heal-decision log lines. The aura AI handler's success rank is 2 instead of vanilla 1 (2 unblocks the sticky selection floor - contest needs rank composite above the persisted ranking); refusals stay rank 0.

### Added

- Loading screen text from GameData: `sfsf\screens.json` entries may take an object form (`mesh`, optional `title_id` / `description_id` / `description_count`) next to the legacy string form; when Strings (2016) records are provided, `CreateSplashScreenHelper` draws the map title (font 7, black, top-center on the art plaque) and description (font 8, gold 0x11d, left-aligned below the picture, engine word-wrap, paragraphs joined from consecutive records with blank lines) over the custom loading screen - records without ids keep the baked-art look 1:1, a missing Strings record logs a warning and only the paragraphs found before the first miss are shown, and invalid ids/counts/keys/ranges are rejected at load time with mod errors.
- New module `sf_splash_screen_hook`: the splash screen creation contour moves here verbatim from `sf_vanilla_fix_hook` (dump_offsets stays behind), plus the continue-after-load feature - after a custom-screen (screens.json match) single-player load finishes, the loading screen stays up under `SetPauseMode` with a borderless "Click to continue" button (quest-active label look: font 7, 1.0/0.882/0.592 on both caption labels, bottom-right 764/712/240/36 design px) until clicked; the vanilla busy predicate entry (`FUN_005b8c70`) is whole-function hooked via E9 so all three call sites (sound, ESC gate, teardown gate) see the extended busy, ESC stays inert during the wait exactly like a vanilla loading screen, and the teardown/MP/vanilla-map paths stay 1:1 vanilla. `getMapFromSave` now reads the map name into a 0x11187-byte holder (offset of the map-name slot plus one `SF_String`) instead of hydrating a full `SF_CGdWorld`; `CAppSession_data` gains the named `CNetMain` / `session_state` fields and `CMnuButton_data` the `internal_labels[2]` pair (layouts pinned by compile-time checks in the temporary test harness).
- `HEALING_SPELL` spell tag (`SpellTag` 0x800). Tagged vanilla spell lines: Healing (2), Sentinel Healing (44), Greater Healing (45), Suicide Heal (105), Healing Tower (144), Healing Aura (166); the aura wrapper line AuraHealing (103) is intentionally not tagged (it carries no heal payload itself - its sub-spells of line 166 do).
- Incoming-healing wrappers `sumIncomingHealFromList` / `sumIncomingPendingHeals` / `sumIncomingPendingHealsAllFigures` (internal, not published in the mod API tables). `sumIncomingPendingHeals` returns the total incoming healing of a target: the in-flight list pairs - counted honestly, only `HEALING_SPELL` tagged lines at each pair's own `params[0]` (a flying damage spell is not incoming healing) - plus allies currently walking to cast healing spells (jobs WalkToTarget 39 / ManualWalkToTarget 125 / PreCast 103), the window between the AI decision and the cast start that the list cannot see. `sumIncomingHealFromList` is the list part alone (snapshot owned internally); `sumIncomingPendingHealsAllFigures` is the roster-free walk-phase variant.
- Healing Aura (AuraHealing line 103) candidate check now counts all incoming healing of a candidate - the in-flight tagged pairs snapshot plus the pending walking casts scan - instead of only the sub-spell heal amount, so the aura stops stacking on targets that are already being healed.
- `healing_ai_handler` usefulness gate (a deliberate divergence from vanilla): the single-target healer refuses a target (rank 0) while its wound is below the smaller of max health / 10 and the spell's heal volume / 2 (both floored, HP units); an equal wound still triggers. The gate is additional to the vanilla full-health check and the rank 1/2 priority logic is untouched; heal volumes of 1 HP or less keep the gate passive. The healing aura is intentionally left without the gate (its ticks are small and infrequent).
- Custom campaign intro videos (`intro_video` campaign json field, a bare video name without `.bik`): starting a custom campaign (campaign type 3+) now plays `videos\<name>.bik` - the field holds just the video name, resolved strictly inside the game's `videos\` directory by design (it cannot point anywhere else), when the name is valid (no drive colon, no `..`, no forward or leading backslash, at most 63 characters) and `videos\<name>.bik` exists - the existence pre-check masks the engine wrapper result down to its lowest byte (the wrapper returns the boolean in `AL` only, the rest of `EAX` is undefined), so a missing file reliably falls back instead of reaching the constructor's silent missing-file state; the engine's `PlayCampaignIntroVideo` sequence is replicated step by step: the CUiVideo container in the engine's 0x348-byte allocation (never `sizeof(SF_CUiVideo)`, whose header model has a dead tail past that edge; an allocation failure falls back to the default intro with a log line), `SetName("<Cont>VideoController")`, the container pointer parked where the engine parks it at the same step of the sequence, menu-screen attach through vtable slot +0x338, and the modal event wired to the engine's own `OnIntroVideoFinished` (the engine stops the video and starts the map on finish, naturally or on skip). An empty or missing field, a policy-violating path (one `log_warning` line) or a missing `.bik` file (one `log_error` line) falls back to the vanilla engine intro unchanged, so existing mods keep their behaviour; vanilla campaign types 0/1/2, the SotP import path, FGM and coop never enter the new branch. On every new-game intro start (custom and vanilla alike) a still-attached modal video from a quit during playback is closed first with the engine's own close-container slot (result 1) - a no-op while the pointer is clear, so untouched starts behave exactly as before and no fallback path can leave menu input frozen.

## 5.0.0-RC

### Breaking

- Removed the hero registration API: `registerHero`, `linkHeroJSON` and the `SFHero` structure no longer exist in `registrationAPI`. Custom heroes are data-driven instead - JSON files in `sfsf\heroes\` (previously `sfsf\<mod id>\heroes\` linked from the mod).
- `getChanceToResistSpell` final parameter changed from `SF_SpellEffectInfo effect_info` to `uint16_t spell_index`.
- `createModInfo` signature changed from `char *mod_version` to `const char *mod_version`.
- Struct layouts changed in `sf_general_structures.h`. Mods built against 4.0.2 headers must be recompiled:
  - `CGdControllerClientData` — `AutoClass72` and `CGdEventIterator` grew from 5 to 8 entries (+24 bytes).
  - `CAppMenu_data` — remapped from `data[0x28]` blocks into named fields.
  - `SFSF_ModlistStruct` — added `author_label` and `type_label`.
  - `CMnuBase_data` — `flags` split out of `data[0x118]`.
  - `CUiMain_data` — `CGdMain`, `AC95`, `AC101`, `campaign_type` and `game_info` named.
  - `CAppMain_data` — `CAppSession` typed.

### Added

- Learnable abilities via JSON: `sfsf\abilities\*.json` files hold an array of `{skill, spec, level, ability_id}` records feeding the shared level-up registry. Records with `skill == 0 && spec == 0` are avatar level-up records (`level` = avatar level), `ability_id == 0` disables an ability for the key. Files override vanilla entries; every override logs a conflict naming both sources. Registered by the Ability Learn Module.
- Custom heroes are data-driven: `sfsf\heroes\*.json` (schema unchanged: `creo_id` + `gear`, max 7 entries). Files override vanilla heroes the same way - an empty `gear` list clears the gear of an already registered hero. Registered by the Custom Hero Module.
- Custom campaigns. Campaigns are defined by JSON files in `sfsf\campaigns\` and registered by the Custom Campaign Module. See README for the schema and rules.
- Custom campaign selection screen, reached from a `CUSTOM CAMPAIGNS` main menu button that appears only when at least one campaign is registered.
- Per-campaign save folders, created alongside the vanilla `save`, `temp`, `char`, `campaign2` and `campaign3` folders.
- Custom loading screens. `sfsf\screens.json` takes a map name and assigns a `.msb` mesh under `mesh\` to it, requires `.dds` texture in `textures\` of the same name.
- Mod conflict and error registry (`sf_error_registry`). Claims are tracked per domain: spell ID, spell effect ID, building ID, campaign folder, campaign name, campaign avatar type. Conflicts are attributed to the mod that lost the ID.
- Mod list rework: 11 rows per page with paging, and a detail panel showing name, version, author, mod type tag, description and errors. The framework and core modules are now listed alongside external mods.
- `illusion_ai_handler`, linked to `kGdSpellLineSelfIllusion`.
- `toolboxAPI.getSightRange`.
- `log_warning_level(DebugLevel level, ...)`.
- uiAPI functions: `containerAddControl`, `menuLabelConstructor`, `initMenuElement`, `getFonts`, `getFont`, `menuLabelSetFont`, `menuLabelSetString`, `newOperator`, `setScreenName`, `setCanFocus`, `attachControlToScreen`, `bringToFront`, `vfunction12`, `vfunction163`, `vfunction175`, `vfunction187`, `vfunction207`. - rename pending
- uiAPI `SF_String` functions: `SFprintf`, `SFStringConcat`, `SFStringConcatMulti`, `SFStringSetLength`, `SFStringFromWchar`, `SFStringDestructor`, `SFStringCopy`, `SFStringDeepCopy`, `SFStringCMbStr`, `SFStringConstructor`, `SFStringConstructor_char`, `SFStringConstructor_wchar`.
- Structures with probably correct annotations but use at your own risk: `GdAvatarInternal`, `GdAvatarData`, `GdAvatar`, `AutoClass82`, `SF_GameInfo`,
- Annotation of Structures for `SF_CGdMain`, `CGdMain_data`, `CAppSession`, `CMnuScreen`, `CUtlConfigFile`.
- `DllMain` reports init and version-check failures through `OutputDebugStringA`.

### Changed

- Full rewrite of vanilla game logic for function `CAppMenu::PrepareNewGame`
- Full rewrite of vanilla game logic for function `initFirstMap`: custom campaign folder and map selection, per-campaign starter kit override.
- Full rewrite of vanilla game logic for functions `loadQuickSave` and `quickLoad_helper`.
- Full rewrite of vanilla game logic for function `getSavePath`, resolving custom campaign save folders.
- Full rewrite of vanilla game logic for function `checkDirs`.
- `SF_String` constructors moved from `sf_vanilla_fix_hook.c` to `sf_ui_wrappers.c` and exposed through uiAPI. All internal call sites now go through uiAPI.
- Spell and building conflict checking moved from per-function local maps to the shared error registry.
- Handler replacement and on-hit registration messages moved to `log_debug` / `log_warning_level` at `DEBUG_LOW`.

### Fixed

- `stone_rain_phys_handler` indexed `SF_CGdWorld->unknown1` with a stride of 7 instead of the loop counter.
- `healing_aura_ai_handler` now requires an ally missing at least the sub-spell's heal amount before ranking the cast.
- `effect_self_illusion` now works on everyone, not avatar only.
- `createModInfo` did not check its allocation before writing, and used hardcoded field lengths instead of `sizeof`.

## 4.0.2-RC

### Fixed

- Visual effects from auras not disappearing after the aura ended.
- Incorrect damage calculations in the hit logic override.
- Vanilla unit overlay showing incorrect enchantment levels on rune army units.

### Added

- Foundational support for multiple auras running simultaneously.
