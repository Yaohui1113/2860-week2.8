Portfolio Exercise Timing Results

Problem size: N = 10000

1 thread
Run 1: REPLACE_WITH_TIME
Run 2: REPLACE_WITH_TIME
Run 3: REPLACE_WITH_TIME
Average: REPLACE_WITH_AVERAGE

2 threads
Run 1: REPLACE_WITH_TIME
Run 2: REPLACE_WITH_TIME
Run 3: REPLACE_WITH_TIME
Average: REPLACE_WITH_AVERAGE

4 threads
Run 1: REPLACE_WITH_TIME
Run 2: REPLACE_WITH_TIME
Run 3: REPLACE_WITH_TIME
Average: REPLACE_WITH_AVERAGE

Speed-up for 2 threads: REPLACE_WITH_1_THREAD_AVERAGE / REPLACE_WITH_2_THREAD_AVERAGE = REPLACE_WITH_SPEEDUP
Speed-up for 4 threads: REPLACE_WITH_1_THREAD_AVERAGE / REPLACE_WITH_4_THREAD_AVERAGE = REPLACE_WITH_SPEEDUP

The matrix-vector multiplication was parallelised by dividing the matrix
rows equally between the threads. Each thread calculates separate elements
of the output vector v, so no mutex is required for this step.

The dot product was parallelised by giving each thread a separate partial
sum. After all worker threads completed, the partial sums were combined by
the main thread to obtain the final dot product.
