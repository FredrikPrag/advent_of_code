//"aoc62 is the real program, even for task 1, this is legacy only\n");

// Imports
#include "../../frallfiles.h"
// #include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Program-settings
// #define FILENAME "input_test_case.txt"
#define FILENAME "input.txt"
// #define DEBUG
// #define DEBUG_ARRAYS

// Prototypes
uint8_t rowcol_cunt(char *file_name, uint64_t *number_of_rows,
                    uint64_t *number_of_cols, int64_t *elem_max,
                    int64_t *elem_min, uint8_t print);
uint8_t rowcol_to_matrix_uint16(char *file_name, uint16_t *matrix,
                                uint64_t number_of_rows,
                                uint64_t number_of_cols);
uint8_t matrix_print_char(char *array, uint64_t rows, uint64_t cols);
uint8_t matrix_print_uint16(uint16_t *array, uint64_t rows, uint64_t cols);
uint8_t opcode_array_setter(char *file_name, char *array,
                            uint64_t number_of_row, uint64_t number_of_cols);

int main() {
    printf("\n\n");
    // setting the number of rows and columns
    uint64_t number_of_rows;
    uint64_t number_of_cols;
    int64_t elem_max;
    int64_t elem_min;
#ifdef DEBUG
    rowcol_cunt(FILENAME, &number_of_rows, &number_of_cols, &elem_max,
                &elem_min, 1);
#else
    rowcol_cunt(FILENAME, &number_of_rows, &number_of_cols, 0);
#endif

    // Allocating the space for the big array of numbers, and the opcode-array
    uint16_t *p_mega_array;
    p_mega_array = (uint16_t *)calloc(
        number_of_rows - 1,
        number_of_cols * (sizeof(uint16_t))); // -1 rows to have one for OPcode
    char *p_opcode_array;
    p_opcode_array = (char *)calloc(number_of_cols, sizeof(char));

    if (p_mega_array == NULL) {
        printf("big problems, not enough space in heap for mega-array");
        free(p_mega_array);

        return 1;
    } else {
#ifdef DEBUG
        printf("all good, ready to go with mega-array\n");
#endif
    }
    if (p_opcode_array == NULL) {
        printf("big problems, not enough space in heap for opcode-array");
        free(p_opcode_array);

        return 1;
    } else {
#ifdef DEBUG
        printf("all good, ready to go with opcode-array\n");
#endif
    }

// Verifying the unset arrays
#ifdef DEBUG_ARRAYS
    matrix_print_uint16(p_mega_array, number_of_rows - 1, number_of_cols);
    printf("\n\n");
    matrix_print_char(p_opcode_array, 1, number_of_cols);
#endif

    // Setting the arrays
    rowcol_to_matrix_uint16(FILENAME, p_mega_array, number_of_rows - 1,
                            number_of_cols);
    opcode_array_setter(FILENAME, p_opcode_array, number_of_rows,
                        number_of_cols);

// Verifying the arrays
#ifdef DEBUG_ARRAYS
    matrix_print_uint16(p_mega_array, number_of_rows - 1, number_of_cols);
    printf("\n\n");
    matrix_print_char(p_opcode_array, 1, number_of_cols);
#endif

    // Calculating the stuff, doing the task
    uint64_t sum = 0;
    uint64_t col_sum;
    for (uint64_t col = 0; col < number_of_cols; col++) {
        if (p_opcode_array[col] == '+') {
            col_sum = 0;
            // printf("Lets do a sum!\n");
            for (uint64_t row = 0; row < number_of_rows - 1; row++) {
                col_sum += p_mega_array[row * number_of_cols + col];
            }
            // printf("col_sum after addition: %lu\n", col_sum);
            sum += col_sum;
        }
        if (p_opcode_array[col] == '*') {
            col_sum = 1;
            // printf("Lets do a multi!\n");
            for (uint64_t row = 0; row < number_of_rows - 1; row++) {
                col_sum *= p_mega_array[row * number_of_cols + col];
            }
            // printf("col_sum after multi: %lu\n", col_sum);
            sum += col_sum;
        }
    }
    printf("The final answer is: %lu\n", sum);

    // Freeing up the space from the arrays
    free(p_mega_array);
    free(p_opcode_array);
    printf("aoc62 is the real program, even for task 1, this is legacy only\n");

    return 0;
}

uint8_t opcode_array_setter(char *file_name, char *array,
                            uint64_t number_of_row, uint64_t number_of_cols) {
    const uint32_t MAX_LINE_LENGTH = 100000;

    FILE *pf;
    char *input_file = file_name;
    pf = fopen(input_file, "r");
    if (!pf) {
        printf("Something wrong with file-opening in opcode_setter, mayby "
               "wrong file-name?");
        fclose(pf);

        return 1;
    }

    char *line;
    line = (char *)malloc(sizeof(char) * MAX_LINE_LENGTH);
    if (!line) {
        printf("Issues finding memory for a line, terminating opcode-setter");
        fclose(pf);
        free(line);

        return 1;
    }

    uint64_t col;

    // Speedrunning the file to get to the right line
    for (uint64_t row = 0; row < number_of_row - 1; row++) {
        fgets(line, MAX_LINE_LENGTH - 1, pf);
    }

    // printf("The string: %s\n",line);
    fgets(line, MAX_LINE_LENGTH - 1, pf);
    // printf("The string: %s\n",line);
    char *token = strtok(
        line, ", \t\n"); // Use " \t" to split by both space and tab, also ','
    col = 0;
    while (token != NULL) {
        if (*token != '\0' && *token != ' ' && *token != '\t' &&
            *token != ',' && *token != '\n' && *token != EOF) {
            // printf("The token as string: %s\n",token);
            // printf("The token as char: %c\n",token[0]);
            array[col] = token[0];
            col++;
        }
        token = strtok(NULL, " \t"); // Continue with the next token
    }
    fclose(pf);
    free(line);

    return 0;
}
