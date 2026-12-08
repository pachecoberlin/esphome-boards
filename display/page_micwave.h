#pragma once

#include "mic_wave_buffer.h"

template<typename T>
void draw_micwave(T& it)
{
    constexpr int GRAPH_LEFT = 10;
    constexpr int GRAPH_TOP = 65;
    constexpr int GRAPH_BOTTOM = 185;
	constexpr int DISPLAY_GAIN = 8;

    constexpr int GRAPH_HEIGHT =
        GRAPH_BOTTOM - GRAPH_TOP;

    constexpr int CENTER_Y =
        GRAPH_TOP + GRAPH_HEIGHT / 2;

    constexpr int HALF_HEIGHT =
        GRAPH_HEIGHT / 2;

    const int graph_width =
        it.get_width() - (GRAPH_LEFT * 2);

    const std::size_t buffer_size =
        mic_wave_buffer.size();

    // Mittellinie
    it.horizontal_line(
        GRAPH_LEFT,
        CENTER_Y,
        graph_width,
        gray
    );

    // Waveform
    for (std::size_t index = 0; index < buffer_size; index++)
    {
        const MicWaveSample& sample =
            mic_wave_buffer.get(index);

        const int x =
            GRAPH_LEFT +
            static_cast<int>(
                index * graph_width / buffer_size
            );

        int y_min =
            CENTER_Y -
            static_cast<int>(
                static_cast<int32_t>(sample.maximum) *
                HALF_HEIGHT / 32768
            );

        int y_max =
            CENTER_Y -
            static_cast<int>(
                static_cast<int32_t>(sample.minimum) *
                HALF_HEIGHT / 32768 *
				DISPLAY_GAIN
            );

        if (y_min < GRAPH_TOP)
        {
            y_min = GRAPH_TOP;
        }

        if (y_max > GRAPH_BOTTOM)
        {
            y_max = GRAPH_BOTTOM;
        }

        const int height =
            y_max - y_min + 1;

        it.vertical_line(
            x,
            y_min,
            height,
            white
        );
    }

    // RMS-Anzeige
    if (id(microphone_rms).has_state())
    {
        it.printf(
            it.get_width() / 2,
            GRAPH_BOTTOM + 8,
            &id(font_min),
            white,
            TextAlign::TOP_CENTER,
            "RMS %.1f dB",
            id(microphone_rms).state
        );
    }
    else
    {
        it.print(
            it.get_width() / 2,
            GRAPH_BOTTOM + 8,
            &id(font_min),
            gray,
            TextAlign::TOP_CENTER,
            "MIC INACTIVE"
        );
    }
}