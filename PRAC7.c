#include <stdio.h>

#define MAX 20

int n;
int G[MAX][MAX];
int x[MAX];
char labels[MAX];

void nextValue(int k) {
    while (1) {
        x[k] = (x[k] + 1) % (n + 1);

        if (x[k] == 0) {
            return;
        }

        if (G[x[k - 1]][x[k]] == 1) {

            int j;
            for (j = 1; j < k; j++) {
                if (x[j] == x[k]) {
                    break;
                }
            }

            if (j == k) {
                if (k < n || (k == n && G[x[n]][x[1]] == 1)) {
                    return;
                }
            }
        }
    }
}

void Hamiltonian(int k) {
    while (1) {
        nextValue(k);

        if (x[k] == 0) {
            return;
        }

        if (k == n) {
            printf("Hamiltonian cycle: ");
            for (int i = 1; i <= n; i++) {
                printf("%c ", labels[x[i]]);
            }
            printf("%c\n", labels[x[1]]);
        }
        else {
            Hamiltonian(k + 1);
        }
    }
}

void resetPath() {
    for (int i = 1; i <= n; i++) {
        x[i] = 0;
    }
    x[1] = 1;
}

int main() {

    n = 5;

    printf("--- First Matrix (A, B, C, D, E) ---\n");

    labels[1] = 'A';
    labels[2] = 'B';
    labels[3] = 'C';
    labels[4] = 'D';
    labels[5] = 'E';

    int temp1[6][6] = {
        {0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0, 1},
        {0, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 0},
        {0, 0, 1, 1, 0, 1},
        {0, 1, 0, 0, 1, 0}
    };

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            G[i][j] = temp1[i][j];
        }
    }

    resetPath();
    Hamiltonian(2);

    printf("\n--- Second Matrix (T, M, S, H, C) ---\n");

    labels[1] = 'T';
    labels[2] = 'M';
    labels[3] = 'S';
    labels[4] = 'H';
    labels[5] = 'C';

    int temp2[6][6] = {
        {0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0, 1},
        {0, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 1},
        {0, 0, 1, 1, 0, 1},
        {0, 1, 0, 1, 1, 0}
    };

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            G[i][j] = temp2[i][j];
        }
    }

    resetPath();
    Hamiltonian(2);

    return 0;
}

