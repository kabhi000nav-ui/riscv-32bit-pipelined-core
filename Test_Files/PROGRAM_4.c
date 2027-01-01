#include <stdio.h>

int main() {
    int A[8] = {5, 12, 7, 4, 15, 8, 3, 10};
    int B[8];

    int sum = 0;
    int max = A[0];
    int min = A[0];

    int even_count = 0;
    int positive_count = 0;

    for (int i = 0; i < 8; i++) {

        sum = sum + A[i];

        if (A[i] > max)
            max = A[i];

        if (A[i] < min)
            min = A[i];

        if ((A[i] & 1) == 0)
            even_count++;

        if (A[i] > 0)
            positive_count++;

        // Calculate square using repeated addition
        int square = 0;

        for (int j = 0; j < A[i]; j++)
            square = square + A[i];

        B[i] = square;
    }

    // Only added: printing the results
    printf("Sum            = %d\n", sum);
    printf("Max            = %d\n", max);
    printf("Min            = %d\n", min);
    printf("Even count     = %d\n", even_count);
    printf("Positive count = %d\n", positive_count);

    printf("Squares        = ");
    for (int i = 0; i < 8; i++)
        printf("%d ", B[i]);
    printf("\n");

    return 0;
}