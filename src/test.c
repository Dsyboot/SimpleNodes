// Librerias para manejar el standard output y memoria
#include <stdio.h>
#include <stdlib.h>

// Libreria externa para manejar nodos enteros
#include "nodos.h"

// Modifica el tipo primitivo a usar en la seccion de nodos.h (los primeros 2 define)
// Los strings estan completamente soportados!
// Esto usa internamente muchos punteros, pero creeme que merece la pena por la simplicidad
// Ademas de estar totalmente libre de fugas de memoria! Solo procura limpiar el root!
int main()
{
    // Crear un puntero root para hacer las pruebas (actualmente el tipo de dato es string)
    NodeRoot *root = create_root();

    // Agregar 3 valores al root
    add_value(root, "Hola");
    add_value(root, "Mundo!");
    add_value(root, "Que tal?");

    // Insertar un valor en la posicion 1 y final
    insert_value(root, 1, "false");
    insert_value(root, root->length, "maybe?");

    // Eliminar el penultimo valor guardado y ordenar
    delete_value(root, root->length - 2);
    sort_root_updo(root);

    // Obtener la representacion en cadena de los datos
    char *data = root_tostr(root);

    // Mostrar en pantalla todos los valores del nodo
    printf("Valores en root: %s\n", data);
    printf("Longitud del root: %zu\n", root->length);
    printf("Posicion de true en root: %zu\n", get_value_pos(root, "maybe?"));

    // Limpiar el root y salir
    free_root(root);
    free(data);
    return 0;
}
