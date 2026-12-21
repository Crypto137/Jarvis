#pragma once

namespace Gazillion
{

enum GlobalTuningVar
{
    eGTV_VendorBuyPrice,
    eGTV_VendorSellPrice,
    eGTV_VendorXPGain,
    eGTV_PVPEnabled,
    eGTV_XPGain,
    eGTV_LootDropRate,
    eGTV_LootSpecialDropRate,
    eGTV_LootRarity,
    eGTV_PartyXPBonusPct,
    eGTV_PlayerTradeEnabled,
    eGTV_CosmicPrestigeXPPct,
    eGTV_LootVaporizationEnabled,
    eGTV_XPBuffDisplay,
    eGTV_SIFBuffDisplay,
    eGTV_RIFBuffDisplay,
    eGTV_OmegaXPPct,
    eGTV_RespectLevelForGlobalXP,
    eGTV_RespectLevelForGlobalRIF,
    eGTV_RespectLevelForGlobalSIF,
    eGTV_RespectLevelForOmegaXP,
    eGTV_RespectLevelForAvatarXP,
    eGTV_RespectLevelForRegionXP,
    eGTV_ServerBonusUnlockLevelOverride,
    eGTV_BoostTimersRunning,
#if GAME_VERSION >= 52
    eGTV_InfinityXPPct,
    eGTV_RespectLevelForInfinityXP,
    eGTV_SuperVerboseMetricsEnabled,
    eGTV_HighVolumeMetricsEnabled,
    eGTV_MediumVolumeMetricsEnabled,
    eGTV_LowVolumeMetricsEnabled,
#endif
#if GAME_VERSION >= 53
    eGTV_LootSourceByRankEnabled,
#endif
    eGTV_NumGlobalTuningVars,
};

enum AreaTuningVar
{
    eATV_AreaMobSpawnHeat,
    eATV_AreaMobSpawnHeatReturn,
    eATV_NumAreaTuningVars,
};

enum WorldEntityTuningVar
{
    eWETV_MobPowerDamage,
    eWETV_MobHealth,
    eWETV_MobXP,
    eWETV_MobDropRate,
    eWETV_MobSpecialDropRate,
    eWETV_Enabled,
    eWETV_MobDropRarity,
    eWETV_VendorEnabled,
    eWETV_Unused1,
    eWETV_EternitySplinterPrice,
    eWETV_LootGroupNum,
    eWETV_LootNoDropPercent,
    eWETV_Visible,
    eWETV_NumWorldEntityTuningVars,
};

enum AvatarEntityTuningVar
{
    eAETV_BonusXPPct,
    eAETV_XPBuffDisplay,
    eAETV_EternitySplinterPrice,
    eAETV_Enabled,
#if GAME_VERSION >= 53
    eAETV_OmegaPrestigeEnabled,
#endif
    eAETV_NumAvatarEntityTuningVars,
};

enum PopObjTuningVar
{
    ePOTV_PopulationObjectWeight,
    ePOTV_NumPopulationObjectTuningVars,
};

enum PowerTuningVar
{
    ePTV_PowerCost,
    ePTV_PowerDamagePVE,
    ePTV_PowerDamagePVP,
    ePTV_PowerEnabled,
    ePTV_NumPowerTuningVars,
};

enum RegionTuningVar
{
    eRTV_PlayerLimit,
    eRTV_Enabled,
    eRT_BonusXPPct,
    eRT_XPBuffDisplay,
#if GAME_VERSION >= 52
    eRT_BonusItemFindMultiplier,
#endif
#if GAME_VERSION >= 53
    eRTV_ClientMapOverride,
#endif
    eRTV_NumRegionTuningVars,
};

enum LootTableTuningVar
{
    eLTTV_Enabled,
    eLTTV_Weight,
    eLTTV_Rolls,
    eLTTV_NoDropPercent,
    eLTTV_GroupNum,
    eLTTV_NumLootTableTuningVars,
};

enum MissionTuningVar
{
    eMTV_Enabled,
    eMTV_EventInstance,
    eMTV_NumMissionTuningVars,
};

enum ConditionTuningVar
{
    eCTV_Enabled,
    eCTV_NumConditionTuningVars,
};

enum PublicEventTuningVar
{
    ePETV_Enabled,
    ePETV_EventInstance,
    ePETV_NumPublicEventTuningVars,
};

#if GAME_VERSION >= 52
enum MetricsFrequencyTuningVar
{
    eMFTV_SampleRate,
    eMFTV_NumMetricsFrequencyTuningVars,
};
#endif

#if GAME_VERSION >= 53
enum DifficultyTuningTuningVar
{
    eDTTV_DamageMobToPlayerDCL,
    eDTTV_DamagePlayerToMobDCL,
    eDTTV_PctXPMultiplier,
    eDTTV_NumDifficultyTuningTuningVars,
};
#endif

struct LeaderboardReport
{
};

}  // namespace Gazillion
