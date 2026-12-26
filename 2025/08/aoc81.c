// Program written in feb2026 by Fredrik Prag
//  Must be compiled with -lm at the end because of math-functions
// More functions for varrays: copy, reverse, qsort, appendtry
// set-functions for varrays: union, difference

// Imports
#include "frallfiles.h"
// #include <ctype.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Program-settings
// #define FILENAME "input_test_case.txt"
#define FILENAME "input.txt"
// #define ACTUAL_LENGTHS    //If defined, takes the sqrt also to calculate the
// actual lengths, not necessary to sort by length.
#define RECURSION_MAX_DEPTH 100
#define CONNECTIONS_TESTCASE 10
#define CONNECTIONS_REAL_CASE 1000
#define FILENAME_TESTCASE "input_test_case.txt"
#define FILENAME_REAL_CASE "input.txt"

// Debugging and printing
// #define DEBUG_SIZE
// #define DEBUG_ONE
// #define DEBUG_UNSORTED
// #define DEBUG_SORTED
// #define DEBUG_SHORTEST_BOXES
// #define DEBUG_CONNECTED_BOXES
// #define DEBUG_VARRAY
// #define DEBUG_VARRAY_STRESSTEST
// #define DEBUG_RECURSION_ONE
// #define DEBUG_SORT_VARRAY

// Strings
#define WARNING_DATA_TYPE "Input exceeds allowed size datatype, terminating program."
#define WARNING_TO_MUCH_DATA "To much data, terminating program."
#define ALLOC_FAIL "Memory allocation failed, terminating program."
#define WARNING_REC_DEPTH "Max allowed recursion-depth reached, terminating prematurely\n"

// Struct prototypes
typedef struct box_t box_t;
typedef struct len_t len_t;
typedef struct varray_u16_t varray_u16_t;

// Prototypes imported
uint8_t rowcol_cunt(
    const char *file_name,
    uint64_t *number_of_rows,
    uint64_t *number_of_cols,
    int64_t *elem_max,
    int64_t *elem_min,
    const uint8_t print
);

// Prototypes local
uint8_t start_up(uint64_t *number_of_boxes, char *file_name);
uint8_t input_to_boxes(uint64_t number_of_boxes, char *file_name, box_t *boxes_array);
uint8_t print_box(box_t *box);
uint8_t print_all_boxes(box_t *boxes_array, uint16_t number_of_boxes);
double len_betw_2_boxes(box_t *box1, box_t *box2);
uint64_t nmb_len_finder(uint64_t number_of_boxes);
uint8_t set_lenghts(len_t *lens_array, uint64_t number_of_boxes, box_t *boxes_array);
uint8_t print_all_lens(len_t *lens_array, uint16_t number_of_lengths);
uint8_t print_len(len_t *len);
int compare_lengths(const void *a, const void *b);
uint8_t node_connect(uint16_t id1, uint16_t id2, box_t *boxes_array);
uint8_t var_array_uint16_append(uint16_t **array, uint32_t *nmb, uint16_t elem);
uint8_t print_all_connections(uint16_t *connected_boxes, uint32_t nmb_con_box, box_t *boxes_array);
uint8_t free_all_pointer_arrays(uint16_t *connected_boxes, uint32_t nmb_con_box, box_t *boxes_array);
uint8_t elem_in_array_uint16(uint16_t elem, uint16_t *array, uint16_t len_array);
void recursion_one(uint16_t id, uint64_t rec_depth, box_t *boxes_array, varray_u16_t *varray_nodes_visited);

void varray_test();
void varray_stress_test_baseline();
void varray_stress_test();
uint8_t varray_u16_print(varray_u16_t *varray);
uint8_t varray_u16_len(varray_u16_t *varray, uint64_t *the_return);
uint8_t varray_u16_append(varray_u16_t *varray, uint16_t elem);
uint8_t varray_u16_free(varray_u16_t *varray);
uint8_t varray_u16_reset(varray_u16_t *varray);
uint8_t varray_u16_pop(varray_u16_t *varray, uint16_t *the_return);
uint8_t varray_u16_has(varray_u16_t *varray, uint16_t elem);
uint8_t varray_u16_qsort_asc(varray_u16_t *varray);
uint8_t varray_u16_qsort_dsc(varray_u16_t *varray);
int compare_u16_asc(const void *n1, const void *n2);
int compare_u16_dsc(const void *n1, const void *n2);

// Structures
struct box_t {
    uint16_t ID;
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint16_t nmb_of_conns;
    box_t **connections_array;
};

struct len_t {
    uint16_t ID1;
    uint16_t ID2;
    double length;
};

struct varray_u16_t {
    uint64_t nmb;
    uint64_t allocated_nmb;
    uint16_t *array;
};

int main() {

    // Finding the sizes of elements for our structs, total size of structs, and
    // making sure input is okay
    uint64_t number_of_boxes;

    if (start_up(&number_of_boxes, FILENAME)) {
        return 1;
    }

    // Array of boxes: Create, Malloc and verify
    box_t *boxes_array;

    boxes_array = (box_t *)malloc(number_of_boxes * sizeof(box_t));
    if (!boxes_array) {
        printf(ALLOC_FAIL);
        return 1;
    }

    // Initializing and creating all the boxes, ids 1-1000, cords from file
    memset(boxes_array, 0,
           number_of_boxes * sizeof(box_t)); // should just have used calloc...
    input_to_boxes(number_of_boxes, FILENAME, boxes_array);

// Verifying the boxes, and the length-function
#ifdef DEBUG_ONE
    print_all_boxes(boxes_array, number_of_boxes);
    double test_len = len_betw_2_boxes(&boxes_array[0], &boxes_array[19]);
    printf("testlength: %f\n", test_len);
#endif

    // Array of lengths: Calulate how many possible lengths there are
    uint64_t number_of_lengths = nmb_len_finder(number_of_boxes);

#ifdef DEBUG_UNSORTED
    printf("Number of possible lenghts: %lu\n", number_of_lengths);
#endif

    // Array of lenghts: Create, Calloc, and verify
    len_t *lens_array;

    lens_array = (len_t *)calloc(number_of_lengths, sizeof(len_t));
    if (!lens_array) {
        printf(ALLOC_FAIL);

        free(boxes_array);
        return 1;
    }

    // Array of lenghts: Set values, and verify
    set_lenghts(lens_array, number_of_boxes,
                boxes_array); // We probably could free boxes_array here
#ifdef DEBUG_UNSORTED
    print_all_lens(lens_array, number_of_lengths);
#endif

    // Array of lenghts: Sort, and verify
    qsort(lens_array, number_of_lengths, sizeof(len_t), compare_lengths);
#ifdef DEBUG_SORTED
    print_all_lens(lens_array, number_of_lengths);
#endif
#ifdef DEBUG_SHORTEST_BOXES
    print_all_lens(lens_array, number_of_lengths);
    printf("\nShortest is between following 2 boxes: ");
    uint8_t box1_ind = lens_array[0].ID1 - 1; //-1 to go from ID to index
    uint8_t box2_ind = lens_array[0].ID2 - 1;

    print_box(&boxes_array[box1_ind]);
    print_box(&boxes_array[box2_ind]);

    printf("\nSecond shortest is between following 2 boxes: ");
    box1_ind = lens_array[1].ID1 - 1; //-1 to go from ID to index
    box2_ind = lens_array[1].ID2 - 1;

    print_box(&boxes_array[box1_ind]);
    print_box(&boxes_array[box2_ind]);
#endif

    // Setting how many connections to make
    uint16_t tot_connections;

    if (0 == strcmp(FILENAME, FILENAME_TESTCASE)) {
        // printf("testcase\n");
        tot_connections = CONNECTIONS_TESTCASE;
    } else if (0 == strcmp(FILENAME, FILENAME_REAL_CASE)) {
        // printf("real case\n");
        tot_connections = CONNECTIONS_REAL_CASE;
    } else {
        // printf("no case\n");
        return 1;
    }

    // Preparing to connect the boxes
    uint16_t *connected_boxes;
    connected_boxes = NULL;
    uint32_t nmb_con_box = 0;

    // Connecting the boxes
    uint16_t id1;
    uint16_t id2;
    for (uint16_t conn = 0; conn < tot_connections; conn++) {
        id1 = lens_array[conn].ID1;
        id2 = lens_array[conn].ID2;
        node_connect(id1, id2, boxes_array);
        var_array_uint16_append(&connected_boxes, &nmb_con_box, id1);
        var_array_uint16_append(&connected_boxes, &nmb_con_box, id2);
    }

// Verifying connections
#ifdef DEBUG_CONNECTED_BOXES
    print_all_connections(connected_boxes, nmb_con_box, boxes_array);
#endif

// Veryfying the varray-functionality
#ifdef DEBUG_VARRAY
    varray_test();
#endif
#ifdef DEBUG_VARRAY_STRESSTEST
    // varray_stress_test_baseline();
    varray_stress_test();
#endif

    // Finding the depth of connections
    varray_u16_t varray_nodes_visited_total = {0}; // The "global" one
    varray_u16_t varray_connection_sizes = {
        0
    }; // This one is for doin math on in the end
    varray_u16_t varray_nodes_visited = {
        0
    }; // The between "global" and "local", after each recursion-round this
       // resets.
    uint64_t connection_size;
    const uint64_t len_connected_boxes = nmb_con_box;
    uint16_t id;
    uint16_t id_insert;
    for (uint64_t i = 0; i < len_connected_boxes; i++) {
        id = connected_boxes[i];
        if (!varray_u16_has(&varray_nodes_visited_total, id)) {
            recursion_one(id, 0, boxes_array, &varray_nodes_visited);
            varray_u16_len(&varray_nodes_visited, &connection_size);
            varray_u16_append(&varray_connection_sizes, connection_size);
            for (uint64_t j = 0; j < connection_size; j++) {
                id_insert = varray_nodes_visited.array[j];
                varray_u16_append(&varray_nodes_visited_total, id_insert);
            }
            varray_u16_reset(&varray_nodes_visited);
        }
    }

// Sorting the result
#ifdef DEBUG_SORT_VARRAY
    varray_u16_print(&varray_connection_sizes);
#endif
    varray_u16_qsort_asc(&varray_connection_sizes);
#ifdef DEBUG_SORT_VARRAY
    varray_u16_print(&varray_connection_sizes);
#endif

    // Doing final calculation
    uint16_t n1, n2, n3;
    varray_u16_pop(&varray_connection_sizes, &n1);
    varray_u16_pop(&varray_connection_sizes, &n2);
    varray_u16_pop(&varray_connection_sizes, &n3);
    uint64_t answer_part_one = n1 * n2 * n3;

    printf("Answer part one: %lu\n", answer_part_one);

    uint16_t final_connection_size = 0;
    // while(final_connection_size <

    // Exiting gracefully
    free_all_pointer_arrays(connected_boxes, nmb_con_box, boxes_array);
    free(boxes_array);
    free(lens_array);
    free(connected_boxes);
    varray_u16_free(&varray_nodes_visited_total);
    varray_u16_free(&varray_connection_sizes);
    varray_u16_free(&varray_nodes_visited);

    return 0;
}

uint8_t start_up(uint64_t *number_of_boxes, char *file_name) {
    uint64_t number_of_rows;

    uint64_t number_of_cols;
    int64_t elem_max;
    int64_t elem_min;
#ifdef DEBUG_SIZE
    rowcol_cunt(file_name, &number_of_rows, &number_of_cols, &elem_max, &elem_min, 1);
    printf("uint16_max: %u\n", UINT16_MAX);
    printf("uint32_max: %u\n", UINT32_MAX); // We have decided on uint32
    printf("uint64_max: %lu\n", UINT64_MAX);
    printf("size of box-struct: %lu bytes\n", sizeof(box_t));
#else
    rowcol_cunt(FILENAME, &number_of_rows, &number_of_cols, &elem_max, &elem_min, 0);
#endif
    if (UINT32_MAX <= elem_max || 0 > elem_min) {
        printf(WARNING_DATA_TYPE);
        return 1;
    }
    if (UINT16_MAX <= number_of_rows) {
        printf(WARNING_TO_MUCH_DATA);
        return 1;
    }
    *number_of_boxes = number_of_rows;

    return 0;
}

uint8_t input_to_boxes(uint64_t number_of_boxes, char *file_name, box_t *boxes_array) {

    // Prepping to be able to read one line at a time. AKA finding how long the
    // lines are. And opening file.
    uint64_t max_line_length;
    FILE *pf;
    char *line;

    uint8_t homogenous;
    line_length_finder(file_name, &max_line_length, 0, &homogenous);
    max_line_length += 2; // Just to make sure we don't break bounds
    pf = fopen(file_name, "r");
    if (!pf) {
        printf("Something wrong with file-opening in input_to_boxes, mayby "
               "wrong file-name?");
        return 1;
    }
    line = (char *)malloc(sizeof(char) * (max_line_length + 1));
    if (!line) {
        printf("Issues finding memory for a line, terminating input_to_boxes");
        fclose(pf);
        return 1;
    }

    // Reading the file, one line at a time, each line corresponding to one box
    char *token;
    uint16_t index;
    for (uint16_t box_nr = 1; box_nr <= number_of_boxes; box_nr++) {
        index = box_nr - 1;

        boxes_array[index].ID = box_nr;
        fgets(line, max_line_length, pf);

        token = strtok(line, ",\n");
        boxes_array[index].x = (uint32_t)atol(token);

        token = strtok(NULL, ",\n");
        boxes_array[index].y = (uint32_t)atol(token);

        token = strtok(NULL, ",\n");
        boxes_array[index].z = (uint32_t)atol(token);
    }

    free(line);
    fclose(pf);
    return 0;
}

uint8_t print_all_boxes(box_t *boxes_array, uint16_t number_of_boxes) {
    for (uint16_t i = 0; i < number_of_boxes; i++) {
        print_box(&boxes_array[i]);
    }
    return 0;
}

uint8_t print_box(box_t *box) {
    printf("\nBox-ID: %u\n", box->ID);
    printf("x-coord: %u\n", box->x);
    printf("y-coord: %u\n", box->y);
    printf("z-coord: %u\n", box->z);

    for (uint16_t i = 0; i < box->nmb_of_conns; i++) {
        printf("a connection exists\n");
    }
    return 0;
}

double len_betw_2_boxes(box_t *box1, box_t *box2) {
    double dx = (double)(abs(box1->x - box2->x));
    double dy = (double)(abs(box1->y - box2->y));
    double dz = (double)(abs(box1->z - box2->z));

#ifdef ACTUAL_LENGTHS
    return sqrt(dx * dx + dy * dy + dz * dz);
#else
    return (dx * dx + dy * dy + dz * dz);
#endif
}

uint64_t nmb_len_finder(uint64_t number_of_boxes) {
    uint64_t count = 0;
    for (uint64_t i = 1; i < number_of_boxes; i++) {
        for (uint64_t j = i + 1; j <= number_of_boxes; j++) {
            // printf("i = %lu, j = %lu\n", i, j);
            count++;
        }
    }
    return count;
}

uint8_t set_lenghts(len_t *lens_array, uint64_t number_of_boxes, box_t *boxes_array) {
    uint64_t lens_index = 0;
    for (uint16_t i = 1; i < number_of_boxes; i++) {
        for (uint16_t j = i + 1; j <= number_of_boxes; j++) {
            // printf("i = %lu, j = %lu\n", i, j);
            lens_array[lens_index].ID1 = i;
            lens_array[lens_index].ID2 = j;
            lens_array[lens_index].length = len_betw_2_boxes(
                &boxes_array[i - 1],
                &boxes_array[j - 1]
            ); //-1 to go to index from nr
            lens_index++;
        }
    }
    return 0;
}

uint8_t print_all_lens(len_t *lens_array, uint16_t number_of_lengths) {
    for (uint16_t i = 0; i < number_of_lengths; i++) {
        print_len(&lens_array[i]);
    }
    return 0;
}

uint8_t print_len(len_t *len) {
    printf("\nLen-ID1: %u\n", len->ID1);
    printf("Len-ID2: %u\n", len->ID2);
    printf("Length: %f\n", len->length);

    return 0;
}

int compare_lengths(const void *a, const void *b) {
    const len_t *len1 = (const len_t *)a;
    const len_t *len2 = (const len_t *)b;
    double result = (len1->length - len2->length);

    if (0 == result) {
        return 0;
    } else if (0 > result) {
        return -1;
    } else if (0 < result) {
        return 1;
    } else {
        printf("problems in comparison");
        return 0;
    }
}

uint8_t node_connect(uint16_t id1, uint16_t id2, box_t *boxes_array) {
    uint16_t ind1 = id1 - 1;
    uint16_t ind2 = id2 - 1;
    box_t *box1 = &boxes_array[ind1];
    box_t *box2 = &boxes_array[ind2];
    // print_box(box1);

    // Giving box1 a pointer to box2
    if (0 == box1->nmb_of_conns) {
        box1->nmb_of_conns += 1;
        box1->connections_array =
            (box_t **)calloc(box1->nmb_of_conns, sizeof(box_t *));
    } else {
        box1->nmb_of_conns += 1;
        uint16_t new_number_of_elems1 = box1->nmb_of_conns;
        box_t **temp_array1 = (box_t **)realloc(
            box1->connections_array, new_number_of_elems1 * sizeof(box_t *)
        );
        if (NULL == temp_array1) {
            printf(ALLOC_FAIL);
            printf("Warning: All connections to a node are cut\n");
            box1->nmb_of_conns = 0;
            free(box1->connections_array);
            return 1;
        }
        box1->connections_array = temp_array1;
    }
    box1->connections_array[box1->nmb_of_conns - 1] =
        box2; // -1 to go from number to index

    // Giving box2 a pointer to box1
    if (0 == box2->nmb_of_conns) {
        box2->nmb_of_conns += 1;
        box2->connections_array =
            (box_t **)calloc(box2->nmb_of_conns, sizeof(box_t *));
    } else {
        box2->nmb_of_conns += 1;
        uint16_t new_number_of_elems2 = box2->nmb_of_conns;
        box_t **temp_array2 = (box_t **)realloc(
            box2->connections_array, new_number_of_elems2 * sizeof(box_t *)
        );
        if (NULL == temp_array2) {
            printf(ALLOC_FAIL);
            printf("Warning: All connections to a node are cut\n");
            box2->nmb_of_conns = 0;
            free(box2->connections_array);
            return 1;
        }
        box2->connections_array = temp_array2;
    }
    box2->connections_array[box2->nmb_of_conns - 1] =
        box1; // -1 to go from number to index

    return 0;
}

uint8_t var_array_uint16_append(uint16_t **array, uint32_t *nmb, uint16_t elem) {

    // Looking if element is already in array
    for (uint32_t i = 0; i < *nmb; i++) {
        if ((*array)[i] == elem) {
            return 0;
        }
    }

    // Putting the element in the array
    uint32_t new_number_of_elems = *nmb + 1;
    uint16_t *temp_pointer =
        (uint16_t *)realloc(*array, new_number_of_elems * sizeof(uint16_t));
    if (NULL == temp_pointer) {
        printf(ALLOC_FAIL);
        return 1;
    }
    *array = temp_pointer;
    (*array)[*nmb] = elem;
    *nmb += 1;

    return 0;
}

uint8_t print_all_connections(uint16_t *connected_boxes, uint32_t nmb_con_box, box_t *boxes_array) {
    uint16_t id;
    for (uint32_t i = 0; i < nmb_con_box; i++) {
        id = connected_boxes[i];
        printf("\nid: %u\n", id);
        print_box(&boxes_array[id - 1]);
    }

    return 0;
}

uint8_t free_all_pointer_arrays(uint16_t *connected_boxes, uint32_t nmb_con_box, box_t *boxes_array) {
    uint16_t id;
    for (uint32_t i = 0; i < nmb_con_box; i++) {
        id = connected_boxes[i];

        if (NULL != boxes_array[id - 1].connections_array) {
            free(boxes_array[id - 1].connections_array);
            boxes_array[id - 1].connections_array = NULL;
        }
    }

    return 0;
}

uint8_t elem_in_array_uint16(uint16_t elem, uint16_t *array, uint16_t len_array) {
    for (uint16_t i = 0; i < len_array; i++) {
        if (elem == array[i]) {
            return 1;
        }
    }

    return 0;
}

void varray_test() {
    uint64_t len;
    uint16_t pop;

    varray_u16_t varr_test = {0};
    varray_u16_print(&varr_test);
    varray_u16_len(&varr_test, &len);
    printf("length is: %lu\n", len);
    for (uint16_t i = 0; i < 10; i++) {
        varray_u16_append(&varr_test, i);
    }
    varray_u16_print(&varr_test);

    do {
        varray_u16_pop(&varr_test, &pop);
        varray_u16_len(&varr_test, &len);
        printf("popped: %u\n", pop);
    } while (len);

    varray_u16_reset(&varr_test);
    for (uint16_t i = 0; i < 10; i++) {
        varray_u16_append(&varr_test, i);
    }
    varray_u16_reset(&varr_test);
    varray_u16_print(&varr_test);

    printf("Here starts has functionality test");

    varray_u16_t varr_test2 = {0};

    uint16_t a_nmb = 0;
    while (!varray_u16_has(&varr_test2, 17)) {
        varray_u16_append(&varr_test2, a_nmb);
        a_nmb++;
    }
    varray_u16_print(&varr_test2);

    /*
        while( !varray_u16_pop(&varr_test, &pop) ){
            printf("popped: %u\n", pop);
        }
    */
    varray_u16_free(&varr_test);
    varray_u16_free(&varr_test2);
}

void varray_stress_test_baseline() {
    printf("***BEGINNING STRESSTEST BASELINE***\n");
    for (uint64_t i = 0; i < UINT64_MAX; i++) {
        ;
    }
}

void varray_stress_test() {

    printf("***BEGINNING STRESSTEST VARRAYS***\n");
    varray_u16_t varr_test = {0};
    uint64_t n = 0;
    while (!varray_u16_append(&varr_test, 17)) {
        n += 1;
    }
    printf("n = %lu\n", n);

    varray_u16_free(&varr_test);
}

uint8_t varray_u16_print(varray_u16_t *varray) {
    if (0 == (*varray).nmb) {
        printf("Varray is empty\n");
        return 0;
    } else {
        printf("[");
        for (uint64_t i = 0; i < (*varray).nmb; i++) {
            printf("%u, ", (*varray).array[i]);
        }
        printf("]\n");
    }

    return 0;
}

uint8_t varray_u16_len(varray_u16_t *varray, uint64_t *the_return) {
    *the_return = (*varray).nmb;
    return 0;
}

uint8_t varray_u16_append(varray_u16_t *varray, uint16_t elem) {
    const uint64_t old_nmb = (*varray).nmb;
    const uint64_t old_allocated_nmb = (*varray).allocated_nmb;
    const uint64_t old_ind = old_nmb - 1;

    // See if this is first append and it is initialized correctly
    if (0 == old_nmb && 0 == old_allocated_nmb &&
        NULL == (*varray).array) { // Initialized/reset correctly
        // We start by letting it have 4 elements
        (*varray).array = (uint16_t *)calloc(4, sizeof(uint16_t));
        if (NULL == (*varray).array) {
            printf("Memory-Allocation failed for varray.\n");
            return 1;
        } else {
            (*varray).array[0] = elem;
            (*varray).nmb = 1;
            (*varray).allocated_nmb = 4;
        }
        return 0;
    }

    // Not first append, first see if we need to reallocate memory, then append.
    else if (old_allocated_nmb >= old_nmb && NULL != (*varray).array) { // Some checks, will fail on bad initialization
        if (old_allocated_nmb == old_nmb) {                             // We need to reallocate
            if ((UINT64_MAX >> 1) - 1 <=
                old_allocated_nmb) { // divided by 2. looks so we wont loop on
                                     // index, -1 to be sure on rounding
                printf(
                    "Varray grown to big, refuses to grow, refuses to append."
                );
                return 1;
            }
            const uint64_t new_allocated_nmb = old_allocated_nmb
                                               << 1; // We double the size
            uint16_t *temp_array = (uint16_t *)realloc(
                (*varray).array, new_allocated_nmb * sizeof(uint16_t)
            );
            if (NULL == temp_array) {
                printf("Memory-Allocation failed for varray.\n");
                return 1;
            } else {
                (*varray).allocated_nmb = new_allocated_nmb;
                (*varray).array = temp_array;
            }
        }
        // Append
        const uint64_t new_ind = old_ind + 1;
        (*varray).array[new_ind] = elem;
        (*varray).nmb += 1;
        return 0;
    }

    return 1;
}

uint8_t varray_u16_free(varray_u16_t *varray) {
    (*varray).nmb = 0;
    (*varray).allocated_nmb = 0;

    if (NULL == (*varray).array) {
        return 0;
    }
    free((*varray).array);
    (*varray).array = NULL;
    return 0;
}

uint8_t varray_u16_reset(varray_u16_t *varray) {
    varray_u16_free(&(*varray));
    return 0;
}

uint8_t varray_u16_pop(varray_u16_t *varray, uint16_t *the_return) {
    const uint64_t old_nmb = (*varray).nmb;
    const uint64_t old_allocated_nmb = (*varray).allocated_nmb;
    const uint64_t old_ind = old_nmb - 1;

    if (0 == old_nmb) {
        return 1;
    }
    // Return top of stack
    *the_return = (*varray).array[old_ind]; // -1 to go from number to index
    (*varray).nmb -= 1;
    const uint64_t new_nmb = old_nmb - 1;

    // Calculate if we should reallocate to make it smaller
    if ((old_allocated_nmb >> 2) >= new_nmb) { // Bit shifted twice, same as /4
        const uint64_t new_allocated_nmb = old_allocated_nmb >> 1;
        uint16_t *temp_array = (uint16_t *)realloc(
            (*varray).array, new_allocated_nmb * sizeof(uint16_t)
        );
        if (NULL == temp_array) {
            printf("Memory-Allocation failed for varray, but no real problem, "
                   "all should work as usual\n");
        } else {
            (*varray).array = temp_array;
            (*varray).allocated_nmb = new_allocated_nmb;
        }
    }

    return 0;
}

uint8_t varray_u16_has(varray_u16_t *varray, uint16_t elem) {
    const uint64_t ind = (*varray).nmb - 1;
    const uint64_t nmb = (*varray).nmb;
    if (0 == nmb) {
        return 0;
    }
    for (uint64_t i = 0; i <= ind; i++) {
        if (elem == (*varray).array[i]) {
            return 1;
        }
    }
    return 0;
}

uint8_t varray_u16_qsort_asc(varray_u16_t *varray) {
    const uint64_t nmb = (*varray).nmb;
    if (1 >= nmb) {
        return 0;
    }
    qsort((*varray).array, nmb, sizeof(uint16_t), compare_u16_asc);
    return 0;
}

uint8_t varray_u16_qsort_dsc(varray_u16_t *varray) {
    const uint64_t nmb = (*varray).nmb;
    if (1 >= nmb) {
        return 0;
    }
    qsort((*varray).array, nmb, sizeof(uint16_t), compare_u16_dsc);
    return 0;
}

int compare_u16_asc(const void *n1, const void *n2) {
    const uint16_t val1 = *(uint16_t *)n1;
    const uint16_t val2 = *(uint16_t *)n2;

    if (val1 < val2) {
        return -1;
    } else if (val1 > val2) {
        return 1;
    } else {
        return 0;
    }
}

int compare_u16_dsc(const void *n1, const void *n2) {
    const uint16_t val1 = *(uint16_t *)n1;
    const uint16_t val2 = *(uint16_t *)n2;

    if (val1 > val2) {
        return -1;
    } else if (val1 < val2) {
        return 1;
    } else {
        return 0;
    }
}

/*
/////RECURSION/////
///
starts in an ID
varray_nodes_visited append ID if not already there
rec_depth += 1
if rec_depth bigger than MAX, print failure and return.
go though connections of this id, for all those ids:
   if id not in varray_nodes_visited:
        recursion(id = newid, rec_depth = rec_depth)
return
*/

void recursion_one(uint16_t id, uint64_t rec_depth, box_t *boxes_array, varray_u16_t *varray_nodes_visited) {
    const uint16_t box_ind = id - 1;
    uint16_t next_id;

#ifdef DEBUG_RECURSION_ONE
    printf("\nid: %u has started a recursion\n", id);
    print_box(&boxes_array[box_ind]);
#endif

    if (!varray_u16_has(&(*varray_nodes_visited), id)) {
        varray_u16_append(&(*varray_nodes_visited), id);
    }
    rec_depth += 1;
    if (RECURSION_MAX_DEPTH <= rec_depth) {
        printf(WARNING_REC_DEPTH);
        return;
    }

    uint16_t neighboors = boxes_array[box_ind].nmb_of_conns;
    for (uint16_t i = 0; i < neighboors; i++) {
        next_id = boxes_array[box_ind].connections_array[i]->ID;
#ifdef DEBUG_RECURSION_ONE
        printf("Next id: %u\n", next_id);
#endif
        if (!varray_u16_has(&(*varray_nodes_visited), next_id)) {
            recursion_one(next_id, rec_depth, boxes_array, &(*varray_nodes_visited));
        }
    }
}
