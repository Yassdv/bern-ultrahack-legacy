# Changelog

## v2.0.0-beta.1
First private beta build of Bern Ultrahack 2.0 (groundwork, no gameplay change yet).
- Unit tests for the Safe Mode rules, the hack data and the replay files (.gdr and .json), run on every push with
  address and undefined-behaviour checks, plus clang-tidy and a formatting check.
- Replay files: JSON starting with a byte order mark or spaces now loads.
- Auto-Update skips beta builds (they come from the private repository).
- Build artifacts are named after the version and come with release notes taken from this changelog.

## v1.3.0
- Fix: Retry / Exit could not be clicked on the level complete screen with Keyboard Only on. Keyboard Only (and
  Cursor in Levels, Lock Cursor, the StartPos keys) now only act while the level is really being played: not when
  paused, not on the end screen. Keyboard Only only drops presses, so a click started in the pause menu is never stuck.
- Fix: Orb Size did not stay on every orb. The size is now applied again every frame on top of whatever scale GD
  gives the orb (music pulse, triggers, respawn), so it holds everywhere and all the time.
- New menu look: neutral graphite windows, plain title bars with a small accent mark, thinner borders, smaller
  switches, options dots only on hover. Corner rounding is reset once to the new default.
- Automatic layout: windows rearrange themselves when one is collapsed, expanded or grows, when the game window is
  resized, and while searching (results are packed together, the saved layout comes back when the search is cleared).
- Automatic width: window width fits the screen (fewest columns that fit the screen height). Both are options in
  Menu > Miscellaneous.
- Code review fixes:
  - Practice Bug Fix works together with Checkpoint Limit Bypass (it saved nothing when both were on).
  - Frame Stepper: "Step Frame" presses made while it is off no longer pile up.
  - Auto Music Sync no longer fights the practice song (it only syncs in practice with Practice Music on).
  - Icon Randomiser: with "Icons" off, only the colours change (the cube icon was still randomised).
  - Speed / TPS status line showed the wrong speed; it now shows the real Speedhack speed, only when it applies.
  - Best Run no longer starts from the last level's percentage.
  - FPS Target / Unlock FPS: turning both off gives GD its own FPS setting back.
  - Click Between Frames respects Keyboard Only.
  - Saved settings and imported profiles are checked: out-of-range values can no longer crash the menu.
  - The menu also rearranges itself when only the window width changes.
- The "MegaHack Legit" ruleset is now called "Strict Legit" (same rules, your choice is kept).

## v1.2.6
- Geode index guidelines: added the mod logo (logo.png), fixed the tags ("cheat" instead of "cheats", 4 tags max),
  moved the repository link to "links.source", expanded about.md and added the Roboto license file.

## v1.2.5
- Fix: the search box disappeared as soon as a search matched something in the Menu window, so the query could
  no longer be edited. The search box now always stays at the top of the Menu window while searching.
- Esc in the search box clears the search.

## v1.2.4
- Noclip: the screen flashes on every would-be death (Flash on Death, colour and opacity options, red by default).
- Show Hitboxes on Death no longer shows up on Noclip hits ("Show with Noclip" is now off by default).

## v1.2.3
- Compact Lists is back: smaller level rows in search results, saved levels and My Levels. It uses GD's own
  compact level row and only changes the row height (row height option). The list type is no longer changed,
  which was what crashed v1.0.1. Profile comments are left out: GD's comment list has its own compact button.

## v1.2.2
- Fix: Orb Size only resized orbs after a death, and only the ones already passed. GD redraws orbs every frame
  (music pulse), which undid the size. The size now goes through that same render scale, so every orb is resized
  as soon as the level loads, all the time.

## v1.2.1
- Fix: no clicks in levels when Bern's Click Between Frames ran next to another CBF mod. Ours now stays off when
  syzzi's Click Between Frames is installed, and it only replaces the game's input when it really received it.

## v1.2.0
- Fix: Click Between Frames froze the game. It registered its own raw input window, which took the mouse and
  keyboard away from GD. It now uses the timestamps Geode already gives every input.
- Click Between Frames moved to the Level window; Click on Steps is now its option.
- New default look: night-blue windows, teal accent, rounded corners, a thin accent border and line under each
  title, titles on the left, a switch on each toggle and three dots for options. Existing settings switch to it once.
- 30 new hacks: No Unfocus Pause, Mute When Unfocused, Background FPS Limit, Cursor in Levels, Keyboard Only,
  Free Memory on Exit, Force Low Detail Mode, Hide Level Background, Volume sliders, No Achievement Popups,
  Click Debounce, Pause Level on Open, Dim Background, Auto Checkpoints, Hide Attempts, Hide Progress Bar,
  Hide Percentage, Hide Practice Buttons, Death Percent, Level Info, Frame Time, Speed / TPS, Deaths, Gamemode,
  Input Display, Copy Level ID, Open on GDBrowser, Restart Game, Free Texture Memory, No Grid (editor).

## v1.1.0 (MegaHack options)
- Fix: StartPos Switcher read the start positions before the level finished loading (2.2081 loads objects over
  several frames). Smart StartPos had the same problem. Both now wait for the level to be loaded.
- StartPos Switcher like MegaHack: Q / E by default (changeable in its options), arrows and "2/5" at the bottom,
  Quick Switch, Allow in Rated Levels, Disable in Practice, Switch After Death, Hide Interface, Interface Scale.
- CPS Counter lights up on every click and while a button is held (colour option).
- Cheat Indicator no longer covers the status lines of its corner.
- New: Show Hitboxes on Death (Show with Noclip, Show Death Object), Show Hitboxes Trail (Draw Length, Require
  Show Hitboxes, Trail Opacity, Highlight Half-ticks), Frame Extrapolation, StartPos Reset Camera.
- MegaHack options: No Particles effect by effect, Noclip Limits (Accuracy Limit / Death Limit), No Collision
  (Hazards, Solids, Slopes, Specials), Smart StartPos (Gamemode, Speed, Size, Mirror portals), Icon Randomiser
  (Icons, Colours).
- New ruleset "MegaHack Legit".

## v1.0.2
- Fix: crash when opening a level list (saved or online levels). Compact Lists swapped the list type and GD
  built list cells for level rows; the hack is removed.
- Boot guard: if a launch freezes or crashes before the main menu, the next launch turns off the hacks that touch
  the window, timing or threads (FPS/TPS, VSync, Speedhack, Click Between Frames, Low Latency, Thread Priority,
  Pitch Shifter, Lock Cursor, Custom Background, Full Performance) and shows a notification.

## v1.0.1
- Fix: the Fullscreen / Borderless / Windowed buttons could leave the game with no mouse input, even after a
  restart. They are replaced by one button that opens GD's graphics options.
- Windows are now laid out automatically like MegaHack: columns across the whole screen, applied once on update
  and again when the game window is resized (option). "Sort Interface" re-applies it.

## v1.0.0 (Phase 8 and complete menu)
- Creator: Accurate Save (levels written to disk on every save), Copy Hack, Custom Object Bypass,
  Default Song Bypass, Editor Extension, Free Scroll, Hide UI, Level Edit, Multiple Editor Trails, No C Mark,
  Place Over, Smooth Editor Trail, Toolbox Button Bypass, Trigger Value Bypass.
- Bypass (local only, nothing written to your save): Slider Limit, Text Length (+ any character), Music Customiser,
  Main Levels, Unlock Icons, Unlock Shops.
- Utility: Crash Game (asks first), Auto-Update (checks GitHub at startup) + Check for Updates,
  community translations (export template, reload, folder, guide in TRANSLATING.md).
- Earlier phases completed: No Pulse, Frozen Animations, Checkpoint Limit Bypass, Allow Pause Buffering (cheat),
  Collect Coins In Practice, Auto Pickup Coins (cheat), Smart StartPos, Auto Music Sync, Custom Background,
  Compact Lists.
- Menu: Favourites window (right-click a hack > Favourite), version shown in the main window title.
- Not done: Keymaster (close to the excluded Unlock Vaults), 0% Practice Complete (fake completion, excluded),
  Frame Extrapolation, Click Between Steps, Show Trajectory, Show Triggers and a few cosmetics (see README).

## v0.7.0 (Phase 7: replay and clicks)
- Replay bot (cheat, Safe Mode): Record / Play tick by tick, practice checkpoints supported, random seed saved.
- Files: Filename, replay list (double-click to load), Load, Save (.gdr or .json), Auto-save (on completion,
  optional on quit), Clear & New, Delete, Convert (.gdr <-> .json), Open Folder.
- Gameplay Options: ignore your clicks while playing, use the replay seed, restart when Play starts, TPS warning.
- Status: Replay State (recording / playing, frame, inputs).
- Auto Clicker (cheat): CPS, hold %, pattern, player 1 / 2 / both.
- Click Between Frames (raw input thread) and Click on Steps.
- Not done: Click Between Steps.

## v0.6.0 (Phase 6: display and speedhack)
- Display: FPS target, Unlock FPS, Vsync (force on / off), Physics TPS (cheat, fixed steps up to 2000 Hz),
  Lock Delta (cheat), Real Time, Borderless / Fullscreen / Windowed buttons.
- Speedhack (cheat, 0.1x to 10x) with Classic Mode (whole game) and Speedhack Audio (pitch follows speed).
- Limits of each setting documented in the README ("Display limits").
- Not done: Frame Extrapolation.

## v0.5.0 (Phase 5: level, practice, utility)
- Cheats (Safe Mode): Noclip (both / P1 / P2) + Noclip Limits (max deaths, min accuracy), No Collision,
  Hitbox Multiplier (player / solids / hazards), Jump Hack, Instant Complete, Frame Stepper (+ Step Frame),
  Random Seed, Force Ice, Force Platformer.
- Level / practice: Show Hitboxes (only on death, player trail), Show Layout (hides decoration),
  StartPos Switcher (arrows or keybinds), Practice Bug Fix (rotation + vertical speed), Practice Music,
  Respawn Time, Auto Kill, Auto Song Download, Auto Deafen (Discord shortcut), Pause During Complete,
  confirmation popups (Exit, Full Reset, Reset, Normal, Practice), Jumpscare (custom picture supported).
- Status: Noclip Accuracy, Noclip Deaths.
- Utility: Uncomplete Level (percentages), Restart Level, Practice Mode, Settings, Resources, AppData,
  Toggle DevTools, P1 / P2 Click.
- Not done: Show Trajectory, Show Triggers, Smart StartPos, Replay Last Checkpoint, Collect Coins In Practice,
  Checkpoint Limit Bypass, Auto Pickup Coins, Auto Music Sync, Allow Pause Buffering, All Modes Platformer,
  Shipcopter, 0% Practice Complete.

## v0.4.0 (Phase 4: performance, orb size, profiles)
- Profiles: save every hack setting under a name (keybinds optional), load (button or double-click), delete,
  copy to the clipboard / import from the clipboard to share, open the profiles folder.
- Low Latency Mode: waits for each frame to be displayed (no driver frame queue) + optional 1 ms timer.
- Full Performance Mode: turns on every FPS-saving hack at once and restores your previous settings when off.
- Orb Size: visual size (cosmetic) and hitbox size (cheat, triggers Safe Mode), applied each attempt.

## v0.3.0 (Phase 3: status, universal, interface)
- Status overlay: lines stacked in any corner, global font / scale / opacity / colour / spacing,
  per-line position and format (`{}` = value), custom message, Hide Status.
- Status lines: FPS, CPS (with best and total), Best Run, Attempts (session or total), Jumps, Percentage
  (decimals), Level Time, Session Time, Clock (12/24 h), Frame Counter, Position, Velocity, Dead, Testmode.
- Universal: Allow Low Volume, Fast Chests, Lock Cursor, Main Menu Play, No Music Fade Out, No Transition,
  Pitch Shifter, Thread Priority, Transition Customiser, Transparent Lists (list background only).
- Interface: "Safe Mode: completion not saved" line on the end screen + Hide Endscreen Cheats,
  Hide Endscreen Extras.
- Not done: Noclip Accuracy / Deaths (phase 5), Replay State (phase 7), Compact Lists, Custom Background,
  Load Audio to Memory, Hide Menu Snow, Hide Iconic on Pause.

## v0.2.0 (Phase 2: cosmetic)
- 35 cosmetic hacks: Accurate Percentage, Hide Pause Button / Menu, Hide Player, Icon Randomiser, No Camera,
  No Camera Zoom, No Circle Effect, No Dash Fire, No Death Effect, No End Shake, No Ghost Trail, No Glow,
  No Mirror, No New Best Popup, No Orb Ring, No Particles, No Portal Circle, No Portal Lightning,
  No Respawn Flash, No Robot Fire, No Shaders, No Shake, No Spider Dash, No Swing Fire, No Trail,
  No Wave Trail, No Wave Pulse, Wave Pulse Size, Player on Top, Player 1 on Top, Show Total Attempts,
  Solid Wave Trail, Stop Triggers on Death, Trail Always On.
- Not done yet (need in-game research): Ball Rotation Bug, Classic Particles / Pulse / Wave Trail, Coin Shower,
  Frozen Animations, No Do Not Flip, No Particles Classic, No Pulse, No Trail Behind Wave,
  StartPos Reset Camera, Trail Cutting, Wave Trail on Death.

## v0.1.0 (Phase 1: core)
- Central hack registry (id, name, category, type, default, keybind, `isCheat`) with automatic saving.
- ImGui menu: one window per category, collapsible and draggable, global fuzzy search with Auto-Select,
  interface scale (auto-bigger on 1440p/4K), open/close animation, "Sort Interface", 7 theme presets,
  custom accent colour, rainbow accent, background opacity, rounding.
- Keybinds: set from any hack (right-click) or from the Keybinds window, list / remove, disable in editor,
  configurable menu key (Tab by default).
- Safe Mode: Auto Safe Mode, forced Safe Mode, Safe Mode popup, Disable Cheats, rulesets (Standard, Legit,
  custom JSON), Cheat Indicator.
- Screenshot: save as PNG, copy to clipboard, or both. The menu is never in the picture.
- Languages: English, French.
