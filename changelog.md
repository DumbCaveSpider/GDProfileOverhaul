## v1.0.8

- Fixed bug where it randomly shows the wrong account's profile when opening different profiles in quick succession
- Added Profile Page Customization support on the Mod Settings.
- Added Popup when your account is rate limited for viewing profiles.
- Improved API support

## v1.0.7

- Added functionality on other devices
- Removed "Show Gradient Background" in mod settings
- Added Modding support for the profile page via `ProfilePopup::get()` <cy>(See Mod Description for more info)</c>
- Added "Always Show Vanilla Profile Page" setting to toggle between the new profile page and the vanilla profile page
- Added "Background Color" setting to toggle between the brown and blue background color on the new profile page

## v1.0.6

- Added notification badge
- Added new button sprite
- Added Follower count in the new profile page
- Fixed inconsistent button sizes on the vanilla and new profile page
- Added Notifications Functionality to the new profile page
- Added Scrollbar on the comment list
- Added Toggle for showing rated or latest level on the profile page
- Fixed Level Cell displaying incorrectly

## v1.0.5

- Fixed crashes on launch on android because of a bindings error

## v1.0.4

- Updated to Geode v6.0.0
- Fixed the logic for the friend request button to show up when the user has their friend request disabled
- Fixed the logic for the comment history to show up when the user has their comment history disabled
- Added 2.2091 profile features
- Improved Account Comment loading

_(Currently Notification and Friend Request isn't implemented on Geode, so the buttons will show a message that they aren't available yet)_

## v1.0.3

- Moved all of the profile-related functions to be inlined.
- Moved the old UI button position
- Fixed issue where on-going friend request button is hidden when the user has their friend request disabled.
- Fixed issue where the comment history is hidden on your own profile when you have your comment history disabled.
- Clicking on the Username on the Info Layer will now open profile page instead of the old one.
- Fixed the clipping issues on the level cell

## v1.0.2

- Fixed the comment list not refreshing correctly
- Fixed the no levels label positioning
- Tweaked the mod settings button position
- Added **Show Mod Settings Button** setting to toggle the mod settings button on the profile page

## v1.0.1

- Fixed the artist logo bug (NCS and Chompo) not aligned with the song name
- Replace all of the vanilla nodes to hide instead of removing it entirely
- Tweaked the comments date label
- Fixed bug where user with creator points doesn't show their rated level
- Fixed bug on the comment list not scrolling using the scroll wheel

## v1.0.0

- get this profile page design out of my head and into the game
