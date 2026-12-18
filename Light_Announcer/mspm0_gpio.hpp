
#pragma once

#include <cstdint>

#include "../hal/gpio.hpp"
#include "ti_msp_dl_config.h"

class mspm0_gpio : public lab1::output_pin
{
public:
    mspm0_gpio(
        GPIO_Regs* port,
        std::uint32_t pin,
        std::uint32_t iomux)
        : port_(port),
          pin_(pin),
          iomux_(iomux)
    {
    }

private:
    GPIO_Regs* port_;
    std::uint32_t pin_;
    std::uint32_t iomux_;

    bool driver_configure(
        settings const& p_settings) override
    {
        // Only support our SysConfig push-pull settings
        if (p_settings.open_drain ||
            p_settings.resistor != lab1::pin_resistor::none)
        {
            return false;
        }

        // Enable input readback of the physical pin
        IOMUX->SECCFG.PINCM[iomux_] |=
            IOMUX_PINCM_INENA_ENABLE;

        return true;
    }

    void driver_level(bool p_high) override
    {
        if (p_high)
        {
            DL_GPIO_setPins(port_, pin_);
        }
        else
        {
            DL_GPIO_clearPins(port_, pin_);
        }
    }

    bool driver_level() override
    {
        return DL_GPIO_readPins(port_, pin_) != 0;
    }
};
