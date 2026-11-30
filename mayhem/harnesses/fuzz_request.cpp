// REST (HTTP) responses from the Discord API: DiscordInstance::HandleRequest, the handler the
// networker thread calls for every completed request (Main.cpp WM_REQUESTDONE).
// Input: byte 0 = request kind (DiscordRequest::eDiscordRequest), byte 1 = HTTP status selector,
// bytes 2..9 = request key (channel/guild/user snowflake), rest = response body.
// HandleRequest catches nlohmann::json exceptions itself; nothing is caught here.
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <string>
#include "dm_reset.hpp"
#include "network/HTTPClient.hpp"
#include "network/DiscordRequest.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	if (size < 10)
		return -1;
	static const int kTypes[] = {
		DiscordRequest::PROFILE, DiscordRequest::GUILDS, DiscordRequest::MESSAGES,
		DiscordRequest::GUILD, DiscordRequest::GATEWAY, DiscordRequest::TYPING,
		DiscordRequest::DELETE_MESSAGE, DiscordRequest::ACK, DiscordRequest::PINS,
		DiscordRequest::PIN_MESSAGE, DiscordRequest::UNPIN_MESSAGE, DiscordRequest::MESSAGE_CREATE,
		DiscordRequest::UPLOAD_ATTACHMENT, DiscordRequest::UPLOAD_ATTACHMENT_2,
		DiscordRequest::LEAVE_GUILD, DiscordRequest::ACK_BULK, DiscordRequest::USER_NOTE,
		DiscordRequest::SET_USER_NOTE,
	};
	static const int kCodes[] = { 200, 204, 400, 401, 403, 404, 429, 502 };
	int itype = kTypes[data[0] % (sizeof kTypes / sizeof kTypes[0])];
	int code = kCodes[data[1] % (sizeof kCodes / sizeof kCodes[0])];
	uint64_t key;
	memcpy(&key, data + 2, sizeof key);
	std::string body((const char*)data + 10, size - 10);

	DmResetAll();
	NetRequest req(code, itype, key, NetRequest::GET, "https://discord.com/api/v9/fuzz", body,
		"", "fuzz-token", "", nullptr, nullptr, 0);
	GetDiscordInstance()->HandleRequest(&req);
	return 0;
}
