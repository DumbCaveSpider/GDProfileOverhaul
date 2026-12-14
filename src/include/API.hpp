// still work in progress, still trying to figure out how to hook my own popup
#pragma once
#include <Geode/loader/Event.hpp>
#include <Geode/loader/EventExport.hpp>
#include <Geode/ui/Popup.hpp>

#define MY_MOD_ID "arcticwoof.profile_overhaul"

namespace profile::api {
    // Returns the currently open profile popup, or an error if none is open.
    GEODE_EVENT_EXPORT(geode::Result<geode::Popup*>, get, (), ());

    // Creates a new profile popup for the given account. Call ->show() on it to display it.
    GEODE_EVENT_EXPORT(geode::Result<geode::Popup*>, create, (int accountId, bool ownProfile), (accountId, ownProfile));
}