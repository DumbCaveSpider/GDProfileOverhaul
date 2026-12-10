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

---

### Other Mod Support
#### <cy>**(This is still work in progress and may not work correctly yet.)**</c>
<cc>For mod developers</c>, they can modify the profile page by using the <cl>`ProfilePopup::get()`</c> function. 
This function returns a pointer to the current <cl>`ProfilePopup`</c> instance, allowing you to <cg>access and modify</c> its properties and methods. Ensure to use the <co>**Node IDs**</c> on the profile page to modify the correct elements.

```cpp
#include <arcticwoof.profile_overhaul/API.hpp>

void modifyProfilePopup() {
    ProfilePopup* profilePopup = ProfilePopup::get();
    if (profilePopup) {
        // add a button to the user-options-menu
        // some made up code to show how it meant to work
        profilePopup->getID("user-options-menu")->addChild(
            Button::createWithSpriteFrameName(
            "modBadge_01_001.png", [this](geode::Button* sender) {
                // do something when the button is clicked
            });
        )
    }
}
```

### Credits

- <cg>**Concepts Design**</c>: [delldex](user:11383938)

![King Clawthorne](arcticwoof.rated_layouts/king.png)
