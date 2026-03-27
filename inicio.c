#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int id = 0;
int parar = 0;

typedef struct Book {
    int id;
    char autor[100];
    char titulo[150];
} Book;

typedef struct Vector {
    Book *data;
    int size;
    int capacity;
} Vector;

void init_vector(Vector *v) {
    FILE *f = fopen("libros.txt", "w");
    fclose(f);
    v->size = 0;
    v->capacity = 2;
    v->data = malloc(sizeof(Book) * v->capacity);
};

void crear_libro(char autor[100], char titulo[150]) {
    FILE *f = fopen("libros.txt", "a");

    if (f == NULL) {
        printf("Error al abrir el archivo");
        return;
    }

    fprintf(f, "%s,%s\n", titulo, autor);
 
    fclose(f);
}

Book create_book(char autor[100], char titulo[150]) {
    Book b;
    b.id = id;
    strcpy(b.autor, autor);
    strcpy(b.titulo, titulo);

    id++;

    return b;
}

void push_back(Vector *v) {
    char autor[100];
    char titulo[150];

    printf("Autor: ");
    scanf("%s", autor);

    printf("Titulo: "),
    scanf("%s", titulo);

    Book b = create_book(autor, titulo);

    if (v->size == v->capacity) {
        v->capacity *= 2;
        v->data = realloc(v->data, sizeof(Book) * v->capacity);
    };

    v->data[v->size] = b;
    v->size++;

    crear_libro(autor, titulo);
};

void buscar_libro(Vector *v) {
    int index;
    printf("Introduce el index del libro que quieres buscar: ");
    scanf("%d", &index);

    if (index < 0 || index > v->size) {
        printf("Index inválido");
        return;
    };

    printf("Titulo: %s\n", v->data[index].titulo);
    printf("Autor: %s\n", v->data[index].autor);
};


int imprimir_libros() {
    FILE *f = fopen("libros.txt", "r");

    if (f == NULL) {
        printf("Error al abrir el archivo");
        return 1;
    };

    char line[250];

    while(fgets(line, sizeof(line), f)) {

        line[strcspn(line, "\n")] = '\0';

        char *title = strtok(line, ",");
        char *autor = strtok(NULL, ",");

        printf("Titulo: %s\n", title);
        printf("Autor: %s\n", autor);
    };

    fclose(f);

    return 0;
};

int eliminar_libro(Vector *v) {
    int index;

    printf("Introduce el index: ");
    scanf("%d", &index);
    if (index < 0 || index > v->size) {
        printf("Index inválido");
        return 1;
    };
    for (int i = index; i < v->size; i++) {
        v->data[index] = v->data[index-1];
    }
    v->size--;
    return 0;
}

void terminal_opciones(Vector *v) {
    int opcion;

    printf("1. Ver libros\n");
    printf("2. Añadir libro\n");
    printf("3. Buscar libro por index\n");
    printf("4. Eliminar libro por index\n");
    printf("5. Salir\n");

    scanf("%d", &opcion);

    switch (opcion) {

        case 1:
            imprimir_libros();
            break;
        
        case 2:
            push_back(v);
            break;

        case 3:
            buscar_libro(v);
            break;

        case 5:
            printf("Saliendo...\n");
            parar = 1;
            break;
        
        case 4:
            eliminar_libro(v);
    }
}

int main() {
    Vector v;
    init_vector(&v);
    while (parar == 0) {
        terminal_opciones(&v);
    };

    free(v.data);

    return 0;
}