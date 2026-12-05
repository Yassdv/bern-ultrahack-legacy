# Bern Ultrahack

Open-source mod menu for **Geometry Dash 2.2081** built on **Geode 5.11.2** (Windows).
Original code (MIT). Ideas inspired by existing open-source menus, no code copied.

Press **Tab** to open the menu. Right-click any hack (or click its three dots) for options, a keybind
and **Favourite** (adds it to the Favourites window). Default look: graphite windows with a small teal accent
mark on each title and a switch on each toggle (change it in Menu > Theme). Windows arrange themselves in columns
that fit your screen, and pack together while you search (Menu > Miscellaneous).

Unlocks in the Bypass window are local: the game is only told things are unlocked while the hack is on,
nothing is written to your save.

## Safe Mode

Every hack that changes physics, collision, speed, completion or stats is flagged `isCheat`.
While a cheat is active (or was active at any point during the attempt) nothing is saved:
progress, new bests, completions, coins, stats and achievements. GD's own test-mode path is reused, so
nothing is sent to the servers either.

- **Auto Safe Mode** (on by default). Turning it off also turns every cheat off.
- **Safe Mode**: always protect, even without cheats.
- **Disable Cheats**: switch every cheat off at once, settings kept.
- **Rulesets**: `Standard`, `Legit` (no cheats), `Strict Legit` (no cheats + the visual hacks that help you play) and your own JSON files in `config/yassdv.bern-ultrahack/rulesets/`.
- **Cheat Indicator**: green = legit, yellow = Safe Mode forced, red = cheated attempt.

Not implemented on purpose: anti-kick, server verification bypass, uploading unverified levels,
fake completions, leaderboard tampering, Verify Hack, Challenge Level, Treasure Room, Unlock Vaults.

## Display limits

- **FPS target / Unlock FPS**: sets the render rate only. Unlock = no cap at all (GPU at 100 %). VSync on still caps at the screen rate.
- **Vsync**: forces GD's own VSync option on or off; the driver can override it.
- **Physics TPS** (cheat): runs the physics in fixed steps of 1/TPS (default 360, 240 = vanilla, off).
  Same input = same result, but levels are built for 240: some timings, triggers and the percentage can differ
  (the percentage is rescaled for levels with a known length). Large lag spikes are capped at 0.25 s.
- **Frame Extrapolation**: frames between two physics ticks show the players and the camera ahead in time
  (visual only, real positions are restored before each tick). The ground, background and trails are not
  extrapolated, so they can lag by up to one tick.
- **Lock Delta** (cheat): every frame counts as exactly 1/FPS (1/240 when FPS is unlocked). The game runs slower
  when your PC can't keep up, but each frame is identical. Off by default, use with a stable FPS.
- **Real Time**: uses the real time between frames instead of cocos' estimate. Can't be combined with Lock Delta
  (Lock Delta wins). Big hitches (over 1 s) are ignored.
- **Borderless / Fullscreen**: opens GD's graphics options, where GD does the switch itself (switching directly broke the mouse input).
- **Speedhack** (cheat, 0.1x to 10x): only scales the game layer by default (menus stay normal). **Classic Mode**
  scales everything (menus, transitions, timers) like older speedhacks. Physics steps stay the same size, only
  their number per second changes, so results stay deterministic.
- **Speedhack Audio**: changes the music and sound pitch with the speed (chipmunk effect), no time stretch.

## Replay limits

- **Record / Play** are cheats (Safe Mode). Inputs are stored with their physics tick, so playback is the same at any FPS.
  Record your replay with the same Physics TPS you play it with (a warning shows when they differ).
- Recording starts at the next restart. In practice mode, dying removes the inputs after the checkpoint.
- The random seed is saved and reused on playback (option). Other things that change between attempts
  (other mods, settings like LDM) can still break a replay.
- **Formats**: `.gdr` is GDR v1 (MessagePack), `.json` has the same fields as text. Both load in either case.
  GDR 2 (binary) files are not supported.
- **Auto Clicker** (cheat): timed on physics ticks (same every attempt). Pattern: `1` = click, `0` = skip, e.g. `110`.
- **Click Between Frames** (Level window): uses the exact timestamps of Geode's raw input. Only the default keys work
  (click, Space, W, Up, A, D, Left, Right); custom GD keybinds are ignored. Clicking the in-level pause button also jumps.
  Don't use it together with another Click Between Frames mod.
- **Click on Steps** (option of Click Between Frames): each click goes to the physics tick it happened in.
- **Click Between Steps**: not done (it would need to split one physics tick in two).

## Build

GitHub Actions builds the `.geode` file on every push (Actions tab, artifact *Bern Ultrahack <version>*, with
`release-notes.md`). Locally: install the [Geode CLI and SDK](https://docs.geode-sdk.org/getting-started/), then `geode build`.

The parts that don't need the game (Safe Mode rules, hack data, replay files) have unit tests that run on Linux
in CI, with clang-tidy and a clang-format check on the files listed in `.format-files`:

```
cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
```

## Hacks

| Hack | Category | Status |
|---|---|---|
| Search | Bern Ultrahack (menu) | done |
| Auto-Select | Bern Ultrahack (menu) | done |
| Language | Bern Ultrahack (menu) | done |
| Theme | Bern Ultrahack (menu) | done |
| Interface Scale | Bern Ultrahack (menu) | done |
| Animations | Bern Ultrahack (menu) | done |
| Menu Key | Bern Ultrahack (menu) | done |
| Sort Interface (columns, automatic layout and width) | Bern Ultrahack (menu) | done (v1.3.0) |
| Favourites window (right-click > Favourite) | Bern Ultrahack (menu) | done |
| Miscellaneous | Bern Ultrahack (menu) | done |
| Choose Hack to Set | Keybinds | done |
| Choose Keybind | Keybinds | done |
| View Keybinds | Keybinds | done |
| Remove Keybinds | Keybinds | done |
| Disable in Editor | Keybinds | done |
| Ruleset | Cheat Safety | done |
| Disable Cheats | Cheat Safety | done |
| Auto Safe Mode | Cheat Safety | done |
| Safe Mode | Cheat Safety | done |
| Safe Mode Popup | Cheat Safety | done |
| Screenshot | Screenshot | done |
| Mode (Save & copy / Save / Copy) | Screenshot | done |
| Open Folder | Screenshot | done |
| Cheat Indicator | Status | done |
| Accurate Percentage | Cosmetic | done |
| Ball Rotation Bug | Cosmetic | not done |
| Classic Particles | Cosmetic | not done |
| Classic Pulse | Cosmetic | not done |
| Classic Wave Trail | Cosmetic | not done |
| Coin Shower | Cosmetic | not done |
| Frozen Animations | Cosmetic | done |
| Hide Pause Button | Cosmetic | done |
| Hide Pause Menu | Cosmetic | done |
| Hide Player | Cosmetic | done |
| Icon Randomiser | Cosmetic | partial (robot and spider keep your icon) |
| No Camera | Cosmetic | done |
| No Camera Zoom | Cosmetic | done |
| No Circle Effect | Cosmetic | done |
| No Dash Fire | Cosmetic | done |
| No Death Effect | Cosmetic | done |
| No Do Not Flip | Cosmetic | not done |
| No End Shake | Cosmetic | done |
| No Ghost Trail | Cosmetic | done |
| No Glow | Cosmetic | done |
| No Mirror | Cosmetic | done |
| No New Best Popup | Cosmetic | done |
| No Orb Ring | Cosmetic | done |
| No Particles (effect by effect) | Cosmetic | partial (effects sorted by .plist name, to check in game) |
| No Particles Classic | Cosmetic | not done |
| No Portal Circle | Cosmetic | done |
| No Portal Lightning | Cosmetic | done |
| No Pulse | Cosmetic | done |
| No Respawn Flash | Cosmetic | done |
| No Robot Fire | Cosmetic | done |
| No Shaders | Cosmetic | done |
| No Shake | Cosmetic | done |
| No Spider Dash | Cosmetic | done |
| No Swing Fire | Cosmetic | done |
| No Trail | Cosmetic | done |
| No Wave Pulse | Cosmetic | partial (to check in game) |
| No Wave Trail | Cosmetic | done |
| No Trail Behind Wave | Cosmetic | not done |
| Player 1 on Top | Cosmetic | done |
| Player on Top | Cosmetic | done |
| Show Total Attempts | Cosmetic | done |
| Solid Wave Trail | Cosmetic | done |
| StartPos Reset Camera | Cosmetic | done (to test) |
| Stop Triggers on Death | Cosmetic | done |
| Trail Always On | Cosmetic | done |
| Trail Cutting | Cosmetic | not done |
| Wave Pulse Size | Cosmetic | partial (to check in game) |
| Wave Trail on Death | Cosmetic | not done |
| FPS Counter | Status | done |
| CPS Counter | Status | done |
| Best Run | Status | done |
| Attempts | Status | done |
| Jumps | Status | done |
| Percentage | Status | done |
| Level Time | Status | done |
| Session Time | Status | done |
| Clock | Status | done |
| Frame Counter | Status | done |
| Position | Status | done |
| Velocity | Status | done |
| Dead | Status | done |
| Noclip Accuracy | Status | done |
| Noclip Deaths | Status | done |
| Replay State | Status | done |
| Testmode | Status | done |
| Hide Status | Status | done |
| Message (custom text) | Status | done |
| Status Settings (font, scale, opacity, colour, spacing) | Status | done |
| Allow Low Volume | Universal | done (to test) |
| Compact Lists | Universal | done again in v1.2.3 (to test) |
| Custom Background | Universal | done |
| Fast Chests | Universal | done |
| Load Audio to Memory | Universal | not done |
| Lock Cursor | Universal | done |
| Main Menu Play | Universal | done (to test) |
| No Music Fade Out | Universal | done (to test) |
| No Transition | Universal | done |
| Pitch Shifter | Universal | done |
| Thread Priority | Universal | done |
| Transition Customiser | Universal | done |
| Transparent Lists | Universal | partial (list background only) |
| Hide Endscreen Cheats | Interface | done |
| Hide Endscreen Extras | Interface | done |
| Hide Menu Snow | Interface | not done |
| Hide Iconic on Pause | Interface | not done |
| Low Latency Mode | Universal | done |
| Full Performance Mode | Universal | done |
| Orb Size (visual / hitbox, hitbox = cheat) | Level | done (fixed again in v1.3.0, to test) |
| Profiles (save, load, delete, clipboard share, keybinds) | Profiles | done |
| Show Hitboxes / Show Hitboxes on Death / Show Hitboxes Trail | Level / Practice | done (to test; no "Uncapped Editor Length") |
| Show Trajectory | Level / Practice | not done |
| Show Layout | Level / Practice | partial (hides decoration only) |
| Show Triggers | Level / Practice | not done |
| Frame Stepper | Level / Practice | done (cheat) |
| Smart StartPos | Level / Practice | done (no "Legacy Calculation") |
| StartPos Switcher | Level / Practice | done (fixed in v1.1.0, to test) |
| Practice Bug Fix | Level / Practice | partial (rotation + vertical speed) |
| Practice Music | Level / Practice | done (to test) |
| Replay Last Checkpoint | Level / Practice | not done |
| Collect Coins In Practice | Level / Practice | done (visual, not saved) |
| Checkpoint Limit Bypass | Level / Practice | done |
| Respawn Time | Level / Practice | done |
| Auto Kill | Level / Practice | done (to test) |
| Auto Pickup Coins (cheat) | Level / Practice | done |
| Auto Music Sync | Level / Practice | partial (levels without song triggers) |
| Auto Song Download | Level / Practice | done |
| Auto Deafen | Level / Practice | done |
| Allow Pause Buffering (cheat) | Level / Practice | done |
| Pause During Complete | Level / Practice | done (to test) |
| Random Seed | Level / Practice | done (cheat) |
| Confirm Exit / Full Reset / Normal / Practice / Reset | Level / Practice | done |
| Force Ice | Level / Practice | done (cheat, to test) |
| Force Platformer | Level / Practice | done (cheat, to test) |
| All Modes Platformer | Level / Practice | not done |
| Shipcopter | Level / Practice | not done |
| Jumpscare | Level / Practice | done |
| Noclip (cheat) | Level / Practice | done |
| Noclip Limits | Level / Practice | done |
| No Collision (cheat; Hazards / Solids / Slopes / Specials) | Level / Practice | partial (per type: to test) |
| Hitbox Multiplier (cheat) | Level / Practice | done |
| Jump Hack (cheat) | Level / Practice | done |
| Instant Complete (cheat) | Level / Practice | done (nothing is saved) |
| 0% Practice Complete | Level / Practice | not done (excluded: it is a fake completion) |
| Uncomplete Level | Utility | partial (percentages only) |
| Restart Level | Utility | done |
| Practice Mode | Utility | done |
| Settings | Utility | done |
| Resources / AppData | Utility | done |
| Toggle DevTools | Utility | done (needs DevTools mod) |
| P1 / P2 Click | Utility | done |
| FPS target | Display | done |
| Unlock FPS | Display | done |
| Physics TPS (cheat) | Display | done |
| Frame Extrapolation | Display | partial (players and camera only) |
| Vsync | Display | done |
| Lock Delta (cheat) | Display | done |
| Real Time | Display | done |
| Borderless | Display | done (opens GD's graphics options) |
| Fullscreen | Display | done (opens GD's graphics options) |
| Speedhack (cheat) | Speedhack | done |
| Speedhack Audio | Speedhack | done |
| Classic Mode | Speedhack | done |
| Record / Play (cheat) | Replay | done |
| Filename | Replay | done |
| Auto-save | Replay | done |
| Save (+ Load, replay list) | Replay | done |
| Clear & New | Replay | done |
| Delete | Replay | done |
| Open Folder | Replay | done |
| Gameplay Options | Replay | done |
| Convert (.json / .gdr) | Replay | done |
| Replay State | Replay (status line) | done |
| Auto Clicker (cheat) | Replay | done |
| Click Between Frames | Level | partial (fixed keys; freeze fixed in v1.2.0) |
| Click Between Steps | Replay | not done |
| Click on Steps (option of Click Between Frames) | Level | done |
| Accurate Save | Creator | done (writes levels to disk on every save) |
| Copy Hack | Creator | done |
| Custom Object Bypass | Creator | done |
| Default Song Bypass | Creator | done |
| Editor Extension | Creator | partial (camera 10x further; placing far away to check) |
| Free Scroll | Creator | done |
| Hide UI | Creator | done |
| Level Edit | Creator | done |
| Multiple Editor Trails | Creator | done |
| No C Mark | Creator | done |
| Place Over | Creator | partial (to check in game) |
| Smooth Editor Trail | Creator | done |
| Toolbox Button Bypass | Creator | partial (to check in game) |
| Trigger Value Bypass | Creator | partial (to check in game) |
| Slider Limit | Bypass | done |
| Text Length | Bypass | done (+ any character option) |
| Music Customiser | Bypass | done |
| Main Levels | Bypass | done |
| Keymaster | Bypass | not done (close to Unlock Vaults, which is excluded) |
| Unlock Icons | Bypass | done |
| Unlock Shops | Bypass | done |
| Crash Game | Utility | done (asks first) |
| Auto-Update | Utility | done (checks GitHub, opens the download page) |
| Contribute Translations | Utility | done (export / reload / folder / guide) |
| No Unfocus Pause | Universal | done (v1.2, to test) |
| Mute When Unfocused | Universal | done (v1.2, to test) |
| Background FPS Limit | Universal | done (v1.2, to test; never inside a level) |
| Cursor in Levels | Universal | done (v1.2, to test) |
| Keyboard Only | Universal | done (end screen fixed in v1.3.0) |
| Free Memory on Exit | Universal | done (v1.2, to test) |
| Force Low Detail Mode | Universal | done (v1.2, to test) |
| Hide Level Background | Universal | done (v1.2, to test) |
| Volume (music / SFX sliders) | Universal | done (v1.2, to test) |
| No Achievement Popups | Universal | done (v1.2, to test) |
| Click Debounce | Universal | done (v1.2, to test) |
| Pause Level on Open | Menu | done (v1.2) |
| Dim Background | Menu | done (v1.2) |
| Auto Checkpoints (practice) | Level | done (v1.2, to test) |
| Hide Attempts / Progress Bar / Percentage / Practice Buttons | Cosmetic | done (v1.2, to test) |
| Death Percent | Cosmetic | done (v1.2, to test) |
| Level Info, Frame Time, Speed / TPS, Deaths, Gamemode | Status | done (v1.2) |
| Input Display | Status | done (v1.2, to test) |
| Copy Level ID, Open on GDBrowser, Restart Game, Free Texture Memory | Utility | done (v1.2) |
| No Grid | Creator | done (v1.2, to test) |

## Credits

- [Geode](https://geode-sdk.org), [Dear ImGui](https://github.com/ocornut/imgui), [gd-imgui-cocos](https://github.com/matcool/gd-imgui-cocos)
- Roboto font (Apache License 2.0, `resources/fonts/LICENSE-Roboto.txt`)
