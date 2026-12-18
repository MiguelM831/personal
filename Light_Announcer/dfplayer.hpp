
#pragma once

#include <cstdint>
#include "../hal/serial.hpp"

class dfplayer
{
public:
    explicit dfplayer(lab6::serial& serial)
        : serial_(serial)
    {
    }

    void select_sd_card()
    {
        send_command(0x09, 2);
    }

    void set_volume(std::uint8_t volume)
    {
        if (volume <= 30)
        {
            send_command(0x06, volume);
        }
    }

    void play_mp3(std::uint16_t track)
    {
        send_command(0x12, track);
    }

private:
    lab6::serial& serial_;

    void send_command(
        std::uint8_t command,
        std::uint16_t parameter)
    {
        std::uint8_t packet[10];

        packet[0] = 0x7E;
        packet[1] = 0xFF;
        packet[2] = 0x06;
        packet[3] = command;
        packet[4] = 0x00;
        packet[5] = parameter >> 8;
        packet[6] = parameter & 0xFF;

        std::uint16_t checksum = 0;

        for (int i = 1; i <= 6; i++)
        {
            checksum += packet[i];
        }

        checksum = -checksum;

        packet[7] = checksum >> 8;
        packet[8] = checksum & 0xFF;
        packet[9] = 0xEF;

        serial_.write(
            std::span<std::uint8_t const>(packet, 10));
    }
};
