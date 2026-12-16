#include <stdio.h>
#include <math.h>

// Власна функція для розрахунку вихідної функції
double f(double x) {
    return pow(x, 4) - 5 * pow(x, 3) - 0.25 * pow(x, 2) + 2;
}

// Власна функція для розрахунку похідної f'(x)
double df(double x) {
    return 4 * pow(x, 3) - 15 * pow(x, 2) - 0.5 * x;
}

//  Власна функція для виведення таблиці
void print_table(double X1, double delta, unsigned int N, int mode) {
    printf("************************************\n");
    if (mode == 1) {
        printf("*    N     *     X      *   F(X)   *\n");
    } else {
        printf("*    N     *     X      *  F'(X)   *\n");
    }
    printf("************************************\n");
    printf("+----------+------------+----------+\n");

    double x = X1;
    for (unsigned int i = 1; i <= N; i++) {
        double val = (mode == 1) ? f(x) : df(x);
        printf("|%10u|%12.2lf|%10.2lf|\n", i, x, val);
        printf("+----------+------------+----------+\n");
        x += delta;
    }
}

int main() {
    int variant;
    double X1, X2, delta;
    unsigned int N;

    // Вибір варіанта та валідація
    do {
        printf("Oberit variant vvedennya (1 abo 2): ");
        scanf("%d", &variant);
        if (variant != 1 && variant != 2) {
            printf("Pomylka! Vvedit 1 abo 2.\n");
        }
    } while (variant != 1 && variant != 2);

    // Введення X1, X2 та перевірка, щоб X2 > X1
    do {
        printf("Vvedit pochatkove znachennya X1: ");
        scanf("%lf", &X1);
        printf("Vvedit kintseve znachennya X2 (X2 > X1): ");
        scanf("%lf", &X2);
        if (X2 <= X1) {
            printf("Pomylka! X2 maye buty bilshym za X1.\n");
        }
    } while (X2 <= X1);

    // Варіант 1.1 або 1.2 + валідація
    if (variant == 1) {
        do {
            printf("Vvedit kilkist tochok N (N >= 2): ");
            scanf("%u", &N);
            if (N < 2) printf("Pomylka! N maye buty >= 2.\n");
        } while (N < 2);
        delta = (X2 - X1) / (N - 1);
    } else {
        do {
            printf("Vvedit krok delta (delta > 0): ");
            scanf("%lf", &delta);
            if (delta <= 0) printf("Pomylka! Krok maye buty > 0.\n");
        } while (delta <= 0);
        N = (unsigned int)((X2 - X1) / delta) + 1;
    }

    // Виведення введених початкових даних перед таблицями
    printf("\nPochatkovi dani: X1 = %.2lf, X2 = %.2lf, delta = %.2lf, N = %u\n\n", X1, X2, delta, N);

    // Виведення таблиці значень основної функції
    printf("Tablytsya znachen funktsiyi f(x):\n");
    print_table(X1, delta, N, 1);

    // Виведення таблиці значень похідної функції
    printf("\nTablytsya znachen pokhidnoyi f'(x):\n");
    print_table(X1, delta, N, 2);

    // Визначення проміжків ізоляції коренів [alpha, beta]
    printf("\nPromizhky izolyatsiyi koreniv [alpha, beta]:\n");
    double x = X1;
    unsigned int i = 1;
    int found = 0;

    while (i < N) {
        double next_x = x + delta;
        if (f(x) * f(next_x) <= 0) {
            printf("[%.2lf ; %.2lf]\n", x, next_x);
            found = 1;
        }
        x = next_x;
        i++;
    }

    if (!found) {
        printf("Na zadanomu vidrizku koreniv ne znaydeno.\n");
    }

    return 0;
}
