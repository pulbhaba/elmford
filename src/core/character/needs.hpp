#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace fantasy::core {

// Fixed-scale integer for needs (decision 0004). One unit is one thousandth
// ("permille") of the scale; no floating point is used.
//
// A need level measures *satisfaction*: need_max (1000) is fully satisfied
// (1.0, for example fed or rested) and need_min (0) is fully depleted.
// Levels fall over elapsed world time and are restored by activities.
using NeedLevel = std::uint16_t;

inline constexpr NeedLevel need_min = 0;
inline constexpr NeedLevel need_max = 1000;

enum class Need : std::uint8_t {
    hunger,
    rest,
};
inline constexpr std::size_t need_count = 2;

// Depletion per need, in scale units lost per world-hour (a world-hour is
// 3600 world-seconds of simulation time). Indexed by `Need`.
using NeedRates = std::array<std::uint16_t, need_count>;

// Documented defaults: hunger empties from full in 20 world-hours, rest in 40.
inline constexpr NeedRates default_need_rates{50, 25};

// Clamps any integer to [need_min, need_max].
[[nodiscard]] constexpr NeedLevel clamp_need(std::int64_t value) noexcept {
    if (value < need_min) {
        return need_min;
    }
    if (value > need_max) {
        return need_max;
    }
    return static_cast<NeedLevel>(value);
}

// Threshold boundaries, all inclusive on the stated side:
//   satisfied: level >= need_satisfied_at (600)
//   urgent:    level <= need_urgent_at    (300)
//   critical:  level <= need_critical_at  (100)
// Levels from 301 to 599 are neither satisfied nor urgent. Every critical
// level is also urgent. A level above need_max is never valid; callers clamp.
inline constexpr NeedLevel need_satisfied_at = 600;
inline constexpr NeedLevel need_urgent_at = 300;
inline constexpr NeedLevel need_critical_at = 100;

[[nodiscard]] constexpr bool is_satisfied(NeedLevel level) noexcept {
    return level >= need_satisfied_at;
}
[[nodiscard]] constexpr bool is_urgent(NeedLevel level) noexcept {
    return level <= need_urgent_at;
}
[[nodiscard]] constexpr bool is_critical(NeedLevel level) noexcept {
    return level <= need_critical_at;
}

// Pure progression: the level after `elapsed` world time has passed at
// `rate_per_hour` units lost per world-hour. The result depends only on the
// arguments (never on wall-clock time), uses integer math, and is clamped to
// [need_min, need_max]. The input level is clamped first. Negative elapsed
// time is treated as zero. The loss is truncated to whole units, so callers
// should advance by the needs cadence (decision 0003) rather than in
// arbitrarily small slices.
[[nodiscard]] NeedLevel progress_need(NeedLevel level, std::uint16_t rate_per_hour,
                                      std::chrono::nanoseconds elapsed) noexcept;

} // namespace fantasy::core
