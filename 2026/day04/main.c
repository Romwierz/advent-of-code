#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Challenge:
// Part 1:
// Figure out the fewest number of instructions required to reprint each barcode in the list (input.txt).
// What is the total number of required instructions?

#define LINEBUF_SIZE 65536
#define COLORS_NUMBER 6
#define INSTR_SEQ_MAX 8

const char colors[] = "roygbv";

void remove_trailing_nl(const char* s) {
    char* tok;
    tok = strchr(s, '\n');
    if (tok) *tok = '\0';
}

bool cmp_instr_seq(char* test_s, const char* barcode_s, size_t n) {
    bool ret = true; // Equal

    for (size_t i = 0; i < n; ++i) {
        if (test_s[i] == barcode_s[i])
            continue;
        if (test_s[i] == '?') {
            test_s[i] = barcode_s[i];
            continue;
        }
        if (barcode_s[i] == '?')
            continue;
        if (i >= strlen(barcode_s))
            break;
        ret = false;
        break;
    }

    return ret;
}

uint32_t count_number_of_instr(char* barcode) {
    char instr_seq[INSTR_SEQ_MAX] = {0};
    char _barcode[INSTR_SEQ_MAX] = {0};
    uint32_t instr_seq_len = 1;

    remove_trailing_nl(barcode);
    memccpy(_barcode, barcode, '\0', INSTR_SEQ_MAX);
    memcpy(instr_seq, _barcode, instr_seq_len);

    for (size_t i = instr_seq_len; i < strlen(barcode); i = i + instr_seq_len) {
        if (!cmp_instr_seq(instr_seq, &_barcode[i], instr_seq_len)) {
            instr_seq_len++;
            memcpy(instr_seq, _barcode, instr_seq_len);
            i = 0;
        }
    }

    return instr_seq_len;
}

int main(void) {
    FILE* fp;
    char line[LINEBUF_SIZE] = {0};
    uint32_t count = 0;

    printf("------------- Advent of Code Day 4 -------------\n");

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        count += count_number_of_instr(line);
    }

    // printf("------------------------------------------------\n");
    printf("Part 1 solution is %d\n", count);
    return 0;
}
