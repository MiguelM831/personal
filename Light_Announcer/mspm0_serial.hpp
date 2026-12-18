
#pragma once

#include <cstddef>
#include <cstdint>

#include "../hal/serial.hpp"
#include "ti_msp_dl_config.h"

class mspm0_serial : public lab6::serial
{
public:
    static constexpr std::size_t buffer_size = 256;

    mspm0_serial(
        UART_Regs* uart,
        std::uint32_t baud_rate,
        bool rx_enabled,
        bool tx_enabled)
        : uart_(uart),
          baud_rate_(baud_rate),
          rx_enabled_(rx_enabled),
          tx_enabled_(tx_enabled)
    {
    }

    // Called by the UART interrupt handler
    std::uint32_t receive_interrupt()
    {
        std::uint32_t count = 0;

        if (!rx_enabled_)
        {
            return count;
        }

        while (!DL_UART_Main_isRXFIFOEmpty(uart_))
        {
            rx_buffer_[rx_cursor_] =
                DL_UART_Main_receiveData(uart_);

            // Publish the byte before advancing the cursor
            __DMB();

            rx_cursor_ = (rx_cursor_ + 1) % buffer_size;

            count++;
        }

        return count;
    }

private:
    UART_Regs* uart_;

    std::uint32_t baud_rate_;

    bool rx_enabled_;
    bool tx_enabled_;

    std::uint8_t rx_buffer_[buffer_size] = {};

    volatile std::size_t rx_cursor_ = 0;

    bool driver_configure(
        settings const& p_settings) override
    {
        // Verify against our SysConfig configuration
        return p_settings.baud_rate == baud_rate_ &&
               p_settings.stop == settings::stop_bits::one &&
               p_settings.parity == settings::parity::none;
    }

    void driver_write(
        std::span<std::uint8_t const> p_data) override
    {
        if (!tx_enabled_)
        {
            return;
        }

        for (std::uint8_t byte : p_data)
        {
            DL_UART_Main_transmitDataBlocking(
                uart_, byte);
        }
    }

    std::span<std::uint8_t const>
    driver_receive_buffer() override
    {
        return std::span<std::uint8_t const>(
            rx_buffer_,
            rx_enabled_ ? buffer_size : 1);
    }

    std::size_t driver_receive_cursor() override
    {
        std::size_t cursor = rx_cursor_;

        __DMB();

        return cursor;
    }
};
