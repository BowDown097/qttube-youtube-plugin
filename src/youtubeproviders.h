#pragma once
#include <qttube-plugin/providers/providertypes.h>

struct YouTubeAuthProvider : QtTubePlugin::AuthenticationProvider
{
    QtTubePlugin::AccountReply* getActiveAccount() override;
    QtTubePlugin::AuthStoreBase* getAuthStore() override;
};

struct YouTubeChannelProvider : QtTubePlugin::ChannelProvider
{
    QtTubePlugin::ChannelReply* getChannel(
        const QString& channelId, const std::any& tabData, const std::any& continuationData) override;
};

struct YouTubeChannelSubProvider : QtTubePlugin::ChannelSubscriptionProvider
{
    QtTubePlugin::Reply<void>* setNotificationPreference(const QString& channelId, const std::any& data) override;
    QtTubePlugin::Reply<void>* subscribe(const QString& channelId, const std::any& data) override;
    QtTubePlugin::Reply<void>* unsubscribe(const QString& channelId, const std::any& data) override;
};

struct YouTubeHistoryProvider : QtTubePlugin::HistoryProvider
{
    QtTubePlugin::BrowseReply* getHistory(const QString& query, const std::any& continuationData) override;
};

struct YouTubeHomeProvider : QtTubePlugin::HomeProvider
{
    QtTubePlugin::BrowseReply* getHome(const std::any& continuationData) override;
};

struct YouTubeLiveChatProvider : QtTubePlugin::LiveChatProvider
{
    QtTubePlugin::LiveChatReply* getChat(const std::any& data) override;
    QtTubePlugin::LiveChatReplayReply* getChatReplay(const std::any& data, qint64 videoOffsetMs) override;
    QtTubePlugin::Reply<void>* sendMessage(const QString& text) override;
};

struct YouTubeNotificationsProvider : QtTubePlugin::NotificationsProvider
{
    QtTubePlugin::NotificationsReply* getNotifications(const std::any& continuationData) override;
};

struct YouTubeSearchProvider : QtTubePlugin::SearchProvider
{
public:
    QtTubePlugin::BrowseReply* getSearch(
        const QString& query,
        const std::unordered_map<QString, int>& activeFilters,
        const std::any& continuationData) override;
    QtTubePlugin::ResolveUrlReply* resolveUrlOrID(const QString& in) override;

    std::vector<std::pair<QString, QStringList>> searchFilters() override
    {
        return {
            { "Upload date", { "Last hour", "Today", "This week", "This month", "This year" } },
            { "Type", { "Video", "Channel", "Playlist", "Movie" } },
            { "Duration", { "Under 4 minutes", "Over 20 minutes", "4-20 minutes" } },
            { "Features", { "Live", "4K", "HD", "Subtitles/CC", "Creative Commons", "360°", "VR180", "3D", "HDR", "Location", "Purchased" } },
            { "Sort by", { "Relevance", "Rating", "Upload date", "View count" } }
        };
    }
private:
    QByteArray compileSearchParams(const std::unordered_map<QString, int>& activeFilters);
};

struct YouTubeSettingsProvider : QtTubePlugin::SettingsProvider
{
    QtTubePlugin::SettingsStore* getSettingsStore() override;
};

struct YouTubeSubFeedProvider : QtTubePlugin::SubFeedProvider
{
    QtTubePlugin::BrowseReply* getSubFeed(const std::any& continuationData) override;
};

struct YouTubeWatchProvider : QtTubePlugin::WatchProvider
{
    QtTubePlugin::RecommendedReply* continueRecommended(
        const QString& videoId, const std::any& continuationData) override;
    QtTubePlugin::Player* createPlayer(QtTubePlugin::PlayerSettings* settings, QWidget* parent) override;
    QtTubePlugin::VideoReply* getVideo(const QString& videoId) override;
    QtTubePlugin::Reply<void>* rate(
        const QString& videoId, bool like, bool removing, const std::any& data) override;
};
