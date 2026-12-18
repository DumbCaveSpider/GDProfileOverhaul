#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/ui/Toggler.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/binding/ShareCommentDelegate.hpp>
#include <Geode/binding/ShareCommentLayer.hpp>
#include "OverhaulListBorder.hpp"
#include <cue/ListNode.hpp>
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h"
#include <array>

using namespace geode::prelude;

class ProfilePopup : public geode::Popup, public UserInfoDelegate, public LevelCommentDelegate, public CommentUploadDelegate, public UploadActionDelegate, public UploadPopupDelegate, public ShareCommentDelegate, public LevelManagerDelegate, public LeaderboardManagerDelegate {
    friend ProfilePage;

public:
    static ProfilePopup* create(int accountId, bool ownProfile);
    static ProfilePopup* get();
    // set by the http hook: true while the servers answer with 429 (cloudflare 1015)
    static inline bool s_rateLimited = false;
    bool init(int accountId, bool ownProfile);
    ~ProfilePopup() override;

    void getUserInfoFinished(GJUserScore* score) override;
    void getUserInfoFailed(int id) override;
    void userInfoChanged(GJUserScore* score) override;
    void refreshUserInfoUI();
    void loadCommentsFinished(cocos2d::CCArray* comments, char const* key) override;
    void loadCommentsFailed(char const* key) override;
    void loadLeaderboardFinished(cocos2d::CCArray* scores, char const* key) override;
    void loadLeaderboardFailed(char const* key) override;
    void loadLevelsFinished(cocos2d::CCArray* levels, char const* key) override;
    void loadLevelsFailed(char const* key) override;
    void setupPageInfo(std::string info, char const* key) override;
    void commentUploadFinished(int parentID) override;
    void commentUploadFailed(int parentID, CommentError errorType) override;
    void uploadActionFinished(int id, int response) override;
    void uploadActionFailed(int id, int response) override;
    void onClosePopup(UploadActionPopup* popup) override;

private:
    Ref<GJUserScore> m_score = nullptr;
    std::array<int, 9> m_iconIDs{};
    NineSlice* m_background = nullptr;
    static inline ProfilePopup* m_profilePopup = nullptr;

    // left side panel
    CCMenu* m_closeMenu;
    CCMenu* m_userOptionsMenu;
    CCMenu* m_otherOptionsMenu;
    CCMenu* m_bottomMenu = nullptr;

    // center panel
    CCMenu* m_usernameMenu;
    float m_usernameMenuBaseY = 0.f;
    CCMenu* m_statsMenu;
    CCMenu* m_iconsMenu;
    cue::ListNode* m_commentsList;
    OverhaulListBorder* m_levelCellBorder;

    // recolored by applyBackgroundColors (the player's colors arrive with the profile, after init)
    OverhaulListBorder* m_iconsMenuBorder = nullptr;
    OverhaulListBorder* m_commentsListBorder = nullptr;
    CCLayerColor* m_iconsMenuBg = nullptr;
    CCLayerColor* m_levelCellBg = nullptr;
    void applyBackgroundColors();
    cocos2d::CCNode* m_levelContainer = nullptr;

    // comments UI
    LoadingSpinner* m_commentsSpinner = nullptr;
    geode::Label* m_statusLabel = nullptr;

    // leaderboard menu
    CCMenu* m_leaderboardMenu;

    // right side panel
    CCMenu* m_swapMenu;
    CCMenu* m_socialsMenu;
    CCMenu* m_onlineMenu;

    // level cell
    LoadingSpinner* m_spinner = nullptr;
    LevelCell* m_levelCell = nullptr;
    geode::Label* m_noneLabel = nullptr;
    geode::Toggler* m_levelModeToggle = nullptr;
    bool m_showLatestLevel = false;
    bool m_levelModeChangedByUser = false;
    int m_ratedLevelPage = 0;
    bool m_ratedLevelFetchCompleted = false;
    bool m_ratedLevelFetchFailed = false;
    std::string m_ratedLevelSearchKey;

    // leaderboard state
    int m_moonsRank = 0;
    bool m_moonsRankLoaded = false;

    // members
    int m_accountId;
    bool m_ownProfile;
    int m_commentPage = 0;
    int m_commentItemCount = 0;
    int m_commentPageStart = 0;
    int m_commentPageEnd = 0;
    std::string m_commentKey;
    bool m_refreshScheduled = false;
    bool m_rateLimitAlertShown = false;
    void showRateLimited();
    int m_commentLoadGen = 0;
    // cancelled automatically when the popup is destroyed
    geode::async::TaskHolder<> m_commentPageTask;
    UploadActionPopup* m_uploadPopup = nullptr;

    void loadCommentPage(int page);
    void clearCommentsStatus();
    void showCommentsSpinner();
    void showCommentsStatus();
    void refreshRatedLevelCell();
    void showNoRatedLevelLabel(bool showLatestLevel);
    void refreshComments();
    void requestMoonLeaderboardRank();
    void prepareUploadAction();
    void showUploadPopup(char const* text);
    void showNoshowRatedLevelBtn(bool showLatestLevel);

    Ref<CCLayerGradient> m_gradient = nullptr;

protected:
    void onInfo(CCObject* sender);
};