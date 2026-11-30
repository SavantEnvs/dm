// User settings protobuf sent by the server (READY user_settings_proto, USER_SETTINGS_PROTO_UPDATE):
// SettingsManager::LoadData (the hand-written decoder in deps/protobuf), then every getter and a
// FlushSettings re-encode of the merged message.
#include <cstdint>
#include <cstddef>
#include <map>
#include <vector>
#include "dm_reset.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	DmResetAll();
	SettingsManager* sm = GetSettingsManager();
	sm->LoadData(data, size);

	(void)sm->GetOnlineIndicator();
	(void)sm->GetCustomStatusText();
	(void)sm->GetCustomStatusEmoji();
	(void)sm->GetCustomStatusExpiry();
	(void)sm->GetExplicitFilter();
	(void)sm->GetDMBlockDefault();
	(void)sm->GetMessageCompact();
	std::vector<Snowflake> blocked;
	sm->GetGuildDMBlocklist(blocked);
	(void)sm->GetGuildFolders();
	std::map<Snowflake, std::string> folders;
	std::vector<std::pair<Snowflake, Snowflake>> guilds;
	sm->GetGuildFoldersEx(folders, guilds);

	sm->SetMessageCompact(!sm->GetMessageCompact());
	sm->FlushSettings();
	return 0;
}
