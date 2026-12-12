#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

// Description:
// The map is a grid where each position either contains a tree (#) or just ground (.).
// A four trees can occur exactly at the four corners of a grid-aligned square, e.g.:
// #...#
// .....
// .....
// .....
// #...#

// Challenge:
// Analyze your map of all the trees in the area. How many squares does the map contain?

// Algorithm idea:
// - for every new tree (#) encounterd on a line:
//   - create a TreeSquare object
//   - check if TreeSquare objects already exists on this line (the same Y coordinate) and append
//     this tree to them
// - after checking each line:
//   - check every TreeSquare object on this line and delete it if doesn't have two trees with
//     the same Y coordinate
// Verification:
//   It's too slow, because the number of elements grows too fast which requires constant memory
//   reallocation and a lot of iteration series

#define LINEBUF_SIZE 65536
#define ARENA_SIZE 100000

typedef struct {
    uint32_t x;
    uint32_t y;
} Tree;

typedef struct {
    Tree top_left;
    Tree top_right;
    Tree bottom_left;
    Tree bottom_right;
    uint32_t side_len;
} TreeSquare;

typedef struct {
    TreeSquare* squares;
    bool* occupied;
    size_t count;
    size_t capacity;
} SquaresDA;

void dump_file(FILE *fp, size_t n) {
    char line[LINEBUF_SIZE] = {0};
    for (size_t i = 0; i < n; ++i) {
        if (fgets(line, sizeof(line), fp) == NULL)
            continue;
        printf("%s", line);
    }
    fseek(fp, 0, SEEK_SET);
}

void SDA_init(SquaresDA* da, size_t n) {
    da->capacity = n;
    da->count = 0;
    da->squares = calloc(n, sizeof(TreeSquare));
    da->occupied = calloc(n, sizeof(bool));
}

void SDA_deinit(SquaresDA* da) {
    free(da->squares);
    free(da->occupied);
}

void SDA_add(SquaresDA* da, TreeSquare ts) {
    for (size_t i = 0; i < da->capacity; ++i) {
        if (da->occupied[i] == true)
            continue;
        da->occupied[i] = true;
        da->squares[i] = ts;
        da->count++;
        break; // Squares are only added and deleted once so loop can be terminated
    }

    if (da->count >= da->capacity) {
        size_t prev_cap = da->capacity;
        da->capacity += ARENA_SIZE;
        da->squares = realloc(da->squares, da->capacity * sizeof(TreeSquare));
        da->occupied = realloc(da->occupied, da->capacity * sizeof(bool));
        memset(da->squares + prev_cap, 0, ARENA_SIZE * sizeof(TreeSquare));
        memset(da->occupied + prev_cap, 0, ARENA_SIZE * sizeof(bool));
        SDA_add(da, ts);
    }
}

TreeSquare attach_tree2square(Tree t, TreeSquare* ts) {
    TreeSquare new_ts = {0};

    // Attach as top right
    if (t.x > ts->top_left.x && ts->top_left.y == t.y) {
        uint32_t side_len = t.x - ts->top_left.x;
        if (ts->top_right.x == 0) {
            ts->top_right = t;
            ts->side_len = side_len;
        }
        else if (t.x > ts->top_right.x) {
            new_ts.top_left = ts->top_left;
            new_ts.top_right = t;
            new_ts.side_len = side_len;
        }
    }
    // Attach as bottom left
    else if (t.y > ts->top_left.y && t.y - ts->top_left.y == ts->side_len && ts->top_left.x == t.x) {
        if (ts->bottom_left.x == 0)
            ts->bottom_left = t;
        else if (t.y > ts->bottom_left.y) {
            new_ts.top_left = ts->top_left;
            new_ts.top_right = ts->top_right;
            new_ts.bottom_left = t;
        }
    }
    // Attach as bottom right
    else if (ts->bottom_left.y == t.y && ts->top_right.x == t.x)
        ts->bottom_right = t;

    return new_ts;
}

void attach_tree2squares(Tree t, SquaresDA* da) {
    TreeSquare new_ts = {0};
    for (size_t i = 0; i < da->capacity; ++i) {
        if (da->occupied[i] == false)
            break;
        new_ts = attach_tree2square(t, &da->squares[i]);
        if (new_ts.top_left.x != 0)
            SDA_add(da, new_ts);
    }
}

void purge_incomplete_squares(SquaresDA* da) {
    for (size_t i = 0; i < da->capacity; ++i) {
        if (da->occupied[i] == false)
            break;
        if (da->squares[i].bottom_right.x == 0 || da->squares[i].bottom_right.y == 0) {
            memset(&da->squares[i], 0, sizeof(TreeSquare));
            da->occupied[i] = false;
            da->count--;
        }
    }
}

void purge_incomplete_squares_in_line(SquaresDA* da, size_t y_axis) {
    for (size_t i = 0; i < da->capacity; ++i) {
        if (da->occupied[i] == false)
            continue;
        if (da->squares[i].bottom_left.y == y_axis) {
            memset(&da->squares[i], 0, sizeof(TreeSquare));
            da->occupied[i] = false;
            da->count--;
        }
    }
}


int main(void) {
    const char tree = '#';
    FILE* fp;
    char line[LINEBUF_SIZE] = {0};
    SquaresDA da;
    size_t x_axis = 0, y_axis = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        return 1;
    }

    printf("------------- Advent of Code Day 3 -------------\n");

    SDA_init(&da, ARENA_SIZE);

    // setbuf(stdout, NULL);
    // printf("Counting");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("squares count: %ld\n", da.count);
        x_axis = 0;
        while (x_axis < LINEBUF_SIZE) {
            TreeSquare ts = {0};
            Tree t = { .x = x_axis, .y = y_axis };
            ts.top_left = t;
            if (line[x_axis] == tree) {
                SDA_add(&da, ts);
                attach_tree2squares(t, &da);
            }
            if (line[x_axis] == '\n') {
                purge_incomplete_squares_in_line(&da, y_axis);
                break;
            }
            x_axis++;
        }
        y_axis++;
    }

    purge_incomplete_squares(&da);
    SDA_deinit(&da);

    printf("\n------------------------------------------------\n");
    printf("Part 1 solution is %ld\n", da.count);
    return 0;
}
