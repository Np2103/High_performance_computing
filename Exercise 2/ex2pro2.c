#include <stdio.h>
#include <string.h>
#include <mpi.h>
#include <ctype.h>
int main(int argc, char** argv) {
    char str[100];
    char in_str[100];
    int comm_size, my_rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank); 
    MPI_Status status;
    if (my_rank == 1) {
        strcpy(str, "hello");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 1, MPI_COMM_WORLD);
    } else if (my_rank == 2) {
        strcpy(str, "malayalam");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 2, MPI_COMM_WORLD);
    } else if (my_rank == 3) {
        strcpy(str, "island");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 1, MPI_COMM_WORLD);
    } else if (my_rank == 4) {
        strcpy(str, "level");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 2, MPI_COMM_WORLD);
    } else if (my_rank == 5) {
        strcpy(str, "moms");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 1, MPI_COMM_WORLD);
    } else if (my_rank == 6) {
        strcpy(str, "mmom");
        MPI_Send(str, strlen(str) + 1, MPI_CHAR, 0, 2, MPI_COMM_WORLD);
    } 
    else if (my_rank == 0) {
        printf("Master process %d starting...\n", my_rank);
        for (int i = 1; i < comm_size; i++) {
            MPI_Recv(str, 100, MPI_CHAR, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
            
            if (status.MPI_TAG == 1) { 
                for (int j = 0; str[j] != '\0'; j++) {
                    str[j] = toupper(str[j]);
                }
                printf("Result: %s from process %d\n", str, status.MPI_SOURCE);
            } 
            else if (status.MPI_TAG == 2) { 
                int len = strlen(str);
                for (int j = 0; j < len; j++) {
                    in_str[len - 1 - j] = str[j]; 
                }
                in_str[len] = '\0'; 
                
                if (strcmp(str, in_str) == 0)
                    printf("Result: %s is a Palindrome from process %d\n", str, status.MPI_SOURCE);
                else
                    printf("Result: %s is NOT a palindrome from process %d\n", str, status.MPI_SOURCE);
            }
        }
    }

    MPI_Finalize();
}

