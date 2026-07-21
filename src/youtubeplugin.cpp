#include "youtubeplugin.h"
#include "youtubeproviders.h"
#include <innertube.h>
#include <QMessageBox>
#include <qttube-plugin/utils/localcache.h>

DECLARE_QTTUBE_PLUGIN(YouTubePlugin)

YouTubeAuthStore* g_auth;
YouTubeSettingsStore* g_settings;

void YouTubePlugin::init()
{
    LocalCache* cache = LocalCache::instance("yt-client");
    cache->setMaxSeconds(86400);

    if (const QByteArray cver = cache->value("cver"); !cver.isNull())
    {
        InnerTube::instance()->createClient(InnertubeClient::ClientType::WEB, cver);
    }
    else
    {
        cache->clear();
        InnerTube::instance()->createClient(InnertubeClient::ClientType::WEB, "2.20250421.01.00", true);
        cache->insert("cver", InnerTube::instance()->context()->client.clientVersion.toLatin1());
    }

    QObject::connect(g_auth, &YouTubeAuthStore::authenticateSuccess, [] {
        if (!g_settings->playbackTracking || !g_settings->watchtimeTracking)
        {
            const QString title = QObject::tr("Enable Tracking?");
            const QString text = QObject::tr(
                "To sync your viewing activity with YouTube, playback and watchtime tracking need to be enabled.\n"
                "These features are currently disabled to protect your privacy.\n"
                "Would you like to enable tracking to allow syncing with your YouTube account?\n"
                "You can also change this later in the plugin settings.");

            if (QMessageBox::question(nullptr, title, text) == QMessageBox::Yes)
            {
                g_settings->playbackTracking = true;
                g_settings->watchtimeTracking = true;
                g_settings->save();
            }
        }
    });
}

void YouTubePlugin::registerProviders(QtTubePlugin::ProviderRegistry& reg)
{
    reg.add<YouTubeAuthProvider>(this);
    reg.add<YouTubeChannelProvider>(this);
    reg.add<YouTubeChannelSubProvider>(this);
    reg.add<YouTubeHistoryProvider>(this);
    reg.add<YouTubeHomeProvider>(this);
    reg.add<YouTubeLiveChatProvider>(this);
    reg.add<YouTubeNotificationsProvider>(this);
    reg.add<YouTubeSearchProvider>(this);
    reg.add<YouTubeSettingsProvider>(this);
    reg.add<YouTubeSubFeedProvider>(this);
    reg.add<YouTubeWatchProvider>(this);

    g_auth = static_cast<YouTubeAuthStore*>(getAuthStore());
    g_settings = static_cast<YouTubeSettingsStore*>(getSettingsStore());
}