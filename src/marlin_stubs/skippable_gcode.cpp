#include "skippable_gcode.hpp"

#include <bsod/bsod.h>

SkippableGCode::Guard::Guard() {
    [[maybe_unused]] const auto previous_state = skippable_gcode().state_.exchange(State::running);
    debug_assert(previous_state == State::idle);
}
SkippableGCode::Guard::~Guard() {
    close();
}

bool SkippableGCode::Guard::is_skip_requested() const {
    return closed_ ? skip_was_requested_ : skippable_gcode().is_skip_requested();
}

bool SkippableGCode::Guard::close() {
    if (closed_) {
        return skip_was_requested_;
    }

    const auto previous_state = skippable_gcode().state_.exchange(State::idle);
    [[maybe_unused]] const auto was_running = previous_state == State::running || previous_state == State::skip_requested;
    debug_assert(was_running);

    skip_was_requested_ = previous_state == State::skip_requested;
    closed_ = true;
    return skip_was_requested_;
}

bool SkippableGCode::is_running() const {
    const auto state = state_.load();
    return state == State::running || state == State::skip_requested;
}

bool SkippableGCode::is_skip_requested() const {
    return state_.load() == State::skip_requested;
}

void SkippableGCode::request_skip() {
    auto expected_state = State::running;
    state_.compare_exchange_strong(expected_state, State::skip_requested);
}

SkippableGCode &skippable_gcode() {
    static SkippableGCode instance;
    return instance;
}
