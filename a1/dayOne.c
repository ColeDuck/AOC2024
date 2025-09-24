#include <stdio.h>
#include <stdlib.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);

int main() {
    FILE * fptr = fopen("dayOneInput.txt", "r");
    int n = 1000;
    int * leftList = malloc(n * sizeof(int));
    int * rightList = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        printf("meow\n");
        fscanf(fptr, "%d   %d", &leftList[i], &rightList[i]);
    }

    fclose(fptr);

    //sort
    qsort(leftList, n, sizeof(int), comp);
    qsort(rightList, n, sizeof(int), comp);

    int sum = 0;
    for (int i = 0; i < n; i++) {
        int currNum = leftList[i];
        sum += currNum * countAmount(currNum, rightList, n);
    }

    printf("%d\n", sum);


}

int countAmount(int check, int * arr, int length) {
    int sum = 0;
    for (int i = 0; i < length; i++) {
        if (check == arr[i]) {
            sum++;
        }
    }

    return sum;
}

int comp(const void* a,const void* b) {
  	return *(int*)a - *(int*)b;
}