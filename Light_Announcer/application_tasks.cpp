
#include <cstdint>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "application_tasks.hpp"

// Task debugging variables
volatile uint32_t task1_counter = 0;
volatile uint32_t task2_counter = 0;
volatile uint32_t task3_counter = 0;

// Camera debugging variables
volatile uint32_t camera_read_cursor = 0;
volatile uint8_t detected_state = 0;
volatile uint8_t detected_confidence = 0;
volatile uint32_t valid_packets = 0;
volatile uint32_t invalid_packets = 0;

// Audio debugging variables
volatile uint8_t last_announced_state = 0;
volatile uint32_t audio_commands_sent = 0;
volatile bool audio_initialized = false;


// Heartbeat task
void heartbeat_task(void* argument)
{
    auto& context =
        *static_cast<task_context*>(argument);

    lab1::output_pin& led = context.heartbeat_led;

    while (1)
    {
        task1_counter++;

        led.level(!led.level());

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}


// Camera task
void camera_task(void* argument)
{
    auto& context =
        *static_cast<task_context*>(argument);

    camera_receiver::result detection;

    while (1)
    {
        task2_counter++;

        while (1)
        {
            auto status = context.camera.poll(detection);

            camera_read_cursor =
                context.camera.read_cursor();

            if (status ==
                camera_receiver::packet_status::no_packet)
            {
                break;
            }

            if (status ==
                camera_receiver::packet_status::valid)
            {
                detected_state = detection.state;
                detected_confidence = detection.confidence;

                valid_packets++;

                // Send latest color to the audio task
                xQueueOverwrite(
                    context.color_queue,
                    &detection.state);
            }
            else
            {
                invalid_packets++;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}


// Audio task
void audio_task(void* argument)
{
    auto& context =
        *static_cast<task_context*>(argument);

    // Wait for DFPlayer initialization
    vTaskDelay(pdMS_TO_TICKS(3000));

    // Select microSD card
    context.audio_player.select_sd_card();

    vTaskDelay(pdMS_TO_TICKS(1000));

    // Set volume
    context.audio_player.set_volume(5);

    vTaskDelay(pdMS_TO_TICKS(500));

    audio_initialized = true;

    uint8_t state = 0;

    while (1)
    {
        // Wait for the latest camera result
        if (xQueueReceive(
                context.color_queue,
                &state,
                portMAX_DELAY) == pdPASS)
        {
            task3_counter++;

            // Announce only a new recognized color
            if (state != 0 &&
                state != last_announced_state)
            {
                context.audio_player.play_mp3(state);

                last_announced_state = state;
                audio_commands_sent++;

                vTaskDelay(pdMS_TO_TICKS(1500));
            }
        }
    }
}
