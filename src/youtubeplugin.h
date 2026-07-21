#pragma once
#include "settings/youtubesettingsstore.h"
#include "youtubeauthstore.h"
#include "youtubeproviders.h"
#include <qttube-plugin/plugininterface.h>

struct YouTubePlugin
    : QtTubePlugin::PluginInterface,
      YouTubeAuthProvider,
      YouTubeChannelProvider,
      YouTubeChannelSubProvider,
      YouTubeHistoryProvider,
      YouTubeHomeProvider,
      YouTubeLiveChatProvider,
      YouTubeNotificationsProvider,
      YouTubeSearchProvider,
      YouTubeSettingsProvider,
      YouTubeSubFeedProvider,
      YouTubeWatchProvider
{
    void init() override;
    void registerProviders(QtTubePlugin::ProviderRegistry& reg) override;
};

extern YouTubeAuthStore* g_auth;
extern YouTubeSettingsStore* g_settings;
