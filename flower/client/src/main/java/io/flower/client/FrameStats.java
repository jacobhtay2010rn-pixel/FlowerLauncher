// SPDX-License-Identifier: GPL-3.0-only
package io.flower.client;

import java.util.Arrays;

/** Samples real frame intervals. No allocations on normal frame sampling. */
public final class FrameStats {
    public record Result(double averageFps, double p99EquivalentFps, double p99Millis, int frames) {}
    private final long[] samples;
    private final long reportInterval;
    private int count, next;
    private long previous, lastReport;
    private boolean started;

    public FrameStats(int capacity, long reportIntervalNanos) {
        if (capacity < 2 || reportIntervalNanos <= 0) throw new IllegalArgumentException();
        samples = new long[capacity];
        reportInterval = reportIntervalNanos;
    }

    public Result frame(long now) {
        if (!started) {
            previous = lastReport = now;
            started = true;
            return null;
        }
        long duration = now - previous;
        previous = now;
        // Reset when returning from a long pause/suspension rather than reporting misleading lows.
        if (duration <= 0 || duration >= 2_000_000_000L) {
            count = next = 0;
            lastReport = now;
            return null;
        }
        samples[next] = duration;
        next = (next + 1) % samples.length;
        if (count < samples.length) count++;
        if (now - lastReport < reportInterval || count < 2) return null;
        lastReport = now;
        long[] sorted = Arrays.copyOf(samples, count);
        Arrays.sort(sorted);
        double sum = 0.0;
        for (long v : sorted) sum += v;
        long p99 = sorted[Math.min(count - 1, (int) Math.ceil(count * 0.99) - 1)];
        return new Result(1_000_000_000.0 * count / sum, 1_000_000_000.0 / p99, p99 / 1_000_000.0, count);
    }
}
