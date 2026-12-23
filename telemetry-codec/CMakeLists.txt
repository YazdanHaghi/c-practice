cmake_minimum_required(VERSION 3.16)
project(telemetry_codec LANGUAGES C)

add_executable(test_packet packet.c test_packet.c)
set_target_properties(test_packet PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(test_packet PRIVATE /W4)
else()
    target_compile_options(test_packet PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

enable_testing()
add_test(NAME packet_behavior COMMAND test_packet)
