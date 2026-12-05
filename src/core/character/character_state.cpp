#include "core/character/character_state.hpp"

namespace fantasy::core {

CharacterState::CharacterState(CharacterId character, OccupationId occupation,
                               std::chrono::nanoseconds start_time)
    : character_{character}, occupation_{occupation}, needs_{}, activity_{BehavioralState::idle,
                                                                          start_time} {
    needs_.fill(need_max);
}

CharacterStateResult CharacterState::create(CharacterId character, OccupationId occupation,
                                            std::chrono::nanoseconds start_time,
                                            std::optional<CharacterState>& out) {
    out.reset();
    if (!character.is_valid()) {
        return CharacterStateResult::invalid_character;
    }
    if (!occupation.is_valid()) {
        return CharacterStateResult::invalid_occupation;
    }
    if (start_time < std::chrono::nanoseconds::zero()) {
        return CharacterStateResult::negative_time;
    }
    out = CharacterState{character, occupation, start_time};
    return CharacterStateResult::ok;
}

CharacterStateResult CharacterState::set_occupation(OccupationId occupation) noexcept {
    if (!occupation.is_valid()) {
        return CharacterStateResult::invalid_occupation;
    }
    occupation_ = occupation;
    return CharacterStateResult::ok;
}

void CharacterState::set_need(Need which, std::int64_t level) noexcept {
    needs_[static_cast<std::size_t>(which)] = clamp_need(level);
}

CharacterStateResult CharacterState::begin_activity(BehavioralState behavior,
                                                    std::chrono::nanoseconds now) noexcept {
    if (now < activity_.started_at) {
        return CharacterStateResult::time_regression;
    }
    activity_ = Activity{behavior, now};
    return CharacterStateResult::ok;
}

} // namespace fantasy::core
