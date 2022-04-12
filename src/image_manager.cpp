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

  if (_blur) {
    Timer timer;
    timer.start();
    gaussian_blur_separable(target);
    timer.stop();
    cout << "Sigma: " << _gauss_sigma << ", duration: "<< timer.get_mili() << " ms"<< endl;
  }

  if (_amplitude) {
    amplitude(target);
  }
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

void Image_manager::toggle_amplitude() { _amplitude = !_amplitude; }

void Image_manager::reset() {
  _monochrome = false;
  _amplitude = false;
  _brightness = 0;
  _contrast = 1;
}

double *image_2_array(ALLEGRO_BITMAP *image) {
  int w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
  double *arr = new double[w * h];
  ALLEGRO_COLOR c;
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      c = al_get_pixel(image, j, i);
      arr[w * i + j] = (c.r * 0.299 + c.g * 0.587 + c.b * 0.114);
    }
  }
  al_unlock_bitmap(image);
  return arr;
}

void Image_manager::amplitude(ALLEGRO_BITMAP *image) {
  if (!image)
    return;
  int w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
  int half_w = w / 2 + 1, half_h = h / 2;
  double *in = image_2_array(image);
  fftw_complex *out = new fftw_complex[half_w * h];
  fftw_plan p = fftw_plan_dft_r2c_2d(h, w, in, out, FFTW_MEASURE);
  fftw_execute(p);

  ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
  al_set_target_bitmap(image);
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);
  Color ampl_col;
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < half_w; j++) {
      double ampl = sqrt(out[i * half_w + j][REAL] * out[i * half_w + j][REAL] +
                         out[i * half_w + j][IMAG] * out[i * half_w + j][IMAG]);
      ampl = log(ampl + 1) / log(1000);
      ampl = max(0.0, min(1.0, ampl));
      ampl_col = Color(ampl, ampl, ampl);
      al_put_pixel(half_w - 1 - j, half_h - i + (i / (half_h + 1)) * h,
                   ampl_col);
      al_put_pixel(half_w - 1 + j, half_h + i - (i / (h - half_h)) * h,
                   ampl_col);
    }
  }
  al_unlock_bitmap(image);
  al_set_target_bitmap(old_target);

  delete[] in;
  delete[] out;
}

void Image_manager::set_gauss_sigma(double sigma) {
  _gauss_sigma = sigma;
  _gauss_kernel2d = gauss_kernel_2d(_gauss_sigma);
  _gauss_kernel1d = gauss_kernel_1d(_gauss_sigma);
  _gk_size = _gauss_kernel1d.size();
}

void Image_manager::gaussian_blur_naive(ALLEGRO_BITMAP *image) {
  if (!image)
    return;

  ALLEGRO_BITMAP *image_copy = al_clone_bitmap(image);
  int w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
  int center = _gk_size / 2;

  ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
  al_set_target_bitmap(image);
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);
  al_lock_bitmap(image_copy, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);

  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      Color blured;
      for (int u = -center; u <= center; u++) {
        for (int v = -center; v <= center; v++) {
          blured += _gauss_kernel2d[(center + v) * _gk_size + (center + u)] *
                    al_get_pixel(image_copy, max(0, min(w - 1, j + u)),
                                 max(0, min(h - 1, i + v)));
        }
      }
      al_put_pixel(j, i, blured);
    }
  }

  al_unlock_bitmap(image);
  al_unlock_bitmap(image_copy);

  al_destroy_bitmap(image_copy);

  al_set_target_bitmap(old_target);
}

void Image_manager::gaussian_blur_separable(ALLEGRO_BITMAP *image) {
  if (!image)
    return;

  int w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
  int center = _gk_size / 2;

  ALLEGRO_BITMAP *temp_image = al_create_bitmap(w, h);

  ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
  al_set_target_bitmap(temp_image);
  al_lock_bitmap(temp_image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);

  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      Color blured;
      for (int u = -center; u <= center; u++) {
        blured += _gauss_kernel1d[center + u] *
                  al_get_pixel(image, max(0, min(w - 1, j + u)), i);
      }
      al_put_pixel(j, i, blured);
    }
  }

  al_unlock_bitmap(image);
  al_unlock_bitmap(temp_image);

  al_set_target_bitmap(image);
  al_lock_bitmap(temp_image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READONLY);
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);

  for (int j = 0; j < w; j++) {
    for (int i = 0; i < h; i++) {
      Color blured;
      for (int v = -center; v <= center; v++) {
        blured += _gauss_kernel1d[center + v] *
                  al_get_pixel(temp_image, j, max(0, min(h - 1, i + v)));
      }
      al_put_pixel(j, i, blured);
    }
  }

  al_unlock_bitmap(image);
  al_unlock_bitmap(temp_image);

  al_destroy_bitmap(temp_image);

  al_set_target_bitmap(old_target);
}

void Image_manager::set_bilateral_sigma(double sigma)
{
  _bilat_sigma = sigma;
}

void Image_manager::gaussian_bilateral_filter(ALLEGRO_BITMAP *image)
{
  if (!image)
    return;

  int w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);

  ALLEGRO_BITMAP *simimilarity_image = al_create_bitmap(w * 4, h * 4);
  ALLEGRO_BITMAP *temp_image1 = al_create_bitmap(w * 4, h * 4);
  ALLEGRO_BITMAP *temp_image2 = al_create_bitmap(w * 4, h * 4);

  ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
  al_set_target_bitmap(simimilarity_image);
  al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READWRITE);
  al_lock_bitmap(simimilarity_image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READWRITE);
  al_lock_bitmap(temp_image1, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READWRITE);
  al_lock_bitmap(temp_image2, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_READWRITE);
  for (int i = 0; i < h; i++)
  {
    for (int j = 0; j < w; j++)
    {
      Color pix = al_get_pixel(image, j, i);
      double bright = color_2_brightness(pix);
      for (int k = 0; k < 16; k++)
      {
        float sym = gauss_1d(0.1, log(bright / bilat_bright_diff[k]));
        al_put_pixel(j + w * (k % 4), i + h * (k / 4), al_map_rgb_f(sym, sym, sym));
      }
    }
  }

  int center = _gk_size / 2;

  al_set_target_bitmap(temp_image1);
  for (int i = 0; i < h; i++)
  {
    for (int j = 0; j < w; j++)
    {
      for (int k = 0; k < 16; k++)
      {
        Color blured;
        float sim_sum = 0;
        for (int u = -center; u <= center; u++)
        {
          int x = j + u;
          x = x < 0 || x >= w ? j - u : x;
          float similarity = al_get_pixel(simimilarity_image, x + w * (k % 4), i + h * (k / 4)).r;
          sim_sum += similarity * _gauss_kernel1d[center + u];
          blured += similarity * _gauss_kernel1d[center + u] * al_get_pixel(image, x, i);
        }
        blured /= sim_sum;
        al_put_pixel(j + w * (k % 4), i + h * (k / 4), blured);
      }
    }
  }
  al_set_target_bitmap(temp_image2);
  for (int j = 0; j < w; j++)
  {
    for (int i = 0; i < h; i++)
    {
      for (int k = 0; k < 16; k++)
      {
        Color blured;
        float sim_sum = 0;
        for (int v = -center; v <= center; v++)
        {
          int y = i + v;
          y = y < 0 || y >= h ? i - v : y;
          float similarity = al_get_pixel(simimilarity_image, j + w * (k % 4), y + h * (k / 4)).r;
          sim_sum += similarity * _gauss_kernel1d[center + v];
          blured += similarity * _gauss_kernel1d[center + v] * al_get_pixel(temp_image1, j + w * (k % 4), y + h * (k / 4));
        }
        blured /= sim_sum;
        al_put_pixel(j + w * (k % 4), i + h * (k / 4), blured);
      }
    }
  }

  al_set_target_bitmap(image);
  for (int y = 0; y < h; y++)
  {
    for (int x = 0; x < w; x++)
    {
      Color pix = al_get_pixel(image, x, y);
      double bright = color_2_brightness(pix) / 0.06666666;
      int i = bright;
      int j = i + 1;
      Color w1 = (j - bright) * al_get_pixel(temp_image2, x + w * (i % 4), y + h * (i / 4));
      Color w2 = (bright - i) * al_get_pixel(temp_image2, x + w * (j % 4), y + h * (j / 4));
      al_put_pixel(x, y, w1 + w2);
    }
  }

  al_unlock_bitmap(image);
  al_unlock_bitmap(simimilarity_image);
  al_unlock_bitmap(temp_image1);
  al_unlock_bitmap(temp_image2);

  save_image_file(simimilarity_image, "./art/test.png");
  save_image_file(temp_image1, "./art/test.png");
  save_image_file(temp_image2, "./art/test.png");

  al_destroy_bitmap(simimilarity_image);
  al_destroy_bitmap(temp_image1);
  al_destroy_bitmap(temp_image2);

  al_set_target_bitmap(old_target);
}
