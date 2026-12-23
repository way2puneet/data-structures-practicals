#include <stdio.h>

long singleLoop(int n) {
    long count = 0;
    int i;
    for (i = 0; i < n; i++) {
        count = count + 1;
    }
    return count;
}

long nestedLoop(int n) {
    long count = 0;
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            count = count + 1;
        }
    }
    return count;
}

int main() {
    int size[3] = {10, 100, 1000};
    int k;

    for (k = 0; k < 3; k++) {
        printf("n = %d\n", size[k]);
        printf("  Single loop: %ld operations\n",
               singleLoop(size[k]));
        printf("  Nested loop: %ld operations\n",
               nestedLoop(size[k]));
    }
    return 0;
}
