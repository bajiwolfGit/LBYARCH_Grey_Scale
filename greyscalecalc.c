/*
 * main.c
 * Reads a float-based grayscale image, converts it to uint8 using the
 * x86-64 assembly function imgCvtGrayFloatToInt(), and prints the result.
 *
 * Input format:
 *   height width
 *   <height rows of width float values>
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

extern void imgCvtGrayFloatToInt(int height, int width, float *in, uint8_t *out);

int main(void)
{
    int height, width;

    if (scanf("%d %d", &height, &width) != 2 || height <= 0 || width <= 0) {
        printf("Invalid image size.\n");
        return 1;
    }

    size_t n = (size_t)height * (size_t)width;
    float   *in  = (float *)malloc(n * sizeof(float));
    uint8_t *out = (uint8_t *)malloc(n * sizeof(uint8_t));

    if (in == NULL || out == NULL) {
        printf("Memory allocation failed.\n");
        free(in);
        free(out);
        return 1;
    }

    for (size_t k = 0; k < n; k++) {
        if (scanf("%f", &in[k]) != 1) {
            printf("Not enough pixel values.\n");
            free(in);
            free(out);
            return 1;
        }
    }

    imgCvtGrayFloatToInt(height, width, in, out);

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            printf("%d", out[r * width + c]);
            if (c < width - 1)
                printf(", ");
        }
        printf("\n");
    }

    free(in);
    free(out);
    return 0;
}
