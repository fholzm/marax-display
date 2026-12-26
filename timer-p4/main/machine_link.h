// The machine's serial line on header JP1: temperatures, heater and pump.
//
// Each wire goes to a column of JP1 rather than a single pin: both pins of columns 4-5
// (counted from the USB-C end) are free GPIOs, so a wire works in either row and the
// firmware listens on both. The status page shows which row each wire landed in.
//
//   column 4  machine TX (through the 1k/2k divider)  GPIO52 (inner row) / GPIO33 (outer)
//   column 5  machine RX                               GPIO51 (inner row) / GPIO31 (outer)
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Starts listening to the machine. */
void machine_start(void);

/** Writes what's arriving on the wires, for the status page. */
void machine_describe(char *text, size_t size);

/** The latest temperatures, false while no valid line came in the last few seconds. */
bool machine_latest(int *hx_temp, int *steam_temp, bool *heating);

/** True while the machine's lines say the pump runs; false without a line for 5 s, or if they don't say. */
bool machine_pump_running(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
struct MachineData; // ../src/machine.h

/** The latest valid line, the number of valid lines so far and when the last came (esp_timer µs, -1 never). */
void machine_reading(MachineData &data, uint32_t &readings, int64_t &at_us);
#endif
