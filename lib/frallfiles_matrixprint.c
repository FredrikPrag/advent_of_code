#include "frallfiles_matrixprint.h"
#include <inttypes.h>
#include <stdio.h>

uint8_t matrix_print_char(char *array, uint64_t rows_nmb, uint64_t cols_nmb) {
    for (uint64_t row_ind = 0; row_ind < rows_nmb; row_ind++) {
        printf("[");
        for (uint64_t col_ind = 0; col_ind < cols_nmb; col_ind++) {
            printf("%c", array[row_ind * cols_nmb + col_ind]);
            if (col_ind < cols_nmb - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    return 0;
}

uint8_t matrix_print_char_nofluff(char *array, uint64_t rows_nmb, uint64_t cols_nmb) {
    for (uint64_t row_ind = 0; row_ind < rows_nmb; row_ind++) {
        for (uint64_t col_ind = 0; col_ind < cols_nmb; col_ind++) {
            printf("%c", array[row_ind * cols_nmb + col_ind]);
            if (col_ind < cols_nmb - 1) {
            }
        }
        printf("\n");
    }

    return 0;
}

uint8_t matrix_print_uint16(uint16_t *array, uint64_t rows, uint64_t cols) {
    for (uint64_t row = 0; row < rows; row++) {
        printf("[");
        for (uint64_t col = 0; col < cols; col++) {
            printf("%u", array[row * cols + col]);
            if (col < cols - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    return 0;
}

uint8_t matrix_print_uint64(uint64_t *array, uint64_t rows, uint64_t cols) {
    for (uint64_t row = 0; row < rows; row++) {
        printf("[");
        for (uint64_t col = 0; col < cols; col++) {
            printf("%lu", array[row * cols + col]);
            if (col < cols - 1) {
                printf(", ");
            }
        }
        printf("]\n");
    }

    return 0;
}
