#pragma once

#include "core/simulation/stable_id.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

namespace fantasy::core {

// Fixed-scale integer for attributes and skills (decision 0004). One unit is
// one thousandth ("permille") of the scale; no floating point is used.
using Rating = std::uint16_t;

inline constexpr Rating rating_min = 0;
inline constexpr Rating rating_max = 1000;

// Inclusive range check shared by attributes and skills.
[[nodiscard]] constexpr bool is_valid_rating(Rating value) noexcept {
    return value >= rating_min && value <= rating_max;
}

enum class Attribute : std::uint8_t {
    strength,
    agility,
    endurance,
    intellect,
    perception,
    charm,
};
inline constexpr std::size_t attribute_count = 6;

enum class Skill : std::uint8_t {
    farming,
    foraging,
    crafting,
    trading,
    healing,
    fighting,
};
inline constexpr std::size_t skill_count = 6;

// Outcome of building a CharacterSpec. Anything other than `ok` produces no spec.
enum class CharacterSpecResult {
    ok,
    invalid_id,          // the character ID is the invalid sentinel
    empty_name,          // the name is empty
    rating_out_of_range, // an attribute or skill exceeds rating_max
};

// Specification versus state boundary
// -----------------------------------
// A CharacterSpec holds what a character *is*: identity, name, innate
// attributes, and trained skills as set at creation. It is immutable after
// construction, has no accessor that mutates it, and holds no simulation
// state (no location, needs, inventory, activity, or time).
//
// Mutable `CharacterState` (character_state.hpp) holds what a character *is
// doing or has*: occupation, needs, inventory, behavioral state and current
// activity. It
// refers to its spec by CharacterId and never edits the spec. Skill
// progression, if added later, is state layered over the spec's base values.
//
// Scale: every attribute and skill is a Rating in [rating_min, rating_max] =
// [0, 1000], where 1000 is the maximum of the scale (1.0) and 0 is none.
class CharacterSpec {
public:
    using Ratings = std::array<Rating, attribute_count>;
    using SkillRatings = std::array<Rating, skill_count>;

    // Validates every input. On `ok`, `out` holds the spec; otherwise it is empty.
    [[nodiscard]] static CharacterSpecResult create(CharacterId id, std::string name,
                                                    const Ratings& attributes,
                                                    const SkillRatings& skills,
                                                    std::optional<CharacterSpec>& out);

    [[nodiscard]] CharacterId id() const noexcept { return id_; }
    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] Rating attribute(Attribute which) const noexcept {
        return attributes_[static_cast<std::size_t>(which)];
    }
    [[nodiscard]] Rating skill(Skill which) const noexcept {
        return skills_[static_cast<std::size_t>(which)];
    }

private:
    CharacterSpec(CharacterId id, std::string name, const Ratings& attributes,
                  const SkillRatings& skills);

    CharacterId id_;
    std::string name_;
    Ratings attributes_;
    SkillRatings skills_;
};

} // namespace fantasy::core
