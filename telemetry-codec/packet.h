#ifndef TELEMETRY_PACKET_H
#define TELEMETRY_PACKET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { PACKET_SIZE = 2 };

typedef struct {
    uint8_t sensor_id;
    uint8_t temperature;
} SensorSample;

bool packet_encode(const SensorSample *sample, uint8_t *buffer, size_t capacity);
bool packet_decode(const uint8_t *buffer, size_t length, SensorSample *sample);

#endif
