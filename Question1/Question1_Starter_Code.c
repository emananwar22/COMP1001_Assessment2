/*
 * Assessment 2 - Question 1 starter code
 *
 * This program reads one 8-bit grayscale PGM image, applies a 3 x 3 mean
 * filter to pixels that have a complete neighbourhood, and writes a PGM
 * output image.
 *
 * Students will extend this program to:
 *   A. Process border pixels using zero padding.
 *   B. Process all 24 input images using a loop and dynamically allocated
 *      image buffers.
 *
 * Update INPUT_FILE and OUTPUT_FILE if the supplied image names differ.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH  1028
#define MAX_HEIGHT 1028
#define MAX_PIXELS (MAX_WIDTH * MAX_HEIGHT)

#define INPUT_FILE  "input_images/image0.pgm"
#define OUTPUT_FILE "output_images/image0.pgm"

/* Fixed-size buffers are used in this starter version.
   Part B requires replacing these with dynamic allocations. */
static unsigned char input_image[MAX_PIXELS];
static unsigned char output_image[MAX_PIXELS];

static int read_pgm_token(FILE *file, char *token, size_t token_size)
{
    int ch;
    size_t length = 0;

    /* Skip whitespace and comments before the next token. */
    while ((ch = fgetc(file)) != EOF) {
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (ch == '#') {
            while ((ch = fgetc(file)) != EOF && ch != '\n') {
                /* Skip comment text. */
            }
            continue;
        }
        break;
    }

    if (ch == EOF) {
        return 0;
    }

    do {
        if (length + 1 < token_size) {
            token[length++] = (char)ch;
        }
        ch = fgetc(file);
    } while (ch != EOF && !isspace((unsigned char)ch) && ch != '#');

    /* Handle CRLF after a header token in a P5 file. */
    if (ch == '\r') {
        int next = fgetc(file);
        if (next != '\n' && next != EOF) {
            ungetc(next, file);
        }
    } else if (ch == '#') {
        while ((ch = fgetc(file)) != EOF && ch != '\n') {
            /* Skip comment text. */
        }
    }

    token[length] = '\0';
    return 1;
}

static int read_image(const char *filename, int *width, int *height)
{
    FILE *file = fopen(filename, "rb");
    char token[64];
    int max_value;
    int pixel_count;

    if (file == NULL) {
        fprintf(stderr, "Could not open input file: %s\n", filename);
        return 0;
    }

    if (!read_pgm_token(file, token, sizeof(token)) ||
        (strcmp(token, "P2") != 0 && strcmp(token, "P5") != 0)) {
        fprintf(stderr, "Unsupported image format in %s (expected P2 or P5 PGM).\n",
                filename);
        fclose(file);
        return 0;
    }

    {
        int is_ascii_pgm = (strcmp(token, "P2") == 0);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        *width = atoi(token);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        *height = atoi(token);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        max_value = atoi(token);

        if (*width <= 0 || *height <= 0 ||
            *width > MAX_WIDTH || *height > MAX_HEIGHT ||
            max_value <= 0 || max_value > 255) {
            fprintf(stderr, "Image dimensions or pixel range are not supported: %s\n",
                    filename);
            fclose(file);
            return 0;
        }

        pixel_count = (*width) * (*height);

        if (is_ascii_pgm) {
            for (int i = 0; i < pixel_count; i++) {
                if (!read_pgm_token(file, token, sizeof(token))) {
                    fprintf(stderr, "Unexpected end of image data: %s\n", filename);
                    fclose(file);
                    return 0;
                }
                input_image[i] = (unsigned char)atoi(token);
            }
        } else {
            if (fread(input_image, sizeof(unsigned char),
                      (size_t)pixel_count, file) != (size_t)pixel_count) {
                fprintf(stderr, "Could not read all image data: %s\n", filename);
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    return 1;
}

static int write_image(const char *filename, int width, int height)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        fprintf(stderr, "Could not open output file: %s\n", filename);
        return 0;
    }

    fprintf(file, "P2\n%d %d\n255\n", width, height);

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            fprintf(file, "%u ",
                    (unsigned int)output_image[row * width + col]);
        }
        fputc('\n', file);
    }

    fclose(file);
    return 1;
}

/* Starter implementation: only process pixels with a complete 3 x 3
   neighbourhood. Students will update this function for Question 1A. */
static void smooth_image(int width, int height)
{
    int row;
    int col;

    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            int sum = 0;
            int row_offset;
            int col_offset;

            for (row_offset = -1; row_offset <= 1; row_offset++) {
                for (col_offset = -1; col_offset <= 1; col_offset++) {
                    int neighbour_row = row + row_offset;
                    int neighbour_col = col + col_offset;

                    if (neighbour_row >= 0 && neighbour_row < height &&
                        neighbour_col >= 0 && neighbour_col < width) {
                        int neighbour = neighbour_row * width + neighbour_col;
                        sum += input_image[neighbour];
                    }
                }
            }

            output_image[row * width + col] = (unsigned char)(sum / 9);
        }
    }
}

int main(void)
{
    int width;
    int height;

    if (!read_image(INPUT_FILE, &width, &height)) {
        return EXIT_FAILURE;
    }

    smooth_image(width, height);

    if (!write_image(OUTPUT_FILE, width, height)) {
        return EXIT_FAILURE;
    }

    printf("Processed %s and wrote %s (%d x %d).\n",
           INPUT_FILE, OUTPUT_FILE, width, height);
    return EXIT_SUCCESS;
}
