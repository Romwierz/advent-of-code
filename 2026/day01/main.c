#include <bits/posix2_lim.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

// Challenge:
// Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?

#define BUF_SIZE 65536
#define NO_OF_DIGITS_MAX 100

typedef enum {
    SORT_FROM_LARGEST,
    SORT_FROM_SMALLEST,
} sort_order_t;

const char* input_ids[] = {
    "57",
    "57",
    "55",
    "57",
    "76",
    "78",
    "57",
    "45",
    "43",
    "78",
    "43",
    "76",
    "43",
    "78",
    "57",
    "45",
    "57",
    "76",
    "43",
    "43",
    "76",
};

typedef struct {
    char id[NO_OF_DIGITS_MAX];
    unsigned int count;
} ID;

typedef struct {
    ID* list;
    unsigned int count;
} ID_array;

// Append ID to a list
void append(ID_array* ids, char* id) {
    if (ids->list == NULL)
        return;
    static size_t idx = 0;

    if (ids->list[idx].count == 0 && idx < ids->count + 1) {
        memccpy(ids->list[idx].id, id, '\n', NO_OF_DIGITS_MAX);
        ids->list[idx].count = 1;
        idx++;
        ids->count++;
    }
}

// Increment count for given ID
void increment(ID_array* ids, char* id) {
    if (ids->list == NULL)
        return;
    size_t idx = 0;
    while (ids->list[idx].count != 0 && idx < ids->count) {
        if(strncmp(ids->list[idx].id, id, strlen(id)) == 0) {
            ids->list[idx].count++;
            break;
        }
        idx++;
    }
}

// Check if ID is already in a list
bool is_in_list(ID_array ids, char* id) {
    if (ids.list == NULL)
        return false;
    size_t idx = 0;
    while (ids.list[idx].count != 0 && idx < ids.count) {
        if(strncmp(ids.list[idx].id, id, strlen(id)) == 0)
            return true;
        idx++;
    }
    return false;
}

// Print all array objects
void dump_list(ID_array ids) {
    size_t idx = 0;
    while (ids.list[idx].count != 0 && idx < ids.count) {
        printf("ID %s: %d", ids.list[idx].id, ids.list[idx].count);
        if ((idx + 1) % 3 == 0)
            printf("\n");
        else
            printf("\t");
        idx++;
    }
    printf("\n");
}

void sort(ID_array* ids, sort_order_t sorder) {
    if (ids == NULL)
        return;
    // XOR tricks:
    //  x ^ 0 = x
    //  x ^ x = 0
    // swap(x,y):
    // x1 = x0 ^ y0
    // y1 = x1 ^ y0 = x1 ^ y0 ^ y0 = x0 = x
    // x2 = x1 ^ y1 = x0 ^ y0 ^ x = y0 = y
    for (int i = 0; i < ids->count - 1; ++i) {
        for (int j = i + 1; j < ids->count; ++j) {
            if (sorder == SORT_FROM_LARGEST && ids->list[i].count < ids->list[j].count) {
                ID tmp;
                tmp = ids->list[i];
                ids->list[i] = ids->list[j];
                ids->list[j] = tmp;
            }
            else if (sorder == SORT_FROM_SMALLEST && ids->list[i].count > ids->list[j].count) {
                ID tmp;
                tmp = ids->list[i];
                ids->list[i] = ids->list[j];
                ids->list[j] = tmp;
            }
        }
    }
}

// Pass pointer to empty array of string that will be filled with n most frequent ids by this function
void get_n_most_frequent(ID_array ids, unsigned int n, ID* most_frequent) {
    if (most_frequent == NULL)
        return;
    sort(&ids, SORT_FROM_LARGEST);
    memcpy(most_frequent, ids.list, n * sizeof(ID));
    for (int i = 0; i < n && i < ids.count; ++i) {
        printf("Most frequent %d: ID %s [%d times]\n", i + 1, most_frequent[i].id, most_frequent[i].count);
    }
}

// Pass pointer to empty array of string that will be filled with n least frequent ids by this function
void get_n_least_frequent(ID_array ids, unsigned int n, ID* least_frequent) {
    if (least_frequent == NULL)
        return;
    sort(&ids, SORT_FROM_SMALLEST);
    memcpy(least_frequent, ids.list, n * sizeof(ID));
    for (int i = 0; i < n && i < ids.count; ++i) {
        printf("Least frequent %d: ID %s [%d times]\n", i + 1, least_frequent[i].id, least_frequent[i].count);
    }
}

int count_lines(FILE* file)
{
    char buf[BUF_SIZE];
    int counter = 0;
    for(;;)
    {
        size_t res = fread(buf, 1, BUF_SIZE, file);
        if (ferror(file))
            return -1;

        int i;
        for(i = 0; i < res; i++)
            if (buf[i] == '\n')
                counter++;

        if (feof(file))
            break;
    }

    fseek(file, 0, SEEK_SET);
    return counter;
}

int main(void) {
    FILE* fp;
    char line[LINE_MAX] = {0};
    char* tok;
    size_t len = 0;
    size_t unique_ids_cnt = 0;
    size_t all_ids_cnt;
    ID most_frequent_ids[3] = {0};
    ID least_frequent_ids[3] = {0};
    unsigned long int part1_solution = 0;
    unsigned long int part2_solution = 0;
    ID_array unique_ids = {
        .list = NULL,
        .count = 0
    };

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        return 1;
    }

    all_ids_cnt = count_lines(fp);
    unique_ids.list = calloc(all_ids_cnt, sizeof(ID));

    for (size_t i = 0; i < all_ids_cnt; ++i) {

        if (fgets(line, sizeof(line), fp) == NULL)
            return 1;
        tok = strchr(line, '\n');
        if (tok) *tok = '\0';
        if (is_in_list(unique_ids, line))
            increment(&unique_ids, line);
        else {
            append(&unique_ids, line);
            unique_ids_cnt++;
        }
    }

    printf("------------- Advent of Code Day 1 -------------\n");
    dump_list(unique_ids);
    printf("All IDs: %ld\n", all_ids_cnt);
    printf("Unique IDs: %ld\n", unique_ids_cnt);

    get_n_most_frequent(unique_ids, 3, most_frequent_ids);
    part1_solution = atoi(most_frequent_ids[0].id) * atoi(most_frequent_ids[1].id)
        * atoi(most_frequent_ids[2].id);

    get_n_least_frequent(unique_ids, 3, least_frequent_ids);
    part2_solution = atoi(least_frequent_ids[0].id) * atoi(least_frequent_ids[1].id)
        * atoi(least_frequent_ids[2].id);

    printf("------------------------------------------------\n");
    printf("Part 1 solution is %ld\n", part1_solution);
    printf("Part 2 solution is %ld\n", part2_solution);

    fclose(fp);
    free(unique_ids.list);
    return 0;
}
