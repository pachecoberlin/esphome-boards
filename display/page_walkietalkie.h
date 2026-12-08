#pragma once

template<typename T>
void draw_walkietalkie(T &it)
{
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
          &id(font_medium),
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
          &id(font_medium),
          action_color,
          TextAlign::TOP_CENTER,
          "%s",
          action_text
        );

        it.printf(
          120,
          201,
          &id(font_small),
          gray,
          TextAlign::TOP_CENTER,
          "%s",
		  id(last_stt).c_str()
        );
		}