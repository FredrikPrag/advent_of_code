// Program written in feb2026 by Fredrik Prag

// Imports
#include "frallfiles.h"
#include "frallfiles_matrixprint.h"
#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Program-settings
// #define FILENAME "input_test_case.txt"
#define FILENAME "input.txt"
// #define DEBUG_ONE

// Strings
#define BAD_INPUT_LINE_LENGTH "Bad input, non-homogenous line-length in input, exiting program\n"
#define MEM_ALLOC_FAIL "memory allocation failed, terminating program\n"

// Prototypes imported
uint8_t line_length_finder(const char *file_name, uint64_t *line_length, const uint8_t print, uint8_t *homogenous);
uint8_t rowcol_cunt(
    const char *file_name,
    uint64_t *number_of_rows,
    uint64_t *number_of_cols,
    int64_t *elem_max,
    int64_t *elem_min,
    const uint8_t print
);
uint8_t matrix_print_char(char *array, uint64_t rows, uint64_t cols);
uint8_t txtfile_to_charmatrix_2d(const char *file_name, char *matrix, const uint64_t rows, const uint64_t cols);

// Prototypes local
uint8_t beam_setter(char *matrix_in, char *matrix_beam, uint64_t rows, uint64_t cols);
uint8_t shoot_beam(char *matrix_in, char *matrix_beam, uint64_t rows, uint64_t cols);
uint8_t final_beam_counter(char *matrix_beam, uint64_t rows, uint64_t cols, uint64_t *final_count);
uint8_t number_of_splitters(char *matrix_in, uint64_t rows, uint64_t cols, uint64_t *splitters);

int main() {

    // Finding the linelength and number of rows
    uint64_t line_length;
    uint64_t rows;
    uint64_t cols;

#ifdef DEBUG_ONE
    uint8_t homogenous = 0;
    if (line_length_finder(FILENAME, &line_length, 1, &homogenous) || 0 == homogenous) {
        printf(BAD_INPUT_LINE_LENGTH);
        return 1;
    }
    int64_t elem_max; // Not used
    int64_t elem_min; // Not used
    rowcol_cunt(FILENAME, &rows, &cols, &elem_max, &elem_min, 1);
#else
    uint8_t homogenous = 0;
    if (line_length_finder(FILENAME, &line_length, 0, &homogenous) || 0 == homogenous) {
        printf(BAD_INPUT_LINE_LENGTH);
        return 1;
    }
    int64_t elem_max; // Not used
    int64_t elem_min; // Not used
    rowcol_cunt(FILENAME, &rows, &cols, &elem_max, &elem_min, 0);
#endif
    cols = line_length - 1; // Remove the EOF and newline

    // Allocate space for 2 matrixes, one for input and one for calculated beams
    char *matrix_in;
    char *matrix_beam;

    matrix_in = (char *)malloc(cols * rows * sizeof(char));
    if (!matrix_in) {
        printf(MEM_ALLOC_FAIL);
        return 1;
    }
    matrix_beam = (char *)malloc(cols * rows * sizeof(char));
    if (!matrix_beam) {
        printf(MEM_ALLOC_FAIL);

        free(matrix_in);
        return 1;
    }

    // Filling out matrix_in and matrix_beam
    txtfile_to_charmatrix_2d(FILENAME, matrix_in, rows, cols);
    beam_setter(matrix_in, matrix_beam, rows, cols);

// verifying the matrixes
#ifdef DEBUG_ONE
    printf("Matrixes:\n");
    matrix_print_char(matrix_in, rows, cols);
    printf("\n");
    matrix_print_char(matrix_beam, rows, cols);
#endif

    // Shooting the beam
    shoot_beam(matrix_in, matrix_beam, rows, cols);

    // Looking at the result
    uint64_t final_beams;
    uint64_t splitters;
#ifdef DEBUG_ONE
    printf("\n");
    printf("Matrix after beam:\n");
    matrix_print_char(matrix_beam, rows, cols);
#endif
    final_beam_counter(matrix_beam, rows, cols, &final_beams);
    number_of_splitters(matrix_in, rows, cols, &splitters);
    printf("Final beam-count is: %lu\n", final_beams);
    printf("Final splitter-count is: %lu\n", splitters - 1);

    // Exiting gracefully
    free(matrix_in);
    free(matrix_beam);
    return 0;
}

uint8_t beam_setter(char *matrix_in, char *matrix_beam, uint64_t rows, uint64_t cols) {

    for (uint64_t i = 0; i < rows * cols; i++) {
        if ('S' == matrix_in[i]) {
            matrix_beam[i] = '|';
        } else {
            matrix_beam[i] = '.';
        }
    }

    return 0;
}

uint8_t shoot_beam(char *matrix_in, char *matrix_beam, uint64_t rows, uint64_t cols) {

    uint64_t splits = 0;
    // for row in matrix_beam:
    for (uint64_t rowindex = 0; rowindex < rows - 1; rowindex++) { // rows -1 to not do last row, bc there is no row under.
        // for index (char)
        for (uint64_t col = 0; col < cols; col++) {
            // if index,row is beam:
            if ('|' == matrix_beam[rowindex * cols + col]) {
                // look at matrix_in of index,row: if its a splitter:
                if ('^' == matrix_in[rowindex * cols + col]) {
                    splits += 1;
                    // matrix_beam(row + 1, index -1) AND matrix_beam(row + 1, index +1) = BEAM ('|')
                    if ('.' == matrix_beam[(rowindex + 1) * cols + (col - 1)]) {
                        matrix_beam[(rowindex + 1) * cols + (col - 1)] = '|';
                        // splits += 1;
                    } else {
                        // printf("else\n");
                    }
                    if ('.' == matrix_beam[(rowindex + 1) * cols + (col + 1)]) {
                        matrix_beam[(rowindex + 1) * cols + (col + 1)] = '|';
                        // splits += 1;
                    } else {
                        printf("else\n");
                    }
                    // matrix_beam(row, index) = SPLITTER ('^')
                    matrix_beam[(rowindex)*cols + (col)] = '^';
                } else {
                    matrix_beam[(rowindex + 1) * cols + (col)] = '|';
                }
            }
        }
    }
    printf("Splitts according to shoot-beam: %lu\n", splits);

    return 0;
}

uint8_t final_beam_counter(char *matrix_beam, uint64_t rows, uint64_t cols, uint64_t *final_count) {
    uint64_t count = 0;
    for (uint64_t col = 0; col < cols; col++) {
        if ('|' == matrix_beam[(rows - 1) * cols + col]) {
            count += 1;
        }
    }
    *final_count = count;

    return 0;
}

uint8_t number_of_splitters(char *matrix_in, uint64_t rows, uint64_t cols, uint64_t *splitters) {
    uint64_t count = 0;
    for (uint64_t rowindex = 0; rowindex < rows; rowindex++) {
        for (uint64_t col = 0; col < cols; col++) {
            if ('^' == matrix_in[(rowindex)*cols + col]) {
                count += 1;
            }
        }
    }
    *splitters = count;

    return 0;
}
