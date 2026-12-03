/*
2) Escribir un programa el cual reserve memoria dinámica para almacenar una
cierta cantidad de números enteros (n * int), este valor n debe ser ingresado por
el usuario. Luego solicitarle que ingresé n valores enteros ingresados de a uno y
almacenarlos en la memoria previamente reservada. Mostrar luego todos los
valores ingresados. Liberar la memoria reservada al finalizar el programa.
*/


#include <stdio.h>
#include <stdlib.h>

// Input usuario
void ingresar_numero(char msg[], int *num){
    printf("%s", msg);
    scanf("%d", num);
}

void cargar_numeros(int enteros[], int n){
    int i;
    for (i = 0; i < n; i++)
        ingresar_numero("- Nº%d: ", &enteros[i]);
}

// Salida por pantalla
void mostrar_numeros(int enteros[], int n){
    int i;
    for (i = 0; i < n; i++){
        printf("- Nº%d: %d\n", i, enteros[i]);
    }
}


int main(){
    int *enteros = NULL;
    int n;

    ingresar_numero("Ingrese cantidad N de números a cargar: ", &n);
    enteros = malloc(n * sizeof(int));

    if (enteros == NULL){
        printf("No se pudo guardar memoria dinámica [!]\n");
    } else {
        printf("\n****Ingrese los números a cargar****\n");
        cargar_numeros(enteros, n);

        printf("\n****Los números cargados son****\n");
        mostrar_numeros(enteros, n);
    }

    free(enteros);

    return 0;
}