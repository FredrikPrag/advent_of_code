// Imports
#include "frallfiles.h"
#include <ctype.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Program settings
#define FILENAME "input_testcase.txt"
// #define FILENAME "input.txt"

// Input settings
#define FILENAME_TESTCASE "input_testcase.txt"
#define FILENAME_REAL_CASE "input.txt"

// Debugging and printing
// #define DEBUG_INPUT
// #define DEBUG_CORDS_INPUT

// Strings
#define WARNING_DATA_TYPE "Input exceeds allowed size datatype, terminating program.\n"
#define WARNING_DATA_AMOUNT "To much data, terminating program.\n"
#define ALLOC_FAIL "Memory allocation failed, terminating program.\n"

// Struct prototypes
typedef struct cord_t cord_t;

// Prototypes local
uint64_t nmb_area_finder(uint64_t nmb_red_tiles);
uint8_t startup(uint64_t *nmb_red_tiles, uint64_t *nmb_areas);
uint8_t set_cords(cord_t **p_cords, uint64_t nmb_red_tiles);
uint8_t print_all_cords(cord_t *p_cords, uint64_t nmb_red_tiles);
uint8_t find_biggest_area(cord_t *p_cords, uint64_t nmb_red_tiles, double *biggest_area);
uint8_t find_area(cord_t *p_cords, uint64_t id1, uint64_t id2, double *area);

// Prototypes imported
uint8_t rowcol_cunt(
    const char *file_name,
    uint64_t *number_of_rows,
    uint64_t *number_of_cols,
    int64_t *elem_max,
    int64_t *elem_min,
    const uint8_t print
);

// Structures local

struct cord_t {
    uint64_t id;
    uint32_t x;
    uint32_t y;
};

int main() {

    //////// PART ONE ////////

    // Starting up, assessing input, checking datatypes, setting number of areas and red tiles
    uint64_t nmb_red_tiles;
    uint64_t nmb_areas;
    if (startup(&nmb_red_tiles, &nmb_areas)) {
        return 1;
    }

    // Getting the input and putting them in an array
    cord_t *p_cords = NULL;
    if (set_cords(&p_cords, nmb_red_tiles)) {
        return 0;
    }
#ifdef DEBUG_CORDS_INPUT
    print_all_cords(p_cords, nmb_red_tiles);
#endif

    // Finding the biggest area
    double biggest_area = 0;
    find_biggest_area(p_cords, nmb_red_tiles, &biggest_area);
    double ans_one = biggest_area;
    printf("Answer Part one: %f\n", ans_one);

    //////// PART TWO ////////

    // Exiting gracefully
    if (NULL != p_cords) {
        free(p_cords);
        p_cords = NULL;
    }

    printf("We go all program through\n");
    return 0;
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
    printf("32 max: %u\n", UINT32_MAX);
    printf("nmb of areas: %u\n", *nmb_areas);
#endif
    // printf("32 max: %u\n", UINT32_MAX);
    // printf("16 max: %u\n", UINT16_MAX);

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

    // Counting the rows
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

    ////// Exporing the columns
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
        // printf("The string: %s\n",line);
        fgets(line, max_line_length - 1, pf);
        // printf("The string: %s\n",line);
        token = strtok(line, ", \t\n"); // Use " \t" to split by both space and tab, also ','
        count = 0;
        while (token != NULL) {
            // printf("The token: %s\n",token);
            if (*token != '\0' && *token != ' ' && *token != '\t' && *token != ',' && *token != '\n' && *token != EOF) {
                count++;
                element = (int32_t)atol(token);
                if (1 == count) {
                    (*pp_cords)[row].x = element;
                    (*pp_cords)[row].id = row + 1; // +1 to go from index to nmb
                } else {
                    (*pp_cords)[row].y = element;
                }

                // printf("The count is increased, token: %s\n", token);
            }
            token = strtok(NULL, ", \t"); // Continue with the next token
        }
        // printf("The count is done, count: %d\n",count);
    }
    fclose(pf);

    // Exiting gracefully
    free(line);
    return 0;
}

uint8_t print_all_cords(cord_t *p_cords, uint64_t nmb_red_tiles) {
    for (uint64_t i = 0; i < nmb_red_tiles; i++) {
        printf("ID: %lu, x: %u, y: %u\n", p_cords[i].id, p_cords[i].x, p_cords[i].y);
    }
    return 0;
}

uint8_t find_biggest_area(cord_t *p_cords, uint64_t nmb_red_tiles, double *biggest_area) {

    // Going through all combinations of coordinates
    double area = 0;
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

uint8_t find_area(cord_t *p_cords, uint64_t id1, uint64_t id2, double *area) {
    uint64_t ind1 = id1 - 1;
    uint64_t ind2 = id2 - 1;
    int32_t x1 = (int32_t)p_cords[ind1].x;
    int32_t x2 = (int32_t)p_cords[ind2].x;
    int32_t y1 = (int32_t)p_cords[ind1].y;
    int32_t y2 = (int32_t)p_cords[ind2].y;
    uint32_t dx = (uint32_t)abs(x1 - x2);
    uint32_t dy = (uint32_t)abs(y1 - y2);

    *area = (double)(dx + 1) * (dy + 1);
    return 0;
}
