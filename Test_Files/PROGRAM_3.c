#include <stdio.h>

int main()
{
    int arr[5] = {3, 7, 2, 9, 4};

    int max = arr[0];

    for (int i = 1; i < 5; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    printf("Maximum number = %d\n", max);

    return 0;
}
