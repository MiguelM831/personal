
#pragma once

#include "FreeRTOS.h"
#include "queue.h"

#include "camera_receiver.hpp"
#include "dfplayer.hpp"
#include "../hal/gpio.hpp"

struct task_context
{
    camera_receiver camera;
    dfplayer audio_player;
    lab1::output_pin& heartbeat_led;
    QueueHandle_t color_queue;

    task_context(
        lab6::serial& camera_uart,
        lab6::serial& audio_uart,
        lab1::output_pin& led,
        QueueHandle_t queue)
        : camera(camera_uart),
          audio_player(audio_uart),
          heartbeat_led(led),
          color_queue(queue)
    {
    }
};

void heartbeat_task(void* argument);
void camera_task(void* argument);
void audio_task(void* argument);
