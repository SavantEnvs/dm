#pragma once
#include <string>
// Returned by Frontend::LoadConfig() (the app reads its JSON config through it).
extern std::string g_dmFuzzConfig;
// Last value passed to Frontend::SetHeartbeatInterval (gateway HELLO).
extern int g_dmHeartbeatMs;
// Replace the global DiscordInstance with a fresh one (token "fuzz-token").
void DmResetInstance();
