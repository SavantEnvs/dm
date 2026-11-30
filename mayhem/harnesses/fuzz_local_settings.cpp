// The local JSON config file (settings.json, read through Frontend::LoadConfig):
// LocalSettings::Load, then Save (re-serialize) and CheckTrustedDomain.
//
// LocalSettings::Load calls json::parse without a try/catch, as does the app; malformed JSON
// throws nlohmann::json exceptions, which are caught here (a known clean abort, not memory UB).
#include <cstdint>
#include <cstddef>
#include <string>
#include <nlohmann/json.h>
#include "config/LocalSettings.hpp"
#include "dm_stubs.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	g_dmFuzzConfig.assign((const char*)data, size);
	LocalSettings ls;
	try {
		ls.Load();
		ls.Save();
		(void)ls.CheckTrustedDomain("https://cdn.discordapp.com/attachments/1/2/a.png");
		(void)ls.CheckTrustedDomain("http://example.com:8080/x");
	}
	catch (nlohmann::json::exception&) {
	}
	return 0;
}
