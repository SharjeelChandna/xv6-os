#include "kernel/types.h"
#include "user/user.h"

#define N 10   // size of matrix

// Hardcoded matrices
int A[N][N] = {
    {1,2,3,4,5,6,7,8,9,10},
    {2,3,4,5,6,7,8,9,10,11},
    {3,4,5,6,7,8,9,10,11,12},
    {4,5,6,7,8,9,10,11,12,13},
    {5,6,7,8,9,10,11,12,13,14},
    {6,7,8,9,10,11,12,13,14,15},
    {7,8,9,10,11,12,13,14,15,16},
    {8,9,10,11,12,13,14,15,16,17},
    {9,10,11,12,13,14,15,16,17,18},
    {10,11,12,13,14,15,16,17,18,19}
};

int B[N][N] = {
    {1,1,1,1,1,1,1,1,1,1},
    {2,2,2,2,2,2,2,2,2,2},
    {3,3,3,3,3,3,3,3,3,3},
    {4,4,4,4,4,4,4,4,4,4},
    {5,5,5,5,5,5,5,5,5,5},
    {6,6,6,6,6,6,6,6,6,6},
    {7,7,7,7,7,7,7,7,7,7},
    {8,8,8,8,8,8,8,8,8,8},
    {9,9,9,9,9,9,9,9,9,9},
    {10,10,10,10,10,10,10,10,10,10}
};

int main() {
    int p[2];
    pipe(p);

    for (int i = 0; i < N; i++) {
        int pid = fork();
        if (pid == 0) {
            // child computes row i
            int row[N];
            for (int j = 0; j < N; j++) {
                row[j] = 0;
                for (int k = 0; k < N; k++) {
                    row[j] += A[i][k] * B[k][j];
                }
            }
            // write row into pipe
            write(p[1], row, sizeof(row));
            close(p[1]);
            exit(0);
        }
    }

    // parent
    int C[N][N];
    for (int i = 0; i < N; i++) {
        read(p[0], C[i], sizeof(C[i]));
    }

    // wait for all children
    for (int i = 0; i < N; i++) {
        wait(0);
    }

    // print result
    printf("Result matrix C:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    close(p[0]);
    close(p[1]);
    exit(0);
}
