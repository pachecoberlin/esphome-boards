#pragma once
const auto white = Color(255, 255, 255);
const auto gray = Color(110, 110, 110);
const auto dark_gray = Color(45, 45, 45);
const auto blue = Color(40, 130, 255);
const auto green = Color(30, 200, 100);
const auto yellow = Color(255, 190, 30);
const auto red = Color(255, 60, 60);
const auto cyan = Color(40, 210, 220);

template<typename T>
void draw_header(T &it){
	auto now = id(ha_time).now();
	if (now.is_valid()) {
	  it.strftime(
		0,
		0,
		&id(font_small),
		white,
		TextAlign::TOP_LEFT,
		"%H:%M %a, %d.%m.%y",
		now
	  );
	} else {
	  it.printf(
		0,
		0,
		&id(font_min),
		gray,
		TextAlign::TOP_LEFT,
		"Keine Uhrzeit"
	  );
	}

	if (!isnan(id(outside_temperature).state)) {
	  it.printf(
		239,
		0,
		&id(font_small),
		white,
		TextAlign::TOP_RIGHT,
		"%.1f C",
		id(outside_temperature).state
	  );
	} else {
	  it.printf(
		239,
		0,
		&id(font_min),
		gray,
		TextAlign::TOP_RIGHT,
		"--.- C"
	  );
	}
}

template<typename T>
void draw_footer(T &it){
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
	  0,
	  231,
	  &id(font_min),
	  gray,
	  TextAlign::BOTTOM_LEFT,
	  "WLAN"
	);

	for (int i = 0; i < 4; i++) {
	  const int bar_height = 2 + i * 2;
	  const int x = 20 + i * 6;
	  const int y = 239 - bar_height;

	  if (i < bars) {
		it.filled_rectangle(
		  x,
		  y,
		  4,
		  bar_height,
		  green
		);
	  } else {
		it.rectangle(
		  x,
		  y,
		  4,
		  bar_height,
		  dark_gray
		);
	  }
	}
	
	      /*
       * Seitenpunkte
       */
      const int dot_y = 231;
      const int dot_start_x = 102;
      const int dot_distance = 18;

      for (int page = 0; page < id(page_count); page++) {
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
	if (id(speaker_muted)) {
	  it.printf(
		239,
		239,
		&id(font_small),
		red,
		TextAlign::BOTTOM_RIGHT,
		"Vol: AUS"
	  );
	} else {
	  it.printf(
		239,
		239,
		&id(font_small),
		green,
		TextAlign::BOTTOM_RIGHT,
		"Vol: %.0f%%",
		id(speaker_volume) * 100.0f
	  );
	}
}