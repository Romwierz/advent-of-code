#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Challenge:
// Part 1:
//   Figure out the fewest number of instructions required to reprint each barcode in the list (input.txt).
//   What is the total number of required instructions?
// Part 2:
//   Input data is treated as a long single barcode (newlines are not counted in).

#define LINEBUF_SIZE 65536
#define INSTR_SEQ_MAX 8

void remove_trailing_nl(const char* s) {
    char* tok;
    tok = strchr(s, '\n');
    if (tok) *tok = '\0';
}

// true -> equal,
// false -> not equal
bool cmp_instr_seq(char* test_s, const char* barcode_s, size_t n) {
    bool ret = true;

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

// Read n chars from file (offset off) into buffer skipping 'x' character
void read_file2buf_omit_x(FILE* fp, char* buf, size_t n, long off, char x) {
    char c;
    size_t count = 0;
    off_t prev_position = ftello(fp);
    fseek(fp, off, SEEK_SET);
    while (count < n) {
        c = fgetc(fp);
        while (c == x)
            c = fgetc(fp);
        if (c == EOF)
            break;
        buf[count] = c;
        count++;
    }
    fseek(fp, prev_position, SEEK_SET);
}

// Compare n chars from file with buffer skipping 'x' character
// -1 -> EOF encountered,
//  0 -> not equal,
//  1 -> equal
int cmp_file2buf_omit_x(FILE* fp, char* buf, size_t n, char x) {
    int ret = 1;
    char cf, cb;
    size_t count = 0;
    while (count < n) {
        cf = fgetc(fp);
        cb = buf[count++];
        while (cf == x)
            cf = fgetc(fp);
        if (cf == EOF) {
            ret = -1;
            break;
        }
        if (cb == cf)
            continue;
        if (cb == '?') {
            buf[count - 1] = cf;
            continue;
        }
        if (cf == '?')
            continue;
        ret = 0;
        break;
    }
    return ret;
}

size_t count_chars(FILE* fp) {
    char c;
    size_t count = 0;
    off_t prev_position = ftello(fp);
    fseek(fp, 0, SEEK_SET);
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n')
            continue;
        count++;
    }
    fseek(fp, prev_position, SEEK_SET);
    return count;
}

uint32_t count_number_of_instr_single_barcode(FILE* barcode_file) {
    char* instr_seq;
    uint32_t instr_seq_len = 1;
    const size_t dynamic_block_size = 1000;
    size_t instr_seq_cap = dynamic_block_size;
    const size_t instr_seq_max = count_chars(barcode_file);

    instr_seq = calloc(instr_seq_cap, sizeof(char));

    read_file2buf_omit_x(barcode_file, instr_seq, instr_seq_len, 0, '\n');
    while (instr_seq_len <= instr_seq_max) {
        fseek(barcode_file, 0, SEEK_SET);
        int cmp_res = cmp_file2buf_omit_x(barcode_file, instr_seq, instr_seq_len,'\n');
        while (cmp_res == 1) {
            cmp_res = cmp_file2buf_omit_x(barcode_file, instr_seq, instr_seq_len,'\n');
        }
        if (cmp_res == -1) // EOF encountered
            break;

        instr_seq_len++;

        // Realloc instr_seq buffer if needed
        if (instr_seq_len >= dynamic_block_size) {
            instr_seq_cap += dynamic_block_size;
            instr_seq = realloc(instr_seq, instr_seq_cap * sizeof(char));
            memset(instr_seq, 0, instr_seq_cap);
        }

        read_file2buf_omit_x(barcode_file, instr_seq, instr_seq_len, 0, '\n');
    }

    free(instr_seq);
    return instr_seq_len;
}

int main(void) {
    FILE* fp;
    char line[LINEBUF_SIZE] = {0};
    uint32_t count = 0;
    uint32_t count_single_barcode = 0;

    printf("------------- Advent of Code Day 4 -------------\n");

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening a file\n");
        exit(1);
    }

    fseek(fp, 0, SEEK_SET);
    while (fgets(line, sizeof(line), fp) != NULL) {
        count += count_number_of_instr(line);
    }

    count_single_barcode = count_number_of_instr_single_barcode(fp);

    printf("Part 1 solution is %d\n", count);
    printf("Part 2 solution is %d\n", count_single_barcode);
    return 0;
}
