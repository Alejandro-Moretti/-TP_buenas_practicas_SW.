#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIBROS 20
#define MAX_TITULO 100
#define MAX_AUTOR 50

typedef struct {
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int anioPublicacion;
} Libro;

/*
 * Carga varios libros iniciales.
 */
void cargarLibros(Libro libros[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {

        printf("\nIngrese el título del libro: ");
        scanf("%s", libros[i].titulo);

        printf("Ingrese el autor del libro: ");
        scanf("%s", libros[i].autor);

        printf("Ingrese el año de publicación: ");
        scanf("%d", &libros[i].anioPublicacion);
    }
}

/*
 * Imprime todos los libros de la colección.
 */
void imprimirLibros(const Libro libros[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        printf("\nTítulo: %s\n", libros[i].titulo);
        printf("Autor: %s\n", libros[i].autor);
        printf("Año de publicación: %d\n", libros[i].anioPublicacion);
    }
}

/*
 * Carga un libro nuevo si hay espacio disponible.
 */
void cargarLibroNuevo(Libro libros[], int *cantidad) {

    if (*cantidad >= MAX_LIBROS) {
        printf("\nNo se pueden cargar más libros.\n");
        return;
    }

    int index = *cantidad;

    printf("\nIngrese el título del libro: ");
    scanf("%s", libros[index].titulo);

    printf("Ingrese el autor del libro: ");
    scanf("%s", libros[index].autor);

    printf("Ingrese el año de publicación: ");
    scanf("%d", &libros[index].anioPublicacion);

    (*cantidad)++;
}

/*
 * Busca libros por año.
 */
void buscarPorAnio(const Libro libros[], int cantidad) {

    int anio;
    printf("Ingrese el año a buscar: ");
    scanf("%d", &anio);

    for (int i = 0; i < cantidad; i++) {
        if (libros[i].anioPublicacion == anio) {
            printf("\nTítulo: %s\nAutor: %s\nAño: %d\n",
                   libros[i].titulo,
                   libros[i].autor,
                   libros[i].anioPublicacion);
        }
    }
}

/*
 * Busca libros por título.
 */
void buscarPorTitulo(const Libro libros[], int cantidad) {

    char tituloBuscado[MAX_TITULO];

    printf("Ingrese el título a buscar: ");
    scanf("%s", tituloBuscado);

    for (int i = 0; i < cantidad; i++) {
        if (strcmp(libros[i].titulo, tituloBuscado) == 0) {
            printf("\nTítulo: %s\nAutor: %s\nAño: %d\n",
                   libros[i].titulo,
                   libros[i].autor,
                   libros[i].anioPublicacion);
        }
    }
}

/*
 * Busca libros por autor.
 */
void buscarPorAutor(const Libro libros[], int cantidad) {

    char autorBuscado[MAX_AUTOR];

    printf("Ingrese el autor a buscar: ");
    scanf("%s", autorBuscado);

    for (int i = 0; i < cantidad; i++) {
        if (strcmp(libros[i].autor, autorBuscado) == 0) {
            printf("\nTítulo: %s\nAutor: %s\nAño: %d\n",
                   libros[i].titulo,
                   libros[i].autor,
                   libros[i].anioPublicacion);
        }
    }
}

/*
 * Guarda todos los libros en un archivo de texto.
 */
void guardarLibrosEnArchivo(const Libro libros[], int cantidad) {

    FILE *archivo = fopen("Libros.txt", "w");

    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        fprintf(archivo, "Título: %s\n", libros[i].titulo);
        fprintf(archivo, "Autor: %s\n", libros[i].autor);
        fprintf(archivo, "Año: %d\n\n", libros[i].anioPublicacion);
    }

    fclose(archivo);
    printf("\nLibros guardados correctamente.\n");
}

int main() {

    Libro biblioteca[MAX_LIBROS];
    int cantidad = 0;
    int opcion = -1, opcionBusqueda;

    printf("Ingrese la cantidad de libros a cargar (1–20): ");
    do {
        scanf("%d", &cantidad);
    } while (cantidad < 1 || cantidad > MAX_LIBROS);

    cargarLibros(biblioteca, cantidad);

    do {
        printf("\n1. Imprimir lista de libros\n");
        printf("2. Cargar nuevo libro\n");
        printf("3. Buscar libro\n");
        printf("4. Guardar libros en archivo\n");
        printf("0. Salir\n");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1:
                imprimirLibros(biblioteca, cantidad);
                break;

            case 2:
                cargarLibroNuevo(biblioteca, &cantidad);
                break;

            case 3:
                printf("\n1. Buscar por año\n");
                printf("2. Buscar por título\n");
                printf("3. Buscar por autor\n");
                scanf("%d", &opcionBusqueda);

                if (opcionBusqueda == 1) buscarPorAnio(biblioteca, cantidad);
                if (opcionBusqueda == 2) buscarPorTitulo(biblioteca, cantidad);
                if (opcionBusqueda == 3) buscarPorAutor(biblioteca, cantidad);
                break;

            case 4:
                guardarLibrosEnArchivo(biblioteca, cantidad);
                break;

            case 0:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opción inválida.\n");
        }

    } while (opcion != 0);

    return 0;
}
