
#include <stdio.h>

int main()
{
    int arr[8];

    // Initialize array
    arr[0] = 3;
    arr[1] = 7;
    arr[2] = 2;
    arr[3] = 9;
    arr[4] = 4;

    int sum = 0;
    int max = arr[0];

    // Calculate sum and maximum
    for (int i = 0; i < 5; i++)
    {
        int value = arr[i];

        sum += value;

        if (value > max)
        {
            max = value;
        }
    }

    // Store results
    arr[5] = sum;
    arr[6] = max;
    arr[7] = sum - max;

    // Display results
    printf("INITIAL ARRAY:\n");

    for (int i = 0; i < 5; i++)
    {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    printf("\nRESULTS:\n");
    printf("Sum       = %d\n", arr[5]);
    printf("Maximum   = %d\n", arr[6]);
    printf("Sum - Max = %d\n", arr[7]);

    return 0;
}
