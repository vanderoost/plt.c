#include "mat/mat.h"
#include "plt/plt.h"
#include <_stdlib.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define SAMPLE_COUNT 20000
#define ROWS 16
#define COLS 72

float rand_float(void) { return (float)random() / (float)RAND_MAX - 0.5f; }

int main(void) {

  Mat a = mat_new(48, 64, (float[64 * 64]){});
  Mat b = mat_new(12, 64, (float[64 * 64]){});

  mat_gen(a, rand_float);

  for (size_t i = 0; i < a.rows; ++i) {
    for (size_t j = 0; j < a.cols; ++j) {
      float x = ((float)j / a.cols - 0.5f) * 4.0f;
      float y = ((float)i / a.rows - 0.5f) * 4.0f;

      a.data[i * a.rstr + j * a.cstr] *= 16.0f;

      a.data[i * a.rstr + j * a.cstr] += x * x + y * y - 4.0f;
      a.data[i * a.rstr + j * a.cstr] += 3.0f * sinf(x * 2.0f);
      a.data[i * a.rstr + j * a.cstr] += 3.0f * sinf(y * 3.0f);
      a.data[i * a.rstr + j * a.cstr] -= 0.5f;

      // m.data[i * m.rstr + j * m.cstr] = x;
    }
  }

  for (size_t i = 0; i < a.rows; ++i) {
    for (size_t j = 0; j < a.cols; ++j) {
      float x = ((float)j / a.cols - 0.5f) * 4.0f;
      b.data[i * b.rstr + j * b.cstr] = x;
    }
  }

  // plt_hist_mat(m, 8, 72);
  plt_mat_heat(a);
  puts("");
  plt_mat_heat(b);
  puts("  matrix visualisation in C");

  return 0;
}
