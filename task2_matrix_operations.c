#include <stdio.h>

#define MAX_SIZE 10

void readMatrix(int rows, int cols, int matrix[MAX_SIZE][MAX_SIZE], const char *name) {
    printf("Enter elements of %s (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s[%d][%d]: ", name, i + 1, j + 1);
            if (scanf("%d", &matrix[i][j]) != 1) {
                printf("Invalid input.\n");
                return;
            }
        }
    }
}

void printMatrix(int rows, int cols, const int matrix[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int rows, int cols,
                 const int a[MAX_SIZE][MAX_SIZE],
                 const int b[MAX_SIZE][MAX_SIZE],
                 int result[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiplyMatrices(int rowsA, int colsA, int colsB,
                      const int a[MAX_SIZE][MAX_SIZE],
                      const int b[MAX_SIZE][MAX_SIZE],
                      int result[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0;
            for (int k = 0; k < colsA; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transposeMatrix(int rows, int cols,
                     const int matrix[MAX_SIZE][MAX_SIZE],
                     int result[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main(void) {
    int a[MAX_SIZE][MAX_SIZE] = {{0}};
    int b[MAX_SIZE][MAX_SIZE] = {{0}};
    int result[MAX_SIZE][MAX_SIZE] = {{0}};
    int rowsA, colsA, rowsB, colsB;
    int choice;

    printf("Matrix Operations\n");
    printf("1. Addition\n2. Multiplication\n3. Transpose\n");
    printf("Choose an operation: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return 1;
    }

    if (choice == 1) {
        printf("Enter rows and columns for both matrices (1-%d): ", MAX_SIZE);
        if (scanf("%d %d", &rowsA, &colsA) != 2 ||
            rowsA < 1 || rowsA > MAX_SIZE || colsA < 1 || colsA > MAX_SIZE) {
            printf("Invalid dimensions.\n");
            return 1;
        }
        rowsB = rowsA;
        colsB = colsA;
        readMatrix(rowsA, colsA, a, "A");
        readMatrix(rowsB, colsB, b, "B");
        addMatrices(rowsA, colsA, a, b, result);
        printf("Sum:\n");
        printMatrix(rowsA, colsA, result);
    } else if (choice == 2) {
        printf("Enter rows and columns for matrix A (1-%d): ", MAX_SIZE);
        if (scanf("%d %d", &rowsA, &colsA) != 2 ||
            rowsA < 1 || rowsA > MAX_SIZE || colsA < 1 || colsA > MAX_SIZE) {
            printf("Invalid dimensions.\n");
            return 1;
        }
        printf("Enter rows and columns for matrix B (1-%d): ", MAX_SIZE);
        if (scanf("%d %d", &rowsB, &colsB) != 2 ||
            rowsB < 1 || rowsB > MAX_SIZE || colsB < 1 || colsB > MAX_SIZE) {
            printf("Invalid dimensions.\n");
            return 1;
        }
        if (colsA != rowsB) {
            printf("Cannot multiply: columns of A must equal rows of B.\n");
            return 1;
        }
        readMatrix(rowsA, colsA, a, "A");
        readMatrix(rowsB, colsB, b, "B");
        multiplyMatrices(rowsA, colsA, colsB, a, b, result);
        printf("Product:\n");
        printMatrix(rowsA, colsB, result);
    } else {
        printf("Enter rows and columns for the matrix (1-%d): ", MAX_SIZE);
        if (scanf("%d %d", &rowsA, &colsA) != 2 ||
            rowsA < 1 || rowsA > MAX_SIZE || colsA < 1 || colsA > MAX_SIZE) {
            printf("Invalid dimensions.\n");
            return 1;
        }
        readMatrix(rowsA, colsA, a, "A");
        transposeMatrix(rowsA, colsA, a, result);
        printf("Transpose:\n");
        printMatrix(colsA, rowsA, result);
    }

    return 0;
}
