#include <stdio.h>
#include "EjercicioBiblioteca.h"


int main() {
    struct Biblioteca libros[MAX];
    int numLibros = 0;
    int opcion;

    do {
        printf("\n========== MENU BIBLIOTECA ==========\n");
        printf("1. Ingresar libros\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro por ID\n");
        printf("4. Cambiar el Estado del Libro\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
        case 1:
            IngresarLibro(libros, &numLibros);
            break;

        case 2:
            MostrarLibro(libros, numLibros);
            break;

        case 3:
            BuscarLibro(libros, numLibros);
            break;
        case 4:
            ActualizarLibro(libros, numLibros);
            break;
        case 5:
            EliminarLibro(libros, &numLibros);
            break;

        case 6:
            printf("Saliendo del programa...\n");
            break;

        default:
            printf("Opcion invalida. Intente nuevamente.\n");
        }

    } while (opcion != 6);
    return 0;
}
