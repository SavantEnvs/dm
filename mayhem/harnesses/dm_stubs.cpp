// Linux stand-ins for the Win32 frontend (src/windows) that src/core calls back into.
// They implement the interfaces declared in src/core (Frontend, HTTPClient, WebsocketClient,
// TextInterface) as no-ops so the portable core can be driven without a GUI or network.
#include <string>
#include <set>
#include "DiscordInstance.hpp"
#include "Frontend.hpp"
#include "network/HTTPClient.hpp"
#include "network/WebsocketClient.hpp"
#include "text/TextInterface.hpp"
#include "text/FormattedText.hpp"
#include "dm_stubs.hpp"

std::string g_dmFuzzConfig;
int g_dmHeartbeatMs = -1;
static DiscordInstance* g_pDiscordInstance = nullptr;

DiscordInstance* GetDiscordInstance() { return g_pDiscordInstance; }

void DmResetInstance()
{
	delete g_pDiscordInstance;
	g_pDiscordInstance = new DiscordInstance("fuzz-token");
}

class StubFrontend : public Frontend
{
public:
	void OnLoginAgain() override {}
	void OnLoggedOut() override {}
	void OnSessionClosed(int) override {}
	void OnConnecting() override {}
	void OnConnected() override {}
	void OnAddMessage(Snowflake, const Message&) override {}
	void OnUpdateMessage(Snowflake, const Message&) override {}
	void OnDeleteMessage(Snowflake) override {}
	void OnStartTyping(Snowflake, Snowflake, Snowflake, time_t) override {}
	void OnAttachmentDownloaded(bool, const uint8_t*, size_t, const std::string&) override {}
	void OnAttachmentFailed(bool, const std::string&) override {}
	void OnRequestDone(NetRequest*) override {}
	void OnLoadedPins(Snowflake, const std::string&) override {}
	void OnUpdateAvailable(const std::string&, const std::string&) override {}
	void OnFailedToSendMessage(Snowflake, Snowflake) override {}
	void OnFailedToUploadFile(const std::string&, int) override {}
	void OnFailedToCheckForUpdates(int, const std::string&) override {}
	void OnStartProgress(Snowflake, const std::string&, bool) override {}
	bool OnUpdateProgress(Snowflake, size_t, size_t) override { return true; }
	void OnStopProgress(Snowflake) override {}
	void OnNotification() override {}
	void OnGenericError(const std::string&) override {}
	void OnJsonException(const std::string&) override {}
	void OnCantViewChannel(const std::string&) override {}
	void OnGatewayConnectFailure() override {}
	void OnProtobufError(Protobuf::ErrorCode) override {}
	void UpdateSelectedGuild() override {}
	void UpdateSelectedChannel() override {}
	void UpdateChannelList() override {}
	void UpdateMemberList() override {}
	void UpdateChannelAcknowledge(Snowflake, Snowflake) override {}
	void UpdateProfileAvatar(Snowflake, const std::string&) override {}
	void UpdateProfilePopout(Snowflake) override {}
	void UpdateUserData(Snowflake) override {}
	void UpdateAttachment(Snowflake) override {}
	void RepaintGuildList() override {}
	void RepaintProfile() override {}
	void RepaintProfileWithUserID(Snowflake) override {}
	void RefreshMessages(ScrollDir::eScrollDir, Snowflake) override {}
	void RefreshMembers(const std::set<Snowflake>&) override {}
	void JumpToMessage(Snowflake) override {}
	void LaunchURL(const std::string&) override {}
	void OnWebsocketMessage(int, const std::string&) override {}
	void OnWebsocketClose(int, int, const std::string&) override {}
	void OnWebsocketFail(int, int, const std::string&, bool, bool) override {}
	void SetHeartbeatInterval(int ms) override { g_dmHeartbeatMs = ms; }
	void RegisterIcon(Snowflake, const std::string&) override {}
	void RegisterAvatar(Snowflake, const std::string&) override {}
	void RegisterAttachment(Snowflake, const std::string&) override {}
	void RegisterChannelIcon(Snowflake, const std::string&) override {}
	std::string LoadConfig() override { return g_dmFuzzConfig; }
	bool SaveConfig(const std::string&) override { return true; }
	void RequestQuit() override {}
	bool IsWindowMinimized() override { return false; }
	bool IsWindowFocused() override { return true; }
	std::string GetDirectMessagesText() override { return "Direct Messages"; }
	std::string GetPleaseWaitText() override { return "Please wait..."; }
	std::string GetMonthName(int) override { return "January"; }
	std::string GetTodayAtText() override { return "Today at "; }
	std::string GetYesterdayAtText() override { return "Yesterday at "; }
	std::string GetFormatDateOnlyText() override { return "%d/%m/%Y"; }
	std::string GetFormatTimeLongText() override { return "%d/%m/%Y %H:%M:%S"; }
	std::string GetFormatTimeShortText() override { return "%d/%m/%Y %H:%M"; }
	std::string GetFormatTimeShorterText() override { return "%H:%M"; }
	std::string GetFormatTimestampTimeShort() override { return "%H:%M"; }
	std::string GetFormatTimestampTimeLong() override { return "%H:%M:%S"; }
	std::string GetFormatTimestampDateShort() override { return "%d/%m/%Y"; }
	std::string GetFormatTimestampDateLong() override { return "%d %B %Y"; }
	std::string GetFormatTimestampDateLongTimeShort() override { return "%d %B %Y %H:%M"; }
	std::string GetFormatTimestampDateLongTimeLong() override { return "%A, %d %B %Y %H:%M"; }
	void HideWindow() override {}
	void RestoreWindow() override {}
	void MaximizeWindow() override {}
	int GetMinimumWidth() override { return 640; }
	int GetMinimumHeight() override { return 480; }
	int GetDefaultWidth() override { return 1000; }
	int GetDefaultHeight() override { return 700; }
#ifdef USE_DEBUG_PRINTS
	void DebugPrint(const char*, va_list) override {}
#endif
	bool UseGradientByDefault() override { return false; }
};

static StubFrontend g_frontend;
Frontend* GetFrontend() { return &g_frontend; }

class StubHTTPClient : public HTTPClient
{
public:
	void Init() override {}
	void Kill() override {}
	void StopAllRequests() override {}
	void PrepareQuit() override {}
	std::string ErrorMessage(int) const override { return "error"; }
	void PerformRequest(bool, NetRequest::eType, const std::string&, int, uint64_t,
		std::string, std::string, std::string, NetRequest::NetworkResponseFunc,
		uint8_t*, size_t) override {}
};

static StubHTTPClient g_http;
HTTPClient* GetHTTPClient() { return &g_http; }

// WebsocketClient is a concrete class in src/core; its real implementation
// (network/WebsocketClient.cpp) is Win32-specific, so it is replaced by no-ops here.
WebsocketClient::WebsocketClient() {}
WebsocketClient::~WebsocketClient() {}
void WebsocketClient::Init() {}
void WebsocketClient::Kill() {}
int WebsocketClient::Connect(const std::string&) { return 1; }
WSConnectionMetadata::Pointer WebsocketClient::GetMetadata(int) { return nullptr; }
void WebsocketClient::Close(int, websocketpp::close::status::value) {}
void WebsocketClient::SendMsg(int, const std::string&) {}

static WebsocketClient* g_ws;
WebsocketClient* GetWebsocketClient()
{
	if (!g_ws) g_ws = new WebsocketClient;
	return g_ws;
}

// Markdown text interface: a fixed-width "font" (8px per byte, 16px lines).
Point MdMeasureString(DrawingContext*, const String& word, int styleFlags, bool& outWasWordWrapped, int maxWidth)
{
	outWasWordWrapped = false;
	int w = (int)word.GetWrapped().size() * 8;
	int lines = 1;
	if (maxWidth > 0 && w > maxWidth && (styleFlags & WORD_MLCODE)) {
		lines = (w + maxWidth - 1) / maxWidth;
		w = maxWidth;
		outWasWordWrapped = true;
	}
	return Point(w, 16 * lines);
}
int MdLineHeight(DrawingContext*, int) { return 16; }
int MdSpaceWidth(DrawingContext*, int) { return 4; }
void MdDrawString(DrawingContext*, const Rect&, const String&, int) {}
void MdDrawCodeBackground(DrawingContext*, const Rect&) {}
void MdDrawForwardBackground(DrawingContext*, const Rect&) {}
int MdGetQuoteIndentSize() { return 10; }
void MdSetClippingRect(DrawingContext*, const Rect&) {}
void MdClearClippingRect(DrawingContext*) {}
