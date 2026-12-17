
#include <stdio.h>
#include <stddef.h>

#define MAX_FISICO 20

typedef int t_vec[MAX_FISICO];

typedef struct {
    int positivos;
    int negativos;
    int ceros;
} t_clasificacion;

int clasificar_numeros(const t_vec arreglo, int ml,
                       t_clasificacion *resultado) {

    size_t i;

    if (arreglo == NULL || resultado == NULL ||
        ml < 0 || ml > MAX_FISICO) {
        return 0;
    }

    resultado->positivos = 0;
    resultado->negativos = 0;
    resultado->ceros = 0;

    for (i = 0; i < (size_t) ml; i++) {

        if (arreglo[i] > 0) {
            resultado->positivos++;
        } else if (arreglo[i] < 0) {
            resultado->negativos++;
        } else {
            resultado->ceros++;
        }
    }

    return 1;
}

int main(void) {

    t_vec numeros = {10, -5, 0, 8, -2, 0, 15};
    t_clasificacion resultado;

    if (clasificar_numeros(numeros, 7, &resultado)) {

        printf("Positivos: %d\n", resultado.positivos);
        printf("Negativos: %d\n", resultado.negativos);
        printf("Ceros: %d\n", resultado.ceros);

    } else {
        printf("Error al clasificar los numeros.\n");
    }

    return 0;
}
