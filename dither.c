#include <stdint.h>

// predetermined best matrix
static const uint8_t bayer2x2[2][2] = {{0, 2}, 
                                       {3, 1}};

static const uint8_t bayer4x4[4][4] =   {{0, 8, 2, 10}, 
                                        {12, 4, 14, 6},
                                        {3, 11, 1, 9}, 
                                        {15, 7, 13, 5}};

static const uint8_t bayer8x8[8][8] =   {{0, 32, 8, 40, 2, 34, 10, 42},
                                        {48, 16, 56, 24, 50, 18, 58, 26},
                                        {12, 44, 4, 36, 14, 46, 6, 38},
                                        {60, 28, 52, 20, 62, 30, 54, 22},
                                        {3, 35, 11, 43, 1, 33, 9, 41},
                                        {51, 19, 59, 27, 49, 17, 57, 25},
                                        {15, 47, 7, 39, 13, 45, 5, 37},
                                        {63, 31, 55, 23, 61, 29, 53, 21}};
// invert each pixel
void invert (uint8_t *img, int rows, int cols, int channels) {
    for (int i = 0; i < rows * cols * channels; i++) {
         img[i] = 255 - img[i];
    }
}

// convert the whole image to grayscale
void grayscale (uint8_t *img, int rows, int cols, int channels) {
    for (int i = 0; i < rows * cols * channels; i += 3) {
        img[i] = img[i + 1] = img[i + 2] = (img[i] + img[i + 1] + img[i + 2]) / 3;
    }
}

// basic dithering on a grayscaled image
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


void bayernxn_dither (uint8_t *img, int rows, int cols, int channels, int n) {
    const uint8_t *matrix = *bayer2x2;
    switch (n) {
        case 2:
            matrix = *bayer2x2;
            break;
        case 4:
            matrix = *bayer4x4;
            break;
        case 8:
            matrix = *bayer8x8;
            break;
    }


    uint8_t bayernxn_threshold[n][n];
    grayscale(img, rows, cols, channels);

    // scale the bayer matrix
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            bayernxn_threshold[y][x] = (matrix[y * n + x] + 0.5) * 256 / (n * n);
        }
    }

    // find the number of the pixel and use that mod 2 to find where it should be compared to in the matrix
    int r;
    int c;
    for (int i = 0; i < rows * cols * channels; i += 3) {
        r = (i / 3 / cols) % n;
        c = (i / 3 % cols) % n;
        if (img[i] < bayernxn_threshold[r][c]) {
            img[i] = img[i + 1] = img[i + 2] = 0;
        } else {
            img[i] = img[i + 1] = img[i + 2] = 255;
        }
    }
}



