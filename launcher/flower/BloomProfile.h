// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cstdint>

namespace Bloom {
enum class Mode { Competitive, MaximumFps, Balanced };
struct Profile {
    int minMiB, maxMiB, renderDistance, simulationDistance, particles;
    double entityScale;
    bool entityShadows;
    bool valid() const { return maxMiB >= 2048; }
};
// Conservative heap budgets leave room for Windows, native allocations and other applications.
// Never change GC flags, OS priorities or system settings.
constexpr Profile recommend(Mode mode, std::uint64_t total, std::uint64_t available)
{
    const int target = mode == Mode::Balanced ? 4096 : 3072;
    const auto totalBudget = total > 4096 ? total - 4096 : 0;
    const auto freeBudget = available > 1536 ? available - 1536 : 0;
    auto max = static_cast<int>(std::min({std::uint64_t(target), totalBudget, freeBudget, total / 2}));
    max = max / 256 * 256;
    if (mode == Mode::MaximumFps) return {512, max, 6, 5, 2, .5, false};
    if (mode == Mode::Competitive) return {512, max, 8, 5, 1, .75, false};
    return {512, max, 12, 8, 0, 1.0, true};
}
// Heuristic starting point, not a hardware benchmark: fewer logical threads
// favour lower chunk/entity work. Unknown CPU data falls back to Competitive.
constexpr Mode suggestedMode(int threads, std::uint64_t total, std::uint64_t free)
{
    if (threads > 0 && threads <= 4) return Mode::MaximumFps;
    if (threads <= 8 || recommend(Mode::Balanced, total, free).maxMiB < 4096)
        return Mode::Competitive;
    return Mode::Balanced;
}
}

#include <string>
#include <string_view>
#include <array>

namespace Bloom {
struct OptionsResult {
    std::string bytes;
    int changed = 0;
};
// Edit only existing exact keys; preserve unknown options, line order and line endings.
inline OptionsResult rewriteOptions(std::string_view original, const Profile& p)
{
    const std::array<std::pair<std::string_view, std::string>,5> values{{
        {"renderDistance", std::to_string(p.renderDistance)},
        {"simulationDistance", std::to_string(p.simulationDistance)},
        {"particles", std::to_string(p.particles)},
        {"entityDistanceScaling", p.entityScale == .5 ? "0.5" : p.entityScale == .75 ? "0.75" : "1.0"},
        {"entityShadows", p.entityShadows ? "true" : "false"}
    }};
    OptionsResult out;
    while (!original.empty()) {
        const auto newline = original.find('\n');
        const auto length = newline == std::string_view::npos ? original.size() : newline;
        auto raw = original.substr(0,length);
        auto content = raw;
        const bool cr = !raw.empty() && raw.back() == '\r';
        if (cr) content.remove_suffix(1);
        const auto colon = content.find(':');
        bool matched = false;
        if (colon != std::string_view::npos) {
            for (const auto& [key,value] : values) {
                if (content.substr(0,colon) != key) continue;
                if (content.substr(colon+1) != value) ++out.changed;
                out.bytes.append(key).append(":").append(value);
                if (cr) out.bytes.push_back('\r');
                matched = true;
                break;
            }
        }
        if (!matched) out.bytes.append(raw);
        if (newline == std::string_view::npos) break;
        out.bytes.push_back('\n');
        original.remove_prefix(length+1);
    }
    return out;
}
}
