// gcc day2.c -o day2
// ./day2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(void) {
    FILE* fp = fopen("day2_input.txt", "r");
    if (fp == NULL){
        printf("Unable to open file.");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    int fsz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    printf("File size: %d\n", fsz);

    char path[fsz * sizeof(char)];
    fgets(path, fsz, fp);
    fclose(fp);

    char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v', '\0'};
    for (size_t i = 0; i < fsz; i++) {
        printf("%c", path[i]);
    }
    return 0;

}
