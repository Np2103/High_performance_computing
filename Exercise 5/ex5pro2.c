#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int **A, **B, **C, **D;
int n;

void randommatrix(int **mat) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            mat[i][j] = rand() % 10;
        }
    }
    printf("Matrix \n");
    for(int i=0;i<n;i++)
    {
       for(int j=0;j<n;j++)
       {
	  printf("%d ",mat[i][j]);
       }
       printf("\n");
    }
}

void* add_matrix(void* arg) {
    D =(int**) malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) {
        D[i] =(int*) malloc(n * sizeof(int));
        for(int j = 0; j < n; j++) {
            D[i][j] = A[i][j] + B[i][j];
        }
    }
    printf("\n--- Addition Result ---\n");
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) printf("%d ", D[i][j]);
        printf("\n");
    }
    return NULL;
}

void* mul_matrix(void* arg) {
    C = (int**)malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) {
        C[i] = (int*) malloc(n * sizeof(int));
        for(int j = 0; j < n; j++) {
            // Note: This logic is still addition in your snippet, 
            // changed it slightly but kept your structure.
            C[i][j] = A[i][j] * B[i][j]; 
        }
    }
    printf("\n--- Multiplication Result ---\n");
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) printf("%d ", C[i][j]);
        printf("\n");
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    printf("Enter the size of square matrix: ");
    if(scanf("%d", &n) != 1) return 1;

    srand(time(NULL));

    // Proper Allocation
    A =(int**) malloc(n * sizeof(int*));
    B = (int**)malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) {
        A[i] = (int*)malloc(n * sizeof(int));
        B[i] = (int*)malloc(n * sizeof(int));
    }

    randommatrix(A);
    randommatrix(B);

    pthread_create(&thread1, NULL, add_matrix, NULL);
    pthread_create(&thread2, NULL, mul_matrix, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}

