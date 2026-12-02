#include "plt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void plt_hist(float *data, size_t len, size_t rows, size_t cols) {
  // Get the x range
  float x_min = data[0], x_max = data[0];
  for (size_t i = 1; i < len; ++i) {
    float val = data[i];

    if (val < x_min) {
      x_min = val;
    }

    if (val > x_max) {
      x_max = val;
    }
  }
  float x_range = x_max - x_min;
  float x_scale = x_range > 0.0f ? cols / x_range : 0.0f;

  // Keep track of bucket counts
  size_t buckets[cols] = {};
  for (size_t i = 0; i < len; ++i) {
    size_t bucket_ix = (data[i] - x_min) * x_scale;
    bucket_ix = bucket_ix > cols - 1 ? cols - 1 : bucket_ix;

    buckets[bucket_ix]++;
  }

  // Find the max count
  size_t bucket_max = 0;
  for (size_t i = 0; i < cols; ++i) {
    if (buckets[i] > bucket_max) {
      bucket_max = buckets[i];
    }
  }

  // clang-format off
  char *blocks[] = {
    " ",
    "\u2581",
    "\u2582",
    "\u2583",
    "\u2584",
    "\u2585",
    "\u2586",
    "\u2587",
    "\u2588",
  };
  // clang-format on
  size_t block_count = sizeof(blocks) / sizeof(*blocks) - 1;

  // Scale heights
  for (size_t i = 0; i < cols; ++i) {
    buckets[i] = (buckets[i] * rows * block_count) / bucket_max;
  }

  // Plotting
  for (size_t i = 0; i < rows; ++i) {
    size_t height = (rows - 1 - i) * block_count;

    for (size_t j = 0; j < cols; ++j) {
      int block_ix = buckets[j] - height;
      block_ix = block_ix < 0 ? 0 : block_ix;
      block_ix = block_ix > (int)block_count ? block_count : block_ix;

      printf("%s", blocks[block_ix]);
    }
    printf("\n");
  }
}

void plt_hist_mat(Mat m, size_t rows, size_t cols) {
  plt_hist(m.data, m.rows * m.cols, rows, cols);
}

#define ESC "\033"
#define RES ESC "[0m"

static inline float max(float a, float b) { return a > b ? a : b; }
static inline float min(float a, float b) { return a < b ? a : b; }

static inline float mod(float a, float b) {
  float full;
  float frac = modff(a, &full);

  return (int)full % (int)b + frac;
}
static inline float hsl_f(float h, float s, float l, float n) {
  float k = mod(n + h / 30.0f, 12.0f);
  float a = s * min(l, 1.0f - l);
  return l - a * max(-1.0f, min(min(k - 3.0f, 9.0f - k), 1.0f));
}

void hsl_to_rgb(int *r, int *g, int *b, float h, float s, float l) {
  *r = hsl_f(h, s, l, 0.0f) * 255;
  *g = hsl_f(h, s, l, 8.0f) * 255;
  *b = hsl_f(h, s, l, 4.0f) * 255;
}

void calc_gradient(int *r, int *g, int *b, float val) {
  float h, s, l;

  // h = 320.0f + val * 120.0f;
  // s = 0.4 + 0.6 * val * val;
  // l = 0.50f + 0.48 * val;

  // Tuned better
  h = 330.0f + 90.0f * val;
  s = fminf(1.0f, 0.5f + 0.3f * val + 0.8f * val * val);
  l = 0.5 + 0.45 * val - 0.02f * val * val;

  hsl_to_rgb(r, g, b, h, s, l);
}

void plt_mat_heat(Mat m) {
  float min = m.data[0], max = m.data[0];
  float max_abs = m.data[0];
  max_abs = max_abs < 0.0f ? -max_abs : max_abs;
  for (size_t i = 0; i < m.rows; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      float val = m.data[i * m.rstr + j * m.cstr];

      if (val < min) {
        min = val;
      }
      if (val > max) {
        max = val;
      }

      val = val < 0.0f ? -val : val;
      if (val > max_abs) {
        max_abs = val;
      }
    }
  }

  for (size_t i = 0; i < (m.rows + 1) / 2; ++i) {
    for (size_t j = 0; j < m.cols; ++j) {
      size_t mat_row_fg = i * 2 + 0;
      size_t mat_row_bg = i * 2 + 1;

      int r = 0, g = 0, b = 0;

      // Foreground (top half)
      float val_fg = m.data[mat_row_fg * m.rstr + j * m.cstr] / max_abs;
      val_fg =
          (m.data[mat_row_fg * m.rstr + j * m.cstr] - min) / (max - min) * 2.0f - 1.0f;
      calc_gradient(&r, &g, &b, val_fg);
      printf(ESC "[38;2;%d;%d;%dm", r, g, b);

      // Foreground (bottom half)
      if (mat_row_bg < m.rows) {
        float val_bg = m.data[mat_row_bg * m.rstr + j * m.cstr] / max_abs;
        val_bg = (m.data[mat_row_bg * m.rstr + j * m.cstr] - min) / (max - min) * 2.0f -
                 1.0f;
        calc_gradient(&r, &g, &b, val_bg);
        printf(ESC "[48;2;%d;%d;%dm", r, g, b);
      }

      printf("\u2580");
    }
    printf("\n" RES);
  }
}
