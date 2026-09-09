#pragma once

#include <atomic>
#include <cstdint>

/// A general API for gcode operations that can be skipped from the GUI/connect/...
class SkippableGCode {

public:
    class Guard {

    public:
        Guard();
        Guard(Guard &&) = delete;
        Guard(const Guard &) = delete;
        ~Guard();

        /// \returns whether the currently running operation was marked for skipping
        bool is_skip_requested() const;

        /// Atomically end the operation and consume a pending skip request. Requests arriving
        /// after this call are ignored, so cleanup cannot race with a new skip.
        bool close();

    private:
        bool closed_ = false;
        bool skip_was_requested_ = false;
    };

    /// \returns whether we're currently running a gcode operation that can be skipped
    /// Can be called from any thread
    bool is_running() const;

    /// \returns whether the currently running operation was marked for skipping
    /// Can be called from any thread
    bool is_skip_requested() const;

    /// Requests skip of the currently running operation.
    /// Can be called from any thread.
    void request_skip();

private:
    enum class State : uint8_t {
        idle,
        running,
        skip_requested,
    };

    std::atomic<State> state_ = State::idle;
};

SkippableGCode &skippable_gcode();
