# Bern Ultrahack — historical beta source

**Version 2.0.0-beta.1. Broken historical beta: not recommended for installation.**

This is a complete source snapshot for study of a C++ Geometry Dash mod menu and its early tests. It is not the current Ultrahack release. The implementation is exported unchanged from local Git commit `123a61003ace1060743c132aacab7de6af5ec8ff` (author date 26 October 2026). This archive was prepared on 5 December 2026; that is not evidence that the source was public in October. No backdated commits or artificial contribution history are included.

## Known defect

The subsequent beta.2 changelog explicitly warns that beta.1 could crash on launch because Safe Mode checks called one another recursively. **Do not install this snapshot into your normal game installation.** The bug has intentionally not been repaired here, so the historical source stays intact. See [archive status](docs/ARCHIVE_STATUS.md).

## Contents and license

The original implementation, tests, CMake files, mod manifest, logo and font are retained. The source's existing [MIT license](LICENSE), copyright Yassdv 2026, remains unchanged. The bundled Roboto font has its own Apache-2.0 license in `resources/fonts/LICENSE-Roboto.txt`. See [third-party notices](THIRD_PARTY_NOTICES.md).

No game executable, Geode SDK, compiled mod, credentials, saved games or current proprietary source is shipped. The original README is preserved as [historical documentation](docs/HISTORICAL_README.md); its functionality claims are historical descriptions, not new validation results.

## Build and study

The original mod targets Geometry Dash 2.2081 on Windows with Geode 5.11.2, CMake >=3.21 and C++23. Obtain the SDK separately if studying the full build; follow Geode's version-specific setup. Do not automatically install the resulting `.geode`: its mod ID is the same as other Ultrahack versions and could replace an existing installation.

The original standalone tests target Linux/GCC or Clang, CMake >=3.25 and the dependencies declared in `tests/CMakeLists.txt`:

```sh
cmake -S tests -B build-tests -DCMAKE_BUILD_TYPE=Debug
cmake --build build-tests --parallel 2
ctest --test-dir build-tests --output-on-failure
```

The preparation check configured the test project on Windows/MSVC but compilation failed on the historical GCC/Clang-only `-Wextra` flag. No test pass, sanitizer coverage, full-mod build or in-game compatibility is claimed. Original CI is retained under `docs/legacy-ci` as reference, not as an active workflow.

## Archive policy

This snapshot is provided as-is, with no promise of maintenance, compatibility or support. Study or fork it under its licenses. Newer private versions and unrelated projects are outside this repository. No use for verified records or leaderboard runs is endorsed. Do not rely on the broken Safe Mode implementation to protect game progress.
