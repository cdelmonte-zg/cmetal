// pointers1.c - Arrays as function parameters
//
// array_sum returns the sum of the elements of an array.
// main calls array_sum with an array of five ints.
//
// The file does not compile.
//
// TODO: change the parameters of array_sum and the call in
// main.

#include <stdio.h>

// array_sum returns the sum of the elements of arr.
int array_sum(int arr[]) {
    int sum = 0;
    int len = sizeof(arr) / sizeof(arr[0]);
    for (int i = 0; i < len; i++) {
        sum += arr[i];
    }
    return sum;
}

int main(void) {
    int numbers[] = {10, 20, 30, 40, 50};
    printf("Sum: %d\n", array_sum(numbers));
    return 0;
}
