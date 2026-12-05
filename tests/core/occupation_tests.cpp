#include "core/occupation/occupation.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace fantasy::core;

TEST_CASE("compiled registry looks occupations up by ID") {
    const CompiledOccupationRegistry registry;

    const auto* farmer = registry.find(occupation_farmer);
    REQUIRE(farmer != nullptr);
    REQUIRE(farmer->id == occupation_farmer);
    REQUIRE(farmer->name == "Farmer");
    REQUIRE(farmer->skills == std::vector<Skill>{Skill::farming});

    const auto* forager = registry.find(occupation_forager);
    REQUIRE(forager != nullptr);
    REQUIRE(forager->name == "Forager");
    REQUIRE(forager->skills == std::vector<Skill>{Skill::foraging});

    const auto* laborer = registry.find(occupation_laborer);
    REQUIRE(laborer != nullptr);
    REQUIRE(laborer->name == "Laborer");
    REQUIRE(laborer->skills == std::vector<Skill>{Skill::crafting});
}

TEST_CASE("compiled registry returns null for unknown or invalid IDs") {
    const CompiledOccupationRegistry registry;
    REQUIRE(registry.find(OccupationId{}) == nullptr);
    REQUIRE(registry.find(OccupationId::from_value(99)) == nullptr);
}

TEST_CASE("compiled registry iterates in ascending ID order") {
    const CompiledOccupationRegistry registry;
    const auto all = registry.all();
    REQUIRE(all.size() == 3);
    for (std::size_t i = 1; i < all.size(); ++i) {
        REQUIRE(all[i - 1].id < all[i].id);
    }
    REQUIRE(all[0].name == "Farmer");
    REQUIRE(all[1].name == "Forager");
    REQUIRE(all[2].name == "Laborer");
}

TEST_CASE("registry is usable through the replaceable interface") {
    const CompiledOccupationRegistry compiled;
    const OccupationRegistry& registry = compiled;
    REQUIRE(registry.find(occupation_forager) != nullptr);
    REQUIRE(registry.all().size() == 3);
}
