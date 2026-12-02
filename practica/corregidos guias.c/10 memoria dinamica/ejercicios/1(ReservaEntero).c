/*
Escribir un programa el cual reserve memoria dinámica para almacenar un
número entero (int), le solicite al usuario el ingreso de un número y se asigna
dicho valor en la memoria reservada, luego mostrar dicho valor por pantalla
Liberar la memoria reservada al finalizar el programa.
*/

#include <stdio.h>
#include <stdlib.h>

void ingresar_numero(char msg[], int *num){
    printf("%s", msg);
    scanf("%d", num);
}

int main(){
    int *num = NULL;
    
    num = malloc(sizeof(int));

    if (num == NULL){
        printf("No se pudo guardar espacio !!\n");
    } else {
        ingresar_numero("Ingrese número N: ", num);
        printf("- Su número es: '%d' y se guardó en %p\n", *num, num);
    }

    free(num);

    return 0;
}