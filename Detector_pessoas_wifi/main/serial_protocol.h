#ifndef SERIAL_PROTOCOL_H
#define SERIAL_PROTOCOL_H

#include <stdint.h>
#include <stdbool.h>

#define SERIAL_LINE_MAX 128

void serial_protocol_init(void);

void serial_protocol_send(uint32_t timestamp_ms, int8_t rssi, float energy, float energy_mean, bool motion);

int  serial_protocol_format(char *out, size_t out_len, uint32_t timestamp_ms, int8_t rssi, float energy, float energy_mean, bool motion);

#endif
