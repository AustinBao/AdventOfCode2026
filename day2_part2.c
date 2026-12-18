// gcc day2.c -o day2
// ./day2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>


int calc_distance(int current, int next) {
    static char dist[6][6] = {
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
    // printf("File size: %d\n", fsz);

    char path[fsz * sizeof(char)];
    fgets(path, fsz, fp);
    fclose(fp);

    char path[7];
    printf("Enter pattern: ");
    scanf("%s", path);
    
    int total = 0;
    char current = 'r';
    const char pattern[] = "roygbv"; 
    for (int i = 0; i < 6; i++) {
        int curr_i = strchr(pattern, current) - pattern;
        int next_i = strchr(pattern, path[i]) - pattern;
        current = path[i];
        total += calc_distance(curr_i, next_i);
    }
    clock_t end = clock();    
    printf("Total: %d\n", total);
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Elapsed time: %f seconds\n", elapsed);
    
    return total;
}
