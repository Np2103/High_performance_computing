#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

void multiply_matrices(int m, int n, int p, int *data, double *max) {
    int r, c, k;
    for (r = 0; r < m; r++) {
        int pid = fork();
        if (pid == 0) {
	    struct timespec start,end;
            clock_gettime(CLOCK_MONOTONIC,&start);
            for (c = 0; c < p; c++) {
                int sum = 0;
                for (k = 0; k < n; k++) {
                    sum += data[r * n + k] * data[m * n + k * p + c];
                }
                data[m * n + n * p + r * p + c] = sum;
            }
            clock_gettime(CLOCK_MONOTONIC,&end);
            double time = (end.tv_sec - start.tv_sec)*1000.0+(end.tv_nsec - start.tv_nsec) / 1e6;
            max[r] = time;
            exit(0);
        }
    }
    for (int i = 0; i < m; i++) {
        wait(NULL);
    }
}

int main() {
    int *data, sid, sid2;
    double *max;
    int m, n, p;
    int size;

    printf("\nEnter value of m, n, p: ");
    scanf("%d %d %d", &m, &n, &p);
    size = (m * n) + (n * p) + (m * p);

    sid = shmget(2080, size * sizeof(int), IPC_CREAT | 0777);
    sid2 = shmget(3080, m * sizeof(double), IPC_CREAT | 0777);
    data = (int *)shmat(sid, 0, 0);
    max = (double *)shmat(sid2, 0, 0);

    int choice;
    printf("Choose input method:\n1. Manual Input\n2. Random Generation\n");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("\nEnter matrix A:\n");
        for (int i = 0; i < m * n; i++)
            scanf("%d", &data[i]);

        printf("\nEnter matrix B:\n");
        for (int i = 0; i < n * p; i++)
            scanf("%d", &data[m * n + i]);
    } else if (choice == 2) {
        for (int i = 0; i < m * n; i++)
            data[i] = rand() % 5;

        for (int i = 0; i < n * p; i++)
            data[m * n + i] = rand() % 5;
    } else {
        printf("Invalid choice!\n");
        return 1;
    }

    multiply_matrices(m, n, p, data, max);

    double max_time = max[0];
    for (int i = 1; i < m; i++) {
        if (max_time < max[i])
            max_time = max[i];
    }
    if(m<=10 && p<=10 && n<=10){
       printf("\n matrix a: \n");
       for (int i = 0; i < m * n; i++) {
         printf("%d ", data[i]);
         if ((i + 1) % n == 0)
            printf("\n");
       }
       printf("\n matrix b: \n");
         for (int i = 0; i < n * p; i++) {
         printf("%d ", data[m * n + i]);
         if ((i + 1) % p == 0)
            printf("\n");
       }

      
       printf("\nResult matrix:\n");
       for (int i = 0; i < m * p; i++) {
         printf("%d ", data[m * n + n * p + i]);
         if ((i + 1) % p == 0)
            printf("\n");
       }
}

    printf("\nTime taken: %f ms\n\n", max_time);

    shmdt(data);
    shmdt(max);
    shmctl(sid, IPC_RMID, 0);
    shmctl(sid2, IPC_RMID, 0);

    return 0;
}
