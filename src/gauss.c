#include "gauss.h"
#include <math.h>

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

        /* Wariant 2: wybór elementu głównego przez fabs(). */
        int najlepszy = k;

        for (int i = k + 1; i < n; i++) {
            if (fabs(mat->data[i][k]) >
                fabs(mat->data[najlepszy][k])) {
                najlepszy = i;
            }
        }

        if (fabs(mat->data[najlepszy][k]) < 1e-12)
            return 1;

        /* Zamiana wierszy macierzy A. */
        if (najlepszy != k) {
            for (int j = 0; j < n; j++) {
                double tmp = mat->data[k][j];
                mat->data[k][j] = mat->data[najlepszy][j];
                mat->data[najlepszy][j] = tmp;
            }

            /* Zamiana odpowiednich wartości wektora b. */
            double tmp = b->data[k][0];
            b->data[k][0] = b->data[najlepszy][0];
            b->data[najlepszy][0] = tmp;
        }

        /* Eliminacja elementów poniżej przekątnej. */
        for (int i = k + 1; i < n; i++) {
            double mnoznik =
                mat->data[i][k] / mat->data[k][k];

            for (int j = k; j < n; j++) {
                mat->data[i][j] -=
                    mnoznik * mat->data[k][j];
            }

            b->data[i][0] -=
                mnoznik * b->data[k][0];
        }
    }

    return 0;
}