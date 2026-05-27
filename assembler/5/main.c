#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#ifdef USE_ASM
extern void gaussian_blur_asm(const uint8_t* src, uint8_t* dst, int width, int height, int stride);
#define BLUR_FUNC gaussian_blur_asm
#define MODE_NAME "ASM SSE2"
#else
#include "gaussian_c.h"
#define BLUR_FUNC gaussian_blur_c
#define MODE_NAME "C Pure"
#endif

double get_time() {
	return (double)clock()/CLOCKS_PER_SEC;
}

int main(int argc, char** argv) {
	if (argc != 3) {
		fprintf(stderr, "Использование: %s <input.png> <output.png>\n", argv[0]);
		return 1;
	}	

	int w, h, channels;
	unsigned char* img = stbi_load(argv[1], &w, &h, &channels, 0);
	if (!img) {
		fprintf(stderr, "Ошибка загрузки %s\n", argv[1]); 
		return 1; 
	}
	uint8_t* gray = (uint8_t*)malloc(w * h);
	for (int i = 0; i < w * h; ++i){
		gray[i] = (channels == 1) ? img[i] : (uint8_t)(0.299*img[i*channels] + 0.587*img[i*channels+1] + 0.114*img[i*channels+2]);
	}
	stbi_image_free(img);
	int aligned_w = (w + 7) & ~7;
	int stride = aligned_w + 2;
	int pad_h = h + 2;
	uint8_t* padded = (uint8_t*)calloc(pad_h * stride, sizeof(uint8_t));
	uint8_t* dst = (uint8_t*)malloc(aligned_w * h);
	if (!padded || !dst) { 
		perror("malloc"); 
		free(gray); 
		return 1; 
	}
	for (int y = 0; y < h; ++y){
		memcpy(&padded[(y + 1) * stride + 1], &gray[y * w], w);	
	}
	free(gray);
	for (int y = 1; y < pad_h - 1; ++y) {
		padded[y * stride] = padded[y * stride + 1];
		padded[y * stride + w + 1] = padded[y * stride + w];
	}
	memcpy(padded, &padded[stride], stride);
	memcpy(&padded[(pad_h - 1) * stride], &padded[(pad_h - 2) * stride], stride);
	padded[0] = padded[1]; padded[stride-1] = padded[stride-2];
	padded[(pad_h-1)*stride] = padded[(pad_h-1)*stride+1]; 
	padded[pad_h*stride-1] = padded[pad_h*stride-2];
	double start = get_time();
	BLUR_FUNC(&padded[stride + 1], dst, aligned_w, h, stride);
	double end = get_time();
	stbi_write_png(argv[2], w, h, 1, dst, w);
	printf("[%s] Время: %.6f сек\n", MODE_NAME, end - start);
	free(padded); 
	free(dst);
	return 0;
}
