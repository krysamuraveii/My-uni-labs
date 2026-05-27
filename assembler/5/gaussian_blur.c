#include "gaussian_c.h"

void gaussian_blur_c(const uint8_t* src, uint8_t* dst, int width, int height, int stride) {
	for (int y = 0; y < height; ++y) {
		const uint8_t* mid = src + y * stride; 
		const uint8_t* top = mid - stride;
		const uint8_t* bot = mid + stride;
		for (int x = 0; x < width; ++x) {
			int sum = top[x-1] + 2*top[x] + top[x+1] + 2*mid[x-1] + 4*mid[x] + 2*mid[x+1] +
				bot[x-1] + 2*bot[x] + bot[x+1];
			dst[y * width + x] = (uint8_t)(sum >> 4);
		}
	}
}
