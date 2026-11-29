## v2.0.0
- Made for **Geode 6.0.0** and **Geometry Dash 2.2091**, on Android and Windows (iOS and macOS are left out for now). (For Geometry Dash 2.2081 and Geode 5 use v1.11.1.)
- The code follows the Geode 6 migration guide: the save folder path, the removed `gd` namespace, and the round button is put back after the textures are reloaded (Geode 6 empties the overlay then).
- The number boxes of the Stats tab open a number keyboard on phones.
- Everything else is the same as v1.11.1: the MegaHack interface, the key and hide-button settings, Social, Backgrounds, Bypass, Stats.

## v1.11.1
- New **MegaHack interface** (the same Geode setting as before, now called "MegaHack interface"): the button, the key and the corner taps open dark windows side by side, one per group of options (Player, Visual, Perf, HUD, Misc, Clicks, Bypass, Presets), like the Mega Hack menu. Tap an option to switch it; on number options tap the left or right side of the line to lower or raise it. The "Mega Hack" window has the classic menu and the tabs that are not simple lists.
- New Geode setting **Key to open the menu** (A-Z or F1-F12): opens the menu with a key, also when the round button is hidden.
- The build makes the mod for **Android, iOS, Windows and macOS** again.
- macOS and iOS now use the `macos-15` machines (more available than `macos-latest`), and a new workflow `retry-build.yml` runs the failed jobs again by itself (up to 3 times) when GitHub has no free Mac machine. A `.geode` is always packaged with the systems that worked, and it is replaced by the one with every system as soon as the Mac jobs pass.
- The build now checks the `resources` folder first and says clearly what is missing (it also accepts a folder misspelled as `resourses`).
- The font file `resources/DejaVuSans-Bold.ttf` has to be in the repository: without it the packaging step stops with "Failed to read font file".

## v1.11.0
- Two new options in the mod's settings in Geode (not in the menu):
  - **MegaHack-like menu**: a flat dark panel, a clean font and gray buttons. It applies the next time you open the menu, and the animated backgrounds are off while it is on.
  - **Hide the round button**: the ball disappears completely. To open the menu, tap 5 times quickly in the top-left corner (outside of levels; it also works in the pause menu). Turn the option off to get the button back.

## v1.10.0
- New **Social** tab: type your names for 18 social networks (YouTube, X, Twitch, Discord, Instagram, TikTok, Facebook, Reddit, Telegram, Kick, Steam, GitHub, Spotify, SoundCloud, Snapchat, Bluesky, Threads, Pinterest). Tap *Copy comment*, post it on your GD profile, and everyone who has MegaMod sees round icons on your profile; tapping one asks first and then opens the link.
- The comment holds up to 140 characters, so about 10 networks fit; the tab shows the length while you type.
- Links are always built from a fixed address plus your name (letters, digits and . _ - only), so a comment cannot put a link of its own on a profile.

## v1.9.1
- iOS build fixed: the keyboard shortcuts (Keys tab) are not available on iOS because the game has no keyboard hook there, and the FMOD include that Geode's iOS bindings need is added by the CMake file.
- Now built for **Android, iOS, Windows and macOS** (the build makes one .geode with all of them).
- Some of the Bypass switches depend on functions the game does not have in every system, so there they do nothing: Unlock paths works on Android and macOS; Unlock shops (store items) on Android and Windows; Unlock vault and the Treasure Room part of Unlock shops on every system except iOS; Unlock music customizer and practice music on every system except iOS; Unlock main levels works everywhere (on iOS only when you press play). Everything else works the same on all four.

## v1.9.0
- New **Backgrounds** tab: choose the background of the menu: Original, Space, Rocky or RobTop. The pictures are cut to the inside of the panel (the rainbow edge stays) and move slowly by themselves. Your choice is saved.
- Spanish and Russian names: Fondos / Фоны.

## v1.8.0
- Bypass tab: new options **Unlock shops, Unlock paths, Unlock vault, Unlock main levels, Unlock music customizer and Unlock practice music** (all in English, Spanish and Russian). The tab is now a normal list of switches with 2 pages.
- Unlock practice music: the level's own song plays in practice mode (then turn on Practice Music Sync in the practice settings).
- The icons button is now the "Unlock all icons" switch of the same tab.

## v1.7.0
- Stats tab: new **Game stats** view (button at the bottom). Type how many **orbs, diamonds, demons, jumps and icons** you want and tap Apply. The boxes show your current numbers.
- Icons: the number you set means "the first N icons of every type are yours" (saved by the mod, kept by presets).
- The Stats tab no longer shows the "tap ?" hint, which had no rows to explain there.

## v1.6.1
- Fixed the tiny letters in Spanish and Russian: the font is now bigger and every text (titles, rows, buttons, messages, HUD) is sized to match the English one.
- Fixed the Bypass tab showing an old message (it could appear in the wrong language).

## v1.6.0
- New **Bypass** tab (last tab of the bar, in English, Spanish and Russian) with a button that unlocks every icon and color. The state (ON/OFF) is shown under the button; tap it again to turn it off.
- "Unlock all icons" moved from Misc to the Bypass tab (the saved setting is kept).

## v1.5.0
- The tabs are now a **vertical bar** on the left (7 visible, arrows above and below to slide it).
  The content moved to the right of the bar and was re-fitted; every position was checked so nothing overlaps.

## v1.4.0
- Cheats (noclip, jump hack, game speed) now work in every level: Safe mode is OFF by default.
  It uses a new setting, so an older saved Safe mode does not carry over. The Safe mode button still limits cheats to Practice and Test mode.
- New fun look for the menu: colorful panel with confetti, glows, a rainbow edge and floating stars and bubbles.
- Removed the macros (the Macro tab, recording, playback, import/export and click extrapolation).

## v1.3.0
- The mod is now named **MegaMod** (art and texts unchanged; the id is the same, so saved data is kept).
- **Clicks** tab: show clicks as a circle with a choosable color, size, opacity and time, plus quick colors.
- **StartPos** tab: switch between the start positions of a level.
- **Keys** tab: give keyboard keys to jump, open the menu, panic, macro, start positions and every on/off feature.
- Horizontal tab bar with arrows (11 tabs).
- Fixed: opacity of the ball was cut to 254 instead of 255 at 100%.

## v1.2.0
- New **Macro** tab: record your clicks, play them back, export (clipboard + file) and import (clipboard or saved file).
- **Click extrapolation** (Macro tab, page 2): saves recorded clicks a few ticks earlier to make up for input delay.
- Playback counts as a cheat, so Safe mode limits it to Practice and Test mode.
- HUD shows REC / PLAY while a macro is active.

## v1.1.0
- Safe mode button (two taps to turn it off) always visible at the bottom of the menu.
- English, Spanish and Russian (language button). Own font with Latin accents and Cyrillic.
- The ball can be dragged and its position is saved. "Reset ball" brings it back.
- The ball is hidden in levels and returns in the pause menu (can be turned off).
- Help text of each option appears under the rows instead of a popup.

## v1.0.1
- Fixed a build error in menu.cpp.

## v1.0.0
- First release, by EJB3.
