#include <stdio.h>

int main(void) {
    double a, b, result;
    char op;

    printf("Enter an expression : ");
    if (scanf("%lf %c %lf", &a, &op, &b) != 3) {
        printf("Invalid input.\n");
        return 1;
    }

    switch (op) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            if (b == 0) {
                printf("Error: Division by zero.\n");
                return 1;
            }
            result = a / b;
            break;
        default:
            printf("Invalid operator...\n");
            return 1;
    }

    printf("Result: %.2f\n", result);
    return 0;
}
