#include <algorithm>
#include <allegro5/display.h>
#include <iostream>

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/keycodes.h>

#include "image_manager.hpp"

using namespace std;

int main() {
  al_init();
  al_install_keyboard();

  ALLEGRO_TIMER *timer = al_create_timer(1.0 / 30.0);
  ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();
  al_set_new_display_flags(ALLEGRO_RESIZABLE);
  ALLEGRO_DISPLAY *display = al_create_display(600, 600);
  ALLEGRO_FONT *font = al_create_builtin_font();

  if (!al_init_image_addon()) {
    cout << "Couldn't initialize image addon" << endl;
    return 1;
  }
  al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);

  al_register_event_source(queue, al_get_keyboard_event_source());
  al_register_event_source(queue, al_get_display_event_source(display));
  al_register_event_source(queue, al_get_timer_event_source(timer));

  Image_manager *image_manager = new Image_manager(display);
  ALLEGRO_BITMAP *current_image = al_load_bitmap("./mysha.png"), *temp_image;
  if (!current_image) {
    current_image = nullptr;
  }

  bool monochrome = false;
  float brightness = 0, contrast = 1;

  bool redraw = true, done = false;
  ALLEGRO_EVENT event;

  al_start_timer(timer);
  while (!done) {
    al_wait_for_event(queue, &event);

    switch (event.type) {

    case ALLEGRO_EVENT_KEY_DOWN:
      switch (event.keyboard.keycode) {
      case ALLEGRO_KEY_O:
        temp_image = image_manager->open_image_file(NULL);
        if (temp_image) {
          al_destroy_bitmap(current_image);
          current_image = temp_image;
          temp_image = nullptr;
          redraw = true;
        }
        break;
      case ALLEGRO_KEY_S:
        image_manager->save_image_file(current_image, NULL);
        break;
      case ALLEGRO_KEY_R:
        monochrome = false;
        brightness = 0;
        contrast = 1;
        redraw = true;
        break;
      case ALLEGRO_KEY_B:
        monochrome = !monochrome;
        redraw = true;
        break;
      case ALLEGRO_KEY_UP:
        brightness = std::min(1.0, brightness + 0.1);
        redraw = true;
        break;
      case ALLEGRO_KEY_DOWN:
        brightness = std::max(-1.0, brightness - 0.1);
        redraw = true;
        break;
      case ALLEGRO_KEY_LEFT:
        contrast = contrast / 1.1;
        redraw = true;
        break;
      case ALLEGRO_KEY_RIGHT:
        contrast = contrast * 1.1;
        redraw = true;
        break;
      default:
        break;
      }
      break;

    case ALLEGRO_EVENT_DISPLAY_CLOSE:
      done = true;
      break;
    }

    if (redraw && al_is_event_queue_empty(queue)) {

      if (current_image != nullptr) {
        al_set_target_backbuffer(display);
        al_clear_to_color(al_map_rgb(0, 0, 0));
        al_lock_bitmap(al_get_backbuffer(display), ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);
        al_lock_bitmap(current_image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);
        int width = al_get_bitmap_width(current_image),
            height = al_get_bitmap_height(current_image);
        for (int y = 0; y < height; y++) {
          for (int x = 0; x < width; x++) {
            al_put_pixel(
                x, y,
                image_manager->modify_color(al_get_pixel(current_image, x, y),
                                            brightness, contrast, monochrome));
          }
        }
        al_unlock_bitmap(al_get_backbuffer(display));
        al_unlock_bitmap(current_image);
      }

      al_flip_display();

      redraw = false;
    }
  }

  if (current_image) {
    al_destroy_bitmap(current_image);
  }
  al_destroy_font(font);
  al_destroy_display(display);
  al_destroy_timer(timer);
  al_destroy_event_queue(queue);

  return 0;
}
