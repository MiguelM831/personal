
#include <cstdint>

#include "FreeRTOS.h"
#include "task.h"

#include "ti_msp_dl_config.h"
#include "mspm0_serial.hpp"
#include "mspm0_gpio.hpp"
#include "application.hpp"

// Hardware-specific UART objects
static mspm0_serial camera_uart(
    UART_CAMERA_INST,
    115200,
    true,
    false);

static mspm0_serial audio_uart(
    UART_DFPLAYER_INST,
    9600,
    false,
    true);

// Hardware-specific GPIO object
static mspm0_gpio heartbeat_led(
    GPIO_HEARTBEAT_PORT,
    GPIO_HEARTBEAT_LED_PIN,
    GPIO_HEARTBEAT_LED_IOMUX);

// Hardware debugging variables
volatile bool gpio_config_ok = false;
volatile bool serial_config_ok = false;

volatile uint32_t camera_rx_cursor = 0;
volatile uint32_t received_bytes = 0;
volatile uint32_t uart_interrupt_count = 0;


int main(void)
{
    // Initialize clocks and peripherals
    SYSCFG_DL_init();

    // Configure heartbeat GPIO
    lab1::output_pin::settings led_settings;

    gpio_config_ok =
        heartbeat_led.configure(led_settings);

    if (!gpio_config_ok)
    {
        while (1)
        {
        }
    }

    // Camera UART configuration
    lab6::serial::settings camera_settings;
    camera_settings.baud_rate = 115200;

    // DFPlayer UART configuration
    lab6::serial::settings audio_settings;
    audio_settings.baud_rate = 9600;

    // Validate both serial configurations
    serial_config_ok =
        camera_uart.configure(camera_settings) &&
        audio_uart.configure(audio_settings);

    if (!serial_config_ok)
    {
        while (1)
        {
        }
    }

    // Enable camera UART interrupt
    NVIC_EnableIRQ(UART_CAMERA_INST_INT_IRQN);

    // Start the portable application
    start_application(
        camera_uart,
        audio_uart,
        heartbeat_led);

    while (1)
    {
    }
}


// UART2 interrupt handler
extern "C" void UART2_IRQHandler(void)
{
    uart_interrupt_count++;

    switch (DL_UART_Main_getPendingInterrupt(
        UART_CAMERA_INST))
    {
        case DL_UART_MAIN_IIDX_RX:
        case DL_UART_MAIN_IIDX_RX_TIMEOUT_ERROR:

            received_bytes +=
                camera_uart.receive_interrupt();

            camera_rx_cursor =
                camera_uart.receive_cursor();

            break;

        default:
            break;
    }
}


// FreeRTOS stack overflow hook
extern "C" void vApplicationStackOverflowHook(
    TaskHandle_t xTask,
    char* pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;

    taskDISABLE_INTERRUPTS();

    while (1)
    {
    }
}
