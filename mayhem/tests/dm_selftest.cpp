// Known-answer self-test of the portable Discord Messenger core (src/core), run by mayhem/test.sh.
// Upstream ships no tests; these check observable results of the parsers the fuzzers drive.
// Prints "PASS <name>" / "FAIL <name>" per case.
#include <cstdio>
#include <string>
#include <vector>
#include "text/FormattedText.hpp"
#include "dm_reset.hpp"
#include "config/LocalSettings.hpp"

static int g_failed = 0;
static void check(const char* name, bool ok)
{
	printf("%s %s\n", ok ? "PASS" : "FAIL", name);
	if (!ok) g_failed++;
}

static int flagsOf(FormattedText& ft, const std::string& word)
{
	for (auto& w : ft.GetWords())
		if (w.m_content == word)
			return w.m_flags;
	return -1;
}

int main()
{
	{
		FormattedText ft;
		ft.SetMessage("**bold** plain");
		int fb = flagsOf(ft, "bold"), fp = flagsOf(ft, "plain");
		check("markdown_bold", fb >= 0 && (fb & WORD_STRONG) && fp >= 0 && !(fp & WORD_STRONG));
	}
	{
		FormattedText ft;
		ft.SetMessage("see `code` *it*");
		int fc = flagsOf(ft, "code"), fi = flagsOf(ft, "it");
		check("markdown_code_italic", fc >= 0 && (fc & WORD_CODE) && fi >= 0 && (fi & (WORD_ITALIC | WORD_ITALIE)));
	}
	{
		FormattedText ft;
		ft.SetMessage("aaaa bbbb cccc dddd");
		ft.Layout(nullptr, Rect(0, 0, 80, 1000));
		Rect r = ft.GetExtent();
		// 8px per char, 4px spaces, 80px wide: two words per 16px line -> 2 lines.
		check("markdown_layout_wrap", r.Height() == 32);
	}
	{
		DmResetAll();
		// field 11 (activity) { field 2 (custom status) { field 1 (text) = "hello" } }
		const uint8_t proto[] = { 0x5a, 0x09, 0x12, 0x07, 0x0a, 0x05, 'h', 'e', 'l', 'l', 'o' };
		GetSettingsManager()->LoadData(proto, sizeof proto);
		check("protobuf_custom_status", GetSettingsManager()->GetCustomStatusText() == "hello");
	}
	{
		g_dmFuzzConfig = "{\"Token\":\"abc123\"}";
		LocalSettings ls;
		bool ok = ls.Load();
		check("config_token", ok && ls.GetToken() == "abc123");
	}
	{
		DmResetAll();
		g_dmHeartbeatMs = -1;
		GetDiscordInstance()->HandleGatewayMessage("{\"op\":10,\"d\":{\"heartbeat_interval\":41250}}");
		check("gateway_hello", g_dmHeartbeatMs == 41250);
	}
	printf("SELFTEST DONE failed=%d\n", g_failed);
	return g_failed ? 1 : 0;
}
