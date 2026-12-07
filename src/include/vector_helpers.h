/*
This file is part of confetti.

confetti is free software: you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License as published
by the Free Software Foundation, either version 3 of the License,
or (at your option) any later version.

confetti is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty
of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public License along with confetti.
If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

#include <string.h>
#include <inttypes.h>
#include <math.h>

#include "confetti_export.h"
#include "vector.h"

#pragma region Growing Strategies

/**
 * @brief Grows the vector capacity by approximately 1.5 times.
 *
 * Calculates a new capacity equal to the current capacity multiplied by
 * 1.5, using integer arithmetic. This strategy provides a more
 * memory-conservative alternative to doubling the capacity.
 *
 * @param currentCapacity Current vector capacity.
 * @param newCapacityOut Pointer to receive the calculated capacity.
 *
 * @return `VECTOR_SUCCESS` if the new capacity was calculated successfully.
 * @return `VECTOR_INVALID_PARAMS_ERROR` if `newCapacityOut` is `NULL`.
 * @return `VECTOR_SIZE_LIMIT_REACHED` if the resulting capacity exceeds
 *         the supported capacity limit or cannot be represented safely.
 */
CONFETTI_EXPORT vector_result_t vector_grow_1_5x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut);

/**
 * @brief Grows the vector capacity by a factor of three.
 *
 * Calculates a new capacity equal to three times the current capacity.
 * This strategy reduces the frequency of capacity-growing operations
 * at the cost of potentially allocating more unused memory.
 *
 * @param currentCapacity Current vector capacity.
 * @param newCapacityOut Pointer to receive the calculated capacity.
 *
 * @return `VECTOR_SUCCESS` if the new capacity was calculated successfully.
 * @return `VECTOR_INVALID_PARAMS_ERROR` if `newCapacityOut` is `NULL`.
 * @return `VECTOR_SIZE_LIMIT_REACHED` if the resulting capacity exceeds
 *         the supported capacity limit or cannot be represented safely.
 */
CONFETTI_EXPORT vector_result_t vector_grow_3x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut);

#pragma endregion

#pragma region Comparison Functions

CONFETTI_EXPORT int32_t vector_compare_int8(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_int16(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_int32(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_int64(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

CONFETTI_EXPORT int32_t vector_compare_uint8(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_uint16(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_uint32(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_uint64(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

CONFETTI_EXPORT int32_t vector_compare_float(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
CONFETTI_EXPORT int32_t vector_compare_double(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

CONFETTI_EXPORT int32_t vector_compare_string(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

CONFETTI_EXPORT int32_t vector_compare_bool(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

#pragma endregion

#pragma region Printing Functions

CONFETTI_EXPORT vector_result_t vector_print_int8(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_int16(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_int32(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_int64(const void *value, size_t size, FILE *stream);

CONFETTI_EXPORT vector_result_t vector_print_uint8(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_uint16(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_uint32(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_uint64(const void *value, size_t size, FILE *stream);

CONFETTI_EXPORT vector_result_t vector_print_float(const void *value, size_t size, FILE *stream);
CONFETTI_EXPORT vector_result_t vector_print_double(const void *value, size_t size, FILE *stream);

CONFETTI_EXPORT vector_result_t vector_print_string(const void *value, size_t size, FILE *stream);

CONFETTI_EXPORT vector_result_t vector_print_bool(const void *value, size_t size, FILE *stream);

#pragma endregion
