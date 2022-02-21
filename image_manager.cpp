#include "image_manager.hpp"
#include <algorithm>
#include <allegro5/bitmap_io.h>
#include <allegro5/color.h>
#include <ostream>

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

ALLEGRO_COLOR Image_manager::modify_color(ALLEGRO_COLOR color, float brightness,
                                          float contrast, bool monochrome) {
  color.r *= contrast;
  color.g *= contrast;
  color.b *= contrast;

  color.r += brightness;
  color.g += brightness;
  color.b += brightness;

  if (monochrome) {
    return (color.r + color.g + color.b) / 3.0 < 0.5 ? _black : _white;
  }

  color.r = min(max((double)color.r, 0.0), 1.0);
  color.g = min(max((double)color.g, 0.0), 1.0);
  color.b = min(max((double)color.b, 0.0), 1.0);
  return color;
}
