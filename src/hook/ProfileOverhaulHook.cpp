#include <Geode/binding/CommentCell.hpp>
#include <Geode/binding/FriendsProfilePage.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/GJLevelScoreCell.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/MessageThreadsPage.hpp>
#include <Geode/modify/NotificationsPage.hpp>
#include <Geode/modify/LevelListLayer.hpp>
#include <Geode/modify/LevelListCell.hpp>
#include <Geode/modify/GJMessageCell.hpp>
#include <Geode/modify/GJLevelScoreCell.hpp>
#include <Geode/modify/GJCompactUserCell.hpp>
#include <Geode/modify/FRequestProfilePage.hpp>
#include <Geode/modify/FriendsProfilePage.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/GJRequestCell.hpp>
#include <Geode/modify/GJScoreCell.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/CommentCell.hpp>
#include <Geode/modify/InfoLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/Geode.hpp>
#include "../include/ProfileOverhaulConstant.hpp"
#include "../ProfilePopup.hpp"
#include "Geode/ui/Button.hpp"

using namespace geode::prelude;

class $modify(MenuLayer) {
    void onMyProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            MenuLayer::onMyProfile(sender);
            return;
        }
        ProfilePopup::create(GJAccountManager::get()->m_accountID, true)->show();
    }
};
class $modify(MessageThreadsPage) {
    void onClose(CCObject* sender) {
        profile::suppressProfilePageReopen = !profile::onVanillaProfilePage;
        MessageThreadsPage::onClose(sender);
        profile::suppressProfilePageReopen = false;
    }
};

class $modify(NotificationsPage) {
    void onClose(CCObject* sender) {
        profile::suppressProfilePageReopen = profile::notificationsOpenedFromProfilePopup;
        NotificationsPage::onClose(sender);
        profile::suppressProfilePageReopen = false;
        profile::notificationsOpenedFromProfilePopup = false;
    }
};

class $modify(FRequestProfilePage) {
    void onClose(CCObject* sender) {
        profile::suppressProfilePageReopen = !profile::onVanillaProfilePage && m_sent == false;
        FRequestProfilePage::onClose(sender);
        profile::suppressProfilePageReopen = false;
    }
};

class $modify(FriendsProfilePage) {
    void onClose(CCObject* sender) {
        profile::suppressProfilePageReopen = !profile::onVanillaProfilePage && m_type == UserListType::Friends;
        FriendsProfilePage::onClose(sender);
        profile::suppressProfilePageReopen = false;
    }

    // friend list rows are virtual in 2.2091, the row's button holds the score as its user object
    void onViewProfile(CCObject* sender) {
        auto node = typeinfo_cast<CCNode*>(sender);
        auto score = node ? typeinfo_cast<GJUserScore*>(node->getUserObject()) : nullptr;
        if (!score || score->m_accountID <= 0) {
            FriendsProfilePage::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(score->m_accountID, false)->show();
    }
};

class $modify(ProfilePage) {
    bool init(int accountID, bool ownProfile) {
        if (!ProfilePage::init(accountID, ownProfile)) return false;
        return true;
    }

    void show() {
        if (profile::suppressProfilePageReopen) return;
        ProfilePage::show();
    }

    CCNode* getOrCreateBottomMenu() {
        if (auto menu = m_mainLayer->getChildByIDRecursive("bottom-menu")) return menu;

        auto menu = CCMenu::create();
        auto winSize = CCDirector::get()->getWinSize();
        menu->setID("bottom-menu");
        menu->setContentSize({270.f, 41.5f});
        menu->m_bIgnoreAnchorPointForPosition = false;
        menu->setScale(0.7f);
        menu->setLayout(RowLayout::create()->setAutoScale(false));
        menu->setPosition({winSize.width / 2.f, 37.f});
        m_mainLayer->addChild(menu, 10);
        return menu;
    }

    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);
        auto bottomMenu = getOrCreateBottomMenu();
        if (bottomMenu) {
            bottomMenu->removeChildByID("profile-overhaul-button");
            if (!score) return;
            int accountId = score->m_accountID;
            bool ownProfile = m_ownProfile;
            auto profileBtn = Button::createWithSpriteFrameName("PO-new.png"_spr, [this, accountId, ownProfile](geode::Button* sender) {
                auto popup = ProfilePopup::create(accountId, ownProfile);
                if (!popup) {
                    log::error("Failed to create ProfilePopup for account {}", accountId);
                    return;
                }
                profile::onVanillaProfilePage = false;
                popup->show();
                this->onClose(sender); // last: may release this page
            });
            profileBtn->setID("profile-overhaul-button");
            bottomMenu->addChild(profileBtn);
            bottomMenu->updateLayout();
            if (!m_ownProfile && !m_score->isCurrentUser()) profileBtn->setScale(0.75f);
        }
    }
};

class $modify(LevelCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            LevelCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(this->m_level->m_accountID, false)->show();
        ProfilePopup::get();
    }
};

class $modify(GJRequestCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            GJRequestCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_score->m_accountID, false)->show();
    }
};

class $modify(GJScoreCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            GJScoreCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_score->m_accountID, false)->show();
    }
};

class $modify(LevelInfoLayer) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            LevelInfoLayer::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_level->m_accountID, false)->show();
    }
};

class $modify(LevelListLayer) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            LevelListLayer::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_levelList->m_accountID, false)->show();
    }
};

class $modify(LevelListCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            LevelListCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_levelList->m_accountID, false)->show();
    }
};

class $modify(CommentCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            CommentCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_comment->m_accountID, false)->show();
    }
};

class $modify(GJMessageCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            GJMessageCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_message->m_accountID, false)->show();
    }
};

class $modify(GJLevelScoreCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            GJLevelScoreCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_userScore->m_accountID, false)->show();
    }
};

class $modify(GJCompactUserCell) {
    void onViewProfile(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            GJCompactUserCell::onViewProfile(sender);
            return;
        }
        ProfilePopup::create(m_userScore->m_accountID, false)->show();
    }
};

class $modify(InfoLayer) {
    void onMore(CCObject* sender) {
        if (Mod::get()->getSettingValue<bool>("alwaysShowVanillaProfilePage")) {
            InfoLayer::onMore(sender);
            return;
        }
        if (m_level) ProfilePopup::create(m_level->m_accountID, false)->show();
        if (m_levelList) ProfilePopup::create(m_levelList->m_accountID, false)->show();
        if (m_score) ProfilePopup::create(m_score->m_accountID, false)->show();
    }
};

class $modify(GameLevelManager) {
    void onProcessHttpRequestCompleted(CCHttpClient* client, CCHttpResponse* response) {
        if (response) {
            auto code = response->getResponseCode();
            if (code == 429) ProfilePopup::s_rateLimited = true;
            else if (code >= 200 && code < 300) ProfilePopup::s_rateLimited = false;
        }
        GameLevelManager::onProcessHttpRequestCompleted(client, response);
    }
};
