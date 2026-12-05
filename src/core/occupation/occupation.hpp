#pragma once

#include "core/character/character_spec.hpp"
#include "core/simulation/stable_id.hpp"

#include <span>
#include <string>
#include <vector>

namespace fantasy::core {

// What an occupation *is*: identity, name, and the skills relevant to it.
// Definitions are immutable data; they hold no per-character state.
struct OccupationDefinition {
    OccupationId id;
    std::string name;
    std::vector<Skill> skills; // relevant skills, in definition order
};

// Read-only source of occupation definitions. The compiled-in registry below
// implements it for the first milestone (decision 0006); a data loader could
// provide another implementation later without changing callers.
class OccupationRegistry {
public:
    virtual ~OccupationRegistry() = default;

    // Returns the definition for `id`, or nullptr when it is unknown.
    [[nodiscard]] virtual const OccupationDefinition* find(OccupationId id) const noexcept = 0;

    // All definitions in ascending OccupationId order.
    [[nodiscard]] virtual std::span<const OccupationDefinition> all() const noexcept = 0;
};

// Stable IDs of the compiled-in occupations. Values are never reused.
inline constexpr OccupationId occupation_farmer = OccupationId::from_value(0);
inline constexpr OccupationId occupation_forager = OccupationId::from_value(1);
inline constexpr OccupationId occupation_laborer = OccupationId::from_value(2);

// Registry of the compiled-in occupations: Farmer, Forager, Laborer.
class CompiledOccupationRegistry final : public OccupationRegistry {
public:
    CompiledOccupationRegistry();

    [[nodiscard]] const OccupationDefinition* find(OccupationId id) const noexcept override;
    [[nodiscard]] std::span<const OccupationDefinition> all() const noexcept override {
        return definitions_;
    }

private:
    std::vector<OccupationDefinition> definitions_; // sorted by ascending ID
};

} // namespace fantasy::core
