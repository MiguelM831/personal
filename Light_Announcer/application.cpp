
#include <cstdint>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "application.hpp"
#include "application_tasks.hpp"

// Task stack size in words
static constexpr uint32_t task_stack_size = 256;

// Static task control blocks
static StaticTask_t heartbeat_tcb;
static StaticTask_t camera_tcb;
static StaticTask_t audio_tcb;

// Static task stacks
static StackType_t heartbeat_stack[task_stack_size];
static StackType_t camera_stack[task_stack_size];
static StackType_t audio_stack[task_stack_size];

// Static queue memory
static StaticQueue_t color_queue_control;
static uint8_t color_queue_storage[sizeof(uint8_t)];


void start_application(
    lab6::serial& camera_uart,
    lab6::serial& audio_uart,
    lab1::output_pin& heartbeat_led)
{
    // Create a one-element color queue
    QueueHandle_t color_queue = xQueueCreateStatic(
        1,
        sizeof(uint8_t),
        color_queue_storage,
        &color_queue_control);

    if (color_queue == nullptr)
    {
        while (1)
        {
        }
    }

    // Shared application resources
    static task_context context(
        camera_uart,
        audio_uart,
        heartbeat_led,
        color_queue);

    // Create heartbeat task
    TaskHandle_t heartbeat_handle = xTaskCreateStatic(
        heartbeat_task,
        "Heartbeat",
        task_stack_size,
        &context,
        tskIDLE_PRIORITY + 1,
        heartbeat_stack,
        &heartbeat_tcb);

    // Create camera task
    TaskHandle_t camera_handle = xTaskCreateStatic(
        camera_task,
        "Camera",
        task_stack_size,
        &context,
        tskIDLE_PRIORITY + 1,
        camera_stack,
        &camera_tcb);

    // Create audio task
    TaskHandle_t audio_handle = xTaskCreateStatic(
        audio_task,
        "Audio",
        task_stack_size,
        &context,
        tskIDLE_PRIORITY + 1,
        audio_stack,
        &audio_tcb);

    // Verify all tasks were created
    if (heartbeat_handle == nullptr ||
        camera_handle == nullptr ||
        audio_handle == nullptr)
    {
        while (1)
        {
        }
    }

    // Start FreeRTOS
    vTaskStartScheduler();

    // Scheduler should not return
    while (1)
    {
    }
}
