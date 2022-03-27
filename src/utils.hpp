#ifndef __UTILS_HPP__
#define __UTILS_HPP__

#include <cassert>
#include <cmath>
#include <vector>

#include <allegro5/allegro5.h>
#include <allegro5/color.h>

double const SQRT_2PI = std::sqrt(2 * M_PI);

inline double gauss_1d(double sigma, double x) {
  return std::exp(-((x * x) / (2 * sigma * sigma))) / (SQRT_2PI * sigma);
}

inline double gauss_2d(double sigma, double x, double y) {
  return std::exp(-((x * x + y * y) / (2 * sigma * sigma))) /
         (M_PI * 2 * sigma * sigma);
}

inline std::vector<double> gauss_kernel_1d(double sigma) {
  int size = std::ceil(2 * sigma);
  std::vector<double> kernel(size * 2 + 1);
  double kernel_sum = 0;
  for (int i = -size; i <= size; i++) {
    kernel[i + size] = gauss_1d(sigma, i);
    kernel_sum += kernel[i + size];
  }
  for (int i = 0; i < size * 2 + 1; i++) {
    kernel[i] /= kernel_sum;
  }
  return kernel;
}

inline std::vector<double> gauss_kernel_2d(double sigma) {
  int size = std::ceil(2 * sigma);
  int full_size = size * 2 + 1;
  std::vector<double> kernel(full_size * full_size);
  double kernel_sum = 0;
  for (int i = -size; i <= size; i++) {
    for (int j = -size; j <= size; j++) {
      kernel[(i + size) * full_size + j + size] = gauss_2d(sigma, i, j);
      kernel_sum += kernel[(i + size) * full_size + j + size];
    }
  }
  for (int i = 0; i < full_size; i++) {
    for (int j = 0; j < full_size; j++) {
      kernel[i * full_size + j] /= kernel_sum;
    }
  }
  return kernel;
}

class Color : public ALLEGRO_COLOR {
public:
  Color() {
    r = g = b = 0;
    a = 1;
  }
  Color(float grey) {
    r = g = b = grey;
    a = 1;
  }
  Color(float r, float g, float b) {
    this->r = r;
    this->g = g;
    this->b = b;
    a = 1;
  }
  Color(float r, float g, float b, float a) {
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
  }
  Color operator+() const;
  Color operator-() const;
  Color &operator+=(const Color &A);
  Color &operator-=(const Color &A);
  Color &operator*=(float x);
  Color &operator/=(float x);
  friend inline Color operator+(const Color &A, const Color &B);
  friend inline Color operator-(const Color &A, const Color &B);
  friend inline Color operator*(const Color &A, const float &x);
  friend inline Color operator*(const float &x, const Color &A);
};

inline Color Color::operator+() const { return *this; }

inline Color Color::operator-() const { return Color(-r, -g, -b); }

inline Color &Color::operator+=(const Color &A) {
  r += A.r;
  g += A.g;
  b += A.b;
  return *this;
}

inline Color &Color::operator-=(const Color &A) {
  r -= A.r;
  g -= A.g;
  b -= A.b;
  return *this;
}

inline Color &Color::operator*=(float x) {
  r *= x;
  g *= x;
  b *= x;
  return *this;
}

inline Color &Color::operator/=(float x) {
  assert(x != 0);
  *this *= 1 / x;
  return *this;
}

inline Color operator+(const Color &A, const Color &B) {
  return Color(A.r + B.r, A.g + B.g, A.b + B.b);
}

inline Color operator-(const Color &A, const Color &B) {
  return Color(A.r - B.r, A.g - B.g, A.b - B.b);
}

inline Color operator*(Color &A, float x) {
  return Color(A.r * x, A.g * x, A.b * x);
}

inline Color operator*(float x, Color &A) {
  return A * x;
}

inline Color operator*(ALLEGRO_COLOR A, float x) {
  return Color(A.r * x, A.g * x, A.b * x);
}

inline Color operator*(float x, ALLEGRO_COLOR A) {
  return A * x;
}

#endif // __UTILS_HPP__
