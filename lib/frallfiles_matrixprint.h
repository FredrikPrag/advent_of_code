#pragma once

#include <inttypes.h>

uint8_t matrix_print_char(char *array, uint64_t rows, uint64_t cols);
uint8_t matrix_print_char_nofluff(char *array, uint64_t rows_nmb, uint64_t cols_nmb);
uint8_t matrix_print_uint16(uint16_t *array, uint64_t rows, uint64_t cols);
uint8_t matrix_print_uint64(uint64_t *array, uint64_t rows, uint64_t cols);
