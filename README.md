# Clock HMI (`hmi/`)

Stateless 720×1280 dual-round Qt6/QML front-end (`clock-hmi`) for `project-clock`. It talks exclusively to `org.bee.Clock` over QtDBus and owns no product rules or persistence.

## Rules

- **Stateless presentation only**: `clock-hmi` must own zero product rules, zero business-logic timers, and zero local persistence. It renders snapshots from `org.bee.Clock` and forwards user actions through `Dispatch()`.
- **Talk only to `org.bee.Clock`**: never call `org.bee.Store`, `org.bee.Audio`, `org.bee.Backlight`, `org.bee.Sensors`, or any other `org.bee.*` service directly. Media is always loaded through `org.bee.Clock.OpenMedia`.
- **Respect the HMI vs. Webapp boundary (D17)**:
  - **On the HMI**: active watchfaces, quick local controls (press-and-hold Volume & Brightness, Customize QR code, Notifications viewer, Version dialog, 2-second hold `DebugPanel`), and watchface navigation.
  - **In the Webapp** (reached via the scannable QR code for `webapp_url`): initial setup, App CRUD/reordering, and media upload/management.
- **Recover cleanly from `clock-core` restarts**: subscribe to `org.bee.Clock` signals *before* fetching the initial `GetState()`, ignore stale/out-of-order revisions, and resynchronize automatically via `QDBusServiceWatcher` without requiring an HMI restart.
- **Stay replaceable & renderer-portable**: keep C++/QML integration thin (`Client` + `src/qmlcomponents/`) and avoid GPU-only `QtQuick.Effects.MultiEffect` (which renders blank under `QT_QUICK_BACKEND=software` in the host simulator). Use `QPainter`-based `QQuickPaintedItem` components so rendering matches between simulator and target `eglfs`.

## Display Layout

Fixed 720×1280 canvas composed of two stacked circular panels: `UpperMainPanel` (watchfaces + `UpperMenuOverlay`) and `LowerMainPanel` (`PendulumPanel` / `EnvironmentPanel` + `LowerMenuOverlay`).

## Directory Layout

```text
hmi/
├── CMakeLists.txt
├── src/
│   ├── main.cpp                         # Thin entrypoint, QML registration & CLI parsing
│   ├── Client.{h,cpp}                   # QtDBus adapter exposed as `clockClient` context property
│   └── qmlcomponents/
│       ├── MediaImageProvider.{h,cpp}   # `image://media/<name>` via org.bee.Clock.OpenMedia FD
│       ├── RoundAnimatedImage.{h,cpp}   # QPainter + QMovie circular-clipped animated/static media
│       └── QrCodeItem.{h,cpp}           # QPainter QR code renderer using libqrencode
└── qml/
    ├── Main/Main.qml                    # Root 720×1280 window & overlay coordination
    ├── Components/                      # Reusable QML primitives (RingMenu, Clock, Pendulum,
    │                                    #   SevenSegmentDisplay, RoundProgressBar, RoundImage,
    │                                    #   NotificationOverlay, PanelTransition, etc.)
    ├── Panels/                          # Watchfaces & screens:
    │                                    #   WatchfacesPanel, ClockPanel, SevenSegmentPanel,
    │                                    #   CountdownPanel, RoundProgressBarPanel, CanaryPanel,
    │                                    #   DateFramePanel, PhotoFramePanel, PendulumPanel,
    │                                    #   EnvironmentPanel, UpperMainPanel, LowerMainPanel,
    │                                    #   UpperMenuOverlay, LowerMenuOverlay, SetupPanel,
    │                                    #   DebugPanel
    └── Resources/                       # Built-in default.gif and SVG/PNG icons
```

## QML / C++ Bridge

- **Context property**: `clockClient` (`Client*`) provides all reactive `Q_PROPERTY` bindings (active app metadata, colors, local time/date, duration breakdown, volume/brightness desired vs. actual, sensors, active toast, version, `serviceVersionsText`, `webappUrl`, `uptimeSeconds`) plus `Q_INVOKABLE` actions (`setVolume`, `setBrightness`, `nextApp`, `prevApp`, `dismissToast`, `setThemeColor`, `updateActiveAppColor`, `startSetup`, `completeSetup`, `refreshDiagnostics`, `refreshSensors`) and the `ticked(bool tickPhase)` signal used to synchronize `PendulumPanel`.
- **Registered QML types** (`import BeeMedia 1.0`):
  - `RoundAnimatedImage` — renders animated GIFs and static images from `org.bee.Clock.OpenMedia` with circular clipping.
  - `QrCode` — renders a scannable QR code for `clockClient.webappUrl`.
- **Image provider**: `image://media/<filename>` backed by `MediaImageProvider` calling `org.bee.Clock.OpenMedia`.

## CLI Options

```text
clock-hmi [--bus system|session]
          [--status-file PATH]
          [--set-volume PERCENT]
```

- `--bus`: `system` (default) or `session`.
- `--status-file`: writes the observed HMI view state as JSON on every update (used by headless automated simulator tests).
- `--set-volume`: dispatches an initial `set_volume` command on startup (test helper).

## Useful Things to Know

- **Software renderer compatibility (`QT_QUICK_BACKEND=software`)**: do **not** use GPU-only `QtQuick.Effects.MultiEffect` for circular masking or visual effects—it renders blank under the software backend used in the Docker simulator. Use `QPainter`-based `QQuickPaintedItem` components (`RoundAnimatedImage`, `QrCodeItem`) so rendering is identical in both the host simulator and target `eglfs`.
- **Press-and-hold controls**: Volume and Brightness in [`LowerMenuOverlay.qml`](./qml/Panels/LowerMenuOverlay.qml) use press-and-hold buttons (`60 ms` repeat timer with gray -> green color interpolation), not rotary knobs.
- **Hidden `DebugPanel`**: press and hold the Version entry in [`LowerMenuOverlay.qml`](./qml/Panels/LowerMenuOverlay.qml) for 2 seconds to open [`DebugPanel.qml`](./qml/Panels/DebugPanel.qml), which displays `clock-hmi`, `clock-core`, and all attached service versions/health along with live diagnostics.
- **Versioning**: `clock-hmi` embeds `BEE_VERSION` from [`../cmake/BeeVersion.cmake`](../cmake/BeeVersion.cmake) (`<tag>-<short-hash>[-dirty]`).
- **Dependencies**: Qt6 (`Core`, `Gui`, `Qml`, `Quick`, `DBus`), `libqrencode`, C++20 (`-Wall -Wextra -Wpedantic -Werror`).
- **Running interactively on host**:
  ```sh
  ./simulator/next/start.sh            # X11 interactive window + gateway on 127.0.0.1:18080
  ./simulator/next/start.sh --headless # Offscreen Qt + gateway only
  ```
- **Automated tests**: `sh simulator/next/test.sh` runs headless `clock-hmi` checks across `p2-core-hmi-audio`, `p3-store-core-audio-hmi`, `p4-gateway-hmi`, and `p5-p6-full-stack`.
- **Code style**: QML-specific C++ classes live in [`src/qmlcomponents/`](./src/qmlcomponents); full variable names (no abbreviations); C++ formatted with [`../.clang-format`](../.clang-format).
