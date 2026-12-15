
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 100
#define MAX_PALABRAS 1000

typedef char t_palabra[MAX_CHAR];
typedef char* t_palabra_dinamica;
typedef t_palabra_dinamica* t_texto_dinamico;

// INPUT

void limpiar_buffer(void) {
    int caracter;

    while ((caracter = getchar()) != '\n' && caracter != EOF);
}

int ingresar_num(const char mensaje[], int *num) {
    printf("%s", mensaje);

    if (scanf("%d", num) != 1) {
        limpiar_buffer();
        return 0;
    }

    limpiar_buffer();

    return 1;
}

int ingresar_string(const char mensaje[], t_palabra palabra) {
    size_t longitud;

    printf("%s", mensaje);

    if (fgets(palabra, MAX_CHAR, stdin) == NULL)
        return 0;

    longitud = strlen(palabra);

    if (longitud > 0 && palabra[longitud - 1] == '\n') {
        palabra[longitud - 1] = '\0';
    } else {
        limpiar_buffer();
    }

    return 1;
}

t_palabra_dinamica ingresar_palabra_dinamica(void) {
    t_palabra aux_palabra;
    t_palabra_dinamica palabra;

    if (!ingresar_string("- Ingrese palabra: ", aux_palabra))
        return NULL;

    palabra = malloc(strlen(aux_palabra) + 1);

    if (palabra == NULL)
        return NULL;

    strcpy(palabra, aux_palabra);

    return palabra;
}

// MEMORY

t_texto_dinamico ingresar_texto_dinamico(int cantidad_palabras) {
    int i;

    t_texto_dinamico texto = calloc(
        cantidad_palabras,
        sizeof(t_palabra_dinamica)
    );

    if (texto == NULL)
        return NULL;

    for (i = 0; i < cantidad_palabras; i++) {
        texto[i] = ingresar_palabra_dinamica();

        if (texto[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(texto[j]);

            free(texto);
            return NULL;
        }
    }

    return texto;
}

void liberar_texto_dinamico(
    t_texto_dinamico texto,
    int cantidad_palabras
) {
    if (texto == NULL)
        return;

    for (int i = 0; i < cantidad_palabras; i++)
        free(texto[i]);

    free(texto);
}

// OUTPUT

void mostrar_texto(
    const t_texto_dinamico texto,
    int cantidad_palabras
) {
    if (texto == NULL)
        return;

    printf("\n*** TEXTO INGRESADO ***\n");

    for (int i = 0; i < cantidad_palabras; i++) {
        printf(
            "- Palabra %d: '%s' | Direccion: %p\n",
            i + 1,
            texto[i],
            (void*)texto[i]
        );
    }
}

// MAIN

int main(void) {
    int cantidad_palabras = 0;
    t_texto_dinamico texto = NULL;

    if (!ingresar_num(
        "[+] Ingresar cantidad de palabras: ",
        &cantidad_palabras
    )) {
        printf("[!] Debe ingresar un numero valido.\n");
        return EXIT_FAILURE;
    }

    if (cantidad_palabras <= 0 ||
        cantidad_palabras > MAX_PALABRAS) {
        printf("[!] Cantidad fuera del rango permitido.\n");
        return EXIT_FAILURE;
    }

    texto = ingresar_texto_dinamico(cantidad_palabras);

    if (texto == NULL) {
        printf("[!] No se pudo crear el texto.\n");
        return EXIT_FAILURE;
    }

    mostrar_texto(texto, cantidad_palabras);

    liberar_texto_dinamico(texto, cantidad_palabras);

    return EXIT_SUCCESS;
}
