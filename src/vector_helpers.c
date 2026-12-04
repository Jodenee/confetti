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
 * @file vector_helpers.h
 * @brief Collection of ready-made helper functions for Confetti vectors.
 *
 * Provides reusable comparison, printing and capacity-growing callbacks
 * for common data types and vector usage patterns.
 *
 * These helpers can be supplied to the vector creation and configuration
 * functions as alternatives to the default callbacks or user-defined
 * implementations.
 *
 * The module includes comparison and printing functions for common
 * primitive types, string values, and alternative capacity-growing
 * strategies.
 *
 * @note These helpers are optional. Users may provide their own callbacks
 *       whenever more specialised behaviour is required.
 *
 * @note The helpers do not change the vector's element ownership model.
 *       Element copying and destruction remain the responsibility of
 *       the vector's configured element management behaviour.
 */

#include "vector_helpers.h"
#include <inttypes.h>
#include <math.h>

#define COMPARISION_EQUAL 0
#define COMPARISION_MORE 1
#define COMPARISION_LESS -1

#pragma Growing Strategies

vector_result_t vector_grow_1_5x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut)
{
    if (newCapacityOut == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;
    else if (currentCapacity > INT64_MAX - currentCapacity / 2)
        return VECTOR_SIZE_LIMIT_REACHED;

    int64_t newCapacity = currentCapacity + currentCapacity / 2;

    if (newCapacity <= currentCapacity)
        newCapacity = currentCapacity + COMPARISION_MORE;

    *newCapacityOut = newCapacity;
    return VECTOR_SUCCESS;
}

vector_result_t vector_grow_3x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut)
{
    if (newCapacityOut == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;
    else if (currentCapacity > INT64_MAX / 3)
        return VECTOR_SIZE_LIMIT_REACHED;

    int64_t newCapacity = currentCapacity * 3;

    *newCapacityOut = newCapacity;
    return VECTOR_SUCCESS;
}

#pragma endregion

#pragma Comparison Functions


int32_t vector_compare_int8(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const int8_t intOne = *(const int8_t *)dataOne;
    const int8_t intTwo = *(const int8_t *)dataTwo;

    if (intOne == intTwo)
        return COMPARISION_EQUAL;

    return intOne < intTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_int16(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const int16_t intOne = *(const int16_t *)dataOne;
    const int16_t intTwo = *(const int16_t *)dataTwo;

    if (intOne == intTwo)
        return COMPARISION_EQUAL;

    return intOne < intTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_int32(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const int32_t intOne = *(const int32_t *)dataOne;
    const int32_t intTwo = *(const int32_t *)dataTwo;

    if (intOne == intTwo)
        return COMPARISION_EQUAL;

    return intOne < intTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_int64(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const int64_t intOne = *(const int64_t *)dataOne;
    const int64_t intTwo = *(const int64_t *)dataTwo;

    if (intOne == intTwo)
        return COMPARISION_EQUAL;

    return intOne < intTwo ? COMPARISION_LESS : COMPARISION_MORE;
}


int32_t vector_compare_uint8(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const uint8_t uintOne = *(const uint8_t *)dataOne;
    const uint8_t uintTwo = *(const uint8_t *)dataTwo;

    if (uintOne == uintTwo)
        return COMPARISION_EQUAL;

    return uintOne < uintTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_uint16(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const uint16_t uintOne = *(const uint16_t *)dataOne;
    const uint16_t uintTwo = *(const uint16_t *)dataTwo;

    if (uintOne == uintTwo)
        return COMPARISION_EQUAL;

    return uintOne < uintTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_uint32(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const uint32_t uintOne = *(const uint32_t *)dataOne;
    const uint32_t uintTwo = *(const uint32_t *)dataTwo;

    if (uintOne == uintTwo)
        return COMPARISION_EQUAL;

    return uintOne < uintTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_uint64(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const uint64_t uintOne = *(const uint64_t *)dataOne;
    const uint64_t uintTwo = *(const uint64_t *)dataTwo;

    if (uintOne == uintTwo)
        return COMPARISION_EQUAL;

    return uintOne < uintTwo ? COMPARISION_LESS : COMPARISION_MORE;
}


int32_t vector_compare_float(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const float floatOne = *(const float *)dataOne;
    const float floatTwo = *(const float *)dataTwo;

    const bool floatOneIsNaN = isnan(floatOne);
    const bool floatTwoIsNaN = isnan(floatTwo);

    if (floatOneIsNaN && floatTwoIsNaN)
        return COMPARISION_EQUAL;

    if (floatOneIsNaN)
        return COMPARISION_LESS;

    if (floatTwoIsNaN)
        return COMPARISION_MORE;

    if (floatOne == floatTwo)
        return COMPARISION_EQUAL;

    return floatOne < floatTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_double(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const double doubleOne = *(const double *)dataOne;
    const double doubleTwo = *(const double *)dataTwo;

    const bool doubleOneIsNaN = isnan(doubleOne);
    const bool doubleTwoIsNaN = isnan(doubleTwo);

    if (doubleOneIsNaN && doubleTwoIsNaN)
        return COMPARISION_EQUAL;

    if (doubleOneIsNaN)
        return COMPARISION_LESS;

    if (doubleTwoIsNaN)
        return COMPARISION_MORE;

    if (doubleOne == doubleTwo)
        return COMPARISION_EQUAL;

    return doubleOne < doubleTwo ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_string(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const char *stringOne = (const char *)dataOne;
    const char *stringTwo = (const char *)dataTwo;

    const int result = strcmp(stringOne, stringTwo);

    if (result == 0)
        return COMPARISION_EQUAL;

    return result < 0 ? COMPARISION_LESS : COMPARISION_MORE;
}

int32_t vector_compare_bool(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
)
{
    if (dataOne == NULL && dataTwo == NULL)
        return COMPARISION_EQUAL;

    if (dataOne == NULL)
        return COMPARISION_LESS;

    if (dataTwo == NULL)
        return COMPARISION_MORE;

    const bool boolOne = *(const bool *)dataOne;
    const bool boolTwo = *(const bool *)dataTwo;

    if (boolOne == boolTwo)
        return COMPARISION_EQUAL;

    return boolOne ? COMPARISION_MORE : COMPARISION_LESS;
}

#pragma endregion

#pragma Printing Functions

vector_result_t vector_print_int8(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(int8_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const int8_t number = *(const int8_t *)value;
        streamPrintResult = fprintf(stream, "%" PRId8, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_int16(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(int16_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const int16_t number = *(const int16_t *)value;
        streamPrintResult = fprintf(stream, "%" PRId16, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_int32(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(int32_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const int32_t number = *(const int32_t *)value;
        streamPrintResult = fprintf(stream, "%" PRId32, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_int64(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(int64_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const int64_t number = *(const int64_t *)value;
        streamPrintResult = fprintf(stream, "%" PRId64, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_uint8(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(uint8_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const uint8_t number = *(const uint8_t *)value;
        streamPrintResult = fprintf(stream, "%" PRIu8, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_uint16(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(uint16_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const uint16_t number = *(const uint16_t *)value;
        streamPrintResult = fprintf(stream, "%" PRIu16, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_uint32(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(uint32_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const uint32_t number = *(const uint32_t *)value;
        streamPrintResult = fprintf(stream, "%" PRIu32, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_uint64(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(uint64_t))
            return VECTOR_INVALID_PARAMS_ERROR;

        const uint64_t number = *(const uint64_t *)value;
        streamPrintResult = fprintf(stream, "%" PRIu64, number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_float(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(float))
            return VECTOR_INVALID_PARAMS_ERROR;

        const float number = *(const float *)value;
        streamPrintResult = fprintf(stream, "%.9g", number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_double(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(double))
            return VECTOR_INVALID_PARAMS_ERROR;

        const double number = *(const double *)value;
        streamPrintResult = fprintf(stream, "%.17g", number);
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_string(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(char *))
            return VECTOR_INVALID_PARAMS_ERROR;

        const char *string = *(char *const *)value;

        if (string != NULL)
            streamPrintResult = fprintf(stream, "\"%s\"", string);
        else
            streamPrintResult = fprintf(stream, "NULL");
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

vector_result_t vector_print_bool(const void *value, size_t size, FILE *stream)
{
    if (stream == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;

    int streamPrintResult;

    if (value != NULL)
    {
        if (size != sizeof(bool))
            return VECTOR_INVALID_PARAMS_ERROR;

        const bool boolean = *(const bool *)value;

        if (boolean)
            streamPrintResult = fprintf(stream, "true");
        else
            streamPrintResult = fprintf(stream, "false");
    }
    else
        streamPrintResult = fprintf(stream, "NULL");

    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

#pragma endregion
