#include <stdint.h>

void invert (uint8_t *img, int rows, int cols, int channels) {
    for (int i = 0; i < rows * cols * channels; i++) {
         img[i] = 255 - img[i];
    }
}

void grayscale (uint8_t *img, int rows, int cols, int channels) {
    for (int i = 0; i < rows * cols * channels; i += 3) {
        img[i] = img[i + 1] = img[i + 2] = (img[i] + img[i + 1] + img[i + 2]) / 3;
    }
}

void grayscale_dither (uint8_t *img, int rows, int cols, int channels) {
    grayscale(img, rows, cols, channels);

    for (int i = 0; i < rows * cols * channels; i += 3) {
        if (img[i] < 127) {
            img[i] = img[i + 1] = img[i + 2] = 0;
        } else {
            img[i] = img[i + 1] = img[i + 2] = 255;
        }
    }
}
