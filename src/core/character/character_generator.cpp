#include "core/character/character_generator.hpp"

#include "core/random/random_stream.hpp"

#include <optional>
#include <stdexcept>
#include <string>

namespace fantasy::core {

std::vector<GeneratedCharacter> generate_characters(std::uint64_t world_seed, std::size_t count,
                                                    const OccupationRegistry& registry,
                                                    std::chrono::nanoseconds start_time) {
    std::vector<GeneratedCharacter> result;
    const auto occupations = registry.all();
    if (occupations.empty()) {
        return result;
    }
    result.reserve(count);

    for (std::size_t index = 0; index < count; ++index) {
        const auto id = CharacterId::from_value(index);
        RandomStream stream = derive_stream(world_seed, character_generation_system_id, id.value());

        const auto draw_rating = [&stream] {
            return static_cast<Rating>(stream.uniform_int(rating_min, rating_max));
        };
        CharacterSpec::Ratings attributes{};
        for (auto& rating : attributes) {
            rating = draw_rating();
        }
        CharacterSpec::SkillRatings skills{};
        for (auto& rating : skills) {
            rating = draw_rating();
        }
        const auto occupation_index = static_cast<std::size_t>(
            stream.uniform_int(0, static_cast<std::int64_t>(occupations.size()) - 1));

        std::optional<CharacterSpec> spec;
        std::optional<CharacterState> state;
        if (CharacterSpec::create(id, "Character " + std::to_string(id.value()), attributes, skills,
                                  spec) != CharacterSpecResult::ok ||
            CharacterState::create(id, occupations[occupation_index].id, start_time, state) !=
                CharacterStateResult::ok) {
            throw std::logic_error("generated character failed validation");
        }
        result.push_back(GeneratedCharacter{*spec, *state});
    }
    return result;
}

} // namespace fantasy::core
