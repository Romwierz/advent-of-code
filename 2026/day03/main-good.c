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
    size_t ts_grid_aligned_count;
    size_t ts_rotated_count;
    size_t line_len;
    size_t lines_number;
} Map;

void map_init(Map* map, size_t n) {
    map->capacity = n;
    map->grids = calloc(n, sizeof(char));
    memset(map->grids, GROUND, ARENA_SIZE * sizeof(char));
    map->count = 0;
    map->trees_count = 0;
    map->ts_grid_aligned_count = 0;
    map->ts_rotated_count = 0;
    map->line_len = 0;
}

void map_deinit(Map* map) {
    free(map->grids);
}

void map_fill(Map* map) {
    FILE* fp;
    char line[LINEBUF_SIZE] = {0};
    size_t x_axis = 0, y_axis = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        exit(1);
    }

    // Fill map with data from input.txt
    while (fgets(line, sizeof(line), fp) != NULL) {
        x_axis = 0;
        while (x_axis < LINEBUF_SIZE) {
            if (line[x_axis] == TREE) {
                map->grids[y_axis * map->line_len + x_axis] = TREE;
                map->trees_count++;
            }
            if (line[x_axis] == '\n')
                break;
            map->count++;
            x_axis++;
        }
        // Save line length after first iteration
        if (map->line_len == 0)
            map->line_len = map->count;
        else if (map->count % map->line_len)
            fprintf(stderr, "Error: line length changed\n");
        map->lines_number = ++y_axis;
    }
}

bool check_top_right(Map* map, size_t top_left_idx, uint32_t side_len) {
    size_t tp_candidate_idx = top_left_idx + side_len;
    size_t tp_candidate_idx_max = (top_left_idx / map->line_len + 1) * map->line_len - 1;
    return tp_candidate_idx <= tp_candidate_idx_max &&
        tp_candidate_idx < map->count && map->grids[top_left_idx + side_len] == TREE;
}

bool check_bottom_left(Map* map, size_t top_left_idx, uint32_t side_len) {
    size_t bl_candidate_idx = top_left_idx + map->line_len * side_len;
    return bl_candidate_idx < map->count && map->grids[bl_candidate_idx] == TREE;
}

bool check_bottom_right(Map* map, size_t bottom_left_idx, uint32_t side_len) {
    size_t br_candidate_idx = bottom_left_idx + side_len;
    return br_candidate_idx <= map->count && map->grids[bottom_left_idx + side_len] == TREE;
}

bool is_tree(Map* map, uint32_t x, uint32_t y) {
    return map->grids[y * map->line_len + x] == TREE;
}

void count_squares_grid_aligned(Map* map) {
    printf("Grid-aligned squares found on grids:\n");
    printf("------------------------------------\n[ ");
    for (size_t i = 0; i < map->count; ++i) {
        if (map->grids[i] != TREE)
            continue;
        for (uint32_t side_len = 1; side_len < map->line_len; ++side_len) {
            if (!check_top_right(map, i, side_len))
                continue;
            if (!check_bottom_left(map, i, side_len))
                continue;
            if (!check_bottom_right(map, i + map->line_len * side_len, side_len))
                continue;
            map->ts_grid_aligned_count++;
            printf("%ld ", i);
        }
    }
    printf("]\n");
}

void count_squares_rotated(Map* map) {
    printf("Rotated squares found on grids:\n");
    printf("-------------------------------\n[ ");
    // For every top left tree, search for top right tree
    for (size_t x1 = 0, y1 = 0; map->line_len * y1 + x1 < map->count; ++x1) {
        if (x1 >= map->line_len - 1) {
            x1 = 0;
            y1++;
        }
        if (!is_tree(map, x1, y1))
            continue;
        // For every top right tree, search candidates for bottom left and bottom right
        for (size_t x2 = x1 + 1, y2 = y1 + 1; map->line_len * y2 + x2 < map->count; ++x2) {
            size_t x_delta = 0, y_delta = 0;
            Tree bl_candidate = {0}, br_candidate = {0};
            if (x2 >= map->line_len) {
                x2 = x1 + 1;
                y2++;
            }
            if (!is_tree(map, x2, y2))
                continue;
            // Calculate deltas for top right
            x_delta = x2 - x1;
            y_delta = y2 - y1;
            // Calculate candidates for bottom left and bottom right, and check them
            // BL
            bl_candidate.x = x1 - y_delta;
            bl_candidate.y = y1 + x_delta;
            if (bl_candidate.x >= x1 || bl_candidate.y >= map->lines_number - 1)
                continue;
            if (!is_tree(map, bl_candidate.x, bl_candidate.y))
                continue;
            // BR
            br_candidate.x = x2 - y_delta;
            br_candidate.y = y2 + x_delta;
            if (br_candidate.x >= map->line_len || br_candidate.y >= map->lines_number)
                continue;
            if (!is_tree(map, br_candidate.x, br_candidate.y))
                continue;
            printf("%ld ", y1 * map->line_len + x1);
            map->ts_rotated_count++;
        }
    }
    printf("]\n");
}

int main(void) {
    Map map;

    setbuf(stdout, NULL);
    printf("------------- Advent of Code Day 3 -------------\n");

    map_init(&map, ARENA_SIZE);
    map_fill(&map);

    count_squares_grid_aligned(&map);
    count_squares_rotated(&map);

    map_deinit(&map);

    printf("------------------------------------------------\n");
    printf("Part 1 solution is %ld\n", map.ts_grid_aligned_count);
    printf("Part 2 solution is %ld\n", map.ts_grid_aligned_count + map.ts_rotated_count);
    return 0;
}
