// still work in progress, still trying to figure out how to hook my own popup
#pragma once
#include <Geode/loader/Event.hpp>
#include <Geode/loader/EventExport.hpp>

class ProfilePopup;

#define MY_MOD_ID "arcticwoof.profile_overhaul"

namespace profile::api {
    GEODE_EVENT_EXPORT(geode::Result<ProfilePopup*>, get, (), ());
}