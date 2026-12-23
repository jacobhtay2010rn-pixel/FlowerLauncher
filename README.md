# Flower Launcher • 0.7.0 development preview

Flower Launcher is an **independent, unofficial fork** of Prism Launcher for Minecraft Java Edition. It is not endorsed by or affiliated with Prism Launcher, Mojang or Microsoft.

Upstream source: https://github.com/PrismLauncher/PrismLauncher
Pinned upstream revision: `40dc36e340238f6966c5f343d2ecd05712079fbc`.
The original notices and GPL-3.0-only license remain in this source tree; see LICENSE, COPYING.md and UPSTREAM-README.md.
Flower's new source code is GPL-3.0-only. Original Sakura icon artwork in the Flower-specific files is available under CC BY-SA 4.0, consistent with upstream asset licensing. Recoloured Material assets retain upstream licensing; see launcher/resources/sakura/ATTRIBUTION.md.

## What's implemented in this prototype

- Native Prism-based C++/Qt launcher, retaining its instance grid and controls, game metadata, Java management, import/export and native mod management architecture.
- Separate application name, binary name (`flowerlauncher.exe` on Windows), application identifier and normal data directory. Use the Flower root; do not point both launchers at the same writable directory.
- Sakura palette, dark glass-inspired controls, original blossom app icon and Sakura icon theme. Existing icons remain available as fallbacks.
- Original Midnight Blossom photographic-style backdrop, a new accessible empty library with direct client creation controls, and configurable full cherry blossoms (default), mixed blossoms and petals, or petals alone (0–36 particles), three movement speeds, and adjustable particle size. Animation uses cached artwork and petal sprites with configurable 30, 60 or 120 updates per second targets. It stops updating when the launcher is inactive, hidden or Minecraft is running. Density 0 disables animated particles.
- Bloom Engine button: opt-in Fabric 1.21.11 profiles for Competitive PvP, Extreme FPS and Balanced. It derives conservative heap recommendations from physical/free RAM and sets per-instance memory overrides. When Minecraft has already created options.txt, it changes only existing renderDistance, simulationDistance, particles, entityDistanceScaling and entityShadows keys after explicit confirmation. Original options get a timestamped backup. It does not touch other settings, the registry, JVM collector flags, mods, VSync or system priorities.
- All upstream API defaults for Microsoft, CurseForge and Imgur are cleared; the upstream updater and news are disabled. The inherited API settings allow an approved, separately registered Microsoft client ID and CurseForge key.

## Version 0.7: Prism launch bridge

**Play via Prism** is an optional integration while independent Microsoft app registration and approval remain pending. Install and initialise the official Prism Launcher separately; it alone signs into Microsoft. Open the bridge, select its executable and data folder (containing prismlauncher.cfg), open Prism, add your licensed account, and import the Flower pack. Choose the newly imported instance folder from the chosen Prism data root's default instances directory, then launch via Prism's official CLI. A separate benchmark-enabled variant is imported only when the user selects local logging; the ordinary Flower pack stays unchanged. The bridge reads only instance metadata and bounded game logs, not account files, and displays recent FPS and p99 frame-time samples. It recommends Bloom settings but does not automatically modify external instances, copy credentials, share data directories or synchronise installations. Custom Prism instances directories are not supported by this first bridge. See https://prismlauncher.org/wiki/getting-started/command-line-interface/.

## Version 0.6: Sakura Elite

The Bloom dashboard now shows the last 30 measured log samples as separate FPS and p99 frame-time graphs, automatically refreshed every three seconds while open. These are not instantaneous FPS values; the Flower mod must be installed and its optional logging enabled. No samples are fabricated. A conservative preset suggestion uses logical CPU threads and available RAM, not a predictive benchmark; Extreme FPS and Competitive disable entity shadows when that option already exists. All other existing profile/backup safeguards remain.

The Sakura library uses larger gradient cards with instance status, and the empty library offers an engine shortcut. Flower Effects adds 30/60/120 FPS animation targets (actual rate depends on hardware and OS), opacity and wallpaper brightness, and separately switchable quiet hover/click audio on Windows. Animation uses elapsed time and remains paused when the app is inactive or a game is running. The original blossoms and image are retained.

## Version 0.5: Bloom Engine dashboard

Open **Bloom Engine** even without an instance selected to see detected CPU, GPU, physical/free RAM and previews of the three presets. RAM budgets use available memory; the CPU and GPU are displayed for reference, not used to predict FPS. Select a ready, stopped Fabric 1.21.11 instance to apply a profile. The existing backup and confirmation safeguards still apply.

The dashboard can open the native Mods page for the selected instance. Benchmark settings can create an opt-in local configuration for the bundled Flower Client mod or open an existing configuration for editing. After playing, press Refresh to read the latest measured average FPS, p99 frame time and p99-equivalent FPS sample from the selected instance's latest.log. This is not a live overlay or cross-session history. No data is uploaded, and no FPS improvement is guaranteed. Microsoft sign-in still needs a separately approved application ID.

## Version 0.4: Midnight Blossom

The 0.4 preview redesigns the home screen, toolbar, instance cards, palette and account guidance. Microsoft account sign-in requires an approved Microsoft application ID. In an existing development build, open Settings → APIs → Microsoft Authentication, enter the approved client ID and restart. Do not enter a password or client secret.

## Version 0.3: Flower Client and Bloom performance pack

**Flower Client is not Lunar Client and has no Lunar files or dependencies.** The previous .mrpack was a generic Modrinth pack archive; Windows may have associated that file extension with Lunar or another installed launcher. This version is delivered as an explicit instance import ZIP rather than a double-clickable modpack association.

Use **Flower Client** on the Flower Launcher toolbar to create a fresh, separate Fabric 1.21.11 instance. The native importer reads the bundled ZIP and downloads the pinned third-party releases from Modrinth. The ZIP also contains our own compiled Flower Client mod and original Sakura instance icon. Existing instances are never modified.

You can also test the client in Prism: select **Add Instance → Import**, then browse to `launcher/resources/sakura/packs/Flower-Client-1.21.11.zip`. Select the ZIP directly; do not double-click it and do not extract it before importing.

### Original Flower Client module

- A separately compiled Java 21 Fabric client-only mod, named **Flower Client** (mod ID `flower_client`).
- Original 1024 × 256 Flower title artwork, CLIENT edition label, flower icon and splash text.
- Flower Client window-title prefix, via exact Fabric intermediary 1.21.11 method mappings.
- Optional local frame-statistics logging. Edit `config/flower-client.properties` inside the instance and set `benchmark.logFrameStats=true`, then restart. The module reports measured average FPS, p99 frame time and p99-equivalent FPS to the regular Minecraft log every five seconds. It resets on long gaps; no telemetry is uploaded. Benchmark logging is off by default. `branding.windowTitle=false` disables the custom window prefix.
- Both mixin targets were checked against Yarn/intermediary mappings and the actual Minecraft 1.21.11 client class signatures. Java compilation, class-file format and independent timing tests passed; mixins and textures have not yet been tested in a live authenticated game session. Branding injectors are optional, so a missing injection does not deliberately hard-fail the game.
- No combat automation, account bypass, custom Minecraft binaries, or third-party launcher is included.

The client source is under `flower/client`. With Java 21 and Python available, rebuild it with:

```bash
python flower/client/build_client.py --output Flower-Client-0.3.0-1.21.11.jar
python flower/pack/assemble_client_pack.py Flower-Client-0.3.0-1.21.11.jar
python flower/tests/pack_test.py
```

The build script verifies the exact pinned ECJ, Fabric Loader and Mixin dependency hashes. The ZIP only embeds original Flower assets and our mod; the other mods remain external pinned downloads.

The locked pack contains 7 performance-related mods and 2 dependency libraries:

| Mod | Locked release |
|---|---|
| Sodium | mc1.21.11-0.8.15-fabric |
| Lithium | mc1.21.11-0.21.4-fabric |
| FerriteCore | 8.2.0-fabric |
| ImmediatelyFast | 1.14.4+1.21.11-fabric |
| Entity Culling | 1.12.3 |
| More Culling | 1.6.2 |
| Dynamic FPS | 3.11.6 |
| Fabric API | 0.141.7+1.21.11 |
| Cloth Config API | 21.11.169+fabric |

The pack uses Fabric Loader 0.20.1. All nine versions are listed as stable releases for Fabric/Minecraft 1.21.11 by Modrinth. Their actual downloaded JAR bytes matched the reported sizes and SHA-1/SHA-512 hashes, and the required dependencies listed by Modrinth were resolved. Prism's metadata endpoints also returned Minecraft 1.21.11 (Java 21) and Fabric Loader 0.20.1 successfully. The pack contains a manifest and the original Flower JAR/icon, but no third-party mod JARs or Minecraft files. Individual mod authors retain their respective licenses; links, license IDs and version IDs are in `flower-bloom-lock.json`.

These checks do not prove that the client launches, that mods work in combination, or that the pack increases FPS on your hardware. ModernFix and Noisium were intentionally omitted because the queried Modrinth projects advertised no matching Fabric 1.21.11 release.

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

Add `-RunTests -Portable` for a portable package with CTest verification. The script fetches the pinned submodules, builds and installs the app into `dist\FlowerLauncher`. Open `flowerlauncher.exe` there once the build succeeds. If you distribute a build, distribute the matching complete corresponding source under GPL-3.0-only and preserve notices. Do not publish an untested preview as a stable release.

### Build using GitHub Actions (no local compiler required)

The source includes a separate Flower-specific Windows x64 CI workflow in `.github/workflows/flower-windows.yml`. It configures Qt, MSVC and Java, verifies the bundled manifest, compiles and runs tests, deploys a portable runtime, and checks that the installed binary exits successfully on `--version` before uploading a development artifact. It has not yet been executed; no GitHub repository or CI runner was authorised in the development environment.

1. Create your own GitHub fork of the upstream PrismLauncher repository (retain its license and notices).
2. In the extracted source repository, add your fork as a new remote (replace YOUR-NAME with your username): `git remote add flower https://github.com/YOUR-NAME/PrismLauncher.git`.
3. Push the Flower branch: `git push -u flower HEAD:flower-preview-0.3`. If Git rejects the shallow history, fetch the complete upstream history with `git fetch --unshallow origin` and try again. Never push to Prism's upstream repository.
4. Enable Actions on your fork. The workflow runs on pushes to Flower preview branches; if needed, set the Flower branch as the default branch and use **Actions → Flower Launcher Windows x64 → Run workflow**.
5. Once the workflow actually succeeds, download **FlowerLauncher-Windows-x64** under the run's Artifacts, unzip it, and run `flowerlauncher.exe`. A Microsoft Visual C++ x64 Redistributable may be needed on machines without the runtime. The artifact is unsigned and built without upstream API credentials; use a properly authorised registration through the settings for sign-in.
6. When distributing binaries, also distribute matching corresponding source and license notices as required by GPL-3.0-only. A build identifier is saved as SOURCE-COMMIT.txt.

If the runner fails, provide its build log for diagnosis; no Windows binary is included in this source preview.

### Using the preview

1. Create/import an instance. Select **New Flower Client** to use the packaged performance configuration, or create your own Minecraft **1.21.11** Fabric instance. For existing Prism instances, export a ZIP from Prism and import it into Flower rather than sharing the same mutable root.
2. Configure an authorised Microsoft account. The development build cannot sign in without a valid app registration. Do not bypass Minecraft entitlement checks.
3. Select the instance and click **Bloom Engine**. Review and confirm the RAM and graphics profile.
4. On a fresh instance, after the first game run, close the game and apply the profile again to tune existing graphics options.
5. Use **Flower Effects** to configure petal density/speed. Change memory under Edit Instance → Settings / Java and graphics in game. To restore graphics, stop Minecraft, copy the generated options.txt.flower-*.bak over options.txt after retaining the desired current backup.
6. The New Flower Client workflow installs the curated mods into a new instance through the inherited importer; it does **not** inject or replace mods in existing instances. For existing instances use the Mods page.

## Local tests performed

Flower Client Java 21 compilation completed, FrameStats independent tests passed, actual Minecraft client method signatures matched Yarn/intermediary mappings, and the final import ZIP was checked against the compiled JAR hash. The full Windows C++/Qt launcher remains uncompiled in this environment.

```bash
g++ -std=c++20 -Wall -Wextra -Werror flower/tests/bloom_test.cpp -o bloom-test
./bloom-test
```

Offline pack validation: `python flower/tests/pack_test.py`. To reproduce the network verification and regenerate the exact pack, run `python flower/pack/build_pack.py` (downloads temporary bytes to RAM and refreshes only the pinned lock), then assemble the client pack again.

Standalone tests passed for RAM budget safety over a range of total/free memory values and for the graphics settings transform, including preserving CRLF, unknown lines, no final newline and idempotence. Resource XML and archive contents were checked. This is not equivalent to building or testing Qt/Minecraft.

## Roadmap

- Build Windows x64, test fresh profile startup, instance import, Fabric 1.21.11, API registration, mod downloads and Minecraft launch.
- Test Flower layout at different DPI and window sizes, visual accessibility and pause behaviour.
- Add dynamically refreshed version-aware mod recommendations for other game versions, Java-runtime selection checks, reversible preset history, more flower themes, and measured FPS / 1% low / frametime benchmarking via an optional Fabric companion mod.
- Establish an independent release/update channel with signed builds.

No FPS gains are claimed until A/B tests measure them on actual Minecraft hardware. The engine is first-stage configuration optimisation, not a rendering replacement.
