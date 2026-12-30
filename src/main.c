
#include "gauss.h"
#include "backsubst.h"
#include "mat_io.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Uzycie: %s plik_A plik_b\n", argv[0]);
        return EXIT_FAILURE;
    }

    Matrix *A = readFromFile(argv[1]);
    if (A == NULL) {
        fprintf(stderr, "Blad odczytu macierzy A.\n");
        return EXIT_FAILURE;
    }

    Matrix *b = readFromFile(argv[2]);
    if (b == NULL) {
        fprintf(stderr, "Blad odczytu wektora b.\n");
        freeMatrix(A);
        return EXIT_FAILURE;
    }

    printToScreen(A);
    printToScreen(b);

    int res = eliminate(A, b);

    if (res != 0) {
        fprintf(stderr, "Blad eliminacji Gaussa.\n");
        freeMatrix(A);
        freeMatrix(b);
        return EXIT_FAILURE;
    }

    Matrix *x = createMatrix(b->r, 1);

    if (x == NULL) {
        fprintf(stderr, "Nie mozna utworzyc wektora wynikowego x.\n");
        freeMatrix(A);
        freeMatrix(b);
        return EXIT_FAILURE;
    }

    res = backsubst(x, A, b);

    if (res != 0) {
        fprintf(stderr, "Blad podstawienia wstecznego.\n");
        freeMatrix(x);
        freeMatrix(A);
        freeMatrix(b);
        return EXIT_FAILURE;
    }

    printToScreen(x);

    freeMatrix(x);
    freeMatrix(A);
    freeMatrix(b);

    return EXIT_SUCCESS;
}
