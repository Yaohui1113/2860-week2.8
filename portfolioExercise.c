// Starting code for the portfolio exercise. Some required routines are included in a separate
// file (ending '_extra.h'); this file should not be altered, as it will be replaced with a different
// version for assessment.
//
// Compile as normal, e.g.,
//
// > gcc -o portfolioExercise portfolioExercise.c
//
// and launch with the problem size N and number of threads p as command line arguments, e.g.,
//
// > ./portfolioExercise 12 4

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#include "portfolioExercise_extra.h"

typedef struct {
    int start;
    int end;
    int N;
    float **M;
    float *u;
    float *v;
    float partialDotProduct;
} threadArgs_t;

void* matrixVectorMultiplyPerThread(void *arguments)
{
    threadArgs_t *args = (threadArgs_t*) arguments;

    for (int row = args->start; row < args->end; row++)
    {
        float sum = 0.0f;

        for (int col = 0; col < args->N; col++)
            sum += args->M[row][col] * args->u[col];

        args->v[row] = sum;
    }

    return NULL;
}

void* dotProductPerThread(void *arguments)
{
    threadArgs_t *args = (threadArgs_t*) arguments;
    float localSum = 0.0f;

    for (int i = args->start; i < args->end; i++)
        localSum += args->v[i] * args->v[i];

    args->partialDotProduct = localSum;

    return NULL;
}

int main(int argc, char **argv)
{
    int N, nThreads;
    if (parseCmdLineArgs(argc, argv, &N, &nThreads) == -1)
        return EXIT_FAILURE;

    float **M, *u, *v;
    if (initialiseMatrixAndVector(N, &M, &u, &v) == -1)
        return EXIT_FAILURE;

    if (N <= 12)
        displayProblem(N, M, u, v);

    struct timespec startTime, endTime;
    clock_gettime(CLOCK_REALTIME, &startTime);

    float dotProduct = 0.0f;

    pthread_t *threadIds = malloc(nThreads * sizeof(pthread_t));
    threadArgs_t *threadArgs = malloc(nThreads * sizeof(threadArgs_t));

    if (threadIds == NULL || threadArgs == NULL)
    {
        printf("ERROR: Could not allocate memory for thread data.\n");
        free(threadIds);
        free(threadArgs);
        freeMatrixAndVector(N, M, u, v);
        return EXIT_FAILURE;
    }

    int elementsPerThread = N / nThreads;

    for (int p = 0; p < nThreads; p++)
    {
        threadArgs[p].start = p * elementsPerThread;
        threadArgs[p].end = (p + 1) * elementsPerThread;
        threadArgs[p].N = N;
        threadArgs[p].M = M;
        threadArgs[p].u = u;
        threadArgs[p].v = v;
        threadArgs[p].partialDotProduct = 0.0f;

        if (pthread_create(&threadIds[p], NULL, matrixVectorMultiplyPerThread, &threadArgs[p]) != 0)
        {
            printf("ERROR: Could not create thread %d for matrix-vector multiplication.\n", p);
            free(threadIds);
            free(threadArgs);
            freeMatrixAndVector(N, M, u, v);
            return EXIT_FAILURE;
        }
    }

    for (int p = 0; p < nThreads; p++)
        pthread_join(threadIds[p], NULL);

    // if (N <= 12) displayProblem(N, M, u, v);

    for (int p = 0; p < nThreads; p++)
    {
        if (pthread_create(&threadIds[p], NULL, dotProductPerThread, &threadArgs[p]) != 0)
        {
            printf("ERROR: Could not create thread %d for dot product.\n", p);
            free(threadIds);
            free(threadArgs);
            freeMatrixAndVector(N, M, u, v);
            return EXIT_FAILURE;
        }
    }

    for (int p = 0; p < nThreads; p++)
        pthread_join(threadIds[p], NULL);

    for (int p = 0; p < nThreads; p++)
        dotProduct += threadArgs[p].partialDotProduct;

    printf("Result of parallel calculation: %f\n", dotProduct);

    clock_gettime(CLOCK_REALTIME, &endTime);
    double seconds = (double)(endTime.tv_sec + 1e-9 * endTime.tv_nsec
                            - startTime.tv_sec - 1e-9 * startTime.tv_nsec);
    printf("Time for parallel calculations: %g secs.\n", seconds);

    for (int row = 0; row < N; row++)
    {
        v[row] = 0.0f;

        for (int col = 0; col < N; col++)
            v[row] += M[row][col] * u[col];
    }

    float dotProduct_serial = 0.0f;
    for (int i = 0; i < N; i++)
        dotProduct_serial += v[i] * v[i];

    printf("Result of the serial calculation: %f\n", dotProduct_serial);

    free(threadIds);
    free(threadArgs);
    freeMatrixAndVector(N, M, u, v);

    return EXIT_SUCCESS;
}
