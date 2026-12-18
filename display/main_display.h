|-

      it.fill(Color(0, 0, 0));
      draw_header(it);
      if (id(current_page) == 0) {
           draw_dashboard(it);
      }
      else if (id(current_page) == 1) {
        draw_assistent(it);
      }
      else if (id(current_page) == 2) {
        draw_walkietalkie(it);
      }
      else if (id(current_page) == 3) {
        draw_micwave(it);
      }
      draw_footer(it);
  