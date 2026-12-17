#include "register_types.h"
#include "discord_presence.h"
#include "core/config/engine.h"
#include "core/object/class_db.h"

static DiscordPresence *presence = nullptr;

void initialize_discord_presence_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	ClassDB::register_abstract_class<DiscordPresence>();
	presence = memnew(DiscordPresence);
	Engine::get_singleton()->add_singleton(Engine::Singleton("DiscordPresence", presence));
}

void uninitialize_discord_presence_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	Engine::get_singleton()->remove_singleton("DiscordPresence");
	memdelete(presence);
	presence = nullptr;
}
