# SimpleNodes

SimpleNodes es un mini proyecto hecho solamente en 2 dias para manejar Nodos en el lenguaje de programacion de C

A diferencia de los nodos normales, SimpleNodes incluye muchas funciones para trabajar con nodos, esto gracias al manejo interno de punteros y un padre llamado NodeRoot.

## Diferencias claves

Node es el tipo de dato struct que contiene lo basico de un nodo, un valor, y otro nodo a apuntar o seguir. La diferencia clave entre Node y NodeRoot, es que NodeRoot se puede considerar como la base de una lista enlazada, ya que todos los metodos giran al rededor de este root.

## Definiciones

Definicion de Node:
```C
typedef struct Node
{
    NodeValueType value;
    struct Node *next;
} Node;
```

Definicion de NodeRoot:
```C
typedef struct
{
    size_t length;
    Node *first;
    Node *final;
} NodeRoot;
```

Si has sido observador, notaras que Node tiene un tipo especial, uno llamado NodeValueType, este tipo permite al nodo guardar un valor de cualquier tipo primitivo (incluyendo los strings y los booleans)

NodeValueType no es mas que una macro, esto tiene como objetivo permitir cambiarla para que el nodo trabaje con un tipo diferente en todo el proyecto!

## NodeValueTypeFormat

Este es el mejor amigo de NodeValueType, esta macro le indica al programa como imprimir o formatear NodeValueType, por defecto, NodeValueType es int, y NodeValueTypeFormat es "%d", asi como se observa acontinuacion:
```C
// Cambia este valor de la macro para permitir usar un tipo de dato diferente (default: int)
// Compatible con string, asegurese de cambiar NodeValueTypeFormat para que funcione bien
#define NodeValueType int

// Cambiar tambien NodeValueTypeFormat para que el formato sea el correcto (default: %d)
// Compatible con string. Cuidado: Si pone el valor de "%s", por favor cambia NodeValueType a char *
// Compatible con bool, usa "%b" (no es nativo), si es 0 es false, si es otro valor es true!
#define NodeValueTypeFormat "%d"
```

## MakeFile

Se incluye un makefile simple para clang, junto con un programa de pruebas llamado test.c, esto con el objetivo de que puedas observar las capacidades de este mini proyecto de nodos!

Proximas actualizaciones se tienen pensadas, junto con mejores ejemplos practicos....

## Proximamente...
Next: string support for sorting functions

# Inicio basico

Para usar correctamente esta "libreria" primero copie los archivos nodos.c, nodos.h, makefile a una carpeta donde quiera iniciar, en este repositorio para ejemplo se ha usado src.

Piensa el tipo de dato que necesitas para tu programa, si quieres trabajar con nodos de numeros flotantes, procura modificar el archivo nodos.h para cambiar el tipo y formato del nodo!

Crea el root del nodo de la siguiente manera:
```C
NodeRoot *root = create_root();
```

Recuerda: Es necesario crearlo como un puntero, ya que si no es posible crearlo, este devolvera NULL, en el ejemplo, no se verifica esta situacion, porque supongo que no deberia de haber un problema ya que apenas se inicia (TU procura validarlo, podrias hacerlo asi:)
```C
// Crear el nodo padre (lista enlazada base)
NodeRoot *root = create_root();

// Verificar si no fue posible crearla
if (root == NULL)
{
    // Haz la validacion necesaria para este caso
}
```

Agrega los primeros valores a la lista enlazada! Como por ejemplo:
```C
// Usando add_value(NodeRoot, value)
add_value(root, 12.23f);
add_value(root, -23.12f);
add_value(root, 9.6);

// Usando insert(NodeRoot, position, value)
insert_value(root, 1, 14.23f);
insert_value(root, root->length - 1, 812.3f);
```

Luego de que termines de agregar informacion, seria bueno obtenerla, imprimirla, y si algo ya no necesitas podrias limpiar todo el root para nuevos valores, o eliminar una sola cosa en especifico:
```C
// Obtener el primer y ultimo valor del nodo
float first = get_value(root, 0);
float final = get_value(root, root->length - 1);

// Mostrar en pantalla los valores del root
printf("Primer valor del root: %.2f\n", first);
printf("Ultimo valor del root: %.2f\n", final);

// Borrar el ultimo valor del root e imprimirlo de nuevo
delete_value(root, root->length - 1);
final = get_value(root, root->length - 1);
printf("Ultimo valor del root: %.2f\n", final);

// Limpiar el root para nuevos datos
delete_all_values(root);
```

Espera, pero, y si tengo muchos valores en el root? Como podria obtener sus valores e imprimirlos? Pues, actualmente solo hay 2 posibles soluciones:

#1:
```C
// ## Primera solucion ##
// Obtener todos los valores del root
float *values = get_all_values(root);

// Verificar si no fue posible obtener la informacion
if (values == NULL)
{
    // Manejar el error y salir del metodo
}

// Recorrer todo el arreglo gracias a length
for (size_t i = 0; i < root->length; i++)
{
    // Imprimir todos los valores
    printf("Value #%zu: %.2f\n", i, values[i]);
}

// Liberar la memoria de values
free(values);
```

#2:
```C
// ## Segunda solucion ##
// Obtener la intepretacion del root como cadena
char *data = root_tostr(root);

// Verificar si no fue posible obtener la informacion
if (data == NULL)
{
    // Manejar el error y salir del metodo
}

// Imprimir los valores
printf("Datos del root: %s\n", data);

// Liberar la memoria de data
free(data);
```

Suponiendo que tu root tiene la siguiente informacion: (12.4, -23.4, 1.2, 0.23, -0.1234), entonces la informacion la verias como:

```plaintext
// Solucion #1:
Value #0: 12.4
Value #1: -23.4
Value #2: 1.2
Value #3: 0.23
Value #4: -0.1234

// Solucion #2:
Datos del root: [12.4, -23.4, 1.2, 0.23, -0.1234]
```

Esto dependera de tus necesidades, pero al final, esto es lo que se puede hacer con esta simplificacion de los nodos...

Antes de terminar el programa, es importante que recuerdes liberar la memoria! No querras problemas por culpa de eso verdad? Para liberar la memoria usada por el root y sus nodos debes hacer lo siguiente:
```C
// Liberar la memoria del root
free_root(root);
```

Si te olvidas de algo, o aparecen errores, te recomiendo mucho usar la herramiente de valgrind, esta te ayudara mucho con tus problemas.

Recuerda compilar usando make (nombre archivo)! Mucha suerte y exitos!!