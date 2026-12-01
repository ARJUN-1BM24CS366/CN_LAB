
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int min(int x, int y) {
    return (x < y) ? x : y;
}

int main() {
    int drop = 0, mini, nsec, cap, count = 0;
    int i, inp[25], process;

    srand(time(NULL));

    printf("Enter bucket size: ");
    scanf("%d", &cap);

    printf("Enter processing rate: ");
    scanf("%d", &process);

    printf("Enter number of seconds: ");
    scanf("%d", &nsec);

    for (i = 0; i < nsec; i++) {
        inp[i] = rand() % (cap + 1);
    }

    printf("\nSecond | Received | Sent | Left | Dropped\n");
    printf("------------------------------------------\n");

    for (i = 0; i < nsec; i++) {
        count += inp[i];

        if (count > cap) {
            drop = count - cap;
            count = cap;
        }

        mini = min(count, process);

        printf("%d\t %d\t %d\t %d\t %d\n",
               i + 1, inp[i], mini, count - mini, drop);

        count -= mini;
        drop = 0;
    }

    for (; count != 0; i++) {
        mini = min(count, process);

        printf("%d\t 0\t %d\t %d\t 0\n",
               i + 1, mini, count - mini);

        count -= mini;
    }

    return 0;
}
