#include "core/character/character_generator.hpp"

#include <catch2/catch_test_macros.hpp>

#include <set>

using namespace fantasy::core;

namespace {
bool same_spec(const CharacterSpec& a, const CharacterSpec& b) {
    if (a.id() != b.id() || a.name() != b.name()) {
        return false;
    }
    for (std::size_t i = 0; i < attribute_count; ++i) {
        if (a.attribute(static_cast<Attribute>(i)) != b.attribute(static_cast<Attribute>(i))) {
            return false;
        }
    }
    for (std::size_t i = 0; i < skill_count; ++i) {
        if (a.skill(static_cast<Skill>(i)) != b.skill(static_cast<Skill>(i))) {
            return false;
        }
    }
    return true;
}

bool same_state(const CharacterState& a, const CharacterState& b) {
    return a.character() == b.character() && a.occupation() == b.occupation() &&
           a.behavioral_state() == b.behavioral_state() &&
           a.activity().started_at == b.activity().started_at &&
           a.need(Need::hunger) == b.need(Need::hunger) && a.need(Need::rest) == b.need(Need::rest);
}

bool same(const GeneratedCharacter& a, const GeneratedCharacter& b) {
    return same_spec(a.spec, b.spec) && same_state(a.state, b.state);
}
} // namespace

TEST_CASE("generation is repeatable for the same seed and count") {
    const CompiledOccupationRegistry registry;
    const auto first = generate_characters(42, 20, registry);
    const auto second = generate_characters(42, 20, registry);
    REQUIRE(first.size() == 20);
    REQUIRE(second.size() == 20);
    for (std::size_t i = 0; i < first.size(); ++i) {
        REQUIRE(same(first[i], second[i]));
    }
}

TEST_CASE("different seeds produce different characters") {
    const CompiledOccupationRegistry registry;
    const auto a = generate_characters(1, 20, registry);
    const auto b = generate_characters(2, 20, registry);
    bool any_difference = false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        any_difference = any_difference || !same(a[i], b[i]);
    }
    REQUIRE(any_difference);
}

TEST_CASE("character IDs are stable, unique and ascending") {
    const CompiledOccupationRegistry registry;
    const auto characters = generate_characters(7, 50, registry);
    std::set<CharacterId> ids;
    for (std::size_t i = 0; i < characters.size(); ++i) {
        REQUIRE(characters[i].spec.id() == CharacterId::from_value(i));
        REQUIRE(characters[i].state.character() == characters[i].spec.id());
        ids.insert(characters[i].spec.id());
    }
    REQUIRE(ids.size() == characters.size());
}

TEST_CASE("adding characters does not change earlier ones") {
    const CompiledOccupationRegistry registry;
    const auto few = generate_characters(9, 5, registry);
    const auto many = generate_characters(9, 30, registry);
    for (std::size_t i = 0; i < few.size(); ++i) {
        REQUIRE(same(few[i], many[i]));
    }
}

TEST_CASE("generated characters are initialized validly") {
    const CompiledOccupationRegistry registry;
    const auto characters = generate_characters(3, 100, registry, std::chrono::seconds{12});
    for (const auto& character : characters) {
        for (std::size_t i = 0; i < attribute_count; ++i) {
            REQUIRE(is_valid_rating(character.spec.attribute(static_cast<Attribute>(i))));
        }
        for (std::size_t i = 0; i < skill_count; ++i) {
            REQUIRE(is_valid_rating(character.spec.skill(static_cast<Skill>(i))));
        }
        REQUIRE_FALSE(character.spec.name().empty());
        REQUIRE(registry.find(character.state.occupation()) != nullptr);
        REQUIRE(character.state.behavioral_state() == BehavioralState::idle);
        REQUIRE(character.state.activity().started_at == std::chrono::seconds{12});
        REQUIRE(character.state.need(Need::hunger) == need_max);
        REQUIRE(character.state.need(Need::rest) == need_max);
        REQUIRE(character.state.inventory().empty());
    }
}

TEST_CASE("zero count yields no characters") {
    const CompiledOccupationRegistry registry;
    REQUIRE(generate_characters(1, 0, registry).empty());
}
