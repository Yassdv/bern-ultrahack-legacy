# Status and verification limits

- Exact historical source: v2.0.0-beta.1, commit 123a61003ace1060743c132aacab7de6af5ec8ff.
- Known startup recursion: documented by subsequent local commit 4041237 and its beta.2 changelog. This is historical evidence, not a crash reproduced during preparation. No broken module was loaded into the game.
- Standalone Windows test configuration completed; MSVC compilation fails with D8021: invalid numeric argument /Wextra. Historical test flags require GCC/Clang. Sources and assertions were not changed to force a pass.
- Full mod build, Linux CI, sanitizers and live-game behavior were not qualified.
- Implementation bytes are compared with the selected Git archive. Packaging-only differences are documented in SOURCE_PROVENANCE.json and the root review report.
- The current mod and its configuration were never installed, replaced or launched by this preparation.
