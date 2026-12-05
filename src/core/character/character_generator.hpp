#pragma once

#include "core/character/character_spec.hpp"
#include "core/character/character_state.hpp"
#include "core/occupation/occupation.hpp"

#include <chrono>
#include <cstdint>
#include <vector>

namespace fantasy::core {

// A generated character: its immutable spec and initial mutable state.
struct GeneratedCharacter {
    CharacterSpec spec;
    CharacterState state;
};

// Stable system id used to derive each character's random stream with
// derive_stream (decision 0001). The value is never reused or changed.
inline constexpr std::uint64_t character_generation_system_id = 0x43484152ULL; // "CHAR"

// Generates `count` characters from `world_seed`.
//   - Character IDs are 0 .. count-1, so they are unique and stable.
//   - Each character draws only from derive_stream(seed, system, id), so the
//     result is a pure function of (seed, id, registry) and adding characters
//     never changes earlier ones.
//   - Draw order per character is fixed: attributes (enum order), skills
//     (enum order), then occupation.
//   - Attributes and skills are uniform in [rating_min, rating_max]; the
//     occupation is uniform over the registry's definitions (ascending ID);
//     the name is "Character <id>". State starts idle at `start_time`.
// Returns an empty vector when the registry has no occupations.
[[nodiscard]] std::vector<GeneratedCharacter>
generate_characters(std::uint64_t world_seed, std::size_t count, const OccupationRegistry& registry,
                    std::chrono::nanoseconds start_time = std::chrono::nanoseconds{0});

} // namespace fantasy::core
