#pragma once

#include "core/character/needs.hpp"
#include "core/inventory/inventory.hpp"
#include "core/simulation/stable_id.hpp"

#include <array>
#include <chrono>
#include <optional>

namespace fantasy::core {

// What a character is doing, as a coarse state. Selection logic that chooses
// between these belongs to the settlement feature, not to this type.
enum class BehavioralState : std::uint8_t {
    idle,
    working,
    eating,
    resting,
};

// The current activity: its behavioral state and the simulation time at which
// it started. An idle character still has a current activity (idle).
struct Activity {
    BehavioralState behavior{BehavioralState::idle};
    std::chrono::nanoseconds started_at{0};
};

// Outcome of a CharacterState operation. Anything other than `ok` leaves the
// state unchanged (and produces no state from `create`).
enum class CharacterStateResult {
    ok,
    invalid_character,  // the character ID is the invalid sentinel
    invalid_occupation, // the occupation ID is the invalid sentinel
    negative_time,      // the start time is negative
    time_regression,    // the start time precedes the current activity's start
};

// Mutable character state. It refers to its immutable CharacterSpec only by
// CharacterId and never edits the spec. It holds no UI or renderer data.
// All changes go through the methods below, which keep these invariants:
//   - the character and occupation IDs are valid;
//   - every need level is within [need_min, need_max];
//   - the current activity start time is non-negative and never moves backward.
// Occupation validity is checked as an ID only; whether it exists in a
// registry is the caller's concern.
class CharacterState {
public:
    // Starts idle at `start_time`, with full needs and an empty inventory.
    [[nodiscard]] static CharacterStateResult create(CharacterId character, OccupationId occupation,
                                                     std::chrono::nanoseconds start_time,
                                                     std::optional<CharacterState>& out);

    [[nodiscard]] CharacterId character() const noexcept { return character_; }
    [[nodiscard]] OccupationId occupation() const noexcept { return occupation_; }
    [[nodiscard]] const Activity& activity() const noexcept { return activity_; }
    [[nodiscard]] BehavioralState behavioral_state() const noexcept { return activity_.behavior; }
    [[nodiscard]] NeedLevel need(Need which) const noexcept {
        return needs_[static_cast<std::size_t>(which)];
    }
    [[nodiscard]] const Inventory& inventory() const noexcept { return inventory_; }
    // The inventory enforces its own invariants through its checked operations.
    [[nodiscard]] Inventory& inventory() noexcept { return inventory_; }

    [[nodiscard]] CharacterStateResult set_occupation(OccupationId occupation) noexcept;
    // Stores `level` clamped to the need scale.
    void set_need(Need which, std::int64_t level) noexcept;
    // Replaces the current activity. `now` must not precede the current start.
    [[nodiscard]] CharacterStateResult begin_activity(BehavioralState behavior,
                                                      std::chrono::nanoseconds now) noexcept;

private:
    CharacterState(CharacterId character, OccupationId occupation,
                   std::chrono::nanoseconds start_time);

    CharacterId character_;
    OccupationId occupation_;
    std::array<NeedLevel, need_count> needs_;
    Inventory inventory_;
    Activity activity_;
};

} // namespace fantasy::core
