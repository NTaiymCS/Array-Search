#include <stdio.h>
#include <stdlib.h>

#define SENTINEL (-999)

static int append_value(int **values, size_t *count, size_t *capacity, int value) {
    if (*count == *capacity) {
        size_t new_capacity = (*capacity == 0) ? 8 : *capacity * 2;
        int *new_values = realloc(*values, new_capacity * sizeof(*new_values));

        if (new_values == NULL) {
            fprintf(stderr, "Could not allocate memory for the input.\n");
            return 0;
        }

        *values = new_values;
        *capacity = new_capacity;
    }

    (*values)[(*count)++] = value;
    return 1;
}

static int read_values(const char *prompt, int **values, size_t *count) {
    size_t capacity = 0;
    int value;

    printf("%s", prompt);

    while (1) {
        int status = scanf("%d", &value);

        if (status == EOF) {
            break;
        }

        if (status != 1) {
            fprintf(stderr, "\nPlease enter whole numbers only.\n");
            return 0;
        }

        if (value == SENTINEL) {
            break;
        }

        if (!append_value(values, count, &capacity, value)) {
            return 0;
        }
    }

    return 1;
}

static void copy_array(const int *source, int *destination, size_t count) {
    for (size_t i = 0; i < count; i++) {
        destination[i] = source[i];
    }
}

static void selection_sort(int *values, size_t count) {
    for (size_t i = 0; i + 1 < count; i++) {
        size_t smallest = i;

        for (size_t j = i + 1; j < count; j++) {
            if (values[j] < values[smallest]) {
                smallest = j;
            }
        }

        if (smallest != i) {
            int temporary = values[i];
            values[i] = values[smallest];
            values[smallest] = temporary;
        }
    }
}

static int linear_search(const int *values, size_t count, int target, size_t *comparisons) {
    *comparisons = 0;

    for (size_t i = 0; i < count; i++) {
        (*comparisons)++;

        if (values[i] == target) {
            return (int)i;
        }
    }

    return -1;
}

static int binary_search(const int *sorted_values, size_t count, int target, size_t *comparisons) {
    size_t left = 0;
    size_t right = count;
    int found_index = -1;

    *comparisons = 0;

    /* Find the first matching value so duplicate values are handled consistently. */
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        (*comparisons)++;

        if (sorted_values[middle] < target) {
            left = middle + 1;
        } else {
            if (sorted_values[middle] == target) {
                found_index = (int)middle;
            }
            right = middle;
        }
    }

    return found_index;
}

int main(void) {
    int *values = NULL;
    int *sorted_values = NULL;
    int *search_values = NULL;
    size_t value_count = 0;
    size_t search_count = 0;

    if (!read_values("Enter array values (-999 to finish): ", &values, &value_count)) {
        free(values);
        return EXIT_FAILURE;
    }

    if (value_count == 0) {
        printf("No array values were entered.\n");
        free(values);
        return EXIT_SUCCESS;
    }

    sorted_values = malloc(value_count * sizeof(*sorted_values));
    if (sorted_values == NULL) {
        fprintf(stderr, "Could not allocate memory for the sorted array.\n");
        free(values);
        return EXIT_FAILURE;
    }

    copy_array(values, sorted_values, value_count);
    selection_sort(sorted_values, value_count);

    if (!read_values("Enter values to search for (-999 to finish): ", &search_values, &search_count)) {
        free(values);
        free(sorted_values);
        free(search_values);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < search_count; i++) {
        size_t linear_comparisons = 0;
        size_t binary_comparisons = 0;

        int linear_index = linear_search(values, value_count, search_values[i], &linear_comparisons);
        int binary_index = binary_search(sorted_values, value_count, search_values[i], &binary_comparisons);

        if (linear_index >= 0) {
            printf("Linear Search: %d found at index %d (%zu comparisons)\n",
                   search_values[i], linear_index, linear_comparisons);
        } else {
            printf("Linear Search: %d was not found (%zu comparisons)\n",
                   search_values[i], linear_comparisons);
        }

        if (binary_index >= 0) {
            printf("Binary Search: %d found at index %d in the sorted array (%zu comparisons)\n",
                   search_values[i], binary_index, binary_comparisons);
        } else {
            printf("Binary Search: %d was not found (%zu comparisons)\n",
                   search_values[i], binary_comparisons);
        }
    }

    free(values);
    free(sorted_values);
    free(search_values);
    return EXIT_SUCCESS;
}
