// gcc day2.c -o day2
// ./day2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

int index_of_letter(char find) {
    // shoutout Robert for suggesting I make these static to save memory
    static const char pattern[] = "roygbv"; 
    for(size_t i = 0; i < strlen(pattern); i++) {
        if(find == pattern[i])
            return i;
    }
    return -1;
}


int calc_distance(int current, int next) {
    static const char dist[6][6] = {
        {6, 1, 2, 3, 4, 5},
        {5, 6, 1, 2, 3, 4},
        {4, 5, 6, 1, 2, 3},
        {3, 4, 5, 6, 1, 2},
        {2, 3, 4, 5, 6, 1},
        {1, 2, 3, 4, 5, 6}
    };
    // printf("distance: %d\n", dist[current][next]);
    return dist[current][next];
}

int main(void) {
    clock_t start = clock();

    FILE* fp = fopen("day2_input.txt", "r");
    if (fp == NULL){
        printf("Unable to open file.");
        return 1;
    }
    fseek(fp, 0, SEEK_END);
    int fsz = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char path[fsz * sizeof(char)];
    fgets(path, fsz, fp);
    fclose(fp);

    int total = 0;
    char current = 'r';
    const char pattern[] = "roygbv"; 
    for (int i = 0; i < fsz; i++) {
        // I could do this:
        // int curr_i = index_of_letter(current);
        // int next_i = index_of_letter(path[i]);

        // OR use pointer arithmetic:
        int curr_i = strchr(pattern, current) - pattern;
        int next_i = strchr(pattern, path[i]) - pattern;

        // printf("Current letter: %c. And current indices: %d, %d\n", current, curr_i, next_i);
        current = path[i];
        total += calc_distance(curr_i, next_i);
    }
    
    // printf("Total: %d\n", total);
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Elapsed time: %f seconds\n", elapsed);
    
    return total;
}


// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

// // 0 = not a color; otherwise index + 1
// static const unsigned char IDX[256] = {
//     ['r'] = 1, ['o'] = 2, ['y'] = 3, ['g'] = 4, ['b'] = 5, ['v'] = 6
// };

// int main(void) {
//     FILE *fp = fopen("day2_input.txt", "rb");
//     if (!fp) { perror("day2_input.txt"); return 1; }
//     fseek(fp, 0, SEEK_END);
//     long n = ftell(fp);
//     rewind(fp);

//     unsigned char *buf = malloc(n);
//     if (!buf || fread(buf, 1, n, fp) != (size_t)n) { fclose(fp); return 1; }
//     fclose(fp);

//     struct timespec t0, t1;
//     clock_gettime(CLOCK_MONOTONIC, &t0);

//     long total = 0;
//     int cur = 0;                       // start at 'r'
//     for (long i = 0; i < n; i++) {
//         int nx = IDX[buf[i]];
//         if (!nx) continue;             // skip '\n', '\r', etc.
//         nx--;
//         total += (nx - cur + 5) % 6 + 1;
//         cur = nx;
//     }

//     clock_gettime(CLOCK_MONOTONIC, &t1);
//     long long ns = (t1.tv_sec - t0.tv_sec) * 1000000000LL + (t1.tv_nsec - t0.tv_nsec);
//     printf("Elapsed: %lld ns\n", ns);
//     free(buf);
//     return 0;
// }