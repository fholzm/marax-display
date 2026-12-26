// Whether the pump runs, from the last field of the machine's line. Plain C++, no ESP-IDF,
// so it can be tested on a computer, see test/pump_test.cpp.
#pragma once
#include "machine.h"

namespace pump {

// The machine only says so with each line, a few times to once a second, so the last word
// holds until the next one, over lines that got damaged on the way too. Without any for
// this long the pump counts as stopped, like the rest of the machine's data.
const long long HOLD_MS = 5000;

class Monitor {
public:
  // The pump field of a valid line. PUMP_UNKNOWN (the line has none) changes nothing.
  void update(PumpState state, long long now_ms) {
    if (state == PUMP_UNKNOWN) return;
    expire(now_ms);
    set(state == PUMP_ON, now_ms);
    heard_ms_ = now_ms;
  }

  bool running(long long now_ms) {
    expire(now_ms);
    return on_;
  }

  bool known() const { return heard_ms_ >= 0; } // a line had the field
  unsigned long runs() const { return runs_; }
  long long last_run_ms() const { return last_run_ms_; } // how long the last finished run took

private:
  void expire(long long now_ms) {
    if (on_ && now_ms - heard_ms_ >= HOLD_MS) set(false, heard_ms_ + HOLD_MS);
  }

  void set(bool on, long long at_ms) {
    if (on == on_) return;
    on_ = on;
    if (on) {
      runs_++;
      started_ms_ = at_ms;
    } else {
      last_run_ms_ = at_ms - started_ms_;
    }
  }

  bool on_ = false;
  long long heard_ms_ = -1; // when a line last said, -1 never
  long long started_ms_ = 0;
  unsigned long runs_ = 0;
  long long last_run_ms_ = 0;
};

} // namespace pump
