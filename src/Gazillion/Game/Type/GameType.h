#pragma once

#include <cstdint>

namespace Gazillion
{

// Static data ids
using PrototypeDataRef = uint64_t;
using PrototypeGuid = uint64_t;

constexpr PrototypeDataRef g_PrototypeDataRefInvalid = 0;
constexpr PrototypeGuid g_PrototypeGuidInvalid = 0;

// Runtime ids
using GameId = uint64_t;
using RegionId = uint64_t;
using AreaId = uint64_t;
using CellId = uint64_t;
using EntityId = uint64_t;

constexpr GameId g_GameIdInvalid = 0;
constexpr RegionId g_RegionIdInvalid = 0;
constexpr AreaId g_AreaIdInvalid = 0;
constexpr CellId g_CellIdInvalid = 0;
constexpr EntityId g_EntityIdInvalid = 0;

// Persistence
using DbGuid = uint64_t;

constexpr DbGuid g_DbGuidInvalid = 0;

// Replication
using ReplicationId = uint64_t;

constexpr ReplicationId INVALID_RID = 0;

}  // namespace Gazillion
