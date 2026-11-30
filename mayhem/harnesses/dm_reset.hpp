#pragma once
#include <new>
#include "DiscordInstance.hpp"
#include "config/SettingsManager.hpp"
#include "state/MessageCache.hpp"
#include "state/ProfileCache.hpp"
#include "dm_stubs.hpp"

// Each input starts from a fresh client: new DiscordInstance (which owns the notification
// manager), empty message/profile caches and fresh protobuf settings.
static inline void DmResetAll()
{
	DmResetInstance();
	GetMessageCache()->ClearAllChannels();
	GetProfileCache()->ClearAll();
	SettingsManager* sm = GetSettingsManager();
	sm->~SettingsManager();
	new (sm) SettingsManager();
}
