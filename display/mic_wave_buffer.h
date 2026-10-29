#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

struct MicWaveSample
{
    int16_t minimum{0};
    int16_t maximum{0};
};

class MicWaveBuffer
{
public:
    static constexpr std::size_t BUFFER_SIZE = 120;

    // 80 Samples bei 16 kHz ergeben einen Anzeigewert je 5 ms.
    // Der gesamte Buffer zeigt damit etwa 600 ms.
    static constexpr std::size_t SAMPLES_PER_ENTRY = 80;

    void add_audio_data(const std::vector<uint8_t>& data)
    {
        // Das I2S-Mikrofon liefert standardmäßig 32-Bit-Samples.
        for (std::size_t index = 0; index + 3 < data.size(); index += 4)
        {
            const uint32_t raw_sample =
                static_cast<uint32_t>(data[index]) |
                (static_cast<uint32_t>(data[index + 1]) << 8) |
                (static_cast<uint32_t>(data[index + 2]) << 16) |
                (static_cast<uint32_t>(data[index + 3]) << 24);

            const int32_t sample_32 = static_cast<int32_t>(raw_sample);

            // Die oberen 16 Bit reichen für die Displaydarstellung.
            const int16_t sample =
                static_cast<int16_t>(sample_32 >> 16);

            add_sample(sample);
        }
    }

    const MicWaveSample& get(std::size_t chronological_index) const
    {
        const std::size_t physical_index =
            (write_position_ + chronological_index) % BUFFER_SIZE;

        return buffer_[physical_index];
    }

    std::size_t size() const
    {
        return BUFFER_SIZE;
    }

    void clear()
    {
        buffer_.fill({});
        write_position_ = 0;
        samples_in_entry_ = 0;
        current_minimum_ = 0;
        current_maximum_ = 0;
    }

private:
    void add_sample(int16_t sample)
    {
        if (samples_in_entry_ == 0)
        {
            current_minimum_ = sample;
            current_maximum_ = sample;
        }
        else
        {
            if (sample < current_minimum_)
            {
                current_minimum_ = sample;
            }

            if (sample > current_maximum_)
            {
                current_maximum_ = sample;
            }
        }

        samples_in_entry_++;

        if (samples_in_entry_ < SAMPLES_PER_ENTRY)
        {
            return;
        }

        buffer_[write_position_] = {
            current_minimum_,
            current_maximum_
        };

        write_position_ =
            (write_position_ + 1) % BUFFER_SIZE;

        samples_in_entry_ = 0;
    }

    std::array<MicWaveSample, BUFFER_SIZE> buffer_{};

    std::size_t write_position_{0};
    std::size_t samples_in_entry_{0};

    int16_t current_minimum_{0};
    int16_t current_maximum_{0};
};

inline MicWaveBuffer mic_wave_buffer;