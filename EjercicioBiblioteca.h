#define MAX 10

    struct Biblioteca {
    int ID;
    char Titulo[100];
    char Autor[50];
    int anioPublicacion;
    char Estado[30];
};

    void IngresarLibro(struct Biblioteca libros[],int *cantidad);
    void MostrarLibro(struct Biblioteca libros[],int cantidad);
    void BuscarLibro(struct Biblioteca libros[],int cantidad);
    void ActualizarLibro(struct Biblioteca libros[],int cantidad);
    void EliminarLibro(struct Biblioteca libros[],int *cantidad);

