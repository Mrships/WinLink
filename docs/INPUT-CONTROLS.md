# Input controls: implementation, build and validation

## Behavior

The sharing Mac shows two 0.25–3.00 sliders (0.05 steps) and an inertia switch for each connected Windows computer. Profiles persist under `kvm.input_profiles`, keyed by the stable paired device ID. Both axes share the scroll multiplier. The source Mac and unconfigured computers keep their own speed.

Values preview while dragging. Releasing a slider writes settings and restarts the server once; clients reconnect using WinLink's existing direct/tunnel/relay paths. Reset removes only that device's profile and restores 1.00 / 1.00 / inertia on. Settings changes are serialized in the UI and guarded by the existing backend lock.

English and Simplified Chinese can be selected in Settings. The preference is saved in the normal settings file. UI localization keeps original text for reversible switching and explicitly protects device names, clipboard content, file names, paths and diagnostic logs. Native tray menus use the same saved preference. New UI strings belong in `src/webui/i18n.js`.

## Why the engine is patched

Stock Deskflow 1.27's `DESKFLOW_MOUSE_ADJUSTMENT` affects all remote computers. This fork adds a separate server-side, per-screen input extension without changing Deskflow's network protocol or the Windows client. The full modified engine source is shipped as `Deskflow-source.tar.gz` with its license.

`packaging/deskflow/input-profiles.patch` targets upstream **v1.27.0**, commit **081f6478e654a112168879e67a41ce7d7e4ae3af**. `WinLinkInputProfiles.h` implements per-axis fractional accumulation, bounded conversions and per-device profiles. WinLink passes validated profiles through `WINLINK_INPUT_PROFILES_V1` only to its server subprocess. The administrator helper validates the payload again. A binary feature marker prevents an ordinary engine from advertising working sliders.

The Mac event tap uses point deltas for continuous trackpad scrolling instead of discarding small movements as integer lines. It carries the macOS momentum-phase flag to the server. Native deceleration can be disabled per Windows device; a momentum stream is dropped if the target changes. Discrete wheel events retain Deskflow's existing conversion. There is no extra timer producing duplicate scroll momentum. macOS scrolling with inertia must be enabled to produce momentum events.

## Build the Mac engine

Prerequisites: Python 3.12, a C++20 compiler, CMake 3.24+, Ninja, Qt 6.7+ and OpenSSL 3. For example, use Homebrew Qt/OpenSSL and keep all source/build output below this checkout:

```sh
mkdir -p build
# Exact upstream version, separate from WinLink:
git clone --depth 1 --branch v1.27.0 https://github.com/deskflow/deskflow.git build/deskflow-src
python3 packaging/deskflow/apply.py build/deskflow-src
cmake -S build/deskflow-src -B build/deskflow-build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DSKIP_BUILD_TESTS=ON \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" \
  -DOPENSSL_ROOT_DIR="$(brew --prefix openssl@3)"
cmake --build build/deskflow-build -j4
cmake --install build/deskflow-build --prefix "$PWD/bin"
cp build/deskflow-src/LICENSE bin/Deskflow-LICENSE.txt
tar -czf bin/Deskflow-source.tar.gz --exclude=.git -C build/deskflow-src .
printf '%s\n' 'Deskflow v1.27.0 with WinLink input-profile changes. Complete modified source: Deskflow-source.tar.gz (included).' > bin/Deskflow-SOURCE.txt
# build_mac.sh includes bin/Deskflow.app and the source/license files:
sh build_mac.sh
```

Do not apply the patch twice to the same checkout. The patch checker fails rather than silently accepting a different engine version. The release workflow has the equivalent steps for Mac and Windows, and retains complete modified source in each distribution. The source Mac needs the enhanced engine; compatible existing Windows clients do not need a protocol update for these controls.

## Tests

```sh
python3 -m unittest discover -s tests -v
python3 -m compileall -q src
pip install playwright
playwright install chromium
python3 tests/ui_smoke.py
cmake -S tests/native -B build/input-tests -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build/input-tests
ctest --test-dir build/input-tests --output-on-failure
```

The browser checks exercise real DOM sliders and switches against an isolated native-API stand-in, including a pending-save redraw and a rejected save. Native checks execute the same C++ scaling/inertia implementation linked into the engine. They cannot establish real Windows application scrolling feel; test that on the actual Mac/Windows pair after installing the build.

Builds are unsigned/ad-hoc signed unless `WINLINK_SIGN_IDENTITY` is configured. Keep the original application available while trying a new build, and grant the new build Accessibility access if macOS requests it. The local test package targets Apple Silicon; the release workflow retains separate Intel and Windows builds.

## Command app switching (2026.12.16.1)

On the sharing Mac, the Mac/Windows shortcut-mode buttons reuse the persisted `kvm.swap_keys` preference. Mac mode enables per-Windows `command_switch` profiles. The server adapter releases the ordinary Command-to-Control mapping while using Alt-Tab, keeps Alt down while Command is held, maps backtick/tilde to reverse cycling, and releases injected modifiers on screen exit or disconnect. It restores the ordinary mapping before another Command chord such as copy. Windows mode passes through the original keys. The protocol and Windows client are unchanged. The additional native lifecycle tests cover forward/reverse, repeat, both Command keys, restoring copy/paste, physical key mapping and late key-up events.

## Pinch zoom and horizontal direction (2026.12.16.2)

Mac-to-Windows profiles carry `mac_input` and a persisted `pinch_zoom` toggle. The horizontal sign is converted only for those Windows profiles, after preserving per-axis fractions; vertical direction stays unchanged. A separate session event tap uses AppKit NSEvent magnification decoding while the existing HID tap continues handling keys and scrolling. On the local Mac, gesture events pass through. Relative magnification is accumulated into bounded Control+wheel steps, separately from scroll speed. The existing Windows protocol/client is retained; applications must support Control+wheel zoom. Synthetic Control is released immediately after each operation, and a physically held Control is left alone. Gesture cancellation, screen exit and target changes prevent unfinished pinch input from reaching another screen. Native tests exercise the production AppKit decoder with synthetic data only, and distinguish scrolling from magnification. Real trackpad feel still needs testing on the actual Mac/Windows pair.

## Distance resistance and paced zoom (2026.12.16.3)

`WINLINK_EDGE_DISTANCE_V1` carries a validated integer 0–300 to the server only; the UI default is 60. The elevated helper validates it again. `WinLinkEdgeResistance.h` arms on first contact and accumulates only later outward motion, separately for each edge and source/target pair. Retreat, returning to the interior, button transitions and computer changes reset pressure. There are no timers. macOS primary motion events now preserve raw CG mouse deltas even with a stationary, edge-clamped cursor; secondary motion is measured before pointer scaling. The distance represents input-motion pixels, not physical millimeters or scaled Windows display pixels.

Pinch output is limited to one 120-unit wheel step every 75 ms. Pending movement is bounded, dropped on gesture end/cancel or target change, and cleared on reversal. This avoids multi-level bursts without sending fractional wheel events that some browsers interpret as whole zoom commands. The engine does not promise continuous arbitrary zoom percentages in applications with preset zoom levels. Native and UI tests cover distance controls, invalid settings, reset boundaries and zoom pacing.
