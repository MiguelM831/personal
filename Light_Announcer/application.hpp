
#pragma once

#include "../hal/serial.hpp"
#include "../hal/gpio.hpp"

void start_application(
    lab6::serial& camera_uart,
    lab6::serial& audio_uart,
    lab1::output_pin& heartbeat_led);
