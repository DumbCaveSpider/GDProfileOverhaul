// still work in progress, still trying to figure out how to hook my own popup
#pragma once
#include <Geode/loader/Event.hpp>
#include <Geode/loader/EventExport.hpp>
#include <Geode/ui/Popup.hpp>

#define MY_MOD_ID "arcticwoof.profile_overhaul"

namespace profile::api {
    namespace impl {
        GEODE_EVENT_EXPORT(geode::Result<geode::Popup*>, get, (), ());
        GEODE_EVENT_EXPORT(geode::Result<geode::Popup*>, create, (int accountId, bool ownProfile), (accountId, ownProfile));
    }

    inline geode::Popup* get() {
        return impl::get().unwrapOr(nullptr);
    }

    inline geode::Popup* create(int accountId, bool ownProfile) {
        return impl::create(accountId, ownProfile).unwrapOr(nullptr);
    }
}
