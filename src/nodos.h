// Permitir una unica integracion de esta libreria
// Ademas, este Nodo funciona con todos los tipos primitivos!
#ifndef NODOS_H
#define NODOS_H

// Definicion simple de size_t y agregado de bool
typedef __SIZE_TYPE__ size_t;
#include <stdbool.h>

// OJO: POR FAVOR TENGA MUCHISIMO CUIDADO, TIPOS DIFERENTES TE PUEDEN MATAR EL PROGRAMA
// POR FAVOR PROSIGA CUALQUIER EDICION CON MUCHO CUIDADO!!!!!

// ## Cambiar rapidamente el tipo de dato del Nodo en todo el codigo ##
// Cambia este valor de la macro para permitir usar un tipo de dato diferente (default: int)
// Compatible con string, asegurese de cambiar NodeValueTypeFormat para que funcione bien
#define NodeValueType char *

// Cambiar tambien NodeValueTypeFormat para que el formato sea el correcto (default: %d)
// Compatible con string. Cuidado: Si pone el valor de "%s", por favor cambia NodeValueType a char *
// Compatible con bool, usa "%b" (no es nativo), si es 0 es false, si es otro valor es true!
#define NodeValueTypeFormat "%s"

// Definicion del nodo para todos los metodos
typedef struct Node
{
    NodeValueType value;
    struct Node *next;
} Node;

// Definicion del padre para simplificar los procesos de los nodos
typedef struct
{
    size_t length;
    Node *first;
    Node *final;
} NodeRoot;

// Funcion para crear correctamente el nodo root
NodeRoot *create_root();

// Funcion para agregar un valor a los nodos del root
bool add_value(NodeRoot *root, NodeValueType value);

// Funcion para obtener el valor de un nodo especifico del root
NodeValueType get_value(NodeRoot *root, size_t pos);

// Funcion para obtener todos los valores de los nodos del root
NodeValueType *get_all_values(NodeRoot *root);

// Funcion para insertar un valor entre x posicion de los nodos del root
bool insert_value(NodeRoot *root, size_t pos, NodeValueType value);

// Funcion para eliminar un nodo del root (cualquier posicion)
bool delete_value(NodeRoot *root, size_t pos);

// Funcion para eliminar todos los nodos del root
bool delete_all_values(NodeRoot *root);

// Funcion para obtener la posicion del primer valor del root a buscar
size_t get_value_pos(NodeRoot *root, NodeValueType expected);

// Funcion para representar como arreglo string los elementos del root
char *root_tostr(NodeRoot* root);

// Funcion para liberar toda la memoria utilizada por el root
void free_root(NodeRoot *root);

// ## Funciones de regalo (extras) ##
// Funcion para sortear la informacion del root de menor a mayor
// No compatible al 100% con strings por ahora
bool sort_root_doup(NodeRoot *root);

// Funcion para sortear la informacion del root de mayor a menor
// No compatible al 100% con strings por ahora
bool sort_root_updo(NodeRoot *root);

#endif // NODOS_H
