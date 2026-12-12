#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define LINEBUF_SIZE 65536
#define ARENA_SIZE 100000
#define GROUND '.'
#define TREE '#'

typedef struct {
    uint32_t x;
    uint32_t y;
} Tree;

typedef struct {
    char* grids;
    size_t capacity;
    size_t count;
    size_t trees_count;
    size_t tree_squares_count;
    size_t line_len;
    size_t lines_number;
} Map;

void map_init(Map* map, size_t n) {
    map->capacity = n;
    map->grids = calloc(n, sizeof(char));
    memset(map->grids, GROUND, ARENA_SIZE * sizeof(char));
    map->count = 0;
    map->trees_count = 0;
    map->tree_squares_count = 0;
    map->line_len = 0;
}

void map_deinit(Map* map) {
    free(map->grids);
}

bool check_top_right(Map* map, size_t top_left_idx, uint32_t side_len) {
    bool ret = 0;
    size_t tp_candidate_idx = top_left_idx + side_len;
    size_t tp_candidate_idx_max = (top_left_idx / map->line_len + 1) * map->line_len - 1;
    // size_t tp_candidate_idx_max = (top_left_idx % map->line_len) + side_len;
    if (tp_candidate_idx <= tp_candidate_idx_max && tp_candidate_idx < map->count && map->grids[top_left_idx + side_len] == TREE)
        ret = 1;
    return ret;
}

bool check_bottom_left(Map* map, size_t top_left_idx, uint32_t side_len) {
    bool ret = 0;
    size_t bl_candidate_idx = top_left_idx + map->line_len * side_len;
    if (bl_candidate_idx < map->count && map->grids[bl_candidate_idx] == TREE)
        ret = 1;
    return ret;
}

bool check_bottom_right(Map* map, size_t bottom_left_idx, uint32_t side_len) {
    bool ret = 0;
    size_t br_candidate_idx = bottom_left_idx + side_len;
    if (br_candidate_idx <= map->count && map->grids[bottom_left_idx + side_len] == TREE)
        ret = 1;
    return ret;
}

int main(void) {
    FILE* fp;
    char line[LINEBUF_SIZE] = {0};
    Map map;
    size_t x_axis = 0, y_axis = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        return 1;
    }

    printf("------------- Advent of Code Day 3 -------------\n");

    map_init(&map, ARENA_SIZE);

    // Create a map
    while (fgets(line, sizeof(line), fp) != NULL) {
        x_axis = 0;
        while (x_axis < LINEBUF_SIZE) {
            if (line[x_axis] == TREE) {
                map.grids[y_axis * map.line_len + x_axis] = TREE;
                map.trees_count++;
            }
            if (line[x_axis] == '\n')
                break;
            map.count++;
            x_axis++;
        }
        // Save line length after first iteration
        if (map.line_len == 0)
            map.line_len = map.count;
        else if (map.count % map.line_len)
            fprintf(stderr, "Error: line length changed\n");
        y_axis++;
        printf("trees count: %ld\n", map.trees_count);
        map.lines_number = map.count / map.line_len;
    }

    // For every tree in map, check if tree square exists
    setbuf(stdout, NULL);
    for (size_t i = 0; i < map.count; ++i) {
        if (map.grids[i] != TREE)
            continue;
        printf("Checking tree on grid %ld: ", i);
        for (uint32_t side_len = 1; side_len < map.line_len; ++side_len) {
            if (!check_top_right(&map, i, side_len))
                continue;
            if (!check_bottom_left(&map, i, side_len))
                continue;
            if (!check_bottom_right(&map, i + map.line_len * side_len, side_len))
                continue;
            printf("*");
            map.tree_squares_count++;

            // if (check_top_right(&map, i, side_len)) {
            //     if (check_bottom_left(&map, i, side_len))
            //         if (check_bottom_right(&map, i, side_len)) {
            //             printf(".");
            //             map.tree_squares_count++;
            //         }
            // }
        }
        printf("\n");
    }

    map_deinit(&map);

    printf("------------------------------------------------\n");
    printf("Part 1 solution is %ld\n", map.tree_squares_count);
    return 0;
}
