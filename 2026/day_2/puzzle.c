#include <stdio.h>
#include <errno.h>
#include <string.h>

#define LANG_SIZE 6
#define BUF_SIZE 1024

void sort(char *, int *, int);
void print(char *, int *, int);
int get_distance(char, char *, int *);

int main(int argc, char *argv[]) {
    // Language
    char l[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int count = 0;
    int total = 0;
    int j = 0;
    char p[BUF_SIZE];
    int distances[BUF_SIZE];
    size_t buf_size = BUF_SIZE;
    int p_len;

    if (argc < 1) {
        printf("Use: %s <puzzle input file>\n", argv[0]);
        return EINVAL;
    }

    FILE *fp = fopen(argv[1], "r");
    if ( fp == NULL ) {
        printf("Can't open file: %s\n", argv[1]);
        return 1;
    }
    size_t n = fread(p,  sizeof(char), buf_size - 1, fp);
    fclose(fp);

    printf("Contents: %s\n", p);
    p_len = strlen(p) - 1;
    printf("SIZE: %d\n", p_len);
    printf("P = %s\n", p);

    for (int i = 0; i < p_len; i++) {
        // Initial corner case
        count = get_distance(p[i], l, &j);
        //printf("FOR p[%d] = %c, l[%d] = %c, COUNT: %d\n", i, p[i], j, l[j], count);
        total += count;
        //printf("P[%d] = %c, count = %d, TOTAL = %d\n", i, p[i], count, total);

    }

    printf("\n----------------- PART 2 --------------------\n");
    for (int i = 0; i < p_len; i++) {
        int pos = 0;
        count = get_distance(p[i], l, &pos);
        //printf("Checking: %c: Distance: %d\n", p[i], count);
        distances[i] = count;

    }

    sort(p, distances, p_len);
    //print(p, distances, p_len);

    j = 0;
    total = 0;
    for (int i = 0; i < p_len; i++) {
        // Initial corner case
        count = get_distance(p[i], l, &j);
        total += count;
        //printf("P[%d] = %c, count = %d, TOTAL = %d\n", i, p[i], count, total);
    }
    printf("Max Distance = %d\n", total);


    return 0;
}

// Sort in descending order
void sort(char *symbols, int *values, int len) {
    int tempv;
    char tempc;
    for(int i = 0; i < len; i++) {
        for (int j = 0; j < len - i - 1; j++) {
            if (values[j] < values[j + 1]) {
                tempv = values[j];
                tempc = symbols[j];
                values[j] = values[j + 1];
                values[j + 1] = tempv;
                symbols[j] = symbols[j + 1];
                symbols[j + 1] = tempc;
            }
        }
    }

}

void print(char *symbols, int *values, int len) {
    for(int i = 0; i < len; i++) {
        printf("S[%d] = %c, V[%d] = %d\n", i, symbols[i], i, values[i]);
    }
}


// Get distance and remember the last position
int get_distance(char p, char *l, int *position) { 
        int j = *position;
        int count = 0;
        if (p == l[j]) {
            return LANG_SIZE;
        }

        while(1) {
            if (p == l[j]) {
                break;
            }
            count++;
            j++;
            if ( j >= LANG_SIZE ) {
                j = 0;
            }
        }
        *position = j;
        return count;
}

