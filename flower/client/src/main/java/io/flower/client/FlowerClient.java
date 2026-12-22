// SPDX-License-Identifier: GPL-3.0-only
package io.flower.client;

import net.fabricmc.api.ClientModInitializer;
import net.fabricmc.loader.api.FabricLoader;
import java.io.IOException;
import java.io.Reader;
import java.io.Writer;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardOpenOption;
import java.util.Properties;

/** Original Flower client-side identity and optional frame-time logging. */
public final class FlowerClient implements ClientModInitializer {
    public static final String NAME = "Flower Client";
    public static final String VERSION = "0.3.0";
    private static final System.Logger LOG = System.getLogger("FlowerClient");
    private static volatile boolean titleEnabled = true;
    private static volatile boolean benchmarkEnabled = false;
    private static final FrameStats FRAMES = new FrameStats(8192, 5_000_000_000L);

    @Override public void onInitializeClient() {
        Path file = FabricLoader.getInstance().getConfigDir().resolve("flower-client.properties");
        Properties p = new Properties();
        p.setProperty("branding.windowTitle", "true");
        p.setProperty("benchmark.logFrameStats", "false");
        try {
            Files.createDirectories(file.getParent());
            if (!Files.exists(file)) {
                try (Writer w = Files.newBufferedWriter(file, StandardOpenOption.CREATE_NEW)) {
                    p.store(w, "Flower Client settings. Restart Minecraft after editing. Benchmarking logs local frame statistics; no data is uploaded.");
                }
            } else {
                try (Reader r = Files.newBufferedReader(file)) { p.load(r); }
            }
        } catch (IOException | IllegalArgumentException e) {
            LOG.log(System.Logger.Level.WARNING, "Using default Flower settings: " + e.getMessage());
            p.clear();
        }
        titleEnabled = Boolean.parseBoolean(p.getProperty("branding.windowTitle", "true"));
        benchmarkEnabled = Boolean.parseBoolean(p.getProperty("benchmark.logFrameStats", "false"));
        LOG.log(System.Logger.Level.INFO, NAME + " " + VERSION + " initialised; benchmark logging " + (benchmarkEnabled ? "on" : "off"));
    }

    public static String title(String original) {
        if (!titleEnabled || original == null || original.startsWith(NAME)) return original;
        return NAME + " | " + original;
    }

    public static void frame() {
        if (!benchmarkEnabled) return;
        FrameStats.Result r = FRAMES.frame(System.nanoTime());
        if (r != null) {
            LOG.log(System.Logger.Level.INFO, String.format(java.util.Locale.ROOT,
                "Bloom benchmark: %.1f average FPS · %.1f p99-equivalent FPS · %.2f ms p99 · %d frames (rolling window)",
                r.averageFps(), r.p99EquivalentFps(), r.p99Millis(), r.frames()));
        }
    }
}
