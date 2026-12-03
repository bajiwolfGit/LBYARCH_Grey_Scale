/*
 * greyscalecalc.c
 * Reads a float-based grayscale image, converts it to uint8 using the
 * x86-64 assembly function imgCvtGrayFloatToInt(), and prints the result.
 *
 * Input format:
 *   height width
 *   <height rows of width float values>
 */

#define _CRT_SECURE_NO_WARNINGS   // allow scanf in Visual Studio

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Assembly function: converts each float pixel to uint8 (f * 255)
extern void imgCvtGrayFloatToInt(int height, int width, float *in, uint8_t *out);

int main(void)
{
    int height, width;

    // Read image size; exit if invalid
    if (scanf("%d %d", &height, &width) != 2 || height <= 0 || width <= 0) {
        printf("Invalid image size.\n");
        return 1;
    }

    // Allocate input (float) and output (uint8) arrays
    size_t n = (size_t)height * (size_t)width;
    float   *in  = (float *)malloc(n * sizeof(float));
    uint8_t *out = (uint8_t *)malloc(n * sizeof(uint8_t));

    // Exit if memory allocation failed
    if (in == NULL || out == NULL) {
        printf("Memory allocation failed.\n");
        free(in);
        free(out);
        return 1;
    }

    // Read all float pixel values
    for (size_t k = 0; k < n; k++) {
        if (scanf("%f", &in[k]) != 1) {
            printf("Not enough pixel values.\n");
            free(in);
            free(out);
            return 1;
        }
    }

    // Convert float pixels to uint8 using assembly
    imgCvtGrayFloatToInt(height, width, in, out);

    // Print output image row by row, comma-separated
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            printf("%d", out[r * width + c]);
            if (c < width - 1)
                printf(", ");
        }
        printf("\n");
    }

    // Free memory and exit
    free(in);
    free(out);
    return 0;
}