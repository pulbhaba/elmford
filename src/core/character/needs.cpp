#include "core/character/needs.hpp"

namespace fantasy::core {

NeedLevel progress_need(NeedLevel level, std::uint16_t rate_per_hour,
                        std::chrono::nanoseconds elapsed) noexcept {
    const NeedLevel start = clamp_need(level);
    if (elapsed <= std::chrono::nanoseconds::zero() || rate_per_hour == 0) {
        return start;
    }
    // Split into whole hours and a remainder so the products cannot overflow
    // 64 bits: rate <= 65535 and hours < 2.6e9, remainder < one hour (3.6e12 ns).
    constexpr std::int64_t hour_ns = 3'600'000'000'000;
    const std::int64_t ns = elapsed.count();
    const std::int64_t hours = ns / hour_ns;
    const std::int64_t remainder = ns % hour_ns;
    const std::int64_t loss = hours * rate_per_hour + remainder * rate_per_hour / hour_ns;
    return clamp_need(static_cast<std::int64_t>(start) - loss);
}

} // namespace fantasy::core
