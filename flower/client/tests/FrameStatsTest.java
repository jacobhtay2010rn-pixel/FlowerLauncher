// SPDX-License-Identifier: GPL-3.0-only
package io.flower.client;

public final class FrameStatsTest {
    private static void require(boolean b) { if (!b) throw new AssertionError(); }
    public static void main(String[] args) {
        FrameStats s = new FrameStats(1024, 1_000_000_000L);
        require(s.frame(0) == null);
        FrameStats.Result r = null;
        for (int i = 1; i <= 100; i++) { var next = s.frame(i * 10_000_000L); if (next != null) r = next; }
        require(r != null && r.frames() == 100);
        require(Math.abs(r.averageFps() - 100) < 0.001);
        require(Math.abs(r.p99EquivalentFps() - 100) < 0.001);
        require(Math.abs(r.p99Millis() - 10) < 0.001);
        require(s.frame(4_000_000_000L) == null);
        require(s.frame(4_010_000_000L) == null);
        FrameStats bounded = new FrameStats(4, 40_000_000L);
        bounded.frame(0);
        bounded.frame(10_000_000L);
        bounded.frame(20_000_000L);
        bounded.frame(30_000_000L);
        FrameStats.Result b = bounded.frame(50_000_000L);
        require(b.frames() == 4 && Math.abs(b.averageFps() - 80.0) < 0.001);
        require(Math.abs(b.p99Millis() - 20.0) < 0.001);
        System.out.println("PASS Flower Client frame timing, p99, pause reset, bounded storage.");
    }
}
