/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int ii, jj, i, j;
    int t0, t1, t2, t3, t4, t5, t6, t7;

    if (M == 32 && N == 32) {
        for (ii = 0; ii < 32; ii += 8) {
            for (jj = 0; jj < 32; jj += 8) {
                for (i = ii; i < ii + 8; i++) {
                    t0 = A[i][jj];
                    t1 = A[i][jj + 1];
                    t2 = A[i][jj + 2];
                    t3 = A[i][jj + 3];
                    t4 = A[i][jj + 4];
                    t5 = A[i][jj + 5];
                    t6 = A[i][jj + 6];
                    t7 = A[i][jj + 7];
                    B[jj][i] = t0;
                    B[jj + 1][i] = t1;
                    B[jj + 2][i] = t2;
                    B[jj + 3][i] = t3;
                    B[jj + 4][i] = t4;
                    B[jj + 5][i] = t5;
                    B[jj + 6][i] = t6;
                    B[jj + 7][i] = t7;
                }
            }
        }
    } else if (M == 64 && N == 64) {
        for (ii = 0; ii < 64; ii += 8) {
            for (jj = 0; jj < 64; jj += 8) {
                /* Phase 1: upper 4x8 of A -> upper 4x4 of B_block + buffered upper-right 4x4 */
                for (i = ii; i < ii + 4; i++) {
                    t0 = A[i][jj];
                    t1 = A[i][jj + 1];
                    t2 = A[i][jj + 2];
                    t3 = A[i][jj + 3];
                    t4 = A[i][jj + 4];
                    t5 = A[i][jj + 5];
                    t6 = A[i][jj + 6];
                    t7 = A[i][jj + 7];
                    B[jj][i] = t0;
                    B[jj + 1][i] = t1;
                    B[jj + 2][i] = t2;
                    B[jj + 3][i] = t3;
                    B[jj][i + 4] = t4;
                    B[jj + 1][i + 4] = t5;
                    B[jj + 2][i + 4] = t6;
                    B[jj + 3][i + 4] = t7;
                }
                /* Phase 2: move buffered data to B's lower-left while filling B's upper-right from A's lower-left */
                for (j = jj; j < jj + 4; j++) {
                    t0 = A[ii + 4][j];
                    t1 = A[ii + 5][j];
                    t2 = A[ii + 6][j];
                    t3 = A[ii + 7][j];
                    t4 = B[j][ii + 4];
                    t5 = B[j][ii + 5];
                    t6 = B[j][ii + 6];
                    t7 = B[j][ii + 7];
                    B[j][ii + 4] = t0;
                    B[j][ii + 5] = t1;
                    B[j][ii + 6] = t2;
                    B[j][ii + 7] = t3;
                    B[j + 4][ii] = t4;
                    B[j + 4][ii + 1] = t5;
                    B[j + 4][ii + 2] = t6;
                    B[j + 4][ii + 3] = t7;
                }
                /* Phase 3: lower-right 4x4 of A -> lower-right 4x4 of B */
                for (i = ii + 4; i < ii + 8; i++) {
                    t0 = A[i][jj + 4];
                    t1 = A[i][jj + 5];
                    t2 = A[i][jj + 6];
                    t3 = A[i][jj + 7];
                    B[jj + 4][i] = t0;
                    B[jj + 5][i] = t1;
                    B[jj + 6][i] = t2;
                    B[jj + 7][i] = t3;
                }
            }
        }
    } else {
        for (jj = 0; jj + 8 <= M; jj += 8) {
            for (i = 0; i < N; i++) {
                t0 = A[i][jj];
                t1 = A[i][jj + 1];
                t2 = A[i][jj + 2];
                t3 = A[i][jj + 3];
                t4 = A[i][jj + 4];
                t5 = A[i][jj + 5];
                t6 = A[i][jj + 6];
                t7 = A[i][jj + 7];
                B[jj][i] = t0;
                B[jj + 1][i] = t1;
                B[jj + 2][i] = t2;
                B[jj + 3][i] = t3;
                B[jj + 4][i] = t4;
                B[jj + 5][i] = t5;
                B[jj + 6][i] = t6;
                B[jj + 7][i] = t7;
            }
        }
        for (i = 0; i < N; i++) {
            for (j = (M / 8) * 8; j < M; j++) {
                t0 = A[i][j];
                B[j][i] = t0;
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

