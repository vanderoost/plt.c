#ifndef _PLT_H
#define _PLT_H

#include "mat/mat.h"
#include <stdlib.h>

void plt_hist(float *data, size_t len, size_t rows, size_t cols);
void plt_hist_mat(Mat m, size_t rows, size_t cols);
void plt_mat_heat(Mat m);

#endif // _PLT_H
