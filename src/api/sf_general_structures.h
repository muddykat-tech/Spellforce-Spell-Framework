/**
 * @file sf_general_structures.h
 * @brief Group of Structures and Enums used throught SFSF
 * @ingroup API
 */

 #pragma once
 #include <stdint.h>
 #include <stdbool.h>


/* |-========== General Structures ==========-| */

typedef struct SF_CGdSpell SF_CGdSpell;
typedef struct SF_CGdFigureToolbox SF_CGdFigureToolbox;
typedef struct SF_GdEffect SF_GdEffect;
typedef struct SF_CGdEffect SF_CGdEffect;
typedef struct SF_CGdWorld SF_CGdWorld;
typedef struct SF_CGdWorldToolBox SF_CGdWorldToolBox;
typedef struct SF_CGdFigureJobs SF_CGdFigureJobs;
typedef struct SF_CGdBuilding SF_CGdBuilding;
typedef struct SF_CGdBuildingToolbox SF_CGdBuildingToolbox;
typedef struct AutoClass46 AutoClass46;
typedef struct SF_CGdFigure SF_CGdFigure;
typedef struct SF_SpellEffectInfo SF_SpellEffectInfo;
typedef struct SF_CGdResource SF_CGdResource;
typedef struct SF_CGdPlayer SF_CGdPlayer;
typedef struct SF_CGdObject SF_CGdObject;

typedef struct CMnuLabel CMnuLabel;
typedef struct CGdControllerClient CGdControllerClient;
typedef struct SF_CGdMain SF_CGdMain;

/* |-========== Enums ==========-| */

typedef enum
{
    DEBUG_INFO = 0,    // No debug
    DEBUG_LOW  = 1,
    DEBUG_MED  = 2,
    DEBUG_HIGH = 3,
    DEBUG_ALL  = 4     // Verbose
} DebugLevel;

typedef enum : uint8_t
{
    CHECK_SPELLS_BEFORE_CHECK_BATTLE = 0x04,
    CHECK_SPELLS_BEFORE_JOB2 = 0x02,
    UNFREEZE = 0x1
} SpellFlagKey;

typedef enum : uint16_t
{
    kGdSpellLineFireBurst = 1,
    kGdSpellLineHealing = 2,
    kGdSpellLineDeath = 3,
    kGdSpellLineSlowness = 4,
    kGdSpellLinePoison = 5,
    kGdSpellLineInvulnerability = 6,
    kGdSpellLineCurePoison = 7,
    kGdSpellLineFreeze = 9,
    kGdSpellLineFog = 10,
    kGdSpellLineIlluminate = 11,
    kGdSpellLineFireShield = 12,
    kGdSpellLineFireBall = 13,
    kGdSpellLineIceBurst = 14,
    kGdSpellLineIceShield = 15,
    kGdSpellLineDecay = 16,
    kGdSpellLineDecayArea = 17,
    kGdSpellLinePain = 18,
    kGdSpellLineLifeTap = 19,
    kGdSpellLineSummonGoblin = 20,
    kGdSpellLineHypnotize = 21,
    kGdSpellLineIceShieldStun = 22,
    kGdSpellLinePestilence = 23,
    kGdSpellLineCureDisease = 24,
    kGdSpellLinePetrify = 25,
    kGdSpellLinePainArea = 28,
    kGdSpellLineSummonSkeleton = 29,
    kGdSpellLineRaiseDead = 30,
    kGdSpellLineSummonDemon = 31,
    kGdSpellLineDeathGrasp = 32,
    kGdSpellLineSummonChanneler = 33,
    kGdSpellLineInflexibility = 34,
    kGdSpellLineWeaken = 35,
    kGdSpellLineDarkBanishing = 36,
    kGdSpellLineSlownessArea = 37,
    kGdSpellLineInflexibilityArea = 38,
    kGdSpellLineWeakenArea = 39,
    kGdSpellLinePlagueArea = 40,
    kGdSpellLineRemediless = 41,
    kGdSpellLineDarkMight = 42,
    kGdSpellLineHealingArea = 43,
    kGdSpellLineSentinelHealing = 44,
    kGdSpellLineGreaterHealing = 45,
    kGdSpellLineCharmAnimal = 46,
    kGdSpellLineThornShield = 47,
    kGdSpellLineQuickness = 48,
    kGdSpellLineQuicknessArea = 49,
    kGdSpellLineFlexibility = 50,
    kGdSpellLineFlexibilityArea = 51,
    kGdSpellLineStrengthen = 52,
    kGdSpellLineStrengthenArea = 53,
    kGdSpellLineGuard = 54,
    kGdSpellLineRemoveCurse = 55,
    kGdSpellLineRegenerate = 56,
    kGdSpellLineHolyMight = 57,
    kGdSpellLineHallow = 58,
    kGdSpellLineFireShieldDamage = 60,
    kGdSpellLineThornShieldDamage = 61,
    kGdSpellLineForget = 62,
    kGdSpellLineSelfIllusion = 63,
    kGdSpellLineRetention = 64,
    kGdSpellLineBrilliance = 65,
    kGdSpellLineSacrificeMana = 66,
    kGdSpellLineManaTap = 67,
    kGdSpellLineManaDrain = 68,
    kGdSpellLineShock = 69,
    kGdSpellLineDisrupt = 70,
    kGdSpellLineFear = 71,
    kGdSpellLineConfuse = 72,
    kGdSpellLineRainOfFire = 73,
    kGdSpellLineBlizzard = 74,
    kGdSpellLineAcidCloud = 75,
    kGdSpellLineStoneRain = 76,
    kGdSpellLineWallOfRocks = 77,
    kGdSpellLineRingOfRocks = 78,
    kGdSpellLineAmok = 79,
    kGdSpellLineExtinct = 81,
    kGdSpellLineDetectMetal = 82,
    kGdSpellLineDetectMagic = 83,
    kGdSpellLineArrow = 84,
    kGdSpellLineBerserk = 85, // FAKE BERSERK
    kGdSpellLineInvisibility = 86,
    kGdSpellLineStone = 87,
    kGdSpellLineAuraWeakness = 88,
    kGdSpellLineAuraSuffocation = 89,
    kGdSpellLineSuicideDeath = 90,
    kGdSpellLineAuraLifeTap = 91,
    kGdSpellLineSummonSpectre = 92,
    kGdSpellLineFeignDeath = 93,
    kGdSpellLineAuraSlowFighting = 94,
    kGdSpellLineAuraInflexibility = 95,
    kGdSpellLineDispelWhiteAura = 96,
    kGdSpellLineAuraSlowWalking = 97,
    kGdSpellLineAuraInability = 98,
    kGdSpellLineSuffocation = 99,
    kGdSpellLineInability = 100,
    kGdSpellLineSlowFighting = 101,
    kGdSpellLineAuraStrength = 102,
    kGdSpellLineAuraHealing = 103,
    kGdSpellLineAuraEndurance = 104,
    kGdSpellLineSuicideHeal = 105,
    kGdSpellLineSummonWolf = 106,
    kGdSpellLineAuraRegeneration = 107,
    kGdSpellLineDominateAnimal = 108,
    kGdSpellLineSummonBear = 109,
    kGdSpellLineAuraFastFighting = 110,
    kGdSpellLineAuraFlexibility = 111,
    kGdSpellLineDispelBlackAura = 112,
    kGdSpellLineAuraFastWalking = 113,
    kGdSpellLineAuraLight = 114,
    kGdSpellLineAuraDexterity = 115,
    kGdSpellLineDexterity = 116,
    kGdSpellLineEndurance = 117,
    kGdSpellLineFastFighting = 118,
    kGdSpellLineDistract = 119,
    kGdSpellLineDominate = 120,
    kGdSpellLineObjectIllusion = 121,
    kGdSpellLineCharm = 122,
    kGdSpellLineBefriend = 123,
    kGdSpellLineDisenchant = 124,
    kGdSpellLineCharisma = 125,
    kGdSpellLineShockwave = 126,
    kGdSpellLineAuraHypnotization = 127,
    kGdSpellLineDemoralization = 128,
    kGdSpellLineAuraBrilliance = 129,
    kGdSpellLineEnlightenment = 130,
    kGdSpellLineAuraManaTap = 131,
    kGdSpellLineMeditation = 132,
    kGdSpellLineFireElemental = 133,
    kGdSpellLineWaveOfFire = 134,
    kGdSpellLineMeltResistance = 135,
    kGdSpellLineIceElemental = 136,
    kGdSpellLineWaveOfIce = 137,
    kGdSpellLineChillResistance = 138,
    kGdSpellLineRockBullet = 139,
    kGdSpellLineConservation = 140,
    kGdSpellLineEarthElemental = 141,
    kGdSpellLineWaveOfRocks = 142,
    kGdSpellLineArrowTower = 143,
    kGdSpellLineHealingTower = 144,
    kGdSpellLineIceburstTower = 145,
    kGdSpellLineLifeTapAura = 146,
    kGdSpellLineFireBallEffect = 147,
    kGdSpellLineAbilityWarCry = 148,
    kGdSpellLineAbilityBenefactions = 149,
    kGdSpellLineAbilityPatronize = 150,
    kGdSpellLineAbilityEndurance = 151,
    kGdSpellLineAbilityBerserk = 152,
    kGdSpellLineAbilityBlessing = 153,
    kGdSpellLineAbilityShelter = 154,
    kGdSpellLineAbilityDurability = 155,
    kGdSpellLineAbilityTrueShot = 156,
    kGdSpellLineAbilitySteelSkin = 157,
    kGdSpellLineAbilitySalvo = 158,
    kGdSpellLineFireBurstTower = 159,
    kGdSpellLineSpark = 160,
    kGdSpellLineHypnotizeTower = 161,
    kGdSpellLinePainTower = 162,
    kGdSpellLineStoneTower = 163,
    kGdSpellLineProtectionBlack = 164,
    kGdSpellLineDoNotTouchMe = 165,
    kGdSpellLineHealingAura = 166,
    kGdSpellLineHypnotizeTwo = 167,
    kGdSpellLineIceArrowEffect = 168,
    kGdSpellLineIceBlockEffect = 169,
    kGdSpellLineFireBlockEffect = 170,
    kGdSpellLineExtinctTower = 171,
    kGdSpellLineManaTapAura = 172,
    kGdSpellLineFireResistance = 173,
    kGdSpellLineEssenceBlack = 174,
    kGdSpellLineEssenceWhite = 175,
    kGdSpellLineEssenceElemental = 176,
    kGdSpellLineEssenceMental = 177,
    kGdSpellLineAlmightinessBlack = 178,
    kGdSpellLineAlmightinessWhite = 179,
    kGdSpellLineAlmightinessElemental = 180,
    kGdSpellLineAlmightinessMental = 181,
    kGdSpellLineAlmightinessElementalEffect = 182,
    kGdSpellLineEssenceElementalEffect = 183,
    kGdSpellLineAssistance = 184,
    kGdSpellLineHolyTouch = 185,
    kGdSpellLineRevenge = 186,
    kGdSpellLineRootsArea = 187,
    kGdSpellLineSummonTreeWraith = 188,
    kGdSpellLineRoots = 189,
    kGdSpellLineChainHallow = 190,
    kGdSpellLineReinforcement = 191,
    kGdSpellLineAuraEternity = 192,
    kGdSpellLineChainPain = 193,
    kGdSpellLineCannibalize = 194,
    kGdSpellLineTorture = 195,
    kGdSpellLineChainLifetap = 196,
    kGdSpellLineDominateUndead = 197,
    kGdSpellLineSummonBlade = 198,
    kGdSpellLineMutation = 199,
    kGdSpellLineDarknessArea = 200,
    kGdSpellLineChainMutation = 201,
    kGdSpellLineChainFireburst = 202,
    kGdSpellLineSummonFireGolem = 203,
    kGdSpellLineChainFireball = 204,
    kGdSpellLineChainIceburst = 205,
    kGdSpellLineSummonIceGolem = 206,
    kGdSpellLineFreezeArea = 207,
    kGdSpellLineChainRockBullet = 208,
    kGdSpellLineSummonEarthGolem = 209,
    kGdSpellLineFeetClay = 210,
    kGdSpellLineMirrorImage = 211,
    kGdSpellLineChainCharm = 212,
    kGdSpellLineVoodoo = 213,
    kGdSpellLineChainShock = 214,
    kGdSpellLineHypnotizeArea = 215,
    kGdSpellLineConfuseArea = 216,
    kGdSpellLineChainManatap = 217,
    kGdSpellLineManaShield = 218,
    kGdSpellLineShiftMana = 219,
    kGdSpellLineAbilityShiftLife = 220,
    kGdSpellLineAbilityRiposte = 221,
    kGdSpellLineAbilityCriticalHits = 222,
    kGdSpellLineAuraSiegeHuman = 223,
    kGdSpellLineAuraSiegeElf = 225,
    kGdSpellLineAuraSiegeOrc = 226,
    kGdSpellLineAuraSiegeTroll = 227,
    kGdSpellLineAuraSiegeDarkElf = 228,
    kGdSpellLineEternity = 229,
    kGdSpellLineHallowChained = 230,
    kGdSpellLineLifeTapChained = 231,
    kGdSpellLineManaTapChained = 232,
    kGdSpellLineMutationChained = 233,
    kGdSpellLineFireBurstChained = 234,
    kGdSpellLineIceBurstChained = 235,
    kGdSpellLineRockBulletChained = 236,
    kGdSpellLineCharmChained = 237,
    kGdSpellLineShockChained = 238,
    kGdSpellLineFireBallChained = 239,
    kGdSpellLinePainChained = 240,
    kGdSpellLineFakeSpellOneFigure = 241
} GdSpellLine;

typedef enum : uint16_t
{
    kGdSpellJobFireburst=1,
    kGdSpellJobHealing=2,
    kGdSpellJobDeath=3,
    kGdSpellJobPoison=4,
    kGdSpellJobCurePoison=5,
    kGdSpellJobInvulerability=6,
    kGdSpellJobUnknown1=7,
    kGdSpellJobIcestrike1=8,
    kGdSpellJobFog=9,
    kGdSpellJobStone=10,
    kGdSpellJobSlowness=11,
    kGdSpellJobFreeze=12,
    kGdSpellJobDecay=13,
    kGdSpellJobPain=14,
    kGdSpellJobIceShield=15,
    kGdSpellJobIlluminate=16,
    kGdSpellJobFireBall1=17,
    kGdSpellJobFireShield1=18,
    kGdSpellJobIceShield2=19,
    kGdSpellJobLifetap=20,
    kGdSpellJobDecay2=21,
    kGdSpellJobIceshield3=22,
    kGdSpellJobSummon=23,
    kGdSpellJobPetrify=24,
    kGdSpellJobPestilence=25,
    kGdSpellJobCureDisease=26,
    kGdSpellJobPainArea=27,
    kGdSpellJobDeathGrasp=28,
    kGdSpellJobInflexibility=29,
    kGdSpellJobDetectMagic=30,
    kGdSpellJobWeaken=31,
    kGdSpellJobDarkBanishing=32,
    kGdSpellJobSlownessArea=33,
    kGdSpellJobInflexibilityArea=34,
    kGdSpellJobWeakenArea=35,
    kGdSpellJobPlaugeArea=36,
    kGdSpellJobRemediless=37,
    kGdSpellJobHealingArea=38,
    kGdSpellJobSentinelHealing=39,
    kGdSpellJobQuickness=40,
    kGdSpellJobQuicknessArea=41,
    kGdSpellJobThornshield=42,
    kGdSpellJobFlexibility=43,
    kGdSpellJobFlexibilityArea=44,
    kGdSpellJobStrength=45,
    kGdSpellJobStrengthArea=46,
    kGdSpellJobGuard=47,
    kGdSpellJobRegenerate=48,
    kGdSpellJobHallow=49,
    kGdSpellJobFireshield2=50,
    kGdSpellJobThorns=51,
    kGdSpellJobRaiseDead=52,
    Job0x35=53,
    Job0x36=54,
    kGdSpellJobForget=55,
    kGdSpellJobRetention=56,
    kGdSpellJobBrilliance=57,
    kGdSpellJobSacrificeMana=58,
    kGdSpellJobManaTap=59,
    kGdSpellJobManaDrain=60,
    kGdSpellJobAmok=61,
    kGdSpellJobConfuse=62,
    kGdSpellJobDisrupt=63,
    kGdSpellJobAcidCloud=64,
    kGdSpellJobRainOfFire=65,
    kGdSpellJobShock=66,
    kGdSpellJobBlizzard=67,
    kGdSpellJobRainOfStone=68,
    kGdSpellJobCharmAnimal=69,
    kGdSpellJobInvisibility=70,
    kGdSpellJobExtinct=71,
    kGdSpellJobRemoveCurse=72,
    kGdSpellJobAura=73,
    kGdSpellJobSuffocation=74,
    kGdSpellJobSlowFighting=75,
    kGdSpellJobInability=76,
    kGdSpellJobSuicideDeath=77,
    kGdSpellJobEndurance=78,
    kGdSpellJobFastFighting=79,
    kGdSpellJobDexterity=80,
    kGdSpellJobSuicideHeal=81,
    kGdSpellJobDispelWhiteAura=82,
    kGdSpellJobDispelBlackAura=83,
    kGdSpellJobDominateAnimal=84,
    kGdSpellJobWave=85,
    kGdSpellJobRockBullet=86,
    kGdSpellJobMeltResistance=87,
    kGdSpellJobChillResistance=88,
    kGdSpellJobCharisma=89,
    kGdSpellJobEnlightement=90,
    kGdSpellJobMeditation=91,
    kGdSpellJobShockwave=92,
    kGdSpellJobBefriend=93,
    kGdSpellJobDominate=94,
    kGdSpellJobCharm=95,
    kGdSpellJobTowerArrow=96,
    kGdSpellJobHealingAura=97,
    kGdSpellJobIceStrike2=98,
    kGdSpellJobDistract=99,
    kGdSpellJobDetectMetal=100,
    kGdSpellJobConservation=101,
    kGdSpellJobLifeTapAura=102,
    kGdSpellJobFireball2=103,
    kGdSpellJobSelfIllusion=104,
    kGdSpellJobAbilityWarCry=105,
    kGdSpellJobAbilityBenefactions=106,
    kGdSpellJobAbilityPatronize=107,
    kGdSpellJobAbilityEndurance=108,
    kGdSpellJobAbilityBerserk=109,
    kGdSpellJobAbilityBoons=110,
    kGdSpellJobAbilityShelter=111,
    kGdSpellJobAbilityDurability=112,
    kGdSpellJobAbilityTrueShot=113,
    kGdSpellJobAbilitySteelskin=114,
    kGdSpellJobAbilitySalvo=115,
    kGdSpellJobSpark=116,
    kGdSpellJobDemoralization=117,
    kGdSpellJobHypnotize=118,
    kGdSpellJobTowerPain=119,
    kGdSpellJobTowerStone=120,
    kGdSpellJobCloakOfNor=121,
    kGdSpellJobFeignDeath=122,
    kGdSpellJobDominateBreak=123,
    kGdSpellJobDisenchant=124,
    Unknown2_0x7d=125,
    kGdSpellJobIce1=126,
    kGdSpellJobIce2=127,
    kGdSpellJobFireBullet=128,
    kGdSpellJobTowerExtinct=129,
    kGdSpellJobManaTapAura=130,
    kGdSpellJobFireResistance=131,
    kGdSpellJobEssenceBlack=132,
    kGdSpellJobAlmightinessBlack=133,
    kGdSpellJobEssenceWhite=134,
    kGdSpellJobAlmightinessWhite=135,
    kGdSpellJobEssenceElemental=136,
    kGdSpellJobAlmightinessElemental=137,
    kGdSpellJobEssenceMental=138,
    kGdSpellJobAlmightinessMental=139,
    kGdSpellJobEssenceElemental2=140,
    kGdSpellJobAlmightinessMental2=141,
    kGdSpellJobAssistance=142,
    kGdSpellJobHolyTouch=143,
    kGdSpellJobRootsArea=144,
    kGdSpellJobEternity=145,
    kGdSpellJobCannibalize=146,
    kGdSpellJobDominateUndead=147,
    kGdSpellJobDarknessArea=148,
    kGdSpellJobFreezeArea=149,
    kGdSpellJobShiftMana=150,
    kGdSpellJobRevenge=151,
    kGdSpellJobTorture=152,
    kGdSpellJobReinforcement=153,
    kGdSpellJobHypnotizeArea=154,
    kGdSpellJobFeetOfClay=155,
    kGdSpellJobConfuseArea=156,
    kGdSpellJobMutation=157,
    kGdSpellJobAbilityShiftLife=158,
    kGdSpellJobAbilityRiposte=159,
    kGdSpellJobAbilityCriticalHits=160,
    kGdSpellJobAbilityManashield=161,
    kGdSpellJobChain=162,
    kGdSpellJobRoots=163,
    kGdSpellJobMirage=164,
    kGdSpellJobFakeSpellOneFigure=165,
    kGdSpellJobFeedback=166,
    kGdSpellJobSiegeAura=167
} GdSpellJob;

typedef enum
{
    BUILDING_POSITION_X = 0x01,
    BUILDING_POSITION_Y = 0x02,
    WORKER_HOST_BUILDING_POS_X = 0x3,
    WORKER_HOST_BUILDING_POS_Y = 0x4,
    SPELL_TICK_COUNT_AUX = 0x05,
    EFFECT_EFFECT_INDEX = 0x06,
    EFFECT_SPELL_ID = 0x09,
    SPELL_STAT_MUL_MODIFIER = 0x0A,
    SPELL_CONSERVATION_SHIELD = 0x0B,
    SPELL_PESTILENCE_DAMAGE = 0x0E,
    WORKER_DELIVERY_BUILDING = 0x10,
    EFFECT_SPELL_INDEX = 0x11,
    SPELL_TICK_COUNT = 0x12,
    EFFECT_ENTITY_TYPE2 = 0x13,
    BUILDING_EFFECT_ID = 0x16,
    EFFECT_ENTITY_INDEX2 = 0x1A,
    EFFECT_SUBSPELL_ID = 0x1C,
    EFFECT_EFFECT_TYPE = 0x1D,
    EFFECT_PHYSICAL_DAMAGE = 0x1E,
    BUILDING_ANIM_LENGTH = 0x20,
    EFFECT_MANA_COST = 0x21,
    EFFECT_SPELL_LINE = 0x24,
    BUILDING_ANIM_START = 0x25,
    SPELL_DOUBLE_DAMAGE = 0x26,
    BUILDING_QUEUE_COUNT = 0x28,
    SPELL_STAT_MUL_MODIFIER2 = 0x27,
    SPELL_STAT_MUL_MODIFIER3 = 0x2B,
    SPELL_STAT_MUL_MODIFIER4 = 0x2C,
    EFFECT_ENTITY_INDEX3 = 0x2D,
    EFFECT_ENTITY_INDEX = 0x2F,
    EFFECT_ENTITY_TYPE = 0x30,
    EFFECT_ADD_SUBSPELL = 0x33,
} SpellDataKey;

typedef enum : uint16_t
{
    kGdEffectNone = 0,
    kGdEffectSpellCast = 1,
    kGdEffectSpellHitWorld = 2,
    kGdEffectSpellHitTarget = 3,
    kGdEffectSpellDOTHitTarget = 4,
    kGdEffectSpellMissTarget = 5,
    kGdEffectSpellResolve = 6,
    kGdEffectSummonWorker = 7,
    kGdEffectWorkerAppears = 8,
    kGdEffectSummonHero = 9,
    kGdEffectHeroAppears = 10,
    kGdEffectSpellTargetResisted = 11,
    kGdEffectSpellResolveSelf = 12,
    kGdEffectMeteorFall = 13,
    kGdEffectMeteorHit = 14,
    kGdEffectBlizzardFall = 15,
    kGdEffectBlizzardHit = 16,
    kGdEffectStoneFall = 17,
    kGdEffectStoneHit = 18,
    kGdEffectPetAppears = 19,
    kGdEffectTest = 20,
    kGdEffectMonumentClaimed = 21,
    kGdEffectMonumentWorking = 22,
    kGdEffectAuraResolve = 23,
    kGdEffectProjectile = 24,
    kGdEffectBuilding = 25,
    kGdEffectPlayerBind = 26,
    kGdEffectSummonMainChar = 27,
    kGdEffectMainCharAppears = 28,
    kGdEffectTitanProduction = 29,
    kGdEffectTitanAppears = 30,
    kGdEffectMentalTowerCast = 31,
    kGdEffectMentalTowerIdle = 32,
    kGdEffectMonumentBullet = 33,
    kGdEffectMonumentHitFigure = 34,
    kGdEffectSpellAssistanceHitFigure = 35,
    kGdEffectChainResolve = 36,
    kGdEffectSpellVoodooHitFigure = 37,
    kGdEffectSpellManaShieldHitFigure = 38,
    kGdEffectMax = 39
} CGdEffectType;

typedef enum : uint8_t
{
    kEquipModeUnknown0 = 0,
    kEquipModeFree = 1,
    kEquipModeBodyLocked = 2,
    kEquipModeAllLocked = 3,
} GtCreoEquipMode;

typedef enum : uint8_t
{
    kGtInvSlotNone = 0,
    kGtInvSlotEquipment = 1,
    kGtInvSlotEquipmentChar0 = 2,
    kGtInvSlotEquipmentChar1 = 3,
    kGtInvSlotEquipmentChar2 = 4,
    kGtInvSlotEquipmentChar3 = 5,
    kGtInvSlotEquipmentChar4 = 6,
    kGtInvSlotEquipmentChar5 = 7,
    kGtInvSlotSpell = 8,
    kGtInvSlotSpellBook = 9,
    kGtInvSlotSpellMemoryChar0 = 10,
    kGtInvSlotSpellMemoryChar1 = 11,
    kGtInvSlotSpellMemoryChar2 = 12,
    kGtInvSlotSpellMemoryChar3 = 13,
    kGtInvSlotSpellMemoryChar4 = 14,
    kGtInvSlotSpellMemoryChar5 = 15,
    kGtInvSlotCreo = 16,
    kGtInvSlotCreoHero = 17,
    kGtInvSlotCreoHuman = 18,
    kGtInvSlotCreoDwarf = 19,
    kGtInvSlotCreoElf = 20,
    kGtInvSlotCreoOrc = 21,
    kGtInvSlotCreoTroll = 22,
    kGtInvSlotCreoDarkElf = 23,
    kGtInvSlotMouse = 24,
    kGtInvSlotUnitBuildingPlan = 25,
    kGtInvSlotBuildingHuman = 26,
    kGtInvSlotBuildingElf = 27,
    kGtInvSlotBuildingDwarf = 28,
    kGtInvSlotBuildingOrc = 29,
    kGtInvSlotBuildingTroll = 30,
    kGtInvSlotBuildingDarkElf = 31,
    kGtInvSlotUnitHuman = 32,
    kGtInvSlotUnitElf = 33,
    kGtInvSlotUnitDwarf = 34,
    kGtInvSlotUnitOrc = 35,
    kGtInvSlotUnitTroll = 36,
    kGtInvSlotUnitDarkElf = 37,
    kGtInvSlotMisc = 38,
    kGtInvSlotMerchant = 39,
    kGtInvSlotMaxUsed = 40,
} GtInvSlot;

typedef enum : uint16_t
{
    kGtEquipSlotHead = 0,
    kGtEquipSlotRightHand = 1,
    kGtEquipSlotChest = 2,
    kGtEquipSlotLeftHand = 3,
    kGtEquipSlotRightRing = 4,
    kGtEquipSlotLegs = 5,
    kGtEquipSlotLeftRing = 6,
} GtEquipSlot;

typedef enum
{
    ARMOR,
    AGILITY,
    CHARISMA,
    DEXTERITY,
    HEALTH,
    INTELLIGENCE,
    MANA,
    STAMINA,
    STRENGTH,
    WISDOM,
    RESISTANCE_FIRE,
    RESISTANCE_ICE,
    RESISTANCE_MENTAL,
    RESISTANCE_BLACK,
    WALK_SPEED,
    FIGHT_SPEED,
    CAST_SPEED,
} StatisticDataKey;

typedef enum
{
    kGdJobDefault = 0,
    kGdJobNone = 0,
    kGdJobGroupNothing = 1,
    kGdJobNothing = 1,
    kGdJobStepAside = 2,
    kGdJobGroupWalk = 2,
    kGdJobOfferMe = 3,
    kGdJobShrineWorkerCheckDrop = 4,
    kGdJobCarpenterWork = 5,
    kGdJobWalkToBasePoint = 6,
    kGdJobCastPreResolve = 7,
    kGdJobWalkToAttackMonument = 8,
    kGdJobCattleBreederWalkToDeliverGood = 9,
    kGdJobWoodCutterStoopToDropLog = 10,
    kGdJobCattleBreederCheckDrop = 11,
    kGdJobWoodCutterCheckDrop = 12,
    kGdJobGotoBuildingForWork = 13,
    kGdJobStartWorkAtBuilding = 14,
    kGdJobCattleBreederWalkHome = 15,
    kGdJobCorpseCollectorWalkToCorpse = 16,
    kGdJobBuilderWalkToBuildPos = 17,
    kGdJobBuilderBuild = 18,
    kGdJobCorpseCollectorSearchForWork = 19,
    kGdJobStoneMinerCheckDrop = 20,
    kGdJobMinerCheckResource = 21,
    kGdJobFarmerWalkToDeliverGood = 22,
    kGdJobWoodCutterSearchTree = 23,
    kGdJobWoodCutterWalkToTree = 24,
    kGdJobWoodCutterCheckTree = 25,
    kGdJobWoodCutterCutTree = 26,
    kGdJobWoodCutterWalkHome = 27,
    kGdJobClubMakerSearchForWork = 28,
    kGdJobMinerWalkToWork = 29,
    kGdJobStoneMinerStoopToDropStone = 30,
    kGdJobCorpseCollectorCheckCorpse = 31,
    kGdJobStoneMinerSearchStone = 32,
    kGdJobStoneMinerWalkToStone = 33,
    kGdJobStoneMinerCheckStone = 34,
    kGdJobStoneMinerCrushStone = 35,
    kGdJobStoneMinerWalkHome = 36,
    kGdJobClubMakerWork = 37,
    kGdJobGoto = 38,
    kGdJobWalkToTarget = 39,
    kGdJobHitTarget = 40,
    kGdJobDie = 41,
    kGdJobWarriorNothing = 42,
    kGdJobCast = 43,
    kGdJobCarpenterSearchForWork = 44,
    kGdJobMinerWalkHome = 45,
    kGdJobMinerCheckDrop = 46,
    kGdJobSmelterSearchForWork = 47,
    kGdJobSmelterWork = 48,
    kGdJobMinerWalkToDeliverGood = 49,
    kGdJobCarrierCheckDrop = 50,
    kGdJobGathererSearchResource = 51,
    kGdJobShrineWorkerSearchForWork = 52,
    kGdJobShrineWorkerWalkToMana = 53,
    kGdJobShrineWorkerTakeMana = 54,
    kGdJobShrineWorkerWalkHome = 55,
    kGdJobFoodWorkerSearchForWork = 56,
    kGdJobFoodWorkerWork = 57,
    kGdJobGathererWalkToResource = 58,
    kGdJobGathererCheckResource = 59,
    kGdJobGathererWork = 60,
    kGdJobGathererWalkHome = 61,
    kGdJobPriestSearchForWork = 62,
    kGdJobPriestWork = 63,
    kGdJobFarmerCheckDrop = 64,
    kGdJobFarmerCheckHarvest = 65,
    kGdJobGathererWalkToDeliverGood = 66,
    kGdJobGathererCheckDrop = 67,
    kGdJobEnterBuilding = 68,
    kGdJobExitBuilding = 69,
    kGdJobHunterCheckTarget = 70,
    kGdJobHitTargetRange1 = 71,
    kGdJobStoneMinerWalkToDeliverGood = 72,
    kGdJobWalkToObject = 73,
    kGdJobHitTargetRange2 = 74,
    kGdJobForesterCheckPlant = 75,
    kGdJobForesterSearchForWork = 76,
    kGdJobForesterWalkToWork = 77,
    kGdJobForesterPlant = 78,
    kGdJobForesterWalkHome = 79,
    kGdJobCorpseCollectorWalkHome = 80,
    kGdJobMeleeAbility = 81,
    kGdJobFarmerWaitForWork = 82,
    kGdJobOrcRegenerate = 83,
    kGdJobFarmerWalkToSow = 84,
    kGdJobFarmerSow = 85,
    kGdJobFarmerWalkHomeSow = 86,
    kGdJobCorpseCollectorCutCorpse = 87,
    kGdJobCorpseCollectorWalkToDeliverGood = 88,
    kGdJobFarmerWalkToHarvest = 89,
    kGdJobFarmerHarvest = 90,
    kGdJobFarmerWalkHomeHarvest = 91,
    kGdJobCorpseCollectorCheckDrop = 92,
    kGdJobWoodCutterWalkToDeliverGood = 93,
    kGdJobShrineWorkerCheckMana = 94,
    kGdJobFisherSearchForWork = 95,
    kGdJobFisherWalkToWork = 96,
    kGdJobFisherCheckResource = 97,
    kGdJobFisherWork = 98,
    kGdJobFisherWalkHome = 99,
    kGdJobFisherWalkToDeliverGood = 100,
    kGdJobFisherCheckDrop = 101,
    kGdJobWalkToPortal = 102,
    kGdJobPreCast = 103,
    kGdJobBuilderSearchForWork = 104,
    kGdJobReleaseDelay = 105,
    kGdJobPetIdle = 106,
    kGdJobPetWalkToMaster = 107,
    kGdJobAnimalIdle = 108,
    kGdJobAnimalWalkToNewPlace = 109,
    kGdJobWalkToNPC = 110,
    kGdJobCriticalHit = 111,
    kGdJobMinerSearchResource = 112,
    kGdJobMinerWork = 113,
    kGdJobMinerStoopToDropGood = 114,
    kGdJobFeignDeath = 115,
    kGdJob116 = 116,
    kGdJob117 = 117,
    kGdJob118 = 118,
    kGdJobSmithSearchForWork = 119,
    kGdJobSmithWork = 120,
    kGdJobHunterCheckCorpse = 121,
    kGdJobHunterCutCorpse = 122,
    kGdJobHunterCheckDrop = 123,
    kGdJobCorpseRot = 124,
    kGdJobManualWalkToTarget = 125,
    kGdJobHunterSearchForWork = 126,
    kGdJobHunterWalkToTarget = 127,
    kGdJobHunterHitTarget = 128,
    kGdJobHunterWalkToCorpse = 129,
    kGdJob130 = 130,
    kGdJob131 = 131,
    kGdJobHunterWalkHome = 132,
    kGdJobHunterWalkToDeliverGood = 133,
    kGdJobCattleBreederSearchForWork = 134,
    kGdJobCattleBreederFeed = 135,
    kGdJob136 = 136,
    kGdJobCorpseRotWithLoot = 137,
    kGdJobCastResolve = 138,
    kGdJobWalkToMaster = 139,
    kGdJobCheckBattleSleep = 140,
    kGdJobWalkToAttackBuilding = 141,
    kGdJobWarTowerIdle = 142,
    kGdJobGotHit = 143,
    kGdJobWalkBack = 144,
    kGdJobStrafeLeft = 145,
    kGdJobStrafeRight = 146,
    kGdJobStoop = 147,
    kGdJobStandup = 148,
    kGdJobStrike = 149,
    kGdJobStab = 150,
    kGdJobPunch = 151,
} FigureJobs;


typedef enum : uint8_t
{
    TASK_WORKER = 2,
    TASK_WOODCUTTER = 3,
    TASK_QUARRY = 4,
    TASK_MINE = 5,
    TASK_FORGE = 6,
    TASK_CARPENTER = 7,
    TASK_HERO = 9,
    TASK_MAINCHAR = 10,
    TASK_NPC = 11,
    TASK_PET = 12,
    TASK_HUNTER = 13,
    TASK_HUNTING_LODGE = 14,
    TASK_CATTLE_BREEDER = 15,
    TASK_FISHER = 16,
    TASK_MERCHANT = 17,
    TASK_MASTER_WOODCUTTER = 18,
    TASK_SHRINE = 21,
    TASK_PRIEST = 22,
    TASK_SMELTER = 23,
    TASK_STOREKEEPER = 24,
    TASK_GATHERER = 25,
    TASK_FARMER = 26,
    TASK_FORESTER = 27,
    TASK_SCAVENGER =29,
    TASK_MACE_CARVER = 30,
    TASK_MASTER_FISHER = 32
} CGdFigureTask;

typedef enum
{
    UNDEAD = 0x1,
    RESESRVED_ONLY = 0x2,
    AGGROED = 0x4,
    IS_DEAD = 0x8,
    REDO = 0x10,
    F_CHECK_SPELLS_BEFORE_JOB = 0x20,
    F_CHECK_SPELLS_BEFORE_CHECK_BATTLE = 0x40,
    WALK_JOB_WAIT = 0x80,
    FREEZED = 0x100,
    HAS_LOOT = 0x200,
    HAS_DIALOG = 0x400,
    FEMALE = 0x800,
    GOT_AGGRO = 0x1000,
    RETREAT = 0x2000,
    NO_WAY_TO_TARGET = 0x4000,
    AURA_RUNNING = 0x8000,
    AI_BLOCKED = 0x10000,
    TOWER = 0x20000,
    IS_SWAPPING = 0x40000,
    CUR_ACTIVE_DIALOG = 0x80000,
    IS_IN_FIGHT = 0x100000,
    VIEW_MODE_1ST_3RD = 0x200000,
    IS_TALKING = 0x400000,
    IS_IMPORTANT_DIALOG = 0x800000,
    UNKILLABLE = 0x1000000,
    FOLLOW_MODE = 0x2000000,
    HIT_LEFT_HAND_NEXT = 0x4000000,
    FOREST_SPIRIT = 0x8000000,
    VIP = 0x10000000,
    ILLUSION = 0x20000000,
    SPAWN = 0x40000000,
    USED_FOR_REVENGE = 0x80000000
} GdFigureFlags;

typedef enum : uint16_t
{
    MANUAL_JOB_CHANGE = 1,
    SKIP_ONCE = 2,
    MANUAL_HIT_TARGET = 4,
    CORPSE_CANT_ROT = 8,
    START_WALK = 16,
    RUN_MODE = 32,
    WAR = 64,
    CHECK_BATTLE = 128,
    PATROL_MODE = 256,
    WAY_POINTS_READ_REVERSE = 512,
    SUPERIOR_PATHING = 1024,
    ROUND_HIT = 2048,
    DEATH_BLOW = 4096,
    START_WORK_AT_BUILDING_FORCE_JOB = 8192,
} CGdFigureJobFlags;


/* |-========== Mod Structures ==========-| */

typedef struct __attribute__((packed))
{
    char mod_id[64];
    char mod_version[24];
    char mod_description[128];
    char mod_author[128];
    char mod_errors[256];  //Large Buffer for all error reporting needs.
} SFMod;

typedef void (*log_function_ptr)(const char *format, ...);
typedef void (*log_debug_ptr)(DebugLevel level, const char *format, ...);
typedef struct __attribute__((packed))
{
    log_function_ptr logError;
    log_function_ptr logWarning;
    log_function_ptr logInfo;
    log_debug_ptr logDebug;
} SFLog;

typedef enum : uint16_t
{
    NONE = 0x0,
    SUMMON_SPELL = 0x1,
    DOMINATION_SPELL = 0x2,
    CHAIN_SPELL = 0x4,
    WHITE_AURA_SPELL = 0x8,
    BLACK_AURA_SPELL = 0x10,
    TARGET_ONHIT_SPELL = 0x20,
    COMBAT_ABILITY_SPELL = 0x40,
    AOE_SPELL = 0x80,
    SIEGE_AURA_SPELL = 0x100,
    AURA_SPELL = 0x200,
    STACKABLE_SPELL = 0x400,
    HEALING_SPELL = 0x800,
    SPELL_TAG_COUNT = 13
} SpellTag;

typedef enum : uint32_t
{
    HQ_BUILDING = 0x1,
    WOODCUTTER_BUILDING = 0x2,
    BREEDER_BUILDING = 0x4,
    QUARRY_BUILDING = 0x8,
    FOODSTORE_BUILDING = 0x10,
    HUNTER_BUILDING = 0x20,
    FISHER_BUILDING = 0x40,
    FARM_BUILDING = 0x80,
    MINER_BUILDING = 0x100,
    SMELTER_BUILDING = 0x200,
    SHRINE_BUILDING = 0x400,
    TEMPLE_BUILDING = 0x800,
    FORESTER_BUILDING = 0x1000,
    GATHERER_BUILDING = 0x2000,
    FORGE_BUILDING = 0x4000,
    MACE_CARVER_BUILDING = 0x8000,
    TOWER_BUILDING = 0x10000,
    MASTER_BUILDING = 0x20000,
    MOONSILVER_BUILDING = 0x40000,
    SAWMILL_BUILDING = 0x80000,
    SCAVENGER_BUILDING = 0x100000,
    STONEMASON_BUILDING = 0x200000,
    HABITABLE_BUILDING = 0x400000,
    HABITABLE_SINGLE_BUILDING = 0x800000
} BuildingTag;

typedef enum
{
    PHASE_0 = 0,
    PHASE_1,
    PHASE_2,
    PHASE_3,
    PHASE_4,
    PHASE_5,
    OnHitEnd,
    RANGED_SHOT   /* dispatched ONLY from the ranged branch of sf_onhit_hook AFTER
                   * the donor projectile is fully built; kept AFTER OnHitEnd so the
                   * phase loops (i < OnHitEnd: sf_onhit_hook.c:362, sf_phys_effect_hook.c:129)
                   * never walk it. Contract of the phase: handlers receive
                   * donor_effect_id in the damage slot; the return value is ignored.
                   * Damage-transform handlers (the class of the 8 existing PHASE_0..3
                   * onhit handlers) must NOT be registered here: such a handler gets
                   * donor_effect_id in the damage slot, its return value is ignored
                   * and its side effects still apply; replace+warning guards only
                   * per (line, phase) and do not catch this - registering foreign
                   * (damage-transform) handlers in RANGED_SHOT is prohibited. */
} OnHitPhase;

typedef enum
{
    PRE,
    DEFAULT,
    POST,
    COUNT
} SpellDamagePhase;

typedef struct __attribute__((packed))
{
    uint8_t toggle;  // toggle used to track if a button is enabled or not.
    uint32_t index;   // Used to hold the index of loaded mods for the showmod page
    CMnuLabel *title_label;  // Mod name and version
    CMnuLabel *author_label;  // "by <author>"
    CMnuLabel *desc_label;  // Description Label
    CMnuLabel *page_label;  // Page Index Label
    CMnuLabel *error_label;  // Error Info Label
    CMnuLabel *type_label;  // Mod Type tag (framework / core module), blank for external mods
} SFSF_ModlistStruct;


/* |-========== Global Structures ==========-| */

typedef struct __attribute__((packed))
{
    uint8_t id;
    uint8_t spec;
    uint8_t level;
} GdFigureAbility;

/**
 * @struct ushort_list_node
 * @brief Represents a node in a list of unsigned short values.
 *
 * Used for managing lists of short integer data related to game entities or actions.
 */
typedef struct __attribute__((packed))
{
    uint16_t *first;        /**< Pointer to the first element in the list. */
    uint16_t *data;         /**< Pointer to the data element within the list. */
    uint16_t *post_last;    /**< Pointer to the element following the last in the list. */
} ushort_list_node;

typedef struct __attribute__((packed))
{
    uint32_t *first;        /**< Pointer to the first element in the list. */
    uint32_t *data;         /**< Pointer to the data element within the list. */
    uint32_t *post_last;    /**< Pointer to the element following the last in the list. */
} uint_list_node;

typedef struct __attribute__((packed))
{
    uint16_t X;
    uint16_t Y;
} SF_Coord;

typedef struct __attribute__((packed))
{
    uint32_t R;
    uint32_t G;
} SF_RGColor;

typedef struct __attribute__((packed))
{
    uint8_t entity_type;  // 1 for figure, 2 for building, 3 for object
    uint16_t entity_index;
    SF_Coord position;
} SF_CGdTargetData;

typedef struct __attribute__((packed))
{
    wchar_t *raw_data;
    uint32_t str_length;
    uint32_t str_length_char;
    char *char_data;
} SF_String;

typedef struct __attribute__((packed))
{
    uint32_t partA;
    uint32_t partB;
} SF_Rectangle;


typedef struct __attribute__((packed))
{
    uint8_t font_data[0x1fa0];
} SF_Font;

typedef struct __attribute__((packed))
{
    SF_Font *smth_font[32];
    uint8_t unkn_data[0x8];
} SF_FontStruct;

typedef struct __attribute__((packed))
{
    uint32_t R;
    uint32_t G;
    uint32_t B;
} SF_Color;

/* |-========== AutoClass Start ==========-| */
// These classes are currently only partially understood, and are not fully annotated

typedef struct __attribute__((packed))
{
    uint32_t *ac69_ptr1;
    uint32_t *ac69_ptr2;
    uint32_t *ac69_ptr3;
    uint8_t unkn1;
    uint8_t unkn2;
    uint16_t figure_index;
} AutoClass69;

// This class is required for the RANDOM function, AutoClass14 also seems to hold some relevance to the game world as
// well
// This class is initialized in the GameInit function, so it is likely very important.
typedef struct __attribute__((packed))
{
    uint16_t unknown_field_0;
    uint16_t unknown_field_2;
    uint16_t unknown_field_4;
    uint8_t unknown1[6];
    uint32_t current_step;
    uint8_t unknown_field_10;
    uint8_t unknown2[3];
    uint32_t unknown_field_14;
    uint8_t unknown_field_18;
    uint8_t unknown_field_19;
} AutoClass14;

typedef struct __attribute__((packed))
{
    uint32_t global_player_id;
    uint8_t use;
    uint32_t good_amount[20];
    uint32_t good_remainder[20];
    uint32_t unknown[2];
    uint16_t avatar_figure_index;
    SF_String avatar_name;
    uint16_t hero_figure_index[5];
    SF_String hero_names[5];
    uint16_t unknown2;
    uint16_t civilian_count[6];
    uint16_t warrior_count[2];
    uint8_t unknown3[29];
    uint8_t alliance;
    uint8_t hq_updrade_level[2];
    ushort_list_node monument_list;
    void *building_list;
    uint32_t unknown5[7];
    uint32_t runepower_current;
    uint32_t runepower_max;
    uint16_t group;
    uint32_t unknown6;
    uint16_t unknown7;
    uint8_t swarm_size;
} GdPlayer;

typedef struct __attribute__((packed))
{
    void *UiDbProxy;
    SF_CGdMain *CGdMain;
    CGdControllerClient *CGdControllerClient;
    void *AC95;
    SF_CGdResource *CGdResource;
    SF_CGdBuilding *CGdBuilding;
    SF_CGdBuildingToolbox *CGdBuildingToolbox;
    SF_CGdPlayer *CGdPlayer;
    uint32_t ShowItemId;
} AutoClass101;

typedef struct __attribute__((packed))
{
    uint16_t id;
    uint16_t min_dmg;
    uint16_t max_dmg;
    uint16_t min_rng;
    uint16_t max_rng;
    uint16_t wpn_spd;
    uint16_t wpn_type;
    uint16_t wpn_mat;
} CGdResourceWeaponData;

struct __attribute__((packed)) SF_CGdPlayer
{
    AutoClass14 *opaqueClass;
    uint16_t max_used;
    GdPlayer players[200];
    ushort_list_node nodes[2000];
};

typedef struct __attribute__((packed))
{
    uint16_t uknwn1;
    uint16_t uknwn2;
    uint16_t uknwn3;
    uint8_t uknwn4;
} SF_world_unkn_1;

typedef struct __attribute__((packed))
{
    uint16_t world_cell_flags;
    uint16_t sector;
    uint8_t uknwn2;
    uint8_t tile_type;
} SF_world_unkn_2;

typedef struct __attribute__((packed))
{
    uint8_t uknwn1[10];
    uint8_t block_value;
    uint8_t uknwn2[3];
} SF_world_unkn_3;

typedef struct __attribute__((packed))
{
    SF_Rectangle rect;
    uint8_t unkn1;
} SF_world_unkn_4;

struct __attribute__((packed)) SF_CGdWorld
{
    SF_world_unkn_1 unknown1[10001];
    SF_String map_name;
    uint16_t map_size;
    uint8_t unknown2;
    SF_world_unkn_2 cells[1048576];
    uint16_t heightmap[1048576];
    uint16_t unknown3;
    uint8_t unknown4[131070];
    SF_world_unkn_4 unknown5[100];
    uint16_t change_count;
    SF_world_unkn_3 unknown6[255];
    uint8_t unknown7[63];
};


struct __attribute__((packed)) AutoClass46
{
    void *CGdAiMain;
    AutoClass14 *OpaqueClass;
    SF_CGdBuilding *CGdBuilding;
    SF_CGdBuildingToolbox *CGdBuildingToolBox;
    void *CGdDoubleLinkedList;
    SF_CGdEffect *CGdEffect;
    void *AutoClass30;
    SF_CGdFigure *CGdFigure;
    SF_CGdFigureJobs *CGdFigureJobs;
    SF_CGdFigureToolbox *CGdFigureToolBox;
    void *AutoClass36;
    void *CGdObject;
    void *CGdObjectToolBox;
    SF_CGdPlayer *CGdPlayer;
    SF_CGdResource *CGdResource;
    void *AutoClass22;
    SF_CGdWorld *CGdWorld;
    SF_CGdWorldToolBox *CGdWorldToolBox;
    void *CGdXDataList;
};

typedef struct  __attribute__((packed))
{
    uint16_t object_data_id;
    SF_Coord pos;
    uint16_t data_packet;
    uint16_t angle;
    uint8_t flags;
    uint16_t unknown[4];
} GdObject;

struct __attribute__((packed)) SF_CGdObject
{
    GdObject objects[16384];
    void *astruct40;
    uint32_t unknown[13];
};



typedef struct __attribute__((packed))
{
    void *CGdDecals;
    void *CGdBattleDevelopment;
    void *CGdAiMain;
    void *CGdAStar;
    AutoClass14 *OpaqueClass;
    SF_CGdBuilding *CGdBuilding;
    SF_CGdBuildingToolbox *CGdBuildingToolbox;
    void *CGdDoubleLinkedList;
    void *AutoClass38;
    SF_CGdEffect *CGdEffect;
    void *AutoClass30;
    SF_CGdFigure *CGdFigure;
    SF_CGdFigureJobs *CGdFigureJobs;
    SF_CGdFigureToolbox *CGdFigureToolbox;
    void *CGdFormation;
    void *AutoClass34;
    void *CGdInfluenceMap;
    void *AutoClass36;
    SF_CGdObject *CGdObject;
    void *CGdObjectToolBox;
    void *AutoClass44;
    SF_CGdPlayer *CGdPlayer;
    AutoClass46 *AutoClass46;
    void *AutClass47;
    SF_CGdResource *CGdResource;
    void *CGdSetup;
    SF_CGdSpell *CGdSpell;
    void *AutoClass48;
    void *CGdTile;
    void *AutoClass50;
    void *CGdVisibility;
    void *CGdLakes;
    void *CGdWeather;
    SF_CGdWorld *CGdWorld;
    SF_CGdWorldToolBox *SF_CGdWorldToolBox;
    void *CGdXDataList;
    uint8_t unknown_data[0x418];
} CGdMain_data;

struct __attribute__((packed)) SF_CGdMain
{
    void *vtable_ptr;
    CGdMain_data data;
};

/* Menu Structures */

typedef struct __attribute__((packed))
{
    uint32_t unkn;
    uint32_t param_1_callback;
    uint32_t param_2_callback;
    uint32_t param_3_callback;
    uint8_t data[0x114];
    uint32_t flags;
    uint32_t parent_ptr;
    uint8_t data2[0xdc];
} CMnuBase_data;

typedef struct __attribute__((packed))
{
    uint32_t vftable_ptr;
    CMnuBase_data data;
} CMnuBase;

typedef struct __attribute__((packed))
{
    uint32_t vftablePTR;
    uint8_t unknown_data2[0xcc];
} CUiOption;

/** Label-specific block behind CMnuBase+CMnuVisControl (absolute 0x2A8). */
typedef struct __attribute__((packed))
{
    uint8_t  unknown_0x000[0x1C];        /* unmapped gap */
    SF_Font *field7_0x1c;                /* font slot saved by the label constructor */
    uint8_t  unknown_0x020[0x1C];        /* unmapped gap */
    uint16_t label_state_flags;          /* label+0x2E4: bit 0x4 = word-wrap by label width */
    uint8_t  unknown_0x03E[0x2];         /* unmapped gap */
    uint8_t  field16_0x40[4];            /* start of the embedded text object */
    uint8_t  unknown_0x044[0x7C];        /* unmapped gap */
} CMnuLabel_data;

struct __attribute__((packed)) CMnuLabel
{
    uint32_t vftablePTR;
    CMnuBase_data CMnuBase_data;
    uint8_t CMnuVisControl_data[0x9C];
    CMnuLabel_data CMnuLabel_data;
};

typedef struct __attribute__((packed))
{
    uint32_t vtable_ptr;
    uint32_t param_ptr;
    uint32_t callback_func;
} CUtlCallback2;

typedef struct __attribute__((packed))
{
    uint8_t padding_start[0x13];
    uint32_t button_ptr;
    uint8_t padding_mid[0x95];        /* 0x17..0xAB */
    CMnuLabel *internal_labels[2];    /* 0xAC: caption labels created by the button init */
    uint8_t padding_end[0x7C];        /* 0xB4..0x12F */
} CMnuButton_data;

typedef struct __attribute__((packed))
{
    uint32_t vftablePTR;
    CMnuBase_data CMnuBase_data;
    uint8_t CMnuVisControl_data[0x9c];
    CMnuButton_data CMnuButton_data;
    uint8_t CMnuSmpButton_data[0x50];
} CMnuSmpButton;

typedef struct __attribute__((packed))
{
    uint32_t vftablePTR;
    CMnuBase_data CMnuBase_data;
    uint8_t CMnuVisControl_data[0x9C];
    uint8_t CMnuContainer_data[0x98];
} CMnuContainer;

typedef struct __attribute__((packed))
{
    uint8_t unkn1[0x8];
    uint8_t offset_0x8;
    uint8_t unkn2[0x3];
    uint32_t offset_0xc;
    uint32_t offset_0x10;
    uint8_t offset_0x14;
    uint8_t unkn3[0x3];
    uint32_t offset_0x18;
    uint32_t offset_0x1c;
    uint8_t unknown[0x44];
    SF_String unknown_string;
} data_CUiStartMenu;

typedef struct __attribute__((packed))
{
    uint32_t vftablePTR;
    uint8_t CMnuBase_data[0x208];
    uint8_t CMnuVisControl_data[0x9C];
    uint8_t CMnuContainer_data[0x98];
    data_CUiStartMenu CUiStartMenu_data;
} CUiStartMenu;

typedef struct __attribute__((packed))
{
    uint16_t actionType_id;
    uint16_t actionSubtype_id;
    uint8_t unknown_data[12];
    uint8_t unknown_flag;
    uint8_t padding_maybe;
    uint8_t unknown_config_param;
} SF_UIElement;

typedef struct __attribute__((packed))
{
    uint32_t unknown;
    uint8_t level;
    wchar_t name[40];
    uint32_t unknown_0x55;
    uint16_t unknown2[2];

    SF_Coord bind_pos;
    SF_Coord avatar_pos;

    uint16_t agility;
    uint16_t charisma;
    uint16_t dexterity;
    uint16_t intelligence;
    uint16_t stamina;
    uint16_t strength;
    uint16_t wisdom;

    uint16_t fire_res;
    uint16_t ice_res;
    uint16_t black_res;
    uint16_t mind_res;

    uint16_t walk_speed;
    uint16_t fight_speed;
    uint16_t cast_speed;

    GdFigureAbility abilities[10];
    uint16_t head;
    uint32_t copper;
    uint32_t silver;
    uint32_t gold;

    uint8_t unknown3[12];

    uint32_t xp;
    uint16_t skill_points_total;
    uint16_t stat_points_total;

    uint32_t unknown4;

    uint32_t is_female;

    uint8_t unknown5[9];
    uint16_t avatar_type;
} GdAvatarInternal;

typedef struct __attribute__((packed))
{
    GdAvatarInternal internal;
    uint32_t *begin;
    uint32_t *data;
    uint32_t *end;
} GdAvatarData;


typedef struct __attribute__((packed))
{
    GdAvatarInternal internal;
    uint16_t type;
    uint16_t unknown;
} GdAvatar;

typedef struct __attribute__((packed))
{
    uint16_t unknown1;
    uint8_t unknown2;
    uint8_t unknown3;
    void *unknown4;
    void *unknown5;
    uint8_t kit_index;
    uint8_t padding[3];
    GdAvatarData avatarData;
} AutoClass82;

typedef struct __attribute__((packed))
{
    AutoClass82 AC82;
    uint32_t unknown_0xf0;      /* = 1 in initFirstMap, both branches */
    uint32_t unknown_0xf4;      /* = 3 in initFirstMap, both branches */
    SF_String filename;
    SF_String template_name;
    uint32_t start_mode;        /* 0x118: 1 = tutorial, 2 = direct start */
    SF_String starter_kit_name;
    AutoClass82 AC82_1;       /* avatar snapshot (copied from AC82 in initFirstMap) */
    uint32_t unknown2;
    uint8_t kit_index;
    uint8_t padding[3];
    uint32_t is_tutorial;       /* 0x224: 1 = tutorial active, 0 = not active */
    uint32_t unknown3[2];
    uint32_t is_coop;
    uint32_t unknown4;
} SF_GameInfo;

typedef struct __attribute__((packed))
{
    void *CNetMain;
    uint32_t AutoClass72[8];
    uint32_t CGdEventIterator[8];
    void *unkn_ptr2;
    uint16_t current_player;
    uint8_t padding[0x19a];
} CGdControllerClientData;

struct __attribute__((packed)) CGdControllerClient
{
    void *vftable;
    uint32_t CGdControllerBaseData[0x220];
    CGdControllerClientData data;
};

typedef struct __attribute__((packed))
{
    uint8_t unkn[0xb8];
    uint32_t offset_b8;
    uint8_t unkn2[0x7024];
    SF_CGdMain *CGdMain;
    SF_CGdFigureToolbox *CGdFigureToolBox;
    SF_CGdResource *CGdResource;
    SF_CGdFigure *CGdFigure;
    uint8_t unkn3[0xc];
    CGdControllerClient *CGdControllerClient;
    void *UiDbProxy;
    void *AC95;
    void *AC101;
    uint32_t campaign_type;
    void *unkn4;
    void *CUiGame;
    void *CDrwGameView;
    uint8_t unkn5[0x2A4];
    uint32_t unknown_action_type;
    uint8_t unkn9[0x38];
    void *CUiMainDetailView;
    void *unkn_ptr1;
    void *unkn_ptr2;
    void *CUiBuilding;
    void *CUiBottom;
    void *CUiMonument;
    uint8_t unkn6[0xc];
    SF_GameInfo *game_info;
    void *AutoClass112;
    void *AutoClass113;
    uint8_t unkn7[0x1152];
    uint16_t offset_857e;
    uint8_t uknn8[0xda];
} CUiMain_data;

typedef struct __attribute__((packed))
{
    uint32_t CUiMain_cftable_ptr;
    CMnuBase_data CMnuBaseData;
    uint8_t CMnuVisControl_data[0x9C];
    uint8_t CMnuContainer_data[0x98];
    CUiMain_data CUiMain_data;
} SF_CUiMain;

typedef struct __attribute__((packed))
{
    uint8_t unkn[4];
    uint32_t offset_0x4;
    uint32_t offset_0x8;
    SF_String string1;
    SF_String string2;
    uint32_t offset_0x2c;
} SF_CUiVideoSequence_data;

typedef struct __attribute__((packed))
{
    uint32_t vtable_ptr;
    CMnuBase_data baseData;
    uint8_t CMnuVisControl_data[0x9C];
    uint8_t CMnuContainer_data[0x98];
    SF_CUiVideoSequence_data videoData;
} SF_CUiVideoSequence;

typedef struct __attribute__((packed))
{
    uint32_t vtable_ptr;
    CMnuBase_data baseData;
    uint8_t CMnuVisControl_data[0x9C];
    uint8_t CMnuContainer_data[0x98];
    uint8_t videoData[0xc];
} SF_CUiVideo;

typedef struct __attribute__((packed))
{
    uint8_t unknwn_data[0x78];
    CGdControllerClient *controllerClient;
    SF_CGdMain *CGdMain;
    uint8_t padding_net[0x0c];    /* 0x80..0x8B */
    void *CNetMain;               /* 0x8C: net client pointer; raw = data + 4 (vftable), i.e. +0x90 */
    uint32_t session_state;       /* 0x90: session state machine, 5 = paused; raw = +0x94 */
    uint8_t unknwn_data3[0x90];   /* 0x94..0x123 */
} CAppSession_data;

typedef struct __attribute__((packed))
{
    void *vtable_ptr;
    CAppSession_data data;
} CAppSession;


/** Screen-specific block behind CMnuBase+CMnuVisControl+CMnuContainer (absolute 0x340). */
typedef struct __attribute__((packed))
{
    uint8_t  unknown_0x000[0x428];        /* unmapped gap */
    float    design_width;                /* vfunction12 scale divisor, 800.0f at runtime; label rects use the separate 1024-unit UI space */
    uint8_t  unknown_0x42C[0x4C8 - 0x42C]; /* unmapped gap */
} CMnuScreen_data;

typedef struct __attribute__((packed))
{
    uint32_t vftable_ptr;
    CMnuBase_data CMnuBase_data;
    uint8_t CMnuVisControl_data[0x9c];
    uint8_t CMnuContainer_data[0x98];
    CMnuScreen_data CMnuScreen_data;
} CMnuScreen;

typedef struct __attribute__((packed))
{
    void *Unknown0;
    void *Unknown1;
    void *Unknown2;
    uint32_t Callback0[3];
    uint32_t Callback2[3];
    void *intro_video_ptr;    /**< Current campaign intro video (CUiVideo*):
                                   written by PlayCampaignIntroVideo and the SFSF
                                   custom intro helper, read and cleared by
                                   OnIntroVideoFinished. Raw 0x28 (data+0x24). */
    SF_CUiVideoSequence *CUiVideoSequence_ptr;
    SF_CUiVideo *CUiVideo_ptr;
    void *CMnuMain;
    void *Unknown4;
    CAppSession *CAppSession;
    void *Unknown5;
    void *Unknown6;
    void *CNetMain;
    void *UiDbProxy;
    SF_CUiMain *CUiMain;
    void *Unknown7;
    CMnuContainer *some_container;
    void *CUiMenuPreload;
    void *Unknown8;
    void *Unknown9;
    void *Unknown10;
    CMnuScreen *splash_screen;
    void *Unknown11;
    void *Unknown12;
    void *AC95;
    void *AC101;
    void *ScrConsole;
    void *Unknown13;
    CMnuContainer *loadFileContainer;
    void *Unknown14;
    void *VideoSecData;
    void *Unknown15;
    CMnuLabel *progress_label;
    uint32_t unknown_0x98;
    SF_String unknown_string_0x9c;
    SF_String pregrame_dotmap_string;
    void *unknown_0xbc;
    uint32_t unknown_datablock[3];
    CMnuContainer *someContainer_0xcc;
    void *some_building_0xd0;
    SF_String *some_string_0xd4;
    uint8_t more_data2[0x80];
    uint32_t pregame_load_result;
    uint32_t unknown_0x15c;
    SF_String some_string_0x160;
    SF_String someString_0x170;
    uint8_t AC77[0xdc];
    SF_GameInfo game_info;
    void *Unknown16;
    uint32_t campaign_type;
    void *Unknown17;
    void *Unknown18;
    SF_Coord bind_position;
    uint8_t more_data3[0x1E4];
} CAppMenu_data;

typedef struct __attribute__((packed))
{
    uint32_t vftable_ptr;
    CAppMenu_data CAppMenu_data;
} CAppMenu;

typedef struct __attribute__((packed))
{
    CAppMenu *CAppMenu;
    CAppSession *CAppSession;
    void *CAppSound;
    void *CNetMain;
    void *unknownBitSet;
    void *unknown;
    void *CUtlLua;
    void *unknown2;
    void *unknown3;
    void *unknown4;
} CAppMain_data;

typedef struct __attribute__((packed))
{
    uint32_t vftable_ptr;
    CAppMain_data CAppMain_data;
} CAppMain;

typedef struct __attribute__((packed))
{
    uint8_t lua_data[0x1c]; //is struct itself
    SF_String name_maybe;
} CUtlConfigFile;

typedef struct __attribute__((packed))
{
    uint8_t unknown_datablock[0x6c];
    CMnuContainer *some_container_label;
    void *some_unknown_pointer;
    SF_CGdMain *CGdMain;
    SF_GameInfo *game_info;
    CAppMenu *SF_CAppMenu;
    uint32_t offset_0x80;
    uint32_t campaign_type;
    uint32_t offset_0x88;
    uint32_t offset_0x8c;
    uint32_t offset_0x90;
    SF_String offset_0x94;
    SF_String offset_0xa4;
    uint16_t field69_0xb4;
    uint8_t premade_kit_index; /* Created by retype action */
    uint8_t unknown_datablock_2[0x5];
    SF_String offset_0xbc;
    uint8_t unknown_datablock_3[0xbc];
    uint8_t skip_tutorial; /* Created by retype action */
    uint8_t unknown_datablock_4[0xb];
    CMnuContainer *new_character_container_maybe;
    CMnuContainer *base_campaign_new_character_container;
    uint8_t unknown_datablock_5[0x1c];
    void *some_button;
    CMnuLabel *some_label;
    CMnuBase *unkn_control;
    CMnuContainer *some_container7;
    void *vis_control5;
    CMnuBase *unkn_control2;
    CMnuLabel *vis_control;
    void *some_button2;
    uint8_t unknown_datablock_6[0xc];
    GdAvatarData Avatar_data;
    void *vis_control2;
    void *vis_control3;
    void *ext_button;
    void *smp_ext_button;
    void *smp_ext_button2;
    void *smp_ext_button3;
    void *vis_control4;
    CMnuContainer *campaign_level_load_container_maybe;
    uint8_t unknown_datablock_7[0x24];
    CMnuContainer *base_campaign_predefined_character_selection;
    uint8_t unknown_datablock_8[0x38];
    CMnuLabel *field408_0x344;
    uint8_t unknown_datablock_9[0X58];
    CMnuLabel *some_label_2;
    uint8_t unknown_datablock_a[0x18];
    uint8_t primary_skill; /* Created by retype action */
    uint8_t subskill; /* Created by retype action */
    uint8_t unknown_datablock_b[0xe];
    CMnuContainer *base_campaign_predefined_character_base_container;
    uint8_t unknown_datablock_c[0x94];
    void *smp_ext_button4;
    void *smp_button_sotp;
    uint8_t unknown_datablock_d[0x4];
    SF_String *offset_0x470;
    SF_String *offset_0x474;
    uint8_t unknown_datablock_e[0x30];
    CMnuContainer *some_container6;
    void *some_scrollbar;
    uint8_t unknown_datablock_f[0x14];
    CMnuLabel *field713_0x4c4;
    uint32_t field714_0x4c8;
    uint32_t field715_0x4cc;
} CUiMenuPreLoad_data;

typedef struct  __attribute__((packed))  /* class CUiMenuPreLoad : CMnuContainer */
{
    uint32_t vftable_ptr;
    CMnuBase_data CMnuBase_data;
    uint8_t CMnuVisControl_data[0x9c];
    uint8_t CMnuContainer_data[0x98];
    CUiMenuPreLoad_data CUiMenuPreLoad_data;
}  CUiMenuPreLoad;


/* |-========== Internal Functions ==========-| */
// These functions are used in SFSF internally, and WILL be moved.

typedef void (__thiscall *console_print_ptr)(uint32_t, const char *);
typedef uint16_t (__thiscall *get_spell_spell_line_ptr)(SF_CGdResource *, uint16_t);
typedef uint32_t (__thiscall *figure_toolbox_get_unkn_ptr)(void *, uint16_t);
typedef void (__thiscall *figure_toolbox_add_spell_ptr)(SF_CGdFigureToolbox *, uint16_t,
                                                        uint16_t);
typedef bool (__thiscall *figure_toolbox_is_targetable_ptr)(
    SF_CGdFigureToolbox *CGdFigureToolbox, uint16_t figure_index);
typedef uint32_t (__thiscall *FUN_0069eaf0_ptr)(void *ac69, void *ac69_2,
                                                void *ac69_3, void *ac69_4);
typedef void (*fidfree_ptr)(uint32_t *memory_ptr);
typedef void (__thiscall *menu_label_ptr)(CMnuLabel *_this);
typedef void (__thiscall *menu_label_set_string_ptr)(CMnuLabel *_this,
                                                     SF_String *string);
typedef void (__thiscall *initialize_menu_container_ptr)(CMnuContainer *_this);
typedef SF_String *(__thiscall *construct_default_sf_string_ptr)(
    SF_String *_this);

typedef void (__thiscall *construct_start_menu_ptr)(CUiStartMenu *_this,
                                                    uint32_t p1);

typedef void (__thiscall *mnu_label_init_data_ptr)(void *_this, float xpos,
                                                   float ypos, float width,
                                                   float height,
                                                   SF_String *string);
typedef void (__thiscall *message_box_ptr)(uint32_t CAppMenu,
                                           uint16_t description_id,
                                           SF_String *string_ptr,
                                           uint16_t hasOffset);

typedef void (__thiscall *menu_label_constructor_ptr)(CMnuLabel *_this);
typedef void (__thiscall *set_label_flags_ptr)(CMnuLabel *_this,
                                               uint32_t flags);

typedef void (__fastcall *original_menu_func_ptr)(CAppMenu *_this);

/**
 * new_operator_ptr - Engine global operator new (__cdecl).
 * @param size_bytes: Allocation size in bytes.
 * Return: Pointer to the allocated memory, 0 on failure.
 */
typedef void *(__cdecl *new_operator_ptr)(uint32_t size_bytes);
typedef void (__thiscall *container_add_control_ptr)(CMnuContainer *_this,
                                                     CMnuBase *CMnubase,
                                                     char c1, char c2,
                                                     uint32_t p4);
typedef void (__thiscall *menu_label_set_data_ptr)(CMnuLabel *_this,
                                                   uint32_t color_red,
                                                   uint32_t color_green,
                                                   uint32_t color_blue,
                                                   uint8_t unknchar);
typedef void (__thiscall *get_sf_color_ptr)(SF_String *_this,
                                            uint32_t color_id);
typedef SF_FontStruct *(*get_smth_fonts_ptr)(void);
typedef SF_Font *(__thiscall *get_font_ptr)(SF_FontStruct *_this,
                                            uint32_t font_id);
typedef void (__thiscall *menu_label_set_font_ptr)(void *_this, SF_Font *font);
typedef CUiOption *(__thiscall *create_option_ptr)(CUiOption *_this);

// SF Menu / GUI Hooks for Auras
typedef void (__thiscall *autoclass113_fun_00a27530_ptr)(
    void *_this_autoclass113);
typedef uint32_t *(__thiscall *fun_0086dd60_ptr)(void *_this, uint8_t p1,
                                                 uint32_t p2);
typedef void (__thiscall *autoclass113_fun_00a278c0_ptr)(
    void *_this_autoclass113, uint32_t p1);

// Weird __cdecl class here, blind passthrough and hope it works.
typedef uint16_t (__cdecl *fun_00a2a1d0_ptr)(void *some_ptr, void *some_ptr_2);

/**
 * fun_00a49b10_ptr - Rebuilds or clears the spell button slots of the
 * selected figure on the controller client.
 * @param rebuild_buttons: Non-zero rebuilds the slots from the selected
 *        figure's spell list (cast_type1==1 and ==2 groups, 4 slots each);
 *        zero clears/hides them.
 */
typedef void (__thiscall *fun_00a49b10_ptr)(CGdControllerClient *_this,
                                            uint8_t rebuild_buttons);

/**
 * fun_00a28d60_ptr - Reads one element of a uint32 vector wrapper.
 * @param out_value: Receives the element value.
 * @param element_index: Index of the element to read.
 * Return: out_value, for call chaining.
 */
typedef uint32_t *(__thiscall *fun_00a28d60_ptr)(void *_this, void *out_value,
                                                 uint32_t element_index);
/**
 * fun_009a4020_ptr - Switches the building panel to a page.
 * @param page_index: Index of the building panel page to display.
 */
typedef void (__thiscall *fun_009a4020_ptr)(void *_this, uint32_t page_index);

typedef void (__thiscall *vfun164_ptr)(void *CMnuContainer);
/**
 * vfun163_ptr - Shows a container (CMnuContainer::Show).
 * @param refresh_mode: Selects the post-show refresh path (non-zero and
 *        zero take different vtable refresh calls).
 */
typedef void (__thiscall *vfun163_ptr)(void *CMnuContainer,
                                       uint8_t refresh_mode);
typedef void *(__thiscall *vfun41_ptr)(void *CMnuContainer);

/**
 * fun_006a0140_ptr - Handles a UI action with a target descriptor
 * (framework calls it for action ids 10000-10002).
 * @param action_value: Opaque value derived from the clicked action's
 *        data list; exact meaning not established.
 * @param target_data: Target descriptor (SF_CGdTargetData) built by the
 *        caller; the framework zeroes its position.
 * @param action_flag_1: Opaque flag; framework passes 0.
 * @param action_flag_2: Opaque flag; framework passes 0.
 * Return: Status value (caller ignores it; meaning not established).
 */
typedef uint32_t (__thiscall *fun_006a0140_ptr)(void *_this,
                                                uint16_t action_value,
                                                SF_CGdTargetData *target_data,
                                                uint8_t action_flag_1,
                                                uint8_t action_flag_2);
/**
 * fun_009a2790_ptr - Passes a uint32 vector range to the engine.
 * @param first_element: First element pointer of the vector.
 * @param element_count: Number of elements ((post_last - first) / 4).
 */
typedef void (__thiscall *fun_009a2790_ptr)(void *_this, void *first_element,
                                            uint32_t element_count);
typedef uint32_t (__thiscall *fun_0069f8d0_ptr)(void *_this, uint32_t p1);
/**
 * fun_0069fb90_ptr - Dispatches a spell cast attempt for a figure with a
 * target descriptor (SF_CGdTargetData).
 * @param targeting_flag: SF_UIElement.unknown_flag byte passed through
 *        (opaque targeting byte).
 * @param config_param: SF_UIElement.unknown_config_param passed through
 *        (opaque config byte).
 * @param mainchar_flag: Non-zero only on the main-character path
 *        (computed from CUiMain state); exact meaning not established.
 * @param mode_flag: Framework passes 0 from the action-activation path
 *        and 1 from the cast-confirm path; exact meaning not established.
 * Return: Status value (caller ignores it; meaning not established).
 */
typedef uint32_t (__thiscall *fun_0069fb90_ptr)(void *_this, uint16_t figure_id,
                                                uint8_t targeting_flag,
                                                uint16_t config_param,
                                                SF_CGdTargetData *data,
                                                uint32_t mainchar_flag,
                                                uint32_t mode_flag);
typedef bool (__thiscall *getSpellLineIsTargetSelf_ptr)(void *_this,
                                                        uint16_t spell_line_id);
typedef void *(__thiscall *fun_009a0750_ptr)(void *_this);
/**
 * fun_009de190_ptr - Vector copy-assign: copies all elements of the source
 * into this vector, reallocating if needed.
 * @param source_vector: Vector whose elements are copied into this.
 * Return: this.
 */
typedef void *(__thiscall *fun_009de190_ptr)(void *_this, void *source_vector);
/**
 * fun_0099f610_ptr - Hands a pending spell cast to the CUiGame cast tool.
 * @param spell_line_id: Spell line / action type id (SF_UIElement.actionType_id).
 * @param spell_sub_id: Subordinate action id (SF_UIElement.actionSubtype_id).
 * @param targeting_flag: SF_UIElement.unknown_flag, opaque targeting byte.
 * @param config_param: SF_UIElement.unknown_config_param, opaque config word.
 */
typedef void (__thiscall *fun_0099f610_ptr)(void *_this,
                                            uint16_t spell_line_id,
                                            uint16_t spell_sub_id,
                                            uint8_t targeting_flag,
                                            uint16_t config_param);
/**
 * fun_009cd1f0_ptr - Sets the pressed state of the active CUiBottom action
 * button.
 * @param pressed_flag: Non-zero presses the button (and releases sibling
 *        buttons), zero releases it.
 */
typedef void (__thiscall *fun_009cd1f0_ptr)(void *SF_CUiBottom,
                                            uint8_t pressed_flag);
/**
 * fun_009a1fd0_ptr - Selects the CUiGame spell cast tool.
 * @param cast_tool_id: Tool id (2, 3, 4 map to dedicated tools, any other
 *        value selects the default tool); stored and reported to the
 *        game callback.
 */
typedef void (__thiscall *fun_009a1fd0_ptr)(void *SF_CUiGame,
                                            uint32_t cast_tool_id);
/**
 * canCastSpell_ptr - Checks whether a figure can cast a spell (engine
 * CGdFigureToolBox::CanCastSpell).
 * @param target_type: Target entity type: 1 = figure target (uses
 *        target_id), 4..5 = position target (uses target_pos_packed).
 * @param target_pos_packed: Target coordinates as a packed SF_Coord passed
 *        by value; used when target_type is 4..5.
 * @param check_range_vis: Non-zero enforces spell min/max range and line
 *        of sight; zero skips both checks.
 * @param ignore_alignment: Zero validates the target against the spell
 *        cast type (hostile/friendly/neutral); non-zero only refuses
 *        UNKILLABLE targets.
 * @param silent_fail: Non-zero suppresses the "cannot cast" notification
 *        event for hero/main-char casters.
 * Return: Non-zero when casting is allowed.
 */
typedef uint32_t (__thiscall *canCastSpell_ptr)(SF_CGdFigureToolbox *_this,
                                                uint16_t figure_id,
                                                uint16_t spell_id,
                                                uint32_t target_id,
                                                uint8_t target_type,
                                                SF_Coord target_pos_packed,
                                                uint32_t check_range_vis,
                                                uint32_t ignore_alignment,
                                                uint32_t silent_fail);
/**
 * fun_00910de0_ptr - Forwards an event to the CMnuScreen stored callback.
 * @param event_param: Opaque parameter forwarded as the 3rd callback argument.
 * @param event_id: Event/message id; must be non-zero for the callback to
 *        run, forwarded as the 4th argument (framework uses 0x140).
 */
typedef void (__thiscall *fun_00910de0_ptr)(void *_this, void *event_param,
                                            uint32_t event_id);

typedef uint32_t (__thiscall *cuiVideoSequence_constructor_ptr)(
    SF_CUiVideo *_this, SF_String *p1);
typedef void (__thiscall *CMnuScreen_attach_control_ptr)(void *_CMnuScreen_ptr,
                                                         CMnuBase *base,
                                                         char flag);

extern void attachVideo(CAppMenu *CAppMenu_ptr,  CMnuContainer *parent,
                        char *video_loc_and_name_charsC);
extern CMnuLabel *__thiscall attach_new_meshed_label(CMnuLabel *label_ptr,
                                                     CMnuContainer *parent,
                                                     char *mesh_name,
                                                     char *label_text,
                                                     uint8_t font_index,
                                                     uint16_t x_pos,
                                                     uint16_t y_pos,
                                                     uint16_t width,
                                                     uint16_t height);
extern CMnuLabel *__thiscall attach_new_label(CMnuLabel *label_ptr,
                                              CMnuContainer *parent,
                                              char *label_text,
                                              uint8_t font_index,
                                              uint16_t x_pos, uint16_t y_pos,
                                              uint16_t width, uint16_t height);
extern CMnuSmpButton *__thiscall attach_new_button(CMnuContainer *parent,
                                                   char *button_mesh_default,
                                                   char *button_mesh_pressed,
                                                   char *button_mesh_highlight,
                                                   char *button_mesh_disabled,
                                                   char *label_char, uint8_t font_index,
                                                   uint16_t x_pos, uint16_t y_pos,
                                                   uint16_t width, uint16_t height,
                                                   int button_index,
                                                   uint32_t callback_function_pointer);

extern SFSF_ModlistStruct mod_struct;

/**
 * @brief Declares a function with the specified return type, name, and arguments.
 *
 * This macro is used to define functions that we use for hooking into the game and to expose these to the API.
 * we use it to cut down on boilerplate code typedefs and structures.
 *
 * @param return_type The return type of the function.
 * @param function_name The name of the function.
 * @param ... The function parameters and types.
 */
 #define DECLARE_FUNCTION(type, name, ...) \
         typedef type (__thiscall *name ## _ptr)(__VA_ARGS__);
