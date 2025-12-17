#include <stdio.h>
#include <string.h>
#include "EjercicioBiblioteca.h"
#define MAX 10


    void IngresarLibro(struct Biblioteca libros[], int *cantidad) {

    printf("******REGISTRO DEL LIBRO******\n");
    int num;

    do {
        printf("Ingrese la cantidad de libros a agregar (1 a %d): ", MAX);
        scanf("%d", &num);
        getchar();

        if (num < 1 || *cantidad + num > MAX) {// valida que no sea menor que 1 y no supere max
            printf("Cantidad invalida o supera el limite.\n");
        }
    } while (num < 1 || *cantidad + num > MAX);

    for (int i = *cantidad; i < *cantidad + num; i++) {//agrega mas libros

        int idRepetido;
        do {
            idRepetido = 0;
            printf("Ingrese el ID del libro: ");
            scanf("%d", &libros[i].ID);
            getchar();

            for (int j = 0; j < i; j++) {
                if (libros[j].ID == libros[i].ID) {//compara id guardado con los otros
                    printf("El ID ya existe. Ingrese otro.\n");
                    idRepetido = 1;
                    break;
                }
            }
        } while (idRepetido);

        printf("Ingrese el titulo del libro: ");
        fgets(libros[i].Titulo, 100, stdin);
        libros[i].Titulo[strcspn(libros[i].Titulo, "\n")] = '\0';

        printf("Ingrese el autor del libro: ");
        fgets(libros[i].Autor, 50, stdin);
        libros[i].Autor[strcspn(libros[i].Autor, "\n")] = '\0';

        int anio;
        do {
            printf("Ingrese el anio de publicacion: ");
            scanf("%d", &anio);
            getchar();

            if (anio < 1 || anio > 2025) {// valida el anio
                printf("Anio invalido. Intente nuevamente.\n");
            }
        } while (anio < 1 || anio > 2025);

        libros[i].anioPublicacion = anio;

        strcpy(libros[i].Estado, "Disponible");// siempre que se ingresa un libro esta disponible
    }

    *cantidad = *cantidad+num; // actualiza libros mientras agregas
}

    void MostrarLibro(struct Biblioteca libros[],int cantidad){

        printf("*******LIBROS DE LA BIBLIOTECA*******\n");
        if (cantidad ==0){
            printf("No hay libros registrados");
        }
    
            printf("--------------------------------------------------------------\n");
            printf("| %-8s  | %-20s | %-20s | %-20s | %-10s |\n","ID","TITULO","AUTOR","ANIO PUBLICACION","ESTADO");//\tID\tTitulo
            printf("--------------------------------------------------------------\n");
            for (int i=0; i<cantidad ; i++){
                printf("| %-8d | %-20s | %-20s | %-20d | %-10s |\n",libros[i].ID,
                libros[i].Titulo,libros[i].Autor,libros[i].anioPublicacion,libros[i].Estado);
            }
            printf("---------------------------------------------------------------\n");
    }

    void BuscarLibro(struct Biblioteca libros[],int cantidad){
        int opcion;
        int encontrado=0;

    do{

    
        printf("Buscar libro por :\n");
        printf("1. ID\n");
        printf("2. Nombre\n");
        printf(" Seleccione una opcion:");
        scanf("%d",&opcion);
        getchar();

         if (opcion != 1 && opcion != 2) {
            printf("Opcion invalida\n");
        }
    
    }   while (opcion !=1 && opcion !=2);
        if (opcion ==1){
            int idbuscado;
            printf("Ingrese el ID del libro: ");
            scanf("%d",&idbuscado);

            for (int i=0;i< cantidad; i++){
                if(libros[i].ID ==idbuscado){ //verifica que sean iguales
                    printf("Libro encontrado\n");
                    printf("ID: %d \n",libros[i].ID);
                    printf("Titulo: %s \n",libros[i].Titulo);
                    printf("Autor: %s \n",libros[i].Autor);
                    printf("Anio Publicacion: %d \n",libros[i].anioPublicacion);
                    printf("Estado: %s \n",libros[i].Estado);
                    encontrado = 1;
                    break;
                }
            }
            
        }else if (opcion ==2){
            char TituloBuscado[100];
            printf("Ingrese el titulo buscado: ");
            fgets(TituloBuscado,100,stdin);
            TituloBuscado[strcspn(TituloBuscado,"\n")]='\0';

            for(int i=0;i<cantidad; i++){
                if(strcmp(libros[i].Titulo, TituloBuscado)==0){//strcmp compara 2 cadenas 
                    printf("Libro encontrado\n");
                    printf("ID: %d\n",libros[i].ID);
                    printf("Titulo: %s\n",libros[i].Titulo);
                    printf("Autor: %s\n",libros[i].Autor);
                    printf("Anio Publicacion: %d\n",libros[i].anioPublicacion);
                    printf("Estado: %s\n",libros[i].Estado);
                    encontrado = 1;
                    break;
                }
            }

        }
        
        if(!encontrado){
            printf("libro no encontrado");
        }
        
    }
    void ActualizarLibro(struct Biblioteca libros[],int cantidad){
        int idbuscado;
        int encontrado=0;
            printf("Ingrese el ID del libro para actualizar: ");
            scanf("%d",&idbuscado);

            for (int i=0;i< cantidad; i++){
                if(libros[i].ID ==idbuscado){// verifica que sean iguales
                    printf("Libro encontrado: \n");
                    printf("Titulo: %s\n", libros[i].Titulo);
                    printf("Estado anterior: %s\n", libros[i].Estado);

            // Cambiar estado automaticamente
            if (strcmp(libros[i].Estado, "Disponible") == 0) {  //compara cadena
                strcpy(libros[i].Estado, "Prestado");           //copia cadena
            } else {
                strcpy(libros[i].Estado, "Disponible");
            }

            printf("Nuevo estado: %s\n", libros[i].Estado);
            encontrado =1;
            break;
        }
    }

    if (!encontrado) {
        printf("Libro no encontrado.\n");
    }
}

    void EliminarLibro(struct Biblioteca libros[], int *cantidad) {
    int idBuscado;
    int indiceEliminar = -1;

    if (*cantidad == 0) {// verifica que haya libros
        printf("No hay libros para eliminar.\n");
        return;
    }

    printf("Ingrese el ID del libro a eliminar: ");
    scanf("%d", &idBuscado);

    // Buscar el libro por ID
    for (int i = 0; i < *cantidad; i++) {
        if (libros[i].ID == idBuscado) {

            if(strcmp(libros[i].Estado, "Prestado")==0){
                printf("No se puede eliminar un libro prestado\n");
                return;
            }
            
            indiceEliminar = i;// Encontramos coincidencia con ID
            break;
        }
    }
    if (indiceEliminar != -1) {// si encuentra el libro
        for (int i = indiceEliminar; i < *cantidad - 1; i++) {
            libros[i] = libros[i + 1];// desplaza la posicion hacia la izquierda
        }
        (*cantidad)--;
        printf("Libro eliminado correctamente.\n");
    } else {
        printf("Libro con ID %d no encontrado.\n", idBuscado);// -1 no se elimina el libro
    }
}