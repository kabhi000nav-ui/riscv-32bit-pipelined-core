#include <stdio.h>

int main() {
    int arr[10];
    int count = 0;

    int m3 = 3;     // next multiple of 3
    int m4 = 4;     // next multiple of 4

    while (count < 10) {

        if (m3 < m4) {
            arr[count] = m3;
            count++;
            m3 = m3 + 3;
        }
        else if (m4 < m3) {
            arr[count] = m4;
            count++;
            m4 = m4 + 4;
        }
        else {                      // m3 == m4 (multiple of 12), store once
            arr[count] = m3;
            count++;
            m3 = m3 + 3;
            m4 = m4 + 4;
        }
    }

    for (int i = 0; i < 10; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}