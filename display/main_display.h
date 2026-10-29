|-

      it.fill(Color(0, 0, 0));
      draw_header(it);
      if (id(current_page) == 0) {
           draw_dashboard(it);
      }
      if (id(current_page) == 1) {
        draw_assistent(it);
      }
      if (id(current_page) == 2) {
        draw_walkietalkie(it);
      }
      if (id(current_page) == 3) {
       // draw_micwave(it);
      }
      draw_footer(it);
  