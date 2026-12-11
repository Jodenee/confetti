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

// Headers

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "linked_list.h"

#include "confetti_export.h"

#pragma region Constants And Types Definitions

#define DEFAULT_HASHTABLE_CAPACITY ((int64_t)16)

typedef struct hashtable hashtable_t;
typedef struct hashtable_iterator hashtable_iterator_t;
typedef struct value value_t;
typedef struct key_value_pair key_value_pair_t;
typedef enum hashtable_result hashtable_result_t; 

#pragma regionend

#pragma region Public Structures

typedef hashtable_result_t (*hashtable_growing_strategy_function_t)(
    const int64_t currentCapacity,
    int64_t *const newCapacityOut);

typedef int32_t (*hashtable_compare_function_t)(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize);

typedef hashtable_result_t (*hashtable_print_function_t)(
    const void *value,
    size_t size,
    FILE *stream);

typedef hashtable_result_t (*hashtable_value_copy_function_t)(
    const void *const value,
    size_t size,
    void **valueOut);

typedef void (*hashtable_element_value_free_function_t)(
    void *value,
    size_t size);

typedef struct hashtable {
    int64_t size;
    int64_t capacity;
    key_value_pair_t** items;
    hashtable_growing_strategy_function_t growingStrategy;

    hashtable_compare_function_t keyCompare;
    hashtable_compare_function_t valueCompare;

    hashtable_print_function_t keyPrint;
    hashtable_print_function_t valuePrint;

    hashtable_value_copy_function_t keyCopy;
    hashtable_value_copy_function_t valueCopy;

    hashtable_element_value_free_function_t keyFree;
    hashtable_element_value_free_function_t valueFree;
} hashtable_t;

typedef struct hashtable_iterator
{
    hashtable_t *hashtable;          /**< Non-owning pointer to the vector being iterated through. */
    int64_t index;                   /**< Index of the current iteration. */
    const key_value_pair_t *item;    /**< Pointer to the current element. */
} hashtable_iterator_t;

typedef struct value {
    void* value;   /* Pointer to the value. */
    uint64_t size; /* The size of the value in memory. */
} value_t;

typedef struct key_value_pair {
    value_t* key;     /* Unique key identifier. */
    value_t* value;   /* Pointer to the value. */
} key_value_pair_t;

typedef enum hashtable_result {
    HASHTABLE_SUCCESS = 1,
    HASHTABLE_KEY_DOES_NOT_EXIST_ERROR = -1,
    HASHTABLE_NULL_ERROR = -2,
    HASHTABLE_INVALID_PARAMS_ERROR = -3,
    HASHTABLE_ALLOCATION_FAILURE = -4
} hashtable_result_t;

#pragma endregion

#pragma region Public Functions

CONFETTI_EXPORT int32_t hashtable_compare_bytes(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize);

CONFETTI_EXPORT hashtable_result_t hashtable_grow_2x(
    int64_t const currentCapacity, int64_t *const newCapacityOut);

CONFETTI_EXPORT hashtable_result_t hashtable_print_address(
    const void *value, size_t size, FILE *stream);

#pragma endregion

#pragma region Public Hashtable Functions

CONFETTI_EXPORT hashtable_result_t hashtable_create(hashtable_t** hashtableOut);

CONFETTI_EXPORT hashtable_result_t hashtable_free(hashtable_t** hashtable);

CONFETTI_EXPORT hashtable_result_t hashtable_print(const hashtable_t* const hashtable);

CONFETTI_EXPORT hashtable_result_t hashtable_insert(hashtable_t* const hashtable, void* key, const void* value, const uint64_t size);

CONFETTI_EXPORT hashtable_result_t hashtable_get(hashtable_t* const hashtable, void* key, linked_list_element_t** elementOut);

CONFETTI_EXPORT hashtable_result_t hashtable_update(hashtable_t* const hashtable, void* key, const void* value, const uint64_t size);

CONFETTI_EXPORT hashtable_result_t hashtable_remove(hashtable_t* const hashtable, const void* key);

CONFETTI_EXPORT hashtable_result_t hashtable_pop(hashtable_t* const hashtable, const void* key, linked_list_element_t** elementOut);

CONFETTI_EXPORT hashtable_result_t hashtable_key_exists(const hashtable_t* const hashtable, const void* key);

CONFETTI_EXPORT hashtable_result_t hashtable_clear(hashtable_t* const hashtable);

CONFETTI_EXPORT hashtable_result_t hashtable_copy(const hashtable_t* const hashtable, hashtable_t** const hashtableOut);

CONFETTI_EXPORT hashtable_result_t hashtable_merge(const hashtable_t* const hashtableOne, const hashtable_t* const hashtableTwo, hashtable_t** const hashtableOut);

CONFETTI_EXPORT hashtable_result_t hashtable_keys(const hashtable_t* const hashtable, void** const keysOut);

CONFETTI_EXPORT hashtable_result_t hashtable_values(const hashtable_t* const hashtable, void** const valuesOut);

CONFETTI_EXPORT hashtable_result_t vector_iterator_create(hashtable_t *const hashtable, hashtable_iterator_t **iteratorOut);

CONFETTI_EXPORT hashtable_result_t vector_iterator_next(hashtable_iterator_t *const iterator);

CONFETTI_EXPORT hashtable_result_t vector_iterator_rewind(hashtable_iterator_t *const iterator);

CONFETTI_EXPORT hashtable_result_t hashtable_iterator_free(hashtable_iterator_t **iterator);

const char *hashtable_result_to_string(hashtable_result_t result);

#pragma endregion
