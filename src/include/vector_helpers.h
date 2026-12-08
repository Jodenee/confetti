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

/**
 * @file vector_helpers.c
 * @brief Implementation of the reusable Confetti vector helper functions.
 *
 * Provides ready-made capacity-growing strategies, comparison
 * functions and element-printing callbacks for common data types.
 *
 * These functions are intended to be used with the callback
 * interfaces declared in vector.h and vector_helpers.h.
 */

#pragma once

#include <string.h>
#include <inttypes.h>
#include <math.h>

#include "confetti_export.h"
#include "vector.h"

#pragma region Growing Strategies

/**
 * @brief Calculates a new capacity approximately 1.5 times the current capacity.
 *
 * Calculates a proposed capacity using integer arithmetic, increasing
 * the current capacity by approximately 50 percent.
 *
 * When integer division would otherwise produce no increase, the
 * function increases the capacity by one instead.
 *
 * The function checks for arithmetic overflow when calculating
 * the resulting capacity.
 *
 * @param currentCapacity Current vector capacity. Must be positive.
 * @param newCapacityOut Receives the calculated capacity. Must not
 *                       be NULL.
 *
 * @return VECTOR_SUCCESS if the new capacity was calculated successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if newCapacityOut is NULL.
 * @return VECTOR_SIZE_LIMIT_REACHED if the calculation would overflow
 *         an int64_t value.
 *
 * @pre currentCapacity must be positive.
 *
 * @note This function calculates a capacity only. It does not allocate
 *       memory or independently validate the vector's allocation limit.
 */
CONFETTI_EXPORT vector_result_t vector_grow_1_5x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut);

/**
 * @brief Calculates a new capacity three times the current capacity.
 *
 * Calculates a proposed capacity equal to three times the supplied
 * current capacity.
 *
 * The function checks for arithmetic overflow before performing
 * the multiplication.
 *
 * @param currentCapacity Current vector capacity. Must be positive.
 * @param newCapacityOut Receives the calculated capacity. Must not
 *                       be NULL.
 *
 * @return VECTOR_SUCCESS if the new capacity was calculated successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if newCapacityOut is NULL.
 * @return VECTOR_SIZE_LIMIT_REACHED if the multiplication would
 *         overflow an int64_t value.
 *
 * @pre currentCapacity must be positive.
 *
 * @note This function calculates a capacity only. It does not allocate
 *       memory or independently validate the vector's allocation limit.
 */
CONFETTI_EXPORT vector_result_t vector_grow_3x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut);

#pragma endregion

#pragma region Comparison Functions

/**
 * @brief Compares two values as int8 values.
 *
 * Interprets both supplied data pointers as pointers to int8 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned int8 objects.
 *
 * @param dataOne Pointer to the first int8 value, or NULL.
 * @param dataTwo Pointer to the second int8 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid int8 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_int8(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as int16 values.
 *
 * Interprets both supplied data pointers as pointers to int16 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned int16 objects.
 *
 * @param dataOne Pointer to the first int16 value, or NULL.
 * @param dataTwo Pointer to the second int16 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid int16 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_int16(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as int32 values.
 *
 * Interprets both supplied data pointers as pointers to int32 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned int32 objects.
 *
 * @param dataOne Pointer to the first int32 value, or NULL.
 * @param dataTwo Pointer to the second int32 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid int32 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_int32(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as int64 values.
 *
 * Interprets both supplied data pointers as pointers to int64 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned int64 objects.
 *
 * @param dataOne Pointer to the first int64 value, or NULL.
 * @param dataTwo Pointer to the second int64 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid int64 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_int64(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

/**
 * @brief Compares two values as uint8 values.
 *
 * Interprets both supplied data pointers as pointers to uint8 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned uint8 objects.
 *
 * @param dataOne Pointer to the first uint8 value, or NULL.
 * @param dataTwo Pointer to the second uint8 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid uint8 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_uint8(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as uint16 values.
 *
 * Interprets both supplied data pointers as pointers to uint16 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned uint16 objects.
 *
 * @param dataOne Pointer to the first uint16 value, or NULL.
 * @param dataTwo Pointer to the second uint16 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid uint16 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_uint16(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as uint32 values.
 *
 * Interprets both supplied data pointers as pointers to uint32 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned uint32 objects.
 *
 * @param dataOne Pointer to the first uint32 value, or NULL.
 * @param dataTwo Pointer to the second uint32 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid uint32 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_uint32(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two values as uint64 values.
 *
 * Interprets both supplied data pointers as pointers to uint64 values
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned uint64 objects.
 *
 * @param dataOne Pointer to the first uint64 value, or NULL.
 * @param dataTwo Pointer to the second uint64 value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid uint64 objects.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_uint64(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

/**
 * @brief Compares two float values, including NaN values.
 *
 * Interprets both supplied data pointers as pointers to float values
 * and compares their floating-point values.
 *
 * A NaN value is considered smaller than every non-NaN value.
 * Two NaN values are considered equal.
 *
 * Positive and negative zero are considered equal.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned float objects.
 *
 * @param dataOne Pointer to the first float value, or NULL.
 * @param dataTwo Pointer to the second float value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are considered equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid float objects.
 *
 * @note NaN values are ordered before all ordinary floating-point values.
 * @note Different NaN representations are considered equal.
 */
CONFETTI_EXPORT int32_t vector_compare_float(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two double values, including NaN values.
 *
 * Interprets both supplied data pointers as pointers to double values
 * and compares their floating-point values.
 *
 * A NaN value is considered smaller than every non-NaN value.
 * Two NaN values are considered equal.
 *
 * Positive and negative zero are considered equal.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned double objects.
 *
 * @param dataOne Pointer to the first double value, or NULL.
 * @param dataTwo Pointer to the second double value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are considered equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid double objects.
 *
 * @note NaN values are ordered before all ordinary floating-point values.
 * @note Different NaN representations are considered equal.
 */
CONFETTI_EXPORT int32_t vector_compare_double(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);
/**
 * @brief Compares two stored string pointers lexicographically.
 *
 * Interprets each supplied data pointer as a pointer to a stored
 * char pointer and dereferences it to obtain the corresponding string.
 *
 * Non-NULL strings are compared lexicographically using strcmp().
 *
 * NULL data pointers and NULL stored string pointers are handled
 * explicitly. Two NULL values are considered equal, while a NULL
 * value is considered smaller than a non-NULL value.
 *
 * The supplied size arguments are ignored.
 *
 * @param dataOne Pointer to the first stored char pointer, or NULL.
 * @param dataTwo Pointer to the second stored char pointer, or NULL.
 * @param dataOneSize Size of the first stored pointer. Unused.
 * @param dataTwoSize Size of the second stored pointer. Unused.
 *
 * @return A negative value if the first string is lexicographically smaller.
 * @return Zero if both strings are considered equal.
 * @return A positive value if the first string is lexicographically greater.
 *
 * @pre Non-NULL data pointers must reference valid char pointer objects.
 * @pre Non-NULL stored strings must be valid null-terminated strings.
 *
 * @note The comparison is case-sensitive.
 * @note The function expects pointer-stored strings, not inline
 *       character arrays.
 */
CONFETTI_EXPORT int32_t vector_compare_string(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

/**
 * @brief Compares two booleans.
 *
 * Interprets both supplied data pointers as pointers to booleans
 * and compares the values using their native comparison operators.
 *
 * The function returns a negative value when the first value is
 * smaller, zero when both values are equal, and a positive value
 * when the first value is greater.
 *
 * NULL data pointers are handled explicitly. Two NULL pointers are
 * considered equal, while a NULL pointer is considered smaller
 * than a non-NULL pointer.
 *
 * The supplied size arguments are ignored. Both non-NULL pointers
 * must reference valid, correctly aligned booleans.
 *
 * @param dataOne Pointer to the first boolean value, or NULL.
 * @param dataTwo Pointer to the second boolean value, or NULL.
 * @param dataOneSize Size of the first value. Unused by this function.
 * @param dataTwoSize Size of the second value. Unused by this function.
 *
 * @return A negative value if the first value is smaller.
 * @return Zero if both values are equal.
 * @return A positive value if the first value is greater.
 *
 * @pre Non-NULL data pointers must reference valid booleans.
 *
 * @note The function does not validate the supplied data sizes.
 */
CONFETTI_EXPORT int32_t vector_compare_bool(const void *const dataOne, const void *const dataTwo, const size_t dataOneSize, const size_t dataTwoSize);

#pragma endregion

#pragma region Printing Functions

/**
 * @brief Prints a int8 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to int8 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(int8).
 *
 * @param value Pointer to the int8 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid int8 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_int8(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a int16 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to int16 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(int16).
 *
 * @param value Pointer to the int16 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid int16 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_int16(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a int32 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to int32 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(int32).
 *
 * @param value Pointer to the int32 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid int32 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_int32(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a int64 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to int64 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(int64).
 *
 * @param value Pointer to the int64 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid int64 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_int64(const void *value, size_t size, FILE *stream);

/**
 * @brief Prints a uint8 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to uint8 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(uint8).
 *
 * @param value Pointer to the uint8 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid uint8 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_uint8(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a uint16 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to uint16 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(uint16).
 *
 * @param value Pointer to the uint16 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid uint16 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_uint16(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a uint32 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to uint32 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(uint32).
 *
 * @param value Pointer to the uint32 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid uint32 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_uint32(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a uint64 value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to uint64 and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(uint64).
 *
 * @param value Pointer to the uint64 value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid uint64 objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_uint64(const void *value, size_t size, FILE *stream);

/**
 * @brief Prints a float value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to float and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(float).
 *
 * @param value Pointer to the float value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid float objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 * @note The value is printed using a precision suitable for
 *       round-tripping typical IEEE 754 values.
 */
CONFETTI_EXPORT vector_result_t vector_print_float(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a double value to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to double and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(double).
 *
 * @param value Pointer to the double value to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid double objects.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 * @note The value is printed using a precision suitable for
 *       round-tripping typical IEEE 754 values.
 */
CONFETTI_EXPORT vector_result_t vector_print_double(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a stored string pointer to an output stream.
 *
 * Interprets value as a pointer to a stored char pointer and
 * dereferences it to obtain the string to print.
 *
 * Non-NULL strings are printed surrounded by double quotation marks.
 *
 * If value or the stored string pointer is NULL, the literal NULL
 * is printed instead.
 *
 * For non-NULL value pointers, size must equal sizeof(char *).
 *
 * @param value Pointer to the stored char pointer, or NULL.
 * @param size Size of the stored pointer in bytes.
 * @param stream Output stream to which the string is written.
 *
 * @return VECTOR_SUCCESS if the string was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference valid char pointer objects.
 * @pre Non-NULL stored strings must be valid null-terminated strings.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note The function expects pointer-stored strings, not inline
 *       character arrays.
 */
CONFETTI_EXPORT vector_result_t vector_print_string(const void *value, size_t size, FILE *stream);
/**
 * @brief Prints a boolean to an output stream.
 *
 * Interprets the supplied value pointer as a pointer to boolean and
 * writes its formatted representation to the specified stream.
 *
 * If value is NULL, the literal NULL is printed instead.
 *
 * For non-NULL values, size must equal sizeof(boolean).
 *
 * @param value Pointer to the boolean to print, or NULL.
 * @param size Size of the supplied value in bytes.
 * @param stream Output stream to which the value is written.
 *
 * @return VECTOR_SUCCESS if the value was printed successfully.
 * @return VECTOR_INVALID_PARAMS_ERROR if stream is NULL or a
 *         non-NULL value has an incorrect size.
 * @return VECTOR_IO_ERROR if writing to the stream fails.
 *
 * @pre Non-NULL value pointers must reference a valid boolean.
 * @pre stream must be a valid, open output stream.
 *
 * @note The function does not take ownership of the output stream.
 * @note A NULL value is printed without validating size.
 */
CONFETTI_EXPORT vector_result_t vector_print_bool(const void *value, size_t size, FILE *stream);

#pragma endregion
