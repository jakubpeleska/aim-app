#include "button.hpp"

ALLEGRO_FONT *Button::font;

void Button::render() {
  al_draw_filled_rectangle(x + 2, y + 2, x + w + 2, y + h + 2, _shadow_color);
  al_draw_filled_rectangle(x, y, x + w, y + h, _bg_color);
  al_draw_text((ALLEGRO_FONT *)font, _text_color, x + (w / 2.0),
               y + (h / 2.0) - 5, ALLEGRO_ALIGN_CENTRE, text->c_str());
}

void Button::on_click() { _on_click(); }
