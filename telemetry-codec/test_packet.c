#include "packet.h"

#include <stdio.h>
#include <stdlib.h>

static void check(bool passed, const char *description)
{
    if (!passed) {
        fprintf(stderr, "FAIL: %s\n", description);
        exit(EXIT_FAILURE);
    }
}

static void check_round_trip(SensorSample input, const uint8_t expected[PACKET_SIZE])
{
    uint8_t bytes[PACKET_SIZE] = {0xAA, 0xAA};
    SensorSample output = {0xAA, 0xAA};

    check(packet_encode(&input, bytes, sizeof bytes), "encode");
    check(bytes[0] == expected[0] && bytes[1] == expected[1], "expected byte order");
    check(packet_decode(bytes, sizeof bytes, &output), "decode");
    check(output.sensor_id == input.sensor_id && output.temperature == input.temperature,
          "decoded fields match input");
    printf("PASS: ID %u, temperature %u -> [%02X %02X] -> ID %u, temperature %u\n",
           (unsigned)input.sensor_id, (unsigned)input.temperature,
           (unsigned)bytes[0], (unsigned)bytes[1],
           (unsigned)output.sensor_id, (unsigned)output.temperature);
}

int main(void)
{
    const SensorSample input = {7, 25};
    const uint8_t expected[] = {0x07, 0x19};
    const uint8_t truncated[] = {0x07};
    check_round_trip(input, expected);

    const SensorSample second_sample = {12, 30};
    const uint8_t second_expected[] = {0x0C, 0x1E};
    check_round_trip(second_sample, second_expected);

    const SensorSample min_id_max_temperature = {0, 255};
    const uint8_t min_id_max_temperature_bytes[] = {0x00, 0xFF};
    check_round_trip(min_id_max_temperature, min_id_max_temperature_bytes);

    const SensorSample max_id_min_temperature = {255, 0};
    const uint8_t max_id_min_temperature_bytes[] = {0xFF, 0x00};
    check_round_trip(max_id_min_temperature, max_id_min_temperature_bytes);

    uint8_t small[] = {0xAA};
    SensorSample output = {99, 88};
    check(!packet_encode(&input, small, sizeof small), "reject short output buffer");
    check(small[0] == 0xAA, "short output buffer unchanged");
    check(!packet_decode(truncated, sizeof truncated, &output), "reject missing temperature");
    check(output.sensor_id == 99 && output.temperature == 88, "sample unchanged");
    puts("PASS: one-byte encode and decode rejected, destinations unchanged");

    uint8_t bytes[3] = {0x12, 0x34, 0xAA};
    check(!packet_encode(&input, bytes, 0), "reject zero capacity");
    check(bytes[0] == 0x12 && bytes[1] == 0x34 && bytes[2] == 0xAA,
          "zero-capacity output buffer unchanged");
    check(!packet_decode(expected, 0, &output), "reject empty input");
    check(output.sensor_id == 99 && output.temperature == 88,
          "sample unchanged after empty input");
    check(!packet_encode(NULL, bytes, sizeof bytes), "reject null input sample");
    check(!packet_encode(&input, NULL, PACKET_SIZE), "reject null output buffer");
    check(!packet_decode(NULL, PACKET_SIZE, &output), "reject null input buffer");
    check(!packet_decode(expected, sizeof expected, NULL), "reject null output sample");
    puts("PASS: empty buffers and null pointers rejected");

    check(packet_encode(&input, bytes, sizeof bytes) && bytes[2] == 0xAA,
          "preserve trailing byte");
    check(packet_decode(bytes, sizeof bytes, &output) &&
          output.sensor_id == 7 && output.temperature == 25, "decode first two bytes");
    puts("PASS: extra byte preserved and ignored");
    return EXIT_SUCCESS;
}
