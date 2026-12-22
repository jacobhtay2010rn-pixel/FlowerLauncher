# Flower Launcher • 0.1 development preview

Flower Launcher is an **independent, unofficial fork** of Prism Launcher for Minecraft Java Edition. It is not endorsed by or affiliated with Prism Launcher, Mojang or Microsoft.

Upstream source: https://github.com/PrismLauncher/PrismLauncher
Pinned upstream revision: `40dc36e340238f6966c5f343d2ecd05712079fbc`.
The original notices and GPL-3.0-only license remain in this source tree; see LICENSE, COPYING.md and UPSTREAM-README.md.
Flower's new source code is GPL-3.0-only. Original Sakura icon artwork in the Flower-specific files is available under CC BY-SA 4.0, consistent with upstream asset licensing. Recoloured Material assets retain upstream licensing; see launcher/resources/sakura/ATTRIBUTION.md.

## What's implemented in this prototype

- Native Prism-based C++/Qt launcher, retaining its instance grid and controls, game metadata, Java management, import/export and native mod management architecture.
- Separate application name, binary name (`flowerlauncher.exe` on Windows), application identifier and normal data directory. Use the Flower root; do not point both launchers at the same writable directory.
- Sakura palette, dark glass-inspired controls, original blossom app icon and Sakura icon theme. Existing icons remain available as fallbacks.
- Custom stylised cherry blossom tree drawn into the instance viewport, with configurable falling petals (0–36) and three movement speeds. Frames are capped at 20 updates per second. It stops updating when the launcher is inactive, hidden or Minecraft is running. Density 0 disables animated particles.
- Bloom Engine button: opt-in Fabric 1.21.11 profiles for Competitive PvP, Maximum FPS and Balanced. It derives conservative heap recommendations from physical/free RAM and sets per-instance memory overrides. When Minecraft has already created options.txt, it changes only existing renderDistance, simulationDistance, particles and entityDistanceScaling keys after explicit confirmation. Original options get a timestamped backup. It does not touch other settings, the registry, JVM collector flags, mods, VSync or system priorities.
- All upstream API defaults for Microsoft, CurseForge and Imgur are cleared; the upstream updater and news are disabled. The inherited API settings allow an approved, separately registered Microsoft client ID and CurseForge key.

## Windows build (not yet verified)

This ZIP is **source**, not a Windows installer or executable. The development environment used to produce it has a Linux C++ compiler but lacks the Qt development kit, CMake and Windows compiler. The full application and Minecraft login/launch have not been built or tested.

### Prerequisites

- Windows 10/11 x64, Visual Studio 2022 Build Tools (Desktop development with C++), a recent MSVC compiler supporting C++23.
- Git, CMake 3.28+, Ninja, JDK 17 for building the inherited launcher Java tools.
- Qt 6.8+ for MSVC x64 (Qt 6.11.2 is the version targeted by the pinned upstream CI), with Qt Network Authorization, SVG and Image Formats components. Use the matching MSVC Qt build.
- Network access for submodules and vcpkg dependencies. Java for the game itself is separate; select the runtime required by Minecraft metadata through the launcher's Java manager.

Extract the entire ZIP, keeping its hidden `.git` directory. Open the **x64 Native Tools Command Prompt for VS 2022**, start PowerShell from it, and run:

```powershell
cd FlowerLauncher
.\build-windows.ps1 -QtRoot "C:\Qt\6.11.2\msvc2022_64"
```

If you have an approved Microsoft application registration for Flower Launcher, pass its public client ID with `-MicrosoftClientId`, otherwise leave blank for the branded development build. The fork requires its own properly registered redirect URI(s) for the inherited auth flow, including the appropriate loopback and/or Flower scheme; an app ID alone does not guarantee Minecraft authentication approval. Do not reuse Prism's application registration. The API defaults can also be changed through the launcher API settings. No client secret should be shipped in a desktop application.

The script fetches the pinned submodules, builds and installs the app into `dist\FlowerLauncher`. Open `flowerlauncher.exe` there once the build succeeds. If you distribute a build, distribute the matching complete corresponding source under GPL-3.0-only and preserve notices. Do not publish an untested preview as a stable release.

### Using the preview

1. Create/import an instance. Select Minecraft **1.21.11** and Fabric. For existing Prism instances, export a ZIP from Prism and import it into Flower rather than sharing the same mutable root.
2. Configure an authorised Microsoft account. The development build cannot sign in without a valid app registration. Do not bypass Minecraft entitlement checks.
3. Select the instance and click **Bloom Engine**. Review and confirm the RAM and graphics profile.
4. On a fresh instance, after the first game run, close the game and apply the profile again to tune existing graphics options.
5. Use **Flower Effects** to configure petal density/speed. Change memory under Edit Instance → Settings / Java and graphics in game. To restore graphics, stop Minecraft, copy the generated options.txt.flower-*.bak over options.txt after retaining the desired current backup.
6. Use the existing Mods page to choose compatible versions of Sodium, Lithium, FerriteCore, ImmediatelyFast and Entity Culling if you wish. The preview does **not** automatically install these mods.

## Local tests performed

```bash
g++ -std=c++20 -Wall -Wextra -Werror flower/tests/bloom_test.cpp -o bloom-test
./bloom-test
```

Standalone tests passed for RAM budget safety over a range of total/free memory values and for the graphics settings transform, including preserving CRLF, unknown lines, no final newline and idempotence. Resource XML and archive contents were checked. This is not equivalent to building or testing Qt/Minecraft.

## Roadmap

- Build Windows x64, test fresh profile startup, instance import, Fabric 1.21.11, API registration, mod downloads and Minecraft launch.
- Test Flower layout at different DPI and window sizes, visual accessibility and pause behaviour.
- Add version-aware performance mod recommendations/installation with explicit review, Java-runtime selection checks, reversible preset history, more flower themes, and measured FPS / 1% low / frametime benchmarking via an optional Fabric companion mod.
- Establish an independent release/update channel with signed builds.

No FPS gains are claimed until A/B tests measure them on actual Minecraft hardware. The engine is first-stage configuration optimisation, not a rendering replacement.
