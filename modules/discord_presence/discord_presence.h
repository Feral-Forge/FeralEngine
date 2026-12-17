#pragma once

#include "core/object/object.h"
#include "core/variant/dictionary.h"

class DiscordPresence : public Object {
	GDCLASS(DiscordPresence, Object);
	struct Impl;
	Impl *impl = nullptr;

protected:
	static void _bind_methods();

public:
	bool start(const String &p_application_id);
	bool set_activity(const Dictionary &p_payload, int64_t p_request_id);
	void poll();
	void shutdown();
	String get_sdk_version() const;
	DiscordPresence();
	~DiscordPresence();
};
