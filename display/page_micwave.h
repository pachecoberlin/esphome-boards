#pragma once

template<typename T>
void draw_micwave(T& it)
{
    // Titel
    it.print(
        it.get_width() / 2,
        35,
        &id(font_min),
        white,
        TextAlign::TOP_CENTER,
        "MICROPHONE"
    );

    // Audio-Level 0.0 .. 1.0
    float level = id(mic_level);

    if (level < 0.0f) level = 0.0f;
    if (level > 1.0f) level = 1.0f;

    constexpr int BAR_COUNT = 21;

    const int center_x = it.get_width() / 2;
    const int center_y = 125;

    const int spacing = 8;
    const int bar_width = 4;

    for (int i = 0; i < BAR_COUNT; i++)
    {
        float distance =
            fabsf(i - (BAR_COUNT / 2.0f))
            / (BAR_COUNT / 2.0f);

        float shape = 1.0f - distance;

        int max_height =
            12 + static_cast<int>(shape * level * 80);

        int x =
            center_x -
            ((BAR_COUNT - 1) * spacing) / 2 +
            (i * spacing);

        it.filled_rectangle(
            x,
            center_y - max_height / 2,
            bar_width,
            max_height,
            white
        );
    }
}