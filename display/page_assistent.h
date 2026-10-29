#pragma once

template<typename T>
void draw_assistent(T &it)
{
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
          &id(font_medium),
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
          &id(font_medium),
          status_color,
          TextAlign::TOP_CENTER,
          "%s",
          status_text
        );

        it.printf(
          120,
          198,
          &id(font_small),
          gray,
          TextAlign::TOP_CENTER,
          "Zum Starten antippen"
        );
		}