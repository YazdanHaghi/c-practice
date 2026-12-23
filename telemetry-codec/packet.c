#include "packet.h"

bool packet_encode(const SensorSample *sample, uint8_t *buffer, size_t capacity)
{
    if (sample == NULL || buffer == NULL || capacity < PACKET_SIZE) {
        return false;
    }

    buffer[0] = sample->sensor_id;
    buffer[1] = sample->temperature;
    return true;
}

bool packet_decode(const uint8_t *buffer, size_t length, SensorSample *sample)
{
    if (buffer == NULL || sample == NULL || length < PACKET_SIZE) {
        return false;
    }

    sample->sensor_id = buffer[0];
    sample->temperature = buffer[1];
    return true;
}
