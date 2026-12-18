
#pragma once

#include <cstdint>
#include <cstddef>

#include "../hal/serial.hpp"

class camera_receiver
{
public:
    struct result
    {
        std::uint8_t state = 0;
        std::uint8_t confidence = 0;
    };

    enum class packet_status
    {
        no_packet,
        valid,
        invalid
    };

    explicit camera_receiver(lab6::serial& serial)
        : serial_(serial)
    {
    }

    packet_status poll(result& detection)
    {
        auto buffer = serial_.receive_buffer();

        std::size_t write_cursor =
            serial_.receive_cursor();

        // Process unread bytes
        while (read_cursor_ != write_cursor)
        {
            std::uint8_t byte = buffer[read_cursor_];

            // Circular buffer wraparound
            read_cursor_ =
                (read_cursor_ + 1) % buffer.size();

            // Wait for the packet start byte
            if (packet_index_ == 0 && byte != 0xA5)
            {
                continue;
            }

            // Store received byte
            packet_[packet_index_] = byte;
            packet_index_++;

            // Process complete packet
            if (packet_index_ == 4)
            {
                std::uint8_t state = packet_[1];
                std::uint8_t confidence = packet_[2];

                std::uint8_t checksum =
                    state ^ confidence ^ 0x5A;

                packet_index_ = 0;

                // Validate packet
                if (packet_[3] == checksum && state <= 3)
                {
                    detection.state = state;
                    detection.confidence = confidence;

                    return packet_status::valid;
                }

                return packet_status::invalid;
            }
        }

        return packet_status::no_packet;
    }

    std::size_t read_cursor() const
    {
        return read_cursor_;
    }

private:
    lab6::serial& serial_;

    std::size_t read_cursor_ = 0;

    std::uint8_t packet_[4] = {};
    std::uint8_t packet_index_ = 0;
};
