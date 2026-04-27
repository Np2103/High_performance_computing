#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, k, j, m, n, p;
    printf("\n--------------------------------------");
    printf("\nEnter size of matrices: ");
    scanf("%d %d %d", &m, &n, &p);
    int **a = (int **)malloc(m * sizeof(int *));
    int **b = (int **)malloc(n * sizeof(int *));
    int **c = (int **)malloc(m * sizeof(int *)); 
    for (i = 0; i < m; i++) {
        a[i] = (int *)malloc(n * sizeof(int));
    }
    for (j = 0; j < n; j++) {
        b[j] = (int *)malloc(p * sizeof(int)); 
    }
    for (k = 0; k < m; k++) {
        c[k] = (int *)malloc(p * sizeof(int)); 
    }

    int ch;
    while (1) {
        printf("\nEnter the choice:");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter first matrix: ");
                for (i = 0; i < m; i++) {
                    for (j = 0; j < n; j++) {
                        scanf("%d", &a[i][j]);
                    }
                }
                printf("Enter second matrix: ");
                for (i = 0; i < n; i++) {
                    for (j = 0; j < p; j++) {
                        scanf("%d", &b[i][j]);
                    }
                }

                struct timespec start, end;
                clock_gettime(CLOCK_MONOTONIC, &start);
                for (i = 0; i < m; i++) {
                    for (j = 0; j < p; j++) {
                        c[i][j] = 0;
                        for (k = 0; k < n; k++) {
                            c[i][j] += a[i][k] * b[k][j];
                        }
                    }
                }
                clock_gettime(CLOCK_MONOTONIC, &end);
                double timetaken = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
                printf("Resultant matrix:\n");
                for (i = 0; i < m; i++) {
                    for (j = 0; j < p; j++) {
                        printf("%d ", c[i][j]);
                    }
                    printf("\n");
                }
                printf("\nTime taken: %f ms\n", timetaken);
                printf("\n-----------------------------------\n");
                break;

            case 2:
                for (i = 0; i < m; i++)
                    for (j = 0;j<n;j++)
                        a[i][j] = rand() % 5;
                for (i = 0; i < n; i++)
                    for (j = 0; j < p; j++)
                        b[i][j] = rand() % 5;
                if(m<=10 && n<=10 && p<=10){
		  printf("\nMatrix A: \n");
                  for (i = 0; i < m; i++) {
		     for (j = 0; j < n; j++) {
		          printf("%d ", b[i][j]);
		     }
		     printf("\n");
	          }
		  printf("\nMatrix B: \n");
	          for (i = 0; i < n; i++) {
		    for (j = 0; j < p; j++) {
		        printf("%d ", b[i][j]);
	            }
	            printf("\n");
	         }
                 }
                clock_gettime(CLOCK_MONOTONIC, &start);
                for (i = 0; i < m; i++) {
                    for (j = 0; j < p; j++) {
                        c[i][j] = 0;
                        for (k = 0; k < n; k++) {
                            c[i][j] += a[i][k] * b[k][j]; 
                        }
                    }
                } 
		if(m <= 10 && p <=10){
                 printf("\nResultant matrix: \n");
	         for (i = 0; i < m; i++) {
		      for (j = 0; j < p; j++) {
			 printf("%d ", c[i][j]);
		      }
		      printf("\n");
	         }
		}
                clock_gettime(CLOCK_MONOTONIC, &end);
                double time = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
                printf("\nTime taken: %f ms\n\n", time);
                break;

            case 3:
                printf("Exiting...\n");
                
                for (i = 0; i < m; i++) free(a[i]);
                for (i = 0; i < n; i++) free(b[i]);
                for (i = 0; i < m; i++) free(c[i]);
                free(a);
                free(b);
                free(c);
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
}
