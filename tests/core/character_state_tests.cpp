#include "core/character/character_state.hpp"
#include "core/occupation/occupation.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <optional>

using namespace fantasy::core;
using std::chrono::seconds;

namespace {
CharacterState make_state(seconds start = seconds{0}) {
    std::optional<CharacterState> state;
    REQUIRE(CharacterState::create(CharacterId::from_value(1), occupation_farmer, start, state) ==
            CharacterStateResult::ok);
    return *state;
}
} // namespace

TEST_CASE("character state starts idle with full needs and an empty inventory") {
    const CharacterState state = make_state(seconds{5});
    REQUIRE(state.character() == CharacterId::from_value(1));
    REQUIRE(state.occupation() == occupation_farmer);
    REQUIRE(state.behavioral_state() == BehavioralState::idle);
    REQUIRE(state.activity().started_at == seconds{5});
    REQUIRE(state.need(Need::hunger) == need_max);
    REQUIRE(state.need(Need::rest) == need_max);
    REQUIRE(state.inventory().empty());
}

TEST_CASE("character state construction rejects invalid input") {
    std::optional<CharacterState> state;
    REQUIRE(CharacterState::create(CharacterId{}, occupation_farmer, seconds{0}, state) ==
            CharacterStateResult::invalid_character);
    REQUIRE_FALSE(state.has_value());
    REQUIRE(CharacterState::create(CharacterId::from_value(1), OccupationId{}, seconds{0},
                                   state) == CharacterStateResult::invalid_occupation);
    REQUIRE_FALSE(state.has_value());
    REQUIRE(CharacterState::create(CharacterId::from_value(1), occupation_farmer, seconds{-1},
                                   state) == CharacterStateResult::negative_time);
    REQUIRE_FALSE(state.has_value());
}

TEST_CASE("occupation changes reject the invalid sentinel") {
    CharacterState state = make_state();
    REQUIRE(state.set_occupation(occupation_forager) == CharacterStateResult::ok);
    REQUIRE(state.occupation() == occupation_forager);
    REQUIRE(state.set_occupation(OccupationId{}) == CharacterStateResult::invalid_occupation);
    REQUIRE(state.occupation() == occupation_forager);
}

TEST_CASE("need updates are clamped to the scale") {
    CharacterState state = make_state();
    state.set_need(Need::hunger, 400);
    REQUIRE(state.need(Need::hunger) == 400);
    REQUIRE(state.need(Need::rest) == need_max);
    state.set_need(Need::hunger, -50);
    REQUIRE(state.need(Need::hunger) == need_min);
    state.set_need(Need::rest, 5000);
    REQUIRE(state.need(Need::rest) == need_max);
}

TEST_CASE("activities record their start time and never move backward") {
    CharacterState state = make_state(seconds{10});
    REQUIRE(state.begin_activity(BehavioralState::working, seconds{20}) ==
            CharacterStateResult::ok);
    REQUIRE(state.behavioral_state() == BehavioralState::working);
    REQUIRE(state.activity().started_at == seconds{20});
    REQUIRE(state.begin_activity(BehavioralState::eating, seconds{19}) ==
            CharacterStateResult::time_regression);
    REQUIRE(state.behavioral_state() == BehavioralState::working);
    REQUIRE(state.activity().started_at == seconds{20});
    REQUIRE(state.begin_activity(BehavioralState::resting, seconds{20}) ==
            CharacterStateResult::ok);
    REQUIRE(state.behavioral_state() == BehavioralState::resting);
}

TEST_CASE("character inventory uses checked operations") {
    CharacterState state = make_state();
    const ResourceId grain = ResourceId::from_value(1);
    REQUIRE(state.inventory().add(grain, 3) == InventoryResult::ok);
    REQUIRE(state.inventory().remove(grain, 5) == InventoryResult::shortfall);
    REQUIRE(state.inventory().quantity(grain) == 3);
}
