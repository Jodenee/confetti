#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include "vector.h"

#define MAX_NAME_LENGTH 255

typedef struct
{
    uint64_t id;
    char* name;
    char* surname;
    uint8_t age;
} person_t;

person_t* create_person(uint64_t id, char* name, char* surname, uint8_t age) {
    person_t* person = (person_t*) malloc(sizeof(person_t));

    if (person == NULL)
        return NULL;

    person->id = id;
    person->age = age;

    int nameLength = strlen(name);
    int surnameLength = strlen(surname);

    if (nameLength > MAX_NAME_LENGTH)
        nameLength = MAX_NAME_LENGTH;

    if (surnameLength > MAX_NAME_LENGTH)
        surnameLength = MAX_NAME_LENGTH;

    char* nameBuffer = (char*) malloc(sizeof(char) * nameLength + 1);

    if (nameBuffer == NULL) {
        free(person);
        return NULL;
    }

    char* surnameBuffer = (char*) malloc(sizeof(char) * surnameLength + 1);

    if (surnameBuffer == NULL) {
        free(person);
        free(nameBuffer);
        return NULL;
    }

    memcpy(nameBuffer, name, sizeof(char) * nameLength);
    memcpy(surnameBuffer, surname, sizeof(char) * surnameLength);

    nameBuffer[nameLength] = '\0';
    surnameBuffer[surnameLength] = '\0';

    person->name = nameBuffer;
    person->surname = surnameBuffer;

    return person;
}

vector_result_t print_person(const void *value, size_t size, FILE *stream) {
    int streamPrintResult;

    if (value == NULL)
        streamPrintResult = fprintf(stream, "NULL");
    else {
        person_t* person = (person_t*) value;
        streamPrintResult = fprintf(
            stream,
            "{ .id=%" PRIu64 ", .name=%s, .surname=%s, .age=%" PRIu8 " }", 
            person->id,
            person->name,
            person->surname,
            person->age,
            person
        );
    }
        
    if (streamPrintResult < 0)
        return VECTOR_IO_ERROR;

    return VECTOR_SUCCESS;
}

int32_t person_compare(
    const void *const dataOne,
    const void *const dataTwo,
    const size_t dataOneSize,
    const size_t dataTwoSize
) {
    if (dataOne == NULL && dataTwo == NULL)
        return 0;

    if (dataOne == NULL)
        return -1;

    if (dataTwo == NULL)
        return 1;

    if (dataOneSize > dataTwoSize)
        return 1;
    else if (dataOneSize < dataTwoSize)
        return -1;

    const person_t *const personOne = (const person_t *const) dataOne;
    const person_t *const personTwo = (const person_t *const) dataTwo;

    bool isEqual = personOne->id == personTwo->id;

    if (isEqual)
        return 0;
    else {
        if (personOne->id > personTwo->id)
            return 1;
        else if (personOne->id < personTwo->id) 
            return -1;
    }

    if (dataOneSize < dataTwoSize)
        return -1;

    if (dataOneSize > dataTwoSize)
        return 1;

    return 0;
}

vector_result_t person_copy(
    const void *const value,
    size_t size,
    void **valueOut)
{
    if (value == NULL) {
        *valueOut = NULL;
        return VECTOR_SUCCESS;
    }

    person_t* original = (person_t*) value;
    person_t *copy = (person_t *)malloc(sizeof(person_t));

    if (copy == NULL)
        return VECTOR_ALLOCATION_FAILURE;

    copy->id = original->id;
    copy->age = original->age;

    char* nameBuffer = (char*) malloc(sizeof(char) * 256);

    if (nameBuffer == NULL) {
        free(copy);
        return VECTOR_ALLOCATION_FAILURE;
    }
    else
        copy->name = nameBuffer;

    char* surnameBuffer = (char*) malloc(sizeof(char) * 256);

    if (surnameBuffer == NULL) {
        free(copy);
        free(nameBuffer);
        return VECTOR_ALLOCATION_FAILURE;
    }
    else
        copy->surname = surnameBuffer;

    strncpy(copy->name, original->name, 256);
    strncpy(copy->surname, original->surname, 256);

    *valueOut = copy;
    return VECTOR_SUCCESS;
}

void person_free(
    void *value,
    size_t size
) {
    if (value == NULL)
        return;

    person_t* person = (person_t*) value;

    free(person->name);
    free(person->surname);

    person->name = NULL;
    person->surname = NULL;

    free(person);
    value = NULL;
}

int main(void)
{
    vector_t *people = NULL;

    vector_result_t result = vector_create(
        DEFAULT_VECTOR_CAPACITY,
        NULL,
        person_compare, 
        NULL,
        person_copy,
        person_free,
        print_person,
        &people
    );

    if (result != VECTOR_SUCCESS)
    {
        fprintf(stderr, "Failed to create vector: %d\n", result);
        return EXIT_FAILURE;
    }

    person_t* personOne = create_person(1, "Crusnr", "Colven", 25);
    person_t* personTwo = create_person(1, "C'venash", "Vishneri", 23);

    // adding custom objects

    vector_append(people, personOne, sizeof(person_t));
    vector_insert(people, 0, personTwo, sizeof(person_t));
    vector_append(people, NULL, sizeof(NULL));

    // finding custom objects

    vector_result_t includesResult = vector_includes(people, personOne, sizeof(person_t));

    if (includesResult == VECTOR_SUCCESS)
        fprintf(stdout, "personOne successfully found inside people vector\n", result);
    else
        fprintf(stderr, "personOne was not successfully find inside people vector\n", result);

    // get a custom object

    vector_element_t* element = NULL;
    vector_get(people, 0, &element);

    person_t* personOneClone = (person_t*) element->value;

    fprintf(stdout, "Retrieved personOneClone value from vector:\n");
    print_person(personOneClone, element->size, stdout);
    fprintf(stdout, "\n");

    vector_element_free(&element);

    // sorting and printing custom objects

    fprintf(stdout, "Unsorted vector:\n");
    vector_print(people, stdout);

    fprintf(stdout, "Sorted vector ascending:\n");
    vector_sort(people, true);
    vector_print(people, stdout);

    fprintf(stdout, "Sorted vector descending:\n");
    vector_sort(people, false);
    vector_print(people, stdout);

    vector_free(&people);
    free(personOne);
    free(personTwo);
    return EXIT_SUCCESS;
}
