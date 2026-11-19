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

#pragma Growing Strategies

vector_result_t vector_grow_1_5x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut
) {
    if (newCapacityOut == NULL)
        return VECTOR_INVALID_PARAMS_ERROR;
    else if (currentCapacity > INT64_MAX - currentCapacity / 2)
        return VECTOR_SIZE_LIMIT_REACHED;

    int64_t newCapacity = currentCapacity + currentCapacity / 2;

    if (newCapacity <= currentCapacity)
        newCapacity = currentCapacity + 1;
    
    *newCapacityOut = newCapacity;
    return VECTOR_SUCCESS;
}

vector_result_t vector_grow_3x(
    int64_t const currentCapacity,
    int64_t *const newCapacityOut
) {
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



#pragma endregion

#pragma Printing Functions



#pragma endregion
