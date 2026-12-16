#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE* fp = fopen("day1_input.txt", "r");
    if (fp == NULL){
        printf("Unable to open file.");
        return 1;
    }
    
    // https://stackoverflow.com/questions/238603/how-can-i-get-a-files-size-in-c
    // https://stackoverflow.com/questions/11839025/fseek-vs-rewind
    fseek(fp, 0, SEEK_END);
    int fsz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    printf("Bytes of file: %d\n", fsz);
    

    int numbers[fsz * sizeof(int)];
    
    int c;
    int i = 0;
    while ((c = fgetc(fp)) != EOF) {
        fscanf(fp, "%d", &numbers[i]);
        printf("%d\n", numbers[i]);
        i++;
    }
    fclose(fp);

    

    return 0;
}