#include <stdio.h>

int moves = 0;

void tower(int n, char source, char aux, char dest) {
    if (n == 1) {
        moves = moves + 1;
        printf("Move %d: disk 1 from %c to %c\n",
               moves, source, dest);
        return;
    }
    tower(n - 1, source, dest, aux);
    moves = moves + 1;
    printf("Move %d: disk %d from %c to %c\n",
           moves, n, source, dest);
    tower(n - 1, aux, source, dest);
}

int main() {
    int n = 3;
    tower(n, 'A', 'B', 'C');
    printf("Total moves for %d disks = %d\n", n, moves);
    return 0;
}
