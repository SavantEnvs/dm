// Gateway (websocket) payloads from the Discord server: DiscordInstance::HandleGatewayMessage,
// which parses every dispatch (READY, READY_SUPPLEMENTAL, MESSAGE_*, GUILD_*, CHANNEL_*,
// member list updates, settings protobufs, ...).
//
// nlohmann::json exceptions are caught: malformed JSON makes json::parse/at() throw on almost
// every input, which the real client does not survive either (a clean, known abort, not a memory
// error), so they are swallowed here to let the fuzzer reach the memory-safety bugs behind them.
#include <cstdint>
#include <cstddef>
#include <string>
#include "dm_reset.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	DmResetAll();
	std::string payload((const char*)data, size);
	try {
		GetDiscordInstance()->HandleGatewayMessage(payload);
	}
	catch (nlohmann::json::exception&) {
	}
	return 0;
}
