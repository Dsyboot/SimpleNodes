// Librerias necesarias para el manejo de nodos
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// El header donde se define lo basico de los nodos
#include "nodos.h"

// Callar un rato al compilador (Demasiado pone la denuncia incluso validadas las macros)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wint-conversion"
#pragma GCC diagnostic ignored "-Wformat"

// Funcion privada para combinar 2 strings en uno nuevo
static char *custom_cpytwostr(char *first, char *second)
{
    // Rechazar si uno de los 2 es null
    if (first == NULL || second == NULL)
        return NULL;

    // Obtener los tamanios de ambos strings
    size_t lenA = strlen(first);
    size_t lenB = strlen(second);

    // Reservar memoria para ambos valores
    char *data = malloc(lenA + lenB + 1);

    // Rechazar si no se pudo reservar
    if (data == NULL)
        return NULL;

    // Copiar los primeros valores al data
    for (int ia = 0; ia < lenA; ia++)
    {
        // Migrar los datos
        data[ia] = first[ia];
    }

    // Copiar los siguientes valores al data
    for (int ib = 0; ib < lenB; ib++)
    {
        // Migrar los datos
        data[lenA + ib] = second[ib];
    }

    // Agregar caracter nulo y regresar la cadena
    data[lenA + lenB] = '\0';
    return data;
}

// Funcion para crear correctamente el nodo root
NodeRoot *create_root()
{
    // Crear el puntero root
    NodeRoot *root = malloc(sizeof(NodeRoot));

    // Devolver NULL si no se pudo crear
    if (root == NULL)
        return NULL;

    // Crear la informacion del root
    root->first = NULL;
    root->final = NULL;
    root->length = 0;

    // Regresar el nuevo root
    return root;
}

// Funcion para agregar un valor a los nodos del root
bool add_value(NodeRoot *root, NodeValueType value)
{
    // Rechazar si el root es NULL
    if (root == NULL)
        return false;

    // Crear un nuevo nodo
    Node *something = malloc(sizeof(Node));

    // Rechazar si something es NULL
    if (something == NULL)
        return false;

    // Inicializar los datos del nodo
    something->value = value;
    something->next = NULL;

    // Verificar si es el primer nodo
    if (root->first == NULL)
    {
        // Agregar este nodo y salir con exito
        root->first = something;
        root->final = NULL;
        root->length = 1;

        // Se pudo agregar
        return true;
    }
    // Verificar si el nodo final es NULL
    else if (root->final == NULL)
    {
        // Agregar el nodo como el final y salir con exito
        root->first->next = something;
        root->final = something;
        root->length++;

        // Se pudo agregar
        return true;
    }

    // ## En teoria ninguno es NULL ##
    // Agregar el nodo como el nuevo final
    root->final->next = something;
    root->final = something;
    root->length++;

    // Se pudo agregar
    return true;
}

// Funcion para obtener el valor de un nodo especifico del root
NodeValueType get_value(NodeRoot *root, size_t pos)
{
    // Rechazar si el root es NULL o si la posicion se pasa del limite
    if (root == NULL || pos >= root->length)
        return false;

    // Crear un valor temporal
    Node *temp = root->first;

    // Recorrer hasta llegar a la posicion
    for (size_t i = 0; i < pos; i++)
    {
        // Guardar el valor siguiente
        temp = temp->next;
    }

    // Devolver el valor de temp
    return temp->value;
}

// Funcion para obtener todos los valores de los nodos del root
NodeValueType *get_all_values(NodeRoot *root)
{
    // Devolver NULL si root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
        return NULL;

    // Crear un bloque de memoria en malloc para todos los valores
    NodeValueType *values = malloc(sizeof(NodeValueType) * root->length);

    // Rechazar si no se pudo crear
    if (values == NULL)
        return NULL;

    // Crear un valor temporal
    Node *temp = root->first;

    // Recorrer hasta llegar al limite del nodo root
    for (size_t i = 0; i < root->length; i++)
    {
        // Guardar el valor siguiente
        values[i] = temp->value;
        temp = temp->next;
    }

    // Regresar el arreglo dinamico
    return values;
}

// Funcion para insertar un valor entre x posicion de los nodos del root
bool insert_value(NodeRoot *root, size_t pos, NodeValueType value)
{
    // No hacer nada si el root es NULL
    if (root == NULL)
        return false;

    // Rechazar si la posicion se pasa del limite
    if (pos > root->length)
        return false;

    // Crear un valor temporal
    Node *temp = root->first;

    // Recorrer hasta llegar a la posicion
    for (size_t i = 0; i < pos - 1; i++)
    {
        // Guardar el valor siguiente
        temp = temp->next;
    }

    // Crear un nuevo nodo
    Node *nval = malloc(sizeof(Node));

    // Verificar si fue posible reservar memoria
    if (nval == NULL)
        return false;

    // Inicializar el nuevo nodo
    nval->value = value;
    nval->next = temp->next;

    // Verificar si next es NULL
    if (nval->next == NULL)
    {
        // Este parece ser el final del nodo
        temp->next = nval;
        root->final = nval;
        root->length++;
    }
    else
    {
        // Parece estar en medio de dos valores
        temp->next = nval;
        root->length++;
    }

    // Se pudo crear correctamente
    return true;
}

// Funcion para eliminar un nodo del root (cualquier posicion)
bool delete_value(NodeRoot *root, size_t pos)
{
    // No hacer nada si el root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
        return false;

    // Rechazar si la posicion se pasa del limite
    if (pos >= root->length)
        return false;

    // Crear valores temporales
    Node *current = root->first;
    Node *before = NULL;

    // Recorrer hasta llegar a la posicion
    for (size_t i = 0; i < pos; i++)
    {
        // Si i > 0, guardar el anterior
        if (i > 0)
            before = current;

        // Guardar el valor siguiente
        current = current->next;
    }

    // Verificar si before no es NULL (el primer valor)
    if (before != NULL)
    {
        // Verificar si current->next es NULL
        if (current->next == NULL)
        {
            // Hacer que before apunte a NULL
            before->next = NULL;
        }
        else
        {
            // Hacer que apunte a temp->next
            before->next = current->next;
        }
    }
    else
    {
        // Decirle al root quien es el nuevo inicio
        root->first = current;
    }

    // Verificar si current->next es null (este era el final)
    if (current->next == NULL)
    {
        // Eliminar del root ese final
        root->final = NULL;
    }

    // Liberar la memoria de temp
    root->length--;
    free(current);

    // Se pudo eliminar correctamente
    return true;
}

// Funcion para eliminar todos los nodos del root
bool delete_all_values(NodeRoot *root)
{
    // No hacer nada si el root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
        return false; // Solo ignorar

    // Crear dos valores temporales para el nodo
    Node *temp = root->first;
    Node *next = NULL;

    // Recorrer el valor temporal
    while (temp != NULL)
    {
        // Intercambiar valores y limpiarlos
        next = temp->next;
        free(temp);
        temp = next;
    }

    // Limpiar la informacion del root
    root->length = 0;
    root->first = NULL;
    root->final = NULL;

    // Se borro todo con exito
    return true;
}

// Funcion para obtener la posicion del primer valor del root a buscar
size_t get_value_pos(NodeRoot *root, NodeValueType expected)
{
    // Devolver -1 si el root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
        return -1; // No se encontro la posicion

    // Crear un valor temporal
    Node *current = root->first;

    // Recorrer hasta llegar a la posicion
    for (size_t i = 0; i < root->length; i++)
    {
        // Verificar si el tipo de dato es un string
        if (strcmp(NodeValueTypeFormat, "%s") == 0)
        {
            // Verificar si contiene el valor
            if (strcmp(current->value, expected) == 0)
                return i; // Es la posicion correcta
        }
        else
        {
            // Verificar si contiene el valor
            if (current->value == expected)
                return i; // Es la posicion correcta
        }

        // Guardar el valor siguiente
        current = current->next;
    }

    // No se encontro el valor
    return -1;
}

// Funcion para representar como arreglo string los elementos del root
char *root_tostr(NodeRoot *root)
{
    // Verificar si el root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
    {
        // Reservar memoria para 3 valores
        char *empty = malloc(sizeof(char) * 3);

        // Verificar si es NULL
        if (empty == NULL)
            return NULL;

        // Crear el texto
        snprintf(empty, 3, "[]");

        // Regresar ese texto
        return empty;
    }

    // Crear un buffer temporal para los digitos
    char *info = malloc(sizeof(char) * 2);

    // Devolver NULL si no se pudo crear la info
    if (info == NULL)
        return NULL;

    // Guardar en el string el inicio del string
    snprintf(info, 2, "[");

    // Crear un valor temporal para el nodo
    Node *temp = root->first;

    // Recorrer hasta llegar al limite del nodo root
    for (size_t i = 0; i < root->length; i++)
    {
        // ## Crear informacion para almacenar ese archivo ##
        // Crear un buffer para la informacion
        char *buffer = NULL;

        // Verificar si el formato es un string
        if (strcmp(NodeValueTypeFormat, "%s") == 0)
        {
            // Crear el nuevo buffer con el size del string
            char *tmp = malloc(sizeof(char) * (strlen(temp->value) + 6));

            // Rechazar si no se pudo guardar
            if (tmp == NULL)
            {
                // Limpiar todo y regresar NULL
                free(info);
                return NULL;
            }

            // Guardar el string usando %s (es lo esperado no?)
            sprintf(tmp, "'%s'", temp->value);
            buffer = tmp;
        }
        else
        {
            // Almacenar 32 bytes (mas que suficientes para un buffer)
            char *tmp = malloc(sizeof(char) * 32);

            // Rechazar si no se pudo guardar
            if (tmp == NULL)
            {
                // Limpiar todo y regresar NULL
                free(info);
                return NULL;
            }

            // Verificar si es formato bool
            if (strcmp(NodeValueTypeFormat, "%b") == 0)
            {
                // Guardar el string simulando un valor bool
                sprintf(tmp, "%s", (temp->value) ? "true" : "false");
            }
            else
            {
                // Guardar el string usando NodeValueTypeFormat
                sprintf(tmp, NodeValueTypeFormat, temp->value);
            }

            // Reasignar la direccion del buffer
            buffer = tmp;
        }

        // Obtener el tamanio del buffer
        size_t size = strlen(buffer);

        // Verificar si es el final
        if (i == root->length - 1)
        {
            // Agregar lo que falta
            buffer[size] = ']';
            buffer[size + 1] = '\0';
        }
        else
        {
            // Agregar lo que falta
            buffer[size] = ',';
            buffer[size + 1] = ' ';
            buffer[size + 2] = '\0';
        }

        // Guardar la combinacion de ambos datos
        char *possible = custom_cpytwostr(info, buffer);

        // Devolver un error si no fue posible copiar
        if (possible == NULL)
            return NULL;

        // Limpiar informacion vieja
        free(info); // Liberar info vieja
        free(buffer); // Limpiar buffer

        // Guardar la informacion nueva
        temp = temp->next;
        info = possible;
    }

    // Regresar correctamente la cadena
    return info;
}

// Funcion para liberar toda la memoria utilizada por el root
void free_root(NodeRoot *root)
{
    // No hacer nada si el root es NULL
    if (root == NULL)
        return; // Solo ignorar

    // Borrar todos los valores
    delete_all_values(root);

    // Limpiar el root correctamente
    free(root);
}

// ## Funciones de regalo (extras) ##
// Funcion privada para ordenar el root en cualquier sentido
static bool sort_root(NodeRoot *root, bool upToDown)
{
    // ## Algoritmo de la burbuja (maybe this will turn sooooo bad XD) ##
    // Rechazar si el root es NULL o esta vacio
    if (root == NULL || root->first == NULL)
        return false; // Nuh uh

    // Pbtener todos los valores del root
    NodeValueType *values = get_all_values(root);

    // Rechazar si no pudo ser posible
    if (values == NULL)
        return NULL;

    // Crear variables para el proceso de ordenamiento
    size_t length = root->length; // Size of root
    NodeValueType temp; // Variable temporal
    size_t index = 0;   // Indice actual
    bool changes;       // Indica si se hizo cambio

    // Usar un bule do-while para mejor presicion
    do
    {
        // Reiniciar los cambios
        changes = false;

        // Recorrer casi todos los elementos del arreglo
        for (index = 0; index < length - 1; index++)
        {
            // Verificar si el nodo actual es mayor o menor al siguiente
            if ((!upToDown && values[index] > values[index + 1]) ||
                (upToDown && values[index] < values[index + 1]))
            {
                // Intercambiar los valores
                temp = values[index];
                values[index] = values[index + 1];
                values[index + 1] = temp;

                // Notificar cambios
                changes = true;
            }
        }
    }
    while (changes);

    // Limpiar el root
    delete_all_values(root);

    // Agregar de nuevo los valores
    for (size_t i = 0; i < length; i++)
    {
        // Agregar cada valor al root
        add_value(root, values[i]);
    }

    // Liberar la memoria de values y salir con exito
    free(values);
    return true;
}

// Funcion para sortear la informacion del root de menor a mayor
bool sort_root_doup(NodeRoot *root)
{
    // Devoler el resultado del ordenamiento
    return sort_root(root, false);
}

// Funcion para sortear la informacion del root de mayor a menor
bool sort_root_updo(NodeRoot *root)
{
    // Devoler el resultado del ordenamiento
    return sort_root(root, true);
}

// Restaurar las advertencias y errores silenciadas
#pragma GCC diagnostic pop
