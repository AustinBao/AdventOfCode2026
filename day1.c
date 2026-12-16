// gcc day1.c -o day1
// ./day1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int index_of_value(int val, int *arr, size_t n) {
    for(size_t i = 0; i < n; i++) {
        if(arr[i] == val)
            return i;
    }
    return -1;
}


int find_product(size_t n, int start, int numbers[], int amount[], int increment) {
    int k = 0;
    int found = 0;
    int final[3];
    for (int i = 0; i < 3; i++) {
        for(size_t j = 0; j < n; j++) {
            if(amount[j] == start + i * increment) {
                final[k] = numbers[j];
                found++;
                k++;
            }   
        }
        if (found == 3) {
            int product = final[0] * final[1] * final[2];
            printf("Final numbers: %d, %d, %d\n", final[0] , final[1] , final[2]);
            printf("Product: %d\n", product);
            return product;
        }
    }
    return 0;
}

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
    printf("File size: %d\n", fsz);
    
    int numbers[fsz * sizeof(int)];
    int amount[fsz * sizeof(int)];
    memset(amount, 0, fsz * sizeof(int));

    int least = 10000;
    int most = 0;
    int i = 0;
    int num;
    while (fscanf(fp, "%d", &num) != EOF) {
        numbers[i] = num;

        int index = index_of_value(num, numbers, fsz);
        amount[index]++; 
        
        if (amount[index] > most) {
            most = amount[index];
            printf("Most has become: %d\n", amount[index]);
        }
        if (amount[index] < least) {
            least = amount[index];
            printf("Least has become: %d\n", amount[index]);
        }
        i++;
    }
    fclose(fp);

    int most_product = find_product(fsz, most, numbers, amount, -1);
    int least_product = find_product(fsz, least, numbers, amount, 1);

    return 0;
}