#include "serial_protocol.h"
#include <stdio.h>
#include <string.h>

void serial_protocol_init(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
}

int serial_protocol_format(char *out, size_t out_len, uint32_t timestamp_ms, int8_t rssi, float energy, float energy_mean, bool motion) {
    if (out == NULL || out_len == 0) return 0;
    int n = snprintf(out, out_len, "%lu,%d,%.2f,%.2f,%d\n",
                     (unsigned long)timestamp_ms,
                     (int)rssi,
                     energy,
                     energy_mean,
                     motion ? 1 : 0);
    if (n < 0) return 0;
    if ((size_t)n >= out_len) return (int)out_len - 1;
    return n;
}

void serial_protocol_send(uint32_t timestamp_ms, int8_t rssi, float energy, float energy_mean, bool motion) {
    char line[SERIAL_LINE_MAX];
    int n = serial_protocol_format(line, sizeof(line), timestamp_ms, rssi, energy, energy_mean, motion);
    if (n > 0) {
        fputs(line, stdout);
    }
}
