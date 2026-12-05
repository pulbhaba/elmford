#include "core/character/character_spec.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace fantasy::core;

namespace {
const CharacterId hero = CharacterId::from_value(1);
const CharacterSpec::Ratings mid_attributes{500, 500, 500, 500, 500, 500};
const CharacterSpec::SkillRatings no_skills{};
} // namespace

TEST_CASE("character spec stores identity, attributes and skills") {
    CharacterSpec::Ratings attributes{1, 2, 3, 4, 5, 6};
    CharacterSpec::SkillRatings skills{10, 20, 30, 40, 50, 60};
    std::optional<CharacterSpec> spec;
    REQUIRE(CharacterSpec::create(hero, "Mira", attributes, skills, spec) ==
            CharacterSpecResult::ok);
    REQUIRE(spec.has_value());
    REQUIRE(spec->id() == hero);
    REQUIRE(spec->name() == "Mira");
    REQUIRE(spec->attribute(Attribute::strength) == 1);
    REQUIRE(spec->attribute(Attribute::charm) == 6);
    REQUIRE(spec->skill(Skill::farming) == 10);
    REQUIRE(spec->skill(Skill::fighting) == 60);
}

TEST_CASE("character spec accepts the range limits") {
    CharacterSpec::Ratings attributes{rating_min, rating_max, rating_min,
                                      rating_max, rating_min, rating_max};
    CharacterSpec::SkillRatings skills{rating_max, rating_min, rating_max,
                                       rating_min, rating_max, rating_min};
    std::optional<CharacterSpec> spec;
    REQUIRE(CharacterSpec::create(hero, "Edge", attributes, skills, spec) ==
            CharacterSpecResult::ok);
    REQUIRE(spec->attribute(Attribute::agility) == rating_max);
    REQUIRE(spec->skill(Skill::foraging) == rating_min);
}

TEST_CASE("character spec rejects out-of-range ratings") {
    std::optional<CharacterSpec> spec;
    auto attributes = mid_attributes;
    attributes[3] = rating_max + 1;
    REQUIRE(CharacterSpec::create(hero, "Mira", attributes, no_skills, spec) ==
            CharacterSpecResult::rating_out_of_range);
    REQUIRE_FALSE(spec.has_value());

    CharacterSpec::SkillRatings skills{};
    skills[5] = rating_max + 1;
    REQUIRE(CharacterSpec::create(hero, "Mira", mid_attributes, skills, spec) ==
            CharacterSpecResult::rating_out_of_range);
    REQUIRE_FALSE(spec.has_value());
}

TEST_CASE("character spec rejects invalid id and empty name") {
    std::optional<CharacterSpec> spec;
    REQUIRE(CharacterSpec::create(CharacterId{}, "Mira", mid_attributes, no_skills, spec) ==
            CharacterSpecResult::invalid_id);
    REQUIRE(CharacterSpec::create(hero, "", mid_attributes, no_skills, spec) ==
            CharacterSpecResult::empty_name);
    REQUIRE_FALSE(spec.has_value());
}
