#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);
int checkIfSafe(int * report, int length);

int main() {
    FILE * fptr = fopen("dayTwoInput.txt", "r");
    int n = 1000;
    char buffer[1000];
    char * tokens;
    int * storage = malloc(sizeof(int) * 1000);

    int sum = 0;
    for (int i = 0; i < n; i++) {
        //get current line
        fgets(buffer, sizeof(buffer), fptr);
        tokens = strtok(buffer, " ");
        storage[0] = atoi(tokens);

        int length = 1;

        while (1) {
            char * currNum = strtok(NULL, " ");
            if (currNum == NULL) {
                break;
            }
            storage[length] = atoi(currNum);
            length++;
        }

        //now remove each number once and check if any of them are okay.
        for (int i = 0; i < length; i++) {
            int * removedNums = malloc(sizeof(int) * (length - 1));
            //copy into
            int t = 0;
            for (int j = 0; j < length; j++) {
                if (i != j) {
                    removedNums[t] = storage[j];
                    t++;
                }
            }

            if (checkIfSafe(removedNums, length -1)) {
                sum++;
                break;
            }
        }
    }

    printf("%d\n", sum);
}

int checkIfSafe(int * report, int length) {

    if (length < 2) {
        return 0;
    }

    int increasing = report[0] - report[1] < 0;
    int newInc;

    for (int i = 0; i < length - 1; i++) {
        int a = report[i];
        int b = report[i + 1];
        int diff = abs(a-b);
        if (diff < 1 || diff > 3) {
            return 0;
        }

        newInc = a-b < 0;
        if (newInc != increasing) {
            return 0;
        }
    }

    return 1;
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