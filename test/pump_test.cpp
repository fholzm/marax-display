// Checks when the pump counts as running, from the last field of the machine's lines.
// Build and run on a computer:  g++ -std=c++17 -I timer-p4/src test/pump_test.cpp -o /tmp/pump_test && /tmp/pump_test
#include <cstdio>
#include "pump.h"

static int failures = 0;

static void expect(const char *name, long long got, long long want) {
  bool ok = got == want;
  if (!ok) failures++;
  printf("%-4s %-58s got %-6lld want %lld\n", ok ? "ok" : "FAIL", name, got, want);
}

int main() {
  {
    pump::Monitor m;
    expect("nothing heard yet: off", m.running(1000), false);
    expect("  and not known", m.known(), false);
    m.update(PUMP_OFF, 1000);
    expect("off", m.running(1000), false);
    expect("  known now", m.known(), true);
  }
  {
    pump::Monitor m; // a shot, a line a second
    m.update(PUMP_OFF, 0);
    for (int t = 1000; t < 29000; t += 1000) {
      m.update(PUMP_ON, t);
      if (!m.running(t) || !m.running(t + 999)) expect("runs on between the lines", false, true);
    }
    expect("still running before the line that says off", m.running(28999), true);
    m.update(PUMP_OFF, 29000);
    expect("off with that line", m.running(29000), false);
    expect("  one run", (long long)m.runs(), 1);
    expect("  from the first line on to the first off", m.last_run_ms(), 28000);
  }
  {
    pump::Monitor m; // lines lost or cut short during a shot
    m.update(PUMP_ON, 1000);
    m.update(PUMP_UNKNOWN, 2000);
    expect("a line without the field changes nothing", m.running(2000), true);
    expect("lines missing for 4 s: still running", m.running(5000), true);
    m.update(PUMP_ON, 5000);
    m.update(PUMP_OFF, 6000);
    expect("  still one run", (long long)m.runs(), 1);
    expect("  of the whole time", m.last_run_ms(), 5000);
  }
  {
    pump::Monitor m; // the machine switched off while the pump runs
    m.update(PUMP_ON, 1000);
    m.update(PUMP_ON, 2000);
    expect("running until 5 s after the last line", m.running(6999), true);
    expect("then stopped", m.running(7000), false);
    m.update(PUMP_ON, 60000);
    expect("running again: a new run", (long long)m.runs(), 2);
    m.update(PUMP_OFF, 63000);
    expect("  timed from its own start", m.last_run_ms(), 3000);
  }
  {
    pump::Monitor m; // the same with nobody asking in between
    m.update(PUMP_ON, 1000);
    m.update(PUMP_ON, 60000);
    expect("a gap in the lines splits the run by itself", (long long)m.runs(), 2);
    expect("  the first ended when its last word ran out", m.last_run_ms(), 5000);
  }
  {
    pump::Monitor m; // a machine whose lines don't have the field
    for (int t = 0; t < 60000; t += 1000) m.update(PUMP_UNKNOWN, t);
    expect("never in the lines: off", m.running(60000), false);
    expect("  and not known", m.known(), false);
  }

  printf(failures ? "\n%d FAILED\n" : "\nall passed\n", failures);
  return failures ? 1 : 0;
}
