#pragma once

template<typename T>
void draw_dashboard(T &it)
{
        auto now = id(ha_time).now();

        if (now.is_valid()) {
          it.strftime(
            120,
            18,
            &id(font_large),
            white,
            TextAlign::TOP_CENTER,
            "%H:%M",
            now
          );

          it.strftime(
            120,
            70,
            &id(font_small),
            gray,
            TextAlign::TOP_CENTER,
            "%A, %d.%m.%Y",
            now
          );
        } else {
          it.printf(
            120,
            30,
            &id(font_medium),
            gray,
            TextAlign::TOP_CENTER,
            "Keine Uhrzeit"
          );
        }

        if (!isnan(id(outside_temperature).state)) {
          it.printf(
            18,
            115,
            &id(font_medium),
            white,
            TextAlign::TOP_LEFT,
            "Aussen %.1f C",
            id(outside_temperature).state
          );
        } else {
          it.printf(
            18,
            115,
            &id(font_medium),
            gray,
            TextAlign::TOP_LEFT,
            "Aussen --.- C"
          );
        }

        float rssi = id(wifi_signal_db).state;

        int bars = 0;

        if (!isnan(rssi)) {
          if (rssi >= -55) {
            bars = 4;
          } else if (rssi >= -65) {
            bars = 3;
          } else if (rssi >= -75) {
            bars = 2;
          } else if (rssi >= -85) {
            bars = 1;
          }
        }

        it.printf(
          18,
          153,
          &id(font_small),
          gray,
          TextAlign::TOP_LEFT,
          "WLAN"
        );

        for (int i = 0; i < 4; i++) {
          const int bar_height = 5 + i * 5;
          const int x = 75 + i * 13;
          const int y = 172 - bar_height;

          if (i < bars) {
            it.filled_rectangle(
              x,
              y,
              8,
              bar_height,
              green
            );
          } else {
            it.rectangle(
              x,
              y,
              8,
              bar_height,
              dark_gray
            );
          }
        }

        if (id(speaker_muted)) {
          it.printf(
            18,
            190,
            &id(font_medium),
            red,
            TextAlign::TOP_LEFT,
            "Lautsprecher: AUS"
          );
        } else {
          it.printf(
            18,
            190,
            &id(font_medium),
            green,
            TextAlign::TOP_LEFT,
            "Lautstaerke: %.0f%%",
            id(speaker_volume) * 100.0f
          );
        }
}