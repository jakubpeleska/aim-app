#pragma once

#include <algorithm>
#include <ostream>

#include <allegro5/bitmap_io.h>
#include <allegro5/color.h>

#include "image_manager.hpp"

ALLEGRO_BITMAP *Image_manager::open_image_file(const char *init_path) {
  if (!init_path) {
    init_path = _last_path.c_str();
  }

  ALLEGRO_FILECHOOSER *image_browser = al_create_native_file_dialog(
      init_path, "Choose an image", "*.jpg;*.png;*.hdr;",
      ALLEGRO_FILECHOOSER_PICTURES);
  ;

  if (!al_show_native_file_dialog(_parent_display, image_browser) ||
      al_get_native_file_dialog_count(image_browser) < 1) {
    cout << "No image file was selected!" << endl;
    al_destroy_native_file_dialog(image_browser);
    return nullptr;
  }

  const char *image_path = al_get_native_file_dialog_path(image_browser, 0);
  _last_path = image_path;

  ALLEGRO_BITMAP *image = al_load_bitmap(image_path);

  if (!image) {
    cout << "Couldn't load image file! - " << image_path << endl;
    al_destroy_native_file_dialog(image_browser);
    return nullptr;
  }

  al_set_window_title(_parent_display, image_path);

  al_destroy_native_file_dialog(image_browser);
  return image;
}

bool Image_manager::save_image_file(ALLEGRO_BITMAP *image,
                                    const char *init_path) {
  if (!image) {
    cout << "Invalid image object!" << endl;
    return false;
  }

  if (!init_path) {
    init_path = _last_path.c_str();
  }

  ALLEGRO_FILECHOOSER *image_browser = al_create_native_file_dialog(
      init_path, "Save an image", "*", ALLEGRO_FILECHOOSER_SAVE);
  ;

  if (!al_show_native_file_dialog(_parent_display, image_browser) ||
      al_get_native_file_dialog_count(image_browser) < 1) {
    cout << "No image path was selected!" << endl;
    al_destroy_native_file_dialog(image_browser);
    return false;
  }

  const char *image_path = al_get_native_file_dialog_path(image_browser, 0);
  _last_path = image_path;

  cout << image_path << endl;

  bool ret = al_save_bitmap(image_path, image);

  al_destroy_native_file_dialog(image_browser);

  return ret;
}

void Image_manager::apply_contrast(ALLEGRO_COLOR &color, float contrast) {
  color.r *= contrast;
  color.g *= contrast;
  color.b *= contrast;
}

void Image_manager::apply_brightness(ALLEGRO_COLOR &color, float brightness) {
  color.r += brightness;
  color.g += brightness;
  color.b += brightness;
}

void Image_manager::to_monochrome(ALLEGRO_COLOR &color,
                                  float monochrome_threshold) {
  color = (color.r + color.g + color.b) / 3.0 < monochrome_threshold ? _black
                                                                     : _white;
}

void Image_manager::apply_all(ALLEGRO_COLOR &color) {
  apply_contrast(color, _contrast);
  apply_brightness(color, _brightness);

  if (_monochrome) {
    to_monochrome(color, _monochrome_threshold);
  } else {
    color.r = min(max((double)color.r, 0.0), 1.0);
    color.g = min(max((double)color.g, 0.0), 1.0);
    color.b = min(max((double)color.b, 0.0), 1.0);
  }
}

void Image_manager::update_image(ALLEGRO_BITMAP *source,
                                 ALLEGRO_BITMAP *target) {
  ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
  al_set_target_bitmap(target);
  al_lock_bitmap(target, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);
  al_lock_bitmap(source, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);
  int width = al_get_bitmap_width(source),
      height = al_get_bitmap_height(source);
  // iterating over all pixels of the image
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      ALLEGRO_COLOR color = al_get_pixel(source, x, y);
      // apply all pixel modifications
      apply_all(color);
      al_put_pixel(x, y, color);
    }
  }
  al_unlock_bitmap(source);
  al_unlock_bitmap(target);
  al_set_target_bitmap(old_target);
}

void Image_manager::delta_brightness(float delta) {
  if (delta > 0) {
    _brightness = std::min((float)1.0, _brightness + delta);
  } else {
    _brightness = std::max((float)-1.0, _brightness + delta);
  }
}
void Image_manager::delta_contrast(float delta) {
  _contrast = _contrast * delta;
}
void Image_manager::toggle_monochrome() { _monochrome = !_monochrome; }
void Image_manager::delta_monochrome_threshold() {}

void Image_manager::reset() {
  _monochrome = false;
  _brightness = 0;
  _contrast = 1;
}
