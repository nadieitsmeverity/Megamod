# MegaMobile by EJB3 (Geode mod, GD 2.2081, Geode v5)

A touch-friendly mod menu. Mod id: `ejb3.megamobile`. All code is original; it was written by learning
from how existing menus are organized, not by copying them.

## How to use it
Tap the floating **MM** ball to open the menu. **Drag** the ball anywhere; its position is saved
(the **Reset ball** button at the bottom brings it back). While you play a level the ball is hidden;
it comes back when you pause (you can turn that off in Misc) and in every menu.

The menu has 13 tabs in a **vertical bar** on the left; the arrows above and below it slide the bar up and down
(7 tabs are visible at a time, the open tab is a little bigger).
It works with toggles, +/- buttons and pages (no scrolling):
**Player, Visual, Perf, HUD, Misc, Clicks, StartPos, Keys, Presets, Stats, Bypass, Backgrounds, Social**. Tap **?** on a row and its explanation appears under the rows.
Your choices are saved automatically (`megamobile-config.txt` in the mod's save folder).

**Bottom buttons (always visible):**
- **Safe mode: ON/OFF** (left). **OFF by default**: noclip, jump hack and game speed work in every level, not only
  in Practice mode. Turn it ON to limit them to Practice and Test mode. To turn it back OFF you tap twice (the first
  tap only shows a warning). Turning it ON is one tap.
- **Language** (center): English, Espanol, Russian. Changes the whole menu and the HUD.
- **Reset ball** (right).

## Languages
English, Spanish and Russian. English uses the game's own fonts. For Spanish and Russian the mod
builds its own font from DejaVu Sans Bold (free license, see `LICENSE-DejaVu.txt`) because the game's
fonts do not cover Cyrillic reliably. If that font could not be built, the mod falls back to the game's fonts
(Russian letters could then look empty: use English).

## Features (32 options + 3 hidden settings)
**Player**
- Noclip (+ **Noclip min accuracy %**: if your accuracy in the attempt falls under it, you can die again)
- Jump hack
- Game speed 0.10 to 1.00 (slow motion for practice)
- Custom respawn time (+ Respawn time in seconds)

**Visual**: No glow (applies to objects placed from then on; restart the level), No shaders, No particles,
No death effect, Hide player, No camera triggers, No mirror

**Perf**: Auto Low Detail (turns LDM on when you open a level page), **Eco mode** (when FPS falls under the
Eco target, shaders and new particles switch off until it recovers), Eco target FPS

**HUD** (top-left of the level): Show FPS, Show session stats, Show noclip accuracy, Cheat indicator

**Stats tab**: attempts, deaths, furthest death, last deaths, and your **hot zone** (the 5% stretch of the
level where you die most). Reset button included.

**Presets**: Panic (everything off), Practice, Performance, Minimal visuals. Presets never turn on a cheat
and never change the ball, the language or the Safe mode switch.

**Stats tab**: this session's numbers, plus a **Game stats** view where you type the orbs, diamonds, demons, jumps and icons you want and tap Apply.

**Social tab**: type your names for 18 social networks, copy the comment and post it on your GD profile. Players with MegaMod see round icons next to your profile (they ask before opening a link). Up to 140 characters, about 10 networks.

**Backgrounds tab**: pick the menu background (Original, Space, Rocky, RobTop); it is saved and moves slowly.

**Bypass tab** (2 pages of switches, all local to your device): unlock all icons and colors, shops, paths, vault, main levels, the music customizer and the practice music.

**Misc**: **Safe mode** (off by default; ON limits cheats to Practice and Test mode),
ball size / opacity / show-in-pause.

## Clicks tab (Show clicks)
Draws a circle where you tap the screen, in menus and in levels. It fades out and grows a little.
- **Page 1:** Show clicks on/off, circle size, opacity, time, and a row of 8 ready-made colors (tap one).
- **Page 2:** red, green and blue (0-255, steps of 5) and a preview circle with the real color and size.
The circle never blocks your tap: the touch always goes through to the game.

## StartPos tab (change start position)
Shows the start positions (StartPos objects) of the level you are in and lets you move between them
(Previous / Next). The first one after the last is the normal start of the level.
- It only works inside a level, so open the menu from the pause menu (the ball shows there).
- If the level is paused, the change is applied as soon as you resume. With a key (see Keys) it is immediate.
- Switching starts the level in **test mode**, which does not save progress.
- Levels without StartPos objects say so.

## Keys tab (key binds)
Give any keyboard key to an action: tap **Set**, then press the key (**Esc** cancels). **X** clears it.
Actions: Jump player 1, Jump player 2, Open menu, Panic (all off),
StartPos previous / next, and **every on/off feature** (noclip, jump hack, no glow, show clicks...).
Toggling by key shows a short message at the top of the screen.
- One key belongs to one action: if you give it to a second one, the first loses it and the menu tells you.
- A bound key stops doing its normal game action (the mod uses it and does not pass it on).
- Safe mode is not on the list on purpose: it always needs the two taps in the menu.
- Needs a keyboard (a physical or Bluetooth one on a phone, or a PC). Keys are saved in the config file.
- Key names follow the game's key codes (letters, numbers, F1-F12, arrows, Space...); an unusual key
  shows as "Key N".

## Name
The mod is now called **MegaMod** (the name shown in Geode). The id stays `ejb3.megamobile`, so your saved
settings and keys are kept. The art and the texts inside the menu are unchanged.

## Look
The menu has its own animated look: a purple-to-teal panel with confetti, colored glows and a rainbow edge,
and little stars and bubbles that float slowly behind the buttons. If the background image is missing for any
reason, the normal game panel is used instead.

## What is deliberately NOT included
I left out features whose purpose is to fake or force results, or to bypass the game's protections:
instant level completion, verify/"anti-cheat" bypasses, and shop or online unlocks. Cheats now work in every
level (Safe mode is off by default). If you use them in normal runs, remember that cheating there is
your responsibility.

## Honest limits
- It cannot contain "every function of every menu": the menus I studied have between 8,000 and 41,000
  lines each. This is a solid, organized base with a registry that makes adding features simple.
- Missing compared to big menus: hitboxes, frame stepper, startpos switcher, video recording, keybinds,
  macros and bots. Say which ones you want and I add them in the next version.
- Written for Geode 5.11.2 / GD 2.2081 using function signatures confirmed in a mod that works on that
  version, but I could not compile or run it here. If the build fails, send me the first error lines.
- Speed under 1.00 slows the whole game during levels (not while paused); sound speed is not changed.
- "No glow" and "Auto Low Detail" depend on game fields I verified exist; effects vary per level.

## Build with GitHub Actions (no PC needed)
1. Upload everything in this folder to a repository. If the hidden `.github` folder does not upload from
   your phone, use Add file > Create new file, type `.github/workflows/build.yml` as the name and paste
   that file's content.
2. Open the Actions tab and wait for "Build MegaMobile" (5-10 minutes).
3. Download the "Build Output" artifact, unzip it and put `ejb3.megamobile.geode` in Geode's mods folder.
   The first build also generates the Spanish/Russian font, so it can take a little longer.

## If the build fails
- Geode v5 needs C++23 (already set in CMakeLists.txt).
- "mod.json geode version" mismatch: set `"geode"` in mod.json to the SDK version shown in the log and
  make sure your installed Geode is at least that version.
- A compile error on a function or class name: send the first error lines of the log.

## Tests
`tests/test_logic.cpp` tests the registry, presets, config file, stats and HUD text on any PC:
`g++ -std=c++23 -o t tests/test_logic.cpp && ./t`

## Files
`src/logic.hpp` pure logic and all texts in 3 languages (tested) - `src/state.hpp` shared state and save file -
`src/hooks.cpp` all game hooks - `src/menu.cpp` floating ball and menu.
To add a feature: add one line to `kDefs` and one enum value in `logic.hpp` (same position), then read it
with `mm::vals().on(mm::F::YourFeature)` in a hook. The menu builds its rows from the table by itself.

## Options in Geode's settings

Open Geode, find MegaMod and tap its settings (gear):

- **MegaHack interface**: the button, the key and the corner taps open dark windows side by side, one per group of options (like the Mega Hack menu). Tap an option to switch it on or off; on an option with a number, tap the left side of its line to lower it and the right side to raise it (the middle shows what it does). The first window, "Mega Hack", has the classic menu and its other tabs (Stats, Keys, StartPos, Backgrounds, Social) and the language. Tap empty space (or the back button) to close. The classic menu gets a flat dark look too.
- **Hide the round button**: hides the round MM button completely. Then 5 quick taps in the top-left corner of the screen open the menu (menus and pause menu, not while playing). Turn it off to get the button back.
- **Key to open the menu**: pick a letter (A-Z) or F1-F12 of a keyboard and it opens the menu, also when the button is hidden. It only opens the menu, it never closes it. You can also bind any key to "Open menu" in the Keys tab.

## Versions

- **v2.0.0 and newer**: Geode 6.0.0 and Geometry Dash 2.2091.
- **v1.11.1**: Geode 5.11.2 and Geometry Dash 2.2081 (keep it in another branch if you still need it).

## Platforms

MegaMod is built for **Android (32 and 64 bit) and Windows**; the GitHub build makes one `.geode` with both. The menu, the cheats, the stats, the social tab and the backgrounds are the same on both. A few Bypass switches use game functions that exist on one system only:

| Switch | Android | Windows |
| --- | --- | --- |
| Unlock icons | yes | yes |
| Unlock main levels | yes | yes |
| Unlock paths | yes | no |
| Unlock shops (store items) | yes | yes |
| Unlock shops (Treasure Room) and vault | yes | yes |
| Unlock music customizer / practice music | yes | yes |
| Social tab and icons on profiles | yes | yes |
| Keyboard shortcuts and the key to open the menu | with a keyboard | yes |
