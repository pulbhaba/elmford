#include "core/character/character_spec.hpp"

#include <algorithm>
#include <utility>

namespace fantasy::core {

CharacterSpec::CharacterSpec(CharacterId id, std::string name, const Ratings& attributes,
                             const SkillRatings& skills)
    : id_{id}, name_{std::move(name)}, attributes_{attributes}, skills_{skills} {}

CharacterSpecResult CharacterSpec::create(CharacterId id, std::string name,
                                          const Ratings& attributes, const SkillRatings& skills,
                                          std::optional<CharacterSpec>& out) {
    out.reset();
    if (!id.is_valid()) {
        return CharacterSpecResult::invalid_id;
    }
    if (name.empty()) {
        return CharacterSpecResult::empty_name;
    }
    if (!std::all_of(attributes.begin(), attributes.end(), is_valid_rating) ||
        !std::all_of(skills.begin(), skills.end(), is_valid_rating)) {
        return CharacterSpecResult::rating_out_of_range;
    }
    out = CharacterSpec{id, std::move(name), attributes, skills};
    return CharacterSpecResult::ok;
}

} // namespace fantasy::core
