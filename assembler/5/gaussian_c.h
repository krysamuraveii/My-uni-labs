#ifndef GAUSSIAN_C_H
#define GAUSSIAN_C_H
#include <stdint.h>

void gaussian_blur_c(const uint8_t* src, uint8_t* dst, int width, int height, int stride);

#endif
