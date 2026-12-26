// Imports
#include "frallfiles.h"
#include "frallfiles_matrixprint.h"
#include <ctype.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Program settings
#define FILENAME "input_testcase.txt"
// #define FILENAME "input.txt"
// #define FILENAME "input_testcase_illegal_node_twice2.txt"
// #define FILENAME "input_testcase_illegal_90degree.txt"
// #define FILENAME "input_testcase_illegal_crossing2.txt"

// Debugging and printing
#define PROGRESS
// #define DEBUG_PART_ONE
// #define DEBUG_INPUT
// #define DEBUG_CORDS_INPUT
// #define DEBUG_MAKE_BOARD
#define DEBUG_BOARD_COUNTOUR
// #define DEBUG_CONTOUR_SNAKE_BEHAVIOR
#define DEBUG_BOARD_OUTSIDE_IN
// #define DEBUG_BOARD_FILLING
#define DEVELOP_QUEUE

// Macro functions
#define max(A, B) ((A) > (B) ? (A) : (B))
#define min(A, B) ((A) < (B) ? (A) : (B))

// Strings
#define WARNING_DATA_TYPE "Input exceeds allowed size datatype, terminating program.\n"
#define WARNING_DATA_AMOUNT "To much data, terminating program.\n"
#define ALLOC_FAIL "Memory allocation failed, terminating program.\n"
#define COUNTOUR_SNAKE_WARNING_NODE "Contour-Snake goes into same node twice!\n"
#define COUNTOUR_SNAKE_WARNING_TAILCROSS "Contoursnake crosses it's own tail!\n"
#define COUNTOUR_SNAKE_WARNING_90DEGREE "Contoursnake didn't turn 90 degrees!!\n"

// Struct prototypes
typedef struct cord_t cord_t;
typedef struct board_t board_t;
typedef struct cord_queue_t cord_queue_t;

// Prototypes local
uint64_t nmb_area_finder(uint64_t nmb_red_tiles);
uint8_t startup(uint64_t *nmb_red_tiles, uint64_t *nmb_areas);
uint8_t set_cords(cord_t **p_cords, uint64_t nmb_red_tiles);
uint8_t print_all_cords(cord_t *p_cords, uint64_t nmb_red_tiles);
uint8_t find_biggest_area(cord_t *p_cords, uint64_t nmb_red_tiles, uint64_t *biggest_area);
uint8_t find_area(cord_t *p_cords, uint64_t id1, uint64_t id2, uint64_t *area);
uint8_t make_board(board_t *bd_board, cord_t *p_cords, const uint64_t nmb_red_tiles);
uint8_t fill_contour(board_t *bd_board, cord_t *p_cords, const uint64_t nmb_red_tiles);
uint8_t leg_fill_along_x(board_t *bd_board, const uint32_t y, const uint32_t x1, const uint32_t x2);
uint8_t leg_fill_along_y(board_t *bd_board, const uint32_t x, const uint32_t y1, const uint32_t y2);
uint8_t fill_middle(board_t *bd_board);
uint8_t fill_middle_old(board_t *bd_board);
uint8_t fill_row(board_t *bd_board, const uint32_t y_ind);
uint8_t outside_recursion_fill(board_t *bd_board);
uint8_t queue_tester(board_t *bd_board, cord_t *p_cords, uint64_t nmb_red_tiles, cord_queue_t *que);

// Prototypes imported
uint8_t rowcol_cunt(
    const char *file_name,
    uint64_t *number_of_rows,
    uint64_t *number_of_cols,
    int64_t *elem_max,
    int64_t *elem_min,
    const uint8_t print
);
uint8_t matrix_print_char_nofluff(char *array, uint64_t rows_nmb, uint64_t cols_nmb);

// Structures local
struct cord_t {
    uint64_t id;
    uint32_t x;
    uint32_t y;
};

struct board_t {
    char *array_2d;
    uint32_t rows_nmb;
    uint32_t cols_nmb;
};

struct cord_queue_t {
    cord_t *coords;
    uint64_t cords_nmd;
};

int main() {

    // Init
    int ret = 1;
    cord_queue_t que = {0};
    board_t bd_board = {0};
    cord_t *p_cords = NULL;

    //////// PART ONE ////////

    // Starting up, assessing input, checking datatypes, setting number of areas and red tiles
    uint64_t nmb_red_tiles;
    uint64_t nmb_areas;
    if (startup(&nmb_red_tiles, &nmb_areas)) goto out;

    // Getting the input and putting them in an array
    if (set_cords(&p_cords, nmb_red_tiles)) goto out;
#ifdef DEBUG_CORDS_INPUT
    print_all_cords(p_cords, nmb_red_tiles);
#endif

    // Finding the biggest area
    uint64_t biggest_area = 0;
    find_biggest_area(p_cords, nmb_red_tiles, &biggest_area);
    uint64_t ans_one = biggest_area;
    printf("Answer Part one: %lu\n", ans_one);

    //////// PART TWO ////////

    // Make a 2d-char array inside bd_board
    if (make_board(&bd_board, p_cords, nmb_red_tiles)) goto out;

#ifdef DEBUG_MAKE_BOARD
    printf("nmb of rows: %u\n", bd_board.rows_nmb);
    printf("nmb of cols: %u\n", bd_board.cols_nmb);
    matrix_print_char_nofluff(&(*(bd_board.array_2d)), bd_board.rows_nmb, bd_board.cols_nmb);
#endif

    // Fill the countour
    if (fill_contour(&bd_board, p_cords, nmb_red_tiles)) goto out;

#ifdef DEBUG_BOARD_COUNTOUR
    matrix_print_char_nofluff(&(*(bd_board.array_2d)), bd_board.rows_nmb, bd_board.cols_nmb);
#endif

// Function just for testing the queue-struct
#ifdef DEVELOP_QUEUE
    queue_tester(&bd_board, p_cords, nmb_red_tiles, &que);
#endif

    // Filling from outside
    if (outside_recursion_fill(&bd_board)) goto out;
#ifdef PROGRESS
    printf("Outside-in recursion is done.\n");
#endif
#ifdef DEBUG_BOARD_OUTSIDE_IN
    matrix_print_char_nofluff(&(*(bd_board.array_2d)), bd_board.rows_nmb, bd_board.cols_nmb);
#endif

    // Filling the middle
    fill_middle(&bd_board);
#ifdef DEBUG_BOARD_FILLING
    matrix_print_char_nofluff(&(*(bd_board.array_2d)), bd_board.rows_nmb, bd_board.cols_nmb);
#endif
#ifdef PROGRESS
    printf("Middle has been filled\n");
#endif

    printf("We go all program through\n");
    printf("Part 2 is not finished yet\n");
    ret = 0;

out:
    free(bd_board.array_2d);
    bd_board.array_2d = NULL;

    free(p_cords);
    p_cords = NULL;

    return ret;
}

uint64_t nmb_area_finder(uint64_t nmb_red_tiles) {
    uint64_t count = 0;
    for (uint64_t i = 1; i < nmb_red_tiles; i++) {
        for (uint64_t j = i + 1; j <= nmb_red_tiles; j++) {
            count++;
        }
    }
    return count;
}

uint8_t startup(uint64_t *nmb_red_tiles, uint64_t *nmb_areas) {

    uint64_t dim;
    int64_t elem_max, elem_min;
    if (rowcol_cunt(FILENAME, &(*nmb_red_tiles), &dim, &elem_max, &elem_min, 0)) {
        return 1;
    }
    if (elem_max >= INT32_MAX || elem_min < 0) {
        printf(WARNING_DATA_TYPE);
        return 1;
    }
    uint64_t nmb_areas_su = nmb_area_finder((*nmb_red_tiles));
    if (nmb_areas_su >= UINT32_MAX) {
        printf(WARNING_DATA_AMOUNT);
        return 1;
    } else {
        *nmb_areas = nmb_areas_su;
    }
#ifdef DEBUG_INPUT
    rowcol_cunt(FILENAME, &(*nmb_red_tiles), &dim, &elem_max, &elem_min, 1);
    printf("u32 max: %u\n", UINT32_MAX);
    printf("u16 max: %u\n", UINT16_MAX);
    printf("nmb of areas: %lu\n", *nmb_areas);
#endif

    return 0;
}

uint8_t set_cords(cord_t **pp_cords, uint64_t nmb_red_tiles) {

    // Allocating the cords-array
    if (NULL != *pp_cords) {
        printf(ALLOC_FAIL);
        return 1;
    } else {
        (*pp_cords) = (cord_t *)calloc(nmb_red_tiles, sizeof(cord_t));
    }
    if (NULL == *pp_cords) {
        printf(ALLOC_FAIL);
        return 1;
    }

    ///////////////Modified rowcol_cunt to set the tokens to p_cords///////////////
    const uint64_t LINE_MAX = 4096; // POSIX Standard

    // Setting the line-length for allocation
    uint64_t max_line_length;
    uint8_t homogenous_line_length;
    if (line_length_finder(FILENAME, &max_line_length, 0, &homogenous_line_length)) {
        return 1;
    }
    if (LINE_MAX <= max_line_length) {
        printf("set_cords exits because line-length is to long for fgets\n");
        return 1;
    }
    max_line_length += 2; // Just to make sure we don't break bounds

    ////// Exporting the columns
    FILE *pf;
    pf = fopen(FILENAME, "r");
    if (!pf) {
        printf("Something wrong with file-opening in set_cols, mayby wrong file-name?");

        return 1;
    }
    uint32_t element;
    uint64_t count = 0;
    char *line;
    line = (char *)malloc(sizeof(char) * (max_line_length + 1));
    if (!line) {
        printf("Issues finding memory for a line, terminating set_cords");
        fclose(pf);

        return 1;
    }
    char *token;
    for (uint64_t row = 0; row < nmb_red_tiles; row++) {
        fgets(line, max_line_length - 1, pf);
        token = strtok(line, ", \t\n");
        count = 0;
        while (token != NULL) {
            if (*token != '\0' && *token != ' ' && *token != '\t' && *token != ',' && *token != '\n' && *token != EOF) {
                count++;
                element = (int32_t)atol(token);
                if (1 == count) {
                    (*pp_cords)[row].x = element;
                    (*pp_cords)[row].id = row + 1; // +1 to go from index to nmb
                } else {
                    (*pp_cords)[row].y = element;
                }
            }
            token = strtok(NULL, ", \t"); // Continue with the next token
        }
    }

    // Exiting gracefully
    fclose(pf);
    free(line);
    return 0;
}

uint8_t print_all_cords(cord_t *p_cords, uint64_t nmb_red_tiles) {
    for (uint64_t i = 0; i < nmb_red_tiles; i++) {
        printf("ID: %lu, x: %u, y: %u\n", p_cords[i].id, p_cords[i].x, p_cords[i].y);
    }
    return 0;
}

uint8_t find_biggest_area(cord_t *p_cords, uint64_t nmb_red_tiles, uint64_t *biggest_area) {

    // Going through all combinations of coordinates
    uint64_t area = 0;
    for (uint64_t i = 1; i < nmb_red_tiles; i++) {
        for (uint64_t j = i + 1; j <= nmb_red_tiles; j++) {
            find_area(&(*p_cords), i, j, &area);
            if (area > *biggest_area) {
                *biggest_area = area;
            }
        }
    }

    return 0;
}

uint8_t find_area(cord_t *p_cords, uint64_t id1, uint64_t id2, uint64_t *area) {
    uint64_t ind1 = id1 - 1;
    uint64_t ind2 = id2 - 1;
    int32_t x1 = (int32_t)p_cords[ind1].x;
    int32_t x2 = (int32_t)p_cords[ind2].x;
    int32_t y1 = (int32_t)p_cords[ind1].y;
    int32_t y2 = (int32_t)p_cords[ind2].y;
    uint64_t dx = (uint64_t)abs(x1 - x2);
    uint64_t dy = (uint64_t)abs(y1 - y2);

    *area = (uint64_t)(dx + 1) * (dy + 1);
    return 0;
}

uint8_t make_board(board_t *bd_board, cord_t *p_cords, const uint64_t nmb_red_tiles) {

    // Finding max_x and max_y
    uint32_t max_x = 0;
    uint32_t max_y = 0;
    uint32_t x = 0;
    uint32_t y = 0;
    for (uint64_t i = 0; i < nmb_red_tiles; i++) {
        x = p_cords[i].x;
        y = p_cords[i].y;
        if (x > max_x) {
            max_x = x;
        }
        if (y > max_y) {
            max_y = y;
        }
    }
    max_x += 1; // These are just so the outside filling can go around the whole board on the outside
    max_y += 1;
#ifdef DEBUG_MAKE_BOARD
    printf("max_x: %u\n", max_x);
    printf("max_y: %u\n", max_y);
#endif

    // Allocating space for the board
    uint64_t rows_nmb = max_y + 1; //+1 for index to number
    uint64_t cols_nmb = max_x + 1;
    if (NULL != (*bd_board).array_2d) {
        printf("Unknown error in make_board\n");
        return 1;
    } else {
        (*bd_board).array_2d = (char *)calloc(rows_nmb * cols_nmb, sizeof(char));
    }
    if (NULL == (*bd_board).array_2d) {
        printf(ALLOC_FAIL);
        return 1;
    } else {
        (*bd_board).rows_nmb = rows_nmb;
        (*bd_board).cols_nmb = cols_nmb;
    }
#ifdef PROGRESS
    printf("Board has been allocated\n");
#endif

    // Filling the board with '.'
    for (uint64_t row_ind = 0; row_ind < rows_nmb; row_ind++) {
        for (uint64_t col_ind = 0; col_ind < cols_nmb; col_ind++) {
            ((*bd_board).array_2d)[row_ind * cols_nmb + col_ind] = '.';
        }
    }
#ifdef PROGRESS
    printf("Board has been filled with '.'\n");
#endif

    return 0;
}

uint8_t fill_contour(board_t *bd_board, cord_t *p_cords, const uint64_t nmb_red_tiles) {

#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
    uint8_t next_has_to_be_along_x = 0;
    uint8_t next_has_to_be_along_y = 0;
#endif
    uint32_t x1;
    uint32_t x2 = (p_cords[0]).x; // These being set here primes the loop
    uint32_t y1;
    uint32_t y2 = (p_cords[0]).y;
    for (uint64_t i = 0; i < nmb_red_tiles - 1; i++) { // -1 because we do last to first after loop
        x1 = x2;
        y1 = y2;
        x2 = (p_cords[i + 1]).x; // Is not out of bound because of loop is to -1
        y2 = (p_cords[i + 1]).y;
        if (x1 == x2) { // its changing along y
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
            if (1 == next_has_to_be_along_y) {
                printf(COUNTOUR_SNAKE_WARNING_90DEGREE);
            }
            next_has_to_be_along_x = 0;
            next_has_to_be_along_y = 1;
#endif
            leg_fill_along_y(&(*bd_board), x1, y1, y2);
        } else if (y1 == y2) { // its changing along x
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
            if (1 == next_has_to_be_along_x) {
                printf(COUNTOUR_SNAKE_WARNING_90DEGREE);
            }
            next_has_to_be_along_x = 1;
            next_has_to_be_along_y = 0;
#endif
            leg_fill_along_x(&(*bd_board), y1, x1, x2);
        } else {
            printf("Something wrong in coordinate-input symmetry, terminating program.\n");
            return 1;
        }
    }

    // Fill the last leg from last cord to first cord
    x1 = (p_cords[nmb_red_tiles - 1]).x; // - 1 to go from number to index
    y1 = (p_cords[nmb_red_tiles - 1]).y;
    x2 = (p_cords[0]).x;
    y2 = (p_cords[0]).y;
    if (x1 == x2) { // its changing along y
        leg_fill_along_y(&(*bd_board), x1, y1, y2);
    } else if (y1 == y2) { // its changing along x
        leg_fill_along_x(&(*bd_board), y1, x1, x2);
    } else {
        printf("Something wrong in coordinate-input symmetry, terminating program.\n");
        return 1;
    }
#ifdef PROGRESS
    printf("Board Countour has been set\n");
#endif

    return 0;
}

uint8_t leg_fill_along_x(board_t *bd_board, const uint32_t y, const uint32_t x1, const uint32_t x2) {

    const uint32_t cols_nmb = (*bd_board).cols_nmb;
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
    if ('.' != ((*bd_board).array_2d)[y * cols_nmb + x1]) {
        printf(COUNTOUR_SNAKE_WARNING_NODE);
    }
#endif
    // Put in the red tiles
    ((*bd_board).array_2d)[y * cols_nmb + x1] = '#';

    // Put in the green tiles
    for (uint32_t x = min(x1, x2) + 1; x < max(x1, x2); x++) { // + 1 to skip a red tile
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
        if ('.' != ((*bd_board).array_2d)[y * cols_nmb + x]) {
            printf(COUNTOUR_SNAKE_WARNING_TAILCROSS);
        }
#endif
        ((*bd_board).array_2d)[y * cols_nmb + x] = 'X';
    }

    return 0;
}

uint8_t leg_fill_along_y(board_t *bd_board, const uint32_t x, const uint32_t y1, const uint32_t y2) {

    const uint32_t cols_nmb = (*bd_board).cols_nmb;
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
    if ('.' != ((*bd_board).array_2d)[y1 * cols_nmb + x]) {
        printf(COUNTOUR_SNAKE_WARNING_NODE);
    }
#endif
    ((*bd_board).array_2d)[y1 * cols_nmb + x] = '#';

    // Put in the green tiles
    for (uint32_t y = min(y1, y2) + 1; y < max(y1, y2); y++) { // + 1 to skip a red tile
#ifdef DEBUG_CONTOUR_SNAKE_BEHAVIOR
        if ('.' != ((*bd_board).array_2d)[y * cols_nmb + x]) {
            printf(COUNTOUR_SNAKE_WARNING_TAILCROSS);
        }
#endif
        ((*bd_board).array_2d)[y * cols_nmb + x] = 'X';
    }

    return 0;
}

uint8_t fill_middle_old(board_t *bd_board) {

    for (uint32_t row_ind = 0; row_ind < (*bd_board).rows_nmb; row_ind++) {
        fill_row(&(*bd_board), row_ind);
    }

    return 0;
}

uint8_t fill_middle(board_t *bd_board) {
    printf("function fill_middle placeholder done");

    return 0;
}

uint8_t fill_row(board_t *bd_board, const uint32_t y_ind) {
    const uint32_t cols_nmb = (*bd_board).cols_nmb;
    char *p_char = NULL;
    uint8_t is_filling = 0;

    for (uint32_t x_ind = 0; x_ind < (*bd_board).cols_nmb; x_ind++) {
        p_char = &((*bd_board).array_2d)[y_ind * cols_nmb + x_ind]; // We make a pointer to the looked at char for nicer syntax

        if (0 == is_filling && 'X' == *p_char) {
            is_filling = 1;
        } else if (1 == is_filling && '.' == *p_char) {
            *p_char = 'X';
        } else if (1 == is_filling && 'X' == *p_char) {
            is_filling = 0;
        }
    }

    return 0;
}

uint8_t outside_recursion_fill(board_t *bd_board) {

    return 0;
}

uint8_t queue_tester(board_t *bd_board, cord_t *p_cords, uint64_t nmb_red_tiles, cord_queue_t *que) {

    return 0;
}
