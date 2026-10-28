|-


      it.fill(Color(0, 0, 0));

      /*
       * Seite 0: Dashboard
       */
      if (id(current_page) == 0) {
           draw_dashboard(it);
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
  