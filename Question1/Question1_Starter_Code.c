
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH  1028
#define MAX_HEIGHT 1028
#define MAX_PIXELS (MAX_WIDTH * MAX_HEIGHT)

#define INPUT_FILE  "input_images/image0.pgm"
#define OUTPUT_FILE "output_images/image0.pgm"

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


static int read_image(const char* filename, int* width, int* height,
        unsigned char** input_image)
{
    FILE* file = fopen(filename, "rb");
    char token[64];
    int max_value;
    size_t pixel_count;

    if (file == NULL) {
        fprintf(stderr, "Could not open input file: %s\n", filename);
        return 0;
    }

    if (!read_pgm_token(file, token, sizeof(token)) ||
        (strcmp(token, "P2") != 0 && strcmp(token, "P5") != 0)) {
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
            max_value <= 0 || max_value > 255) {
            fclose(file);
            return 0;
        }

        pixel_count = (size_t)(*width) * (size_t)(*height);

        *input_image = malloc(pixel_count);

        if (*input_image == NULL) {
            fclose(file);
            return 0;
        }

        if (is_ascii_pgm) {
            for (size_t i = 0; i < pixel_count; i++) {
                if (!read_pgm_token(file, token, sizeof(token))) {
                    free(*input_image);
                    *input_image = NULL;
                    fclose(file);
                    return 0;
                }
                (*input_image)[i] = (unsigned char)atoi(token);
            }
        }
        else {
            if (fread(*input_image, 1, pixel_count, file) != pixel_count) {
                free(*input_image);
                *input_image = NULL;
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    return 1;
}

static int write_image(const char* filename, int width, int height,
        unsigned char* output_image)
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

static void smooth_image(int width, int height,
    unsigned char* input_image,
    unsigned char* output_image)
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
    int i;
    int width;
    int height;
    char input_file[100];
    char output_file[100];
    unsigned char* input_image = NULL;
    unsigned char* output_image = NULL;

    for (i = 0; i < 24; i++) {
        sprintf(input_file, "input_images/a%d.pgm", i);
        sprintf(output_file, "output_images/a%d.pgm", i);

        if (!read_image(input_file, &width, &height, &input_image)) {
            return EXIT_FAILURE;
        }

        output_image = malloc((size_t)width * height);

        if (output_image == NULL) {
            free(input_image);
            return EXIT_FAILURE;
        }

        smooth_image(width, height, input_image, output_image);

        if (!write_image(output_file, width, height, output_image)) {
            free(input_image);
            free(output_image);
            return EXIT_FAILURE;
        }

        printf("Processed %s and wrote %s (%d x %d).\n",
            input_file, output_file, width, height);

        free(input_image);
        free(output_image);
        input_image = NULL;
        output_image = NULL;
    }

    return EXIT_SUCCESS;
}
