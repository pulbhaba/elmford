#include "core/occupation/occupation.hpp"

#include <algorithm>

namespace fantasy::core {

CompiledOccupationRegistry::CompiledOccupationRegistry()
    : definitions_{
          {occupation_farmer, "Farmer", {Skill::farming}},
          {occupation_forager, "Forager", {Skill::foraging}},
          {occupation_laborer, "Laborer", {Skill::crafting}},
      } {}

const OccupationDefinition* CompiledOccupationRegistry::find(OccupationId id) const noexcept {
    const auto it = std::lower_bound(
        definitions_.begin(), definitions_.end(), id,
        [](const OccupationDefinition& definition, OccupationId key) { return definition.id < key; });
    return it != definitions_.end() && it->id == id ? &*it : nullptr;
}

} // namespace fantasy::core
