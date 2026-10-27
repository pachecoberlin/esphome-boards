|-
      const auto white = Color(255, 255, 255);
      const auto gray = Color(110, 110, 110);
      const auto dark_gray = Color(45, 45, 45);
      const auto blue = Color(40, 130, 255);
      const auto green = Color(30, 200, 100);
      const auto yellow = Color(255, 190, 30);
      const auto red = Color(255, 60, 60);
      const auto cyan = Color(40, 210, 220);

      it.fill(Color(0, 0, 0));

      /*
       * Seite 0: Dashboard
       */
      if (id(current_page) == 0) {
        auto now = id(ha_time).now();

        if (now.is_valid()) {
          it.strftime(
            120,
            18,
            id(font_large),
            white,
            TextAlign::TOP_CENTER,
            "%H:%M",
            now
          );

          it.strftime(
            120,
            70,
            id(font_small),
            gray,
            TextAlign::TOP_CENTER,
            "%A, %d.%m.%Y",
            now
          );
        } else {
          it.printf(
            120,
            30,
            id(font_medium),
            gray,
            TextAlign::TOP_CENTER,
            "Keine Uhrzeit"
          );
        }

        if (!isnan(id(outside_temperature).state)) {
          it.printf(
            18,
            115,
            id(font_medium),
            white,
            TextAlign::TOP_LEFT,
            "Aussen %.1f C",
            id(outside_temperature).state
          );
        } else {
          it.printf(
            18,
            115,
            id(font_medium),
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
          id(font_small),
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
            id(font_medium),
            red,
            TextAlign::TOP_LEFT,
            "Lautsprecher: AUS"
          );
        } else {
          it.printf(
            18,
            190,
            id(font_medium),
            green,
            TextAlign::TOP_LEFT,
            "Lautstaerke: %.0f%%",
            id(speaker_volume) * 100.0f
          );
        }
      }

      /*
       * Seite 1: Sprachassistent
       */
      if (id(current_page) == 1) {
        Color status_color = gray;
        const char *status_text = "Nicht verbunden";

        switch (id(assist_status)) {
          case 1:
            status_color = blue;
            status_text = "Bereit";
            break;

          case 2:
            status_color = green;
            status_text = "Hoert zu";
            break;

          case 3:
            status_color = yellow;
            status_text = "Verarbeitet";
            break;

          case 4:
            status_color = red;
            status_text = "Spricht";
            break;

          case 5:
            status_color = red;
            status_text = "Fehler";
            break;

          default:
            break;
        }

        it.printf(
          120,
          18,
          id(font_medium),
          white,
          TextAlign::TOP_CENTER,
          "Sprachassistent"
        );

        it.circle(120, 105, 52, status_color);
        it.circle(120, 105, 51, status_color);

        // Vereinfachtes Mikrofonsymbol
        it.filled_rectangle(
          108,
          76,
          24,
          42,
          status_color
        );

        it.filled_circle(
          120,
          76,
          12,
          status_color
        );

        it.filled_circle(
          120,
          118,
          12,
          status_color
        );

        it.line(96, 106, 96, 118, status_color);
        it.line(144, 106, 144, 118, status_color);

        it.line(96, 118, 102, 128, status_color);
        it.line(144, 118, 138, 128, status_color);

        it.line(102, 128, 112, 134, status_color);
        it.line(138, 128, 128, 134, status_color);

        it.line(112, 134, 128, 134, status_color);

        it.line(120, 134, 120, 147, status_color);
        it.line(108, 147, 132, 147, status_color);


        it.printf(
          120,
          167,
          id(font_medium),
          status_color,
          TextAlign::TOP_CENTER,
          "%s",
          status_text
        );

        it.printf(
          120,
          198,
          id(font_small),
          gray,
          TextAlign::TOP_CENTER,
          "Zum Starten antippen"
        );
      }

      /*
       * Seite 2: Walkie-Talkie
       */
      if (id(current_page) == 2) {
        const char *headline = "Walkie-Talkie";
        const char *action_text = "Aufnahme starten";
        const char *hint_text = "Erster Touch";
        Color action_color = blue;

        if (id(walkie_recording)) {
          action_text = "Aufnahme laeuft";
          hint_text = "Touch beendet Aufnahme";
          action_color = red;
        } else if (id(walkie_recorded)) {
          action_text = "Im Haus abspielen";
          hint_text = "Naechster Touch spielt ab";
          action_color = green;
        }

        it.printf(
          120,
          18,
          id(font_medium),
          white,
          TextAlign::TOP_CENTER,
          "%s",
          headline
        );

        it.filled_circle(
          120,
          106,
          53,
          action_color
        );

        if (id(walkie_recording)) {
          it.filled_rectangle(
            102,
            88,
            36,
            36,
            white
          );
        } else if (id(walkie_recorded)) {
          it.filled_triangle(
            106,
            82,
            106,
            130,
            145,
            106,
            white
          );
        } else {
          it.filled_circle(
            120,
            106,
            21,
            white
          );
        }

        it.printf(
          120,
          169,
          id(font_medium),
          action_color,
          TextAlign::TOP_CENTER,
          "%s",
          action_text
        );

        it.printf(
          120,
          201,
          id(font_small),
          gray,
          TextAlign::TOP_CENTER,
          "%s",
          hint_text
        );
      }

      /*
       * Seitenpunkte
       */
      const int dot_y = 231;
      const int dot_start_x = 102;
      const int dot_distance = 18;

      for (int page = 0; page < 3; page++) {
        const int dot_x =
            dot_start_x + page * dot_distance;

        if (page == id(current_page)) {
          it.filled_circle(
            dot_x,
            dot_y,
            5,
            cyan
          );
        } else {
          it.circle(
            dot_x,
            dot_y,
            4,
            gray
          );
        }
      }
  