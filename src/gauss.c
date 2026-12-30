#include "gauss.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b)
{
    int n = mat->r;

    if (n <= 0 || mat->c != n || b->r != n || b->c != 1)
        return 1;

    for (int k = 0; k < n; k++) {

        /* Szukamy największego elementu w kolumnie k. */
        int p = k;

        for (int i = k + 1; i < n; i++) {
            double a = mat->data[i][k];
            double max = mat->data[p][k];

            if ((a < 0 ? -a : a) > (max < 0 ? -max : max))
                p = i;
        }

        /* Jeśli cała kolumna ma zera, układ jest osobliwy. */
        if (mat->data[p][k] == 0.0)
            return 1;

        /* Zamiana wierszy A i b. */
        if (p != k) {
            double *tmp = mat->data[p];
            mat->data[p] = mat->data[k];
            mat->data[k] = tmp;

            double t = b->data[p][0];
            b->data[p][0] = b->data[k][0];
            b->data[k][0] = t;
        }

        /* Zerujemy elementy poniżej przekątnej. */
        for (int i = k + 1; i < n; i++) {
            double m = mat->data[i][k] / mat->data[k][k];

            for (int j = k; j < n; j++) {
                mat->data[i][j] -= m * mat->data[k][j];
            }

            b->data[i][0] -= m * b->data[k][0];
        }
    }

    return 0;
}