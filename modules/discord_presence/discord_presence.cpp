// Keep third-party headers ahead of engine macros. SDK implementation occurs once.
#define DISCORDPP_IMPLEMENTATION
#define DISCORD_API __declspec(dllimport)
#include "discordpp.h"
#include <mutex>

#include "discord_presence.h"
#include "core/object/class_db.h"

struct DiscordPresence::Impl {
	struct Result {
		int64_t request_id;
		bool successful;
		std::string message;
	};
	struct Mailbox {
		std::mutex mutex;
		std::vector<Result> results;
	};
	std::unique_ptr<discordpp::Client> client;
	std::shared_ptr<Mailbox> mailbox;
	String application_id;
	bool pending = false;
};

void DiscordPresence::_bind_methods() {
	ClassDB::bind_method(D_METHOD("start", "application_id"), &DiscordPresence::start);
	ClassDB::bind_method(D_METHOD("set_activity", "payload", "request_id"), &DiscordPresence::set_activity);
	ClassDB::bind_method(D_METHOD("poll"), &DiscordPresence::poll);
	ClassDB::bind_method(D_METHOD("shutdown"), &DiscordPresence::shutdown);
	ClassDB::bind_method(D_METHOD("get_sdk_version"), &DiscordPresence::get_sdk_version);
	ADD_SIGNAL(MethodInfo("activity_result", PropertyInfo(Variant::INT, "request_id"), PropertyInfo(Variant::BOOL, "successful"), PropertyInfo(Variant::STRING, "message")));
}

DiscordPresence::DiscordPresence() {
	impl = memnew(Impl);
}

DiscordPresence::~DiscordPresence() {
	shutdown();
	memdelete(impl);
}

String DiscordPresence::get_sdk_version() const {
	return itos(discordpp::Client::GetVersionMajor()) + "." + itos(discordpp::Client::GetVersionMinor()) + "." + itos(discordpp::Client::GetVersionPatch());
}

bool DiscordPresence::start(const String &p_application_id) {
	if (p_application_id.is_empty() || p_application_id.length() > 19 || p_application_id.to_int() <= 0) {
		return false;
	}
	for (int i = 0; i < p_application_id.length(); i++) {
		if (p_application_id[i] < '0' || p_application_id[i] > '9') {
			return false;
		}
	}
	if (impl->client && impl->application_id == p_application_id) {
		return true;
	}
	shutdown();
	impl->mailbox = std::make_shared<Impl::Mailbox>();
	impl->client = std::make_unique<discordpp::Client>();
	impl->application_id = p_application_id;
	impl->client->SetApplicationId(uint64_t(p_application_id.to_int()));
	// Local Rich Presence works without Connect(), tokens or account linking.
	return true;
}

bool DiscordPresence::set_activity(const Dictionary &p_payload, int64_t p_request_id) {
	if (!impl->client || impl->pending || p_request_id <= 0) {
		return false;
	}
	String details = p_payload.get("details", "");
	String state = p_payload.get("state", "");
	if (details.is_empty() || details.utf8().length() > 128 || state.utf8().length() > 128) {
		return false;
	}
	discordpp::Activity activity;
	activity.SetType(discordpp::ActivityTypes::Playing);
	activity.SetDetails(std::string(details.utf8().get_data()));
	if (!state.is_empty()) {
		activity.SetState(std::string(state.utf8().get_data()));
	}
	int64_t started_at = p_payload.get("started_at", int64_t(0));
	if (started_at > 0) {
		discordpp::ActivityTimestamps timestamps;
		timestamps.SetStart(uint64_t(started_at));
		activity.SetTimestamps(timestamps);
	}
	String image = p_payload.get("large_image", "");
	if (!image.is_empty() && image.utf8().length() <= 256) {
		discordpp::ActivityAssets assets;
		assets.SetLargeImage(std::string(image.utf8().get_data()));
		String text = p_payload.get("large_text", "CyberIdle");
		assets.SetLargeText(std::string(text.substr(0, 128).utf8().get_data()));
		activity.SetAssets(assets);
	}
	impl->pending = true;
	std::weak_ptr<Impl::Mailbox> weak_mailbox = impl->mailbox;
	impl->client->UpdateRichPresence(activity, [weak_mailbox, p_request_id](discordpp::ClientResult result) {
		// Never capture the engine singleton: a late SDK reply may outlive shutdown.
		if (auto mailbox = weak_mailbox.lock()) {
			std::lock_guard<std::mutex> guard(mailbox->mutex);
			mailbox->results.push_back({ p_request_id, result.Successful(), result.ToString() });
		}
	});
	return true;
}

void DiscordPresence::poll() {
	if (!impl->client) {
		return;
	}
	discordpp::RunCallbacks();
	std::vector<Impl::Result> results;
	{
		std::lock_guard<std::mutex> guard(impl->mailbox->mutex);
		results.swap(impl->mailbox->results);
	}
	for (const Impl::Result &result : results) {
		impl->pending = false;
		// GDScript callbacks run only after the SDK callback stack has returned.
		emit_signal("activity_result", result.request_id, result.successful, String::utf8(result.message.c_str()));
	}
}

void DiscordPresence::shutdown() {
	impl->mailbox.reset();
	if (impl->client) {
		impl->client->ClearRichPresence();
		impl->client.reset();
	}
	impl->pending = false;
	impl->application_id = String();
}
