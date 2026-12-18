# Profile Overhaul

**Overhaul the design and UI of the profile page.**

---

### About

**Profile Overhaul** is a mod that <cy>completely overhauls</c> the UI of the profile page.

#### ![🛠️](frame:GJ_hammerIcon_001.png?scale=0.5) This is a complete <cg>**recreation**</c> of the profile page and does not **<co>modify the original profile page</c>**.

#### ![ℹ️](frame:GJ_infoIcon_001.png?scale=0.5) <cc>This mod includes new features that doesn't exist in the original profile page.</c>

---

### New Features

- <cg>**Complete Redesign**</c>: A new design for the profile page, with a more modern and clean look.
- <cl>**Friend Notes and Nicknames**</c>: Add custom notes and nicknames to your friends, to easily tell apart.
- <cy>**Rated Level/Recent Level Display**</c>: Displays the recent/rated level of the profile. Quickly play their level directly in the profile page.
- <cb>**Customizable Background Color**</c>: Change the background color of the profile page to your liking, or use the player's own colors instead.

---

### Other Mod Support
#### <cy>**(This is still work in progress and may not work correctly yet.)**</c>
<cc>For mod developers</c>, Profile Overhaul exposes an API in <cl>`profile::api`</c>. You do <cg>**not**</c> need to make this mod a required dependency: every function returns <cl>`nullptr`</c> if Profile Overhaul isn't installed.

- <cl>`profile::api::get()`</c>: returns the currently open profile popup as a <cl>`geode::Popup*`</c>, or <cl>`nullptr`</c> if none is open.
- <cl>`profile::api::create(int accountId, bool ownProfile)`</c>: creates a new profile popup for the given account as a <cl>`geode::Popup*`</c>, or <cl>`nullptr`</c> if it fails. Call <cl>`show()`</c> on it to display it.

Use the <co>**Node IDs**</c> on the profile page to find and modify the correct elements.

```cpp
#include <arcticwoof.profile_overhaul/API.hpp>

// open the profile page of an account
void openProfile(int accountId) {
    if (auto popup = profile::api::create(accountId, false)) {
        popup->show();
    }
}

// add a button to the currently open profile page
void modifyProfilePopup() {
    if (auto popup = profile::api::get()) {
        if (auto menu = popup->getChildByIDRecursive("user-options-menu")) {
            // add your button to menu here
        }
    }
}
```

### Credits

- <cg>**Concepts Design**</c>: [delldex](user:11383938)
- <cg>**Mod Logo Design**</c>: [Darkore](user:3595559)

![King Clawthorne](arcticwoof.currency-reward-api/king.png)
