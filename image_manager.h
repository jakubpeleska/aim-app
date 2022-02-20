#include <allegro5/color.h>
#include <iostream>
#include <string>
#include <vector>

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_native_dialog.h>

using namespace std;

class Image_manager {
public:
  Image_manager(ALLEGRO_DISPLAY *parent_display) {
    this->_parent_display = parent_display;
  };
  ALLEGRO_BITMAP *open_image_file(const char *init_path);
  bool save_image_file(ALLEGRO_BITMAP *image, const char *init_path);
  ALLEGRO_COLOR modify_color(ALLEGRO_COLOR color, float brightness,
                             float contrast, bool monochrome);

private:
  ALLEGRO_DISPLAY *_parent_display;
  string _last_path;
  ALLEGRO_COLOR _black = {0, 0, 0, 1};
  ALLEGRO_COLOR _white = {1, 1, 1, 1};
};
