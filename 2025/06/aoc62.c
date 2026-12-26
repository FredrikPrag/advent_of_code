// Program written in feb2026 by Fredrik Prag

// Imports
#include "frallfiles.h"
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
// #define DEBUG_PART2
// #define DEBUG_ARRAYS2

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
uint8_t matrix_print_uint16(uint16_t *array, uint64_t rows, uint64_t cols);

// Prototypes local
uint8_t rowcol_to_matrix_uint16(char *file_name, uint16_t *matrix, uint64_t number_of_rows, uint64_t number_of_cols);
uint8_t giga_array_setter(char *file_name, char *array, uint64_t rows, uint64_t cols);
uint8_t opcode_array_setter(char *file_name, char *array, uint64_t number_of_row, uint64_t number_of_cols);
uint8_t task2(
    char *giga_array,
    uint64_t giga_rows,
    uint64_t giga_cols,
    char *opcode_array,
    uint64_t opcode_cols,
    uint64_t *answer
);

int main() {
    printf("\n\n");

    // setting the number of rows and columns
    uint64_t number_of_rows;
    uint64_t number_of_cols;
    int64_t elem_max;
    int64_t elem_min;
#ifdef DEBUG
    rowcol_cunt(FILENAME, &number_of_rows, &number_of_cols, &elem_max, &elem_min, 1);
    printf("Miniumum element: %ls\n", elem_min);
    printf("Maxiumum element: %ls\n", elem_max);
#else
    rowcol_cunt(FILENAME, &number_of_rows, &number_of_cols, &elem_max, &elem_min, 0);
#endif

    // Making sure that the program-input is okay
    if ((UINT16_MAX < elem_max) || (0 > elem_min)) {
        printf("The code needs a major overhaul regarding uint16 for matrixes, "
               "and possibly many more types. Exiting program\n");
        return 1;
    }

    // Allocating the space for the big array of numbers, and the opcode-array,
    // The ordering now means possible memory-leak
    uint16_t *p_mega_array;
    p_mega_array = (uint16_t *)calloc(
        number_of_rows - 1,
        number_of_cols * (sizeof(uint16_t))
    ); // -1 rows to have one for OPcode
    char *p_opcode_array;
    p_opcode_array = (char *)calloc(number_of_cols, sizeof(char));

    if (p_mega_array == NULL) {
        printf("big problems, not enough space in heap for mega-array");
        free(p_opcode_array);

        return 1;
    } else {
#ifdef DEBUG
        printf("all good, ready to go with mega-array\n");
#endif
    }
    if (p_opcode_array == NULL) {
        printf("big problems, not enough space in heap for opcode-array");
        free(p_mega_array);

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
    rowcol_to_matrix_uint16(FILENAME, p_mega_array, number_of_rows - 1, number_of_cols);
    opcode_array_setter(FILENAME, p_opcode_array, number_of_rows, number_of_cols);

// Verifying the arrays
#ifdef DEBUG_ARRAYS
    matrix_print_uint16(p_mega_array, number_of_rows - 1, number_of_cols);
    printf("\n\n");
    matrix_print_char(p_opcode_array, 1, number_of_cols);
#endif

    // Calculating the stuff, doing the task 1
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
    printf("The final answer for part 1 is: %lu\n\n", sum);

    // Starting Task 2, we have to read the file in a different way now.
    // Really the matrix from part1 is not usable anymore, we have to have a
    // character-aligned array Freeing up the space from the arrays, saving the
    // op-code array, calculating the number of rows in giga_array
    free(p_mega_array);
    uint64_t line_length;
    uint8_t homogenous;
#ifdef DEBUG_PART2
    line_length_finder(FILENAME, &line_length, 1, &homogenous);
#else
    line_length_finder(FILENAME, &line_length, 0, &homogenous);
#endif
    uint64_t number_of_giga_cols =
        line_length - 1 +
        1; // Line_length -1 because we dont want \n or EOF, +1 beacuse we want
           // an empty row of spaces in the rightmost part of giga_array

    // Making a GIGA_ARRAY. One array for all the characters in the textfile,
    // each character gets a slot in a matrix, except newlines and EOF. We also
    // include the OP-codes in this one. Line-length -1 because we dont want
    // newlines or EOF
    char *p_giga_array;
    p_giga_array =
        (char *)calloc(number_of_rows, number_of_giga_cols * (sizeof(char)));
    if (NULL == p_giga_array) {
        free(p_opcode_array);
        printf("Error allocating memory for giga array, exiting program");
        return 1;
    }

// Just looking at how unicode behaves
// unicode ' ' = , '+' = , '*' = .
#ifdef DEBUG_PART2
    char c = ' ';
    printf("char:' ' %d\n", c);
    c = '\n';
    printf("char:'\n' %d\n", c);
    c = EOF;
    printf("char:EOF %d\n\n\n", c);
    c = '1';
    printf("char:'1' %hhu\n", c);
#endif

// Verifying the unset giga-array
#ifdef DEBUG_ARRAYS2
    matrix_print_char(p_giga_array, number_of_rows,
                      number_of_giga_cols); // ll -1 because of EOF n \n
    printf("\n\n");
#endif

    // Setting the giga-array
    giga_array_setter(FILENAME, p_giga_array, number_of_rows, number_of_giga_cols);

// Verifying the set giga-array
#ifdef DEBUG_ARRAYS2
    matrix_print_char(p_giga_array, number_of_rows,
                      number_of_giga_cols); // ll -1 because of EOF n \n
    printf("\n\n");
#endif

    // Calculating the stuff, doing the task 2
    uint64_t answer2;
    task2(p_giga_array, number_of_rows, number_of_giga_cols, p_opcode_array, number_of_cols, &answer2);
    printf("The final answer for part 2: %lu\n", answer2);

    // Closing down
    free(p_opcode_array);
    free(p_giga_array);
    return 0;
}

uint8_t opcode_array_setter(char *file_name, char *array, uint64_t number_of_row, uint64_t number_of_cols) {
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
        line, ", \t\n"
    ); // Use " \t" to split by both space and tab, also ','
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

uint8_t giga_array_setter(char *file_name, char *array, uint64_t rows, uint64_t cols) {
    FILE *pf;
    pf = fopen(file_name, "r");
    if (!pf) {
        printf("Something wrong with file-opening in giga_array_setter, mayby "
               "wrong file-name?");
        fclose(pf);

        return 1;
    }
    uint64_t row = 0;
    uint64_t col = 0;
    char c = 'F'; // Needs initialization beacuse I cant be bothered to change
                  // to a do-while
    while (EOF != (c = getc(pf))) {
        if ('\n' == c) {
            array[row * cols + col] = ' '; // Adding the end of line space
            col = 0;
            row++;
        } else {
            array[row * cols + col] = c;
            col++;
        }
    }
    array[row * cols + col] = ' '; // Adding the last ' '
    fclose(pf);

    return 0;
}

uint8_t task2(char *giga_array, uint64_t giga_rows, uint64_t giga_cols, char *opcode_array, uint64_t opcode_cols, uint64_t *answer) {
    uint64_t character = 0; // Reading all lines at once from left to right,
                            // character is steps to right
    uint64_t num_sum = 0;   // for each character in a number
    uint64_t tot_sum = 0;   // The total sum that is the final answer
    uint32_t opcode_counter = 0;
    uint8_t empty;    // For making sure that we catch empty columns
    uint8_t temp_nmb; // The digits we look at, can be 0-9 or ' '

    uint64_t col_sum = (opcode_array[0] == '*')
                           ? 1
                           : 0; // Each total column, opcode_bundle-number

    while (character < giga_cols) {
#ifdef DEBUG_PART2
        printf("\n\nstart of new character: ocode_counter = %u opcode = %c\n", opcode_counter, opcode_array[opcode_counter]);
#endif
        num_sum = 0;

        // Finding the number of the single row, perhaps this should be seperate
        // function.
        empty = 1;
        for (uint32_t row = 0; row < giga_rows - 1;
             row++) { // giga_rows -1 because we dont want the opcode
            temp_nmb = (uint8_t)(giga_array[giga_cols * row + character] -
                                 '0'); // Converting from char to uint8
            if (240 != temp_nmb) {     // 240 is corresponding to ' '
#ifdef DEBUG_PART2
                printf("temp-number: %hhu\n", temp_nmb);
#endif
                empty = 0;
                num_sum *= 10;
                num_sum += temp_nmb;
            }
        }

        // If the number exists (non-empty row): Add it or multiply it to actual
        // opcode-bundle
        if (!empty) {
#ifdef DEBUG_PART2
            printf("num_sum = %lu\n", num_sum);
#endif
            if ('+' == opcode_array[opcode_counter]) {
                col_sum += num_sum;
            } else if ('*' == opcode_array[opcode_counter]) {
                col_sum *= num_sum;
            } else {
                printf("error in code\n");
            }
        } else { // empty row, means opcode-bundle-number is to be added to
                 // tot_sum
            tot_sum += col_sum;
#ifdef DEBUG_PART2
            printf("total sum has been increased by: %lu\n", col_sum);
#endif
            opcode_counter++;

            // Priming for next opcode
            if (opcode_cols >
                opcode_counter) { // Just making sure we are not out of bounds
                                  // for final column
                if ('+' == opcode_array[opcode_counter]) {
#ifdef DEBUG_PART2
                    printf("Resetting colsum to 0");
#endif
                    col_sum = 0; // Zero so adding is possible
                }
                if ('*' == opcode_array[opcode_counter]) {
#ifdef DEBUG_PART2
                    printf("Resetting colsum to 1");
#endif
                    col_sum = 1; // Has to be one so it can be multiplied
                }
            }
        }

        character++;
#ifdef DEBUG_PART2
        printf("incrementing character, new characternumber: %lu\n", character);
#endif
    }

    *answer = tot_sum;

    return 0;
}

uint8_t rowcol_to_matrix_uint16(char *file_name, uint16_t *matrix, uint64_t number_of_rows, uint64_t number_of_cols) {
    const uint32_t MAX_LINE_LENGTH = 4096; // POSIX Standard

    FILE *pf;
    char *input_file = file_name;
    pf = fopen(input_file, "r");
    if (!pf) {
        printf("Something wrong with file-opening in rowcol_to_matrix, mayby "
               "wrong file-name?");
        fclose(pf);

        return 1;
    }
    char *line;
    line = (char *)malloc(sizeof(char) * MAX_LINE_LENGTH);
    if (!line) {
        printf(
            "Issues finding memory for a line, terminating rowcol_to_matrix"
        );
        fclose(pf);
        free(line);

        return 1;
    }
    uint64_t col;
    for (uint64_t row = 0; row < number_of_rows; row++) {
        // printf("The string: %s\n",line);
        fgets(line, MAX_LINE_LENGTH - 1, pf);
        // printf("The string: %s\n",line);
        char *token = strtok(
            line,
            ", \t\n"
        ); // Use " \t" to split by both space and tab, also ','
        col = 0;
        while (token != NULL) {
            if (*token != '\0' && *token != ' ' && *token != '\t' &&
                *token != ',' && *token != '\n' && *token != EOF) {
                // printf("The token as string: %s\n",token);
                uint16_t element = (uint16_t)atol(token);
                // printf("The token as element: %d\n",element);
                matrix[row * number_of_cols + col] = element;
                col++;
            }
            token = strtok(NULL, ", \t"); // Continue with the next token
        }
    }
    fclose(pf);
    free(line);

    return 0;
}
