#include <iostream> // Incluye la librería estándar de entrada y salida (para usar cout y endl)

using namespace std; // Permite usar los elementos del espacio de nombres estándar (como cout) sin el prefijo 'std::'

// Definición de la estructura para cada nodo de la lista doblemente enlazada
struct NodoDoble {
    int dato;               // Variable entera para almacenar el valor o dato del nodo
    NodoDoble* siguiente;   // Puntero que apunta al siguiente nodo en la lista
    NodoDoble* anterior;    // Puntero que apunta al nodo anterior en la lista
}; // Cierre de la estructura NodoDoble

// Definición de la clase que gestionará la lista doblemente enlazada
class ListaDoble {
private:
    NodoDoble* cabeza; // Puntero privado que apunta al primer nodo de la lista (inicio)

public:
    // Constructor de la clase: se ejecuta al crear un objeto ListaDoble
    ListaDoble() : cabeza(nullptr) {} // Inicializa el puntero 'cabeza' como un puntero nulo (lista vacía)

    // Función miembro para insertar un nuevo nodo al principio de la lista
    void insertarInicio(int valor) {
        NodoDoble* nuevo = new NodoDoble; // Asigna dinámicamente memoria en el montón (heap) para un nuevo nodo
        nuevo->dato = valor;              // Asigna el valor recibido por parámetro al campo 'dato' del nuevo nodo
        nuevo->siguiente = cabeza;        // El siguiente del nuevo nodo apuntará a lo que antes era la cabeza de la lista
        nuevo->anterior = nullptr;        // Al ser insertado al inicio, no hay ningún nodo antes que él, por lo que es nullptr

        // Condicional para verificar si la lista ya contenía elementos
        if (cabeza != nullptr) {
            cabeza->anterior = nuevo;     // Si la lista no estaba vacía, el antiguo primer nodo ahora debe apuntar hacia atrás al nuevo nodo
        } // Cierre del bloque if

        cabeza = nuevo; // Actualiza el puntero de la lista para que el nuevo nodo sea ahora la nueva cabeza
    } // Cierre de la función insertarInicio

    // Función miembro para imprimir la lista en orden, desde el principio hasta el final
    void imprimirAdelante() {
        NodoDoble* actual = cabeza; // Crea un puntero auxiliar 'actual' y lo sitúa al inicio (en la cabeza)
        cout << "Lista (adelante): "; // Imprime un encabezado de texto en la consola

        // Bucle para recorrer la lista mientras el nodo actual sea válido (no sea nullptr)
        while (actual != nullptr) {
            cout << actual->dato << " <-> "; // Imprime el dato del nodo actual seguido de una flecha bidireccional
            actual = actual->siguiente;       // Avanza el puntero auxiliar al siguiente nodo de la lista
        } // Cierre del bucle while

        cout << "NULL" << endl; // Imprime "NULL" al final del recorrido para indicar el término de la lista y un salto de línea
    } // Cierre de la función imprimirAdelante
}; // Cierre de la clase ListaDoble y su punto y coma correspondiente

// Función miembro para imprimir la lista en orden inverso, desde el final hasta el principio
void imprimirAtras() {
    NodoDoble* actual = cabeza; // Crea un puntero auxiliar 'actual' y lo sitúa inicialmente al inicio de la lista
    if (actual == nullptr) return; // Si la lista está vacía (cabeza es nula), sale inmediatamente de la función

    // Bucle para avanzar el puntero hasta el último nodo de la lista
    while (actual->siguiente != nullptr) {
        actual = actual->siguiente; // Avanza al siguiente nodo mientras exista uno disponible
    } // Cierre del bucle while para buscar el final

    cout << "Lista (atrás): "; // Imprime un encabezado de texto en la consola para el recorrido inverso

    // Bucle para recorrer la lista hacia atrás usando los punteros 'anterior'
    while (actual != nullptr) {
        cout << actual->dato << " <-> "; // Imprime el dato del nodo actual seguido de la flecha bidireccional
        actual = actual->anterior;        // Retrocede el puntero auxiliar al nodo anterior de la lista
    } // Cierre del bucle while de impresión inversa

    cout << "NULL" << endl; // Imprime "NULL" indicando que llegó al inicio (antes de la cabeza) y hace un salto de línea
} // Cierre de la función imprimirAtras

// Función miembro para buscar y eliminar el primer nodo que contenga un valor específico
void eliminar(int valor) {
    NodoDoble* actual = cabeza; // Crea un puntero auxiliar 'actual' posicionado en la cabeza para comenzar la búsqueda

    // Bucle para buscar el nodo con el valor deseado o llegar al fin de la lista
    while (actual != nullptr && actual->dato != valor) {
        actual = actual->siguiente; // Avanza al siguiente nodo si el actual no es nulo y no tiene el valor buscado
    } // Cierre del bucle de búsqueda

    // Condicional para verificar si el valor no fue encontrado en toda la lista
    if (actual == nullptr) {
        cout << "Valor no encontrado." << endl; // Informa al usuario en consola que el elemento no existe en la lista
        return; // Termina la ejecución de la función de manera prematura al no haber nada que eliminar
    } // Cierre del bloque if

    // Condicional para verificar si el nodo a eliminar NO es el primero (no es la cabeza)
    if (actual->anterior != nullptr) {
        actual->anterior->siguiente = actual->siguiente; // Modifica el puntero 'siguiente' del nodo anterior para que salte el nodo actual
    }
    else { // Bloque que se ejecuta si el nodo a eliminar SÍ es el primero
        // Se elimina la cabeza
        cabeza = actual->siguiente; // Mueve el puntero principal 'cabeza' para que ahora apunte al segundo nodo de la lista
    } // Cierre de la estructura if-else para el enlace previo

    // Condicional para verificar si el nodo a eliminar NO es el último de la lista
    if (actual->siguiente != nullptr) {
        actual->siguiente->anterior = actual->anterior; // Modifica el puntero 'anterior' del nodo posterior para que salte el nodo actual
    } // Cierre del bloque if para el enlace posterior

    delete actual; // Libera la memoria que estaba asignada dinámicamente para el nodo 'actual' (evita fugas de memoria)
    cout << "Valor eliminado: " << valor << endl; // Imprime un mensaje en la consola confirmando el éxito de la eliminación
} // Cierre de la función eliminar
}; // Cierre de la clase (si se estuviera cerrando el bloque principal que abarca ambas imágenes)

// Destructor de la clase: se ejecuta automáticamente cuando el objeto 'ListaDoble' sale de su alcance o se destruye
~ListaDoble() {
    NodoDoble* actual = cabeza; // Crea un puntero auxiliar 'actual' posicionado en la cabeza para iniciar el vaciado de memoria

    // Bucle para recorrer toda la lista y liberar cada nodo secuencialmente
    while (actual != nullptr) {
        NodoDoble* siguiente = actual->siguiente; // Guarda temporalmente la dirección del siguiente nodo antes de borrar el actual
        delete actual;                           // Borra de la memoria dinámica el nodo actual en el que estamos parados
        actual = siguiente;                      // Avanza el puntero auxiliar al nodo que guardamos previamente en 'siguiente'
    } // Cierre del bucle while de liberación de memoria
} // Cierre del destructor ~ListaDoble
}; // Cierre formal de la estructura de la clase 'ListaDoble' (línea 91 de la imagen original)

// Función principal del programa donde inicia la ejecución
int main() {
    ListaDoble lista; // Declara e instancia un objeto de tipo 'ListaDoble' llamado 'lista' (inicializa la cabeza en nullptr)

    lista.insertarInicio(20); // Inserta el valor 20 al inicio de la lista. Estado actual: [20] -> NULL
    lista.insertarInicio(30); // Inserta el valor 30 al inicio. El 20 se mueve. Estado actual: [30] <-> [20]
    lista.insertarInicio(40); // Inserta el valor 40 al inicio. Estado actual: [40] <-> [30] <-> [20]

    cout << "Lista doblemente encadenada:" << endl; // Imprime un texto informativo en consola seguido de un salto de línea
    lista.imprimirAdelante(); // Llama a la función que muestra la lista de inicio a fin. Salida esperada: 40 <-> 30 <-> 20 <-> NULL
    lista.imprimirAtras();    // Llama a la función que muestra la lista de fin a inicio. Salida esperada: 20 <-> 30 <-> 40 <-> NULL

    lista.eliminar(30); // Llama a la función para buscar y remover el nodo con el valor 30. Reajusta los enlaces del 40 y el 20

    cout << "Después de eliminar 30:" << endl; // Imprime un texto para indicar el cambio en el estado de la lista
    lista.imprimirAdelante(); // Muestra la lista modificada hacia adelante. Salida esperada: 40 <-> 20 <-> NULL
    lista.imprimirAtras();    // Muestra la lista modificada hacia atrás. Salida esperada: 20 <-> 40 <-> NULL

    return 0; // Retorna 0 al sistema operativo, indicando que el programa finalizó correctamente sin errores
} // Cierre de la función main


#include <iostream> // Incluye la librería estándar para manejar flujos de entrada y salida (como cout)

using namespace std; // Evita tener que escribir 'std::' antes de cada elemento de la librería estándar

// Definición de la estructura para un nodo de lista simple (solo tiene un enlace hacia adelante)
struct Nodo {
    int dato;        // Variable entera que guarda el valor del nodo
    Nodo* siguiente; // Puntero al siguiente nodo (en las listas simples no hay puntero 'anterior')
}; // Cierre de la estructura Nodo

// Definición de la clase encargada de administrar la lista enlazada simple
class ListaSimple {
private:
    Nodo* cabeza; // Puntero privado que apunta al primer nodo de la lista

public:
    // Constructor de la clase
    ListaSimple() : cabeza(nullptr) {} // Inicializa el puntero 'cabeza' en nullptr indicando que la lista empieza vacía

    // Función miembro para insertar un nuevo nodo al inicio de la lista
    void insertarInicio(int valor) {
        Nodo* nuevo = new Nodo;  // Asigna espacio en memoria dinámica para el nuevo nodo
        nuevo->dato = valor;     // Almacena el valor recibido en el campo 'dato' del nuevo nodo
        nuevo->siguiente = cabeza; // El puntero 'siguiente' del nuevo nodo pasa a apuntar a la antigua cabeza de la lista
        cabeza = nuevo;          // Actualiza la cabeza de la lista para que ahora sea el nuevo nodo creado
    } // Cierre de la función insertarInicio

    // Función miembro para recorrer e imprimir los elementos de la lista en consola
    void imprimir() {
        Nodo* actual = cabeza; // Crea un puntero auxiliar 'actual' posicionado en el inicio de la lista

        // Bucle para iterar por la lista mientras el nodo actual contenga una dirección válida
        while (actual != nullptr) {
            cout << actual->dato << " -> "; // Imprime el valor del nodo actual seguido de una flecha simple
            actual = actual->siguiente;    // Mueve el puntero auxiliar al siguiente nodo de la estructura
        } // Cierre del bucle while

        cout << "NULL" << endl; // Imprime "NULL" para marcar visualmente el final de la lista y realiza un salto de línea
    } // Cierre de la función imprimir

    // Función miembro para buscar y remover el primer nodo que coincida con el valor dado
    void eliminar(int valor) {
        Nodo* actual = cabeza;    // Crea un puntero auxiliar 'actual' que arranca desde el principio
        Nodo* anterior = nullptr; // Crea un segundo puntero auxiliar para recordar el nodo previo (necesario en listas simples)

        // Bucle para buscar el nodo con el valor o alcanzar el final de la lista
        while (actual != nullptr && actual->dato != valor) {
            anterior = actual;         // El puntero 'anterior' se actualiza a la posición del nodo actual
            actual = actual->siguiente; // El puntero 'actual' avanza al siguiente elemento de la lista
        } // Cierre del bucle de búsqueda

        // Condicional en caso de que el valor buscado no exista en la lista
        if (actual == nullptr) {
            cout << "Valor no encontrado." << endl; // Imprime un mensaje de advertencia en la consola
            return; // Aborta la función inmediatamente al no haber nodo que eliminar
        } // Cierre del bloque if

        // Condicional para verificar si el nodo a eliminar es el primero (la cabeza)
        if (anterior == nullptr) {
            // Se elimina la cabeza
            cabeza = actual->siguiente; // Desplaza el puntero 'cabeza' al segundo nodo de la lista
        }
        else { // Si el nodo a eliminar está en medio o al final de la lista
            anterior->siguiente = actual->siguiente; // El nodo anterior se enlaza directamente con el nodo posterior al actual, saltándoselo
        } // Cierre de la estructura if-else de reajuste de enlaces

        delete actual; // Desasigna de la memoria dinámica el espacio ocupado por el nodo eliminado
        cout << "Valor eliminado: " << valor << endl; // Imprime un mensaje en la consola indicando el éxito de la operación
    } // Cierre de la función eliminar

    // Destructor de la clase para liberar toda la memoria dinámica ocupada por los nodos de la lista
    ~ListaSimple() {
        Nodo* actual = cabeza; // Crea un puntero auxiliar 'actual' posicionado en el inicio de la lista

        // Bucle para iterar a través de toda la lista hasta llegar al final (nullptr)
        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente; // Resguarda la dirección del siguiente nodo antes de destruir el actual
            delete actual;                      // Libera de la memoria del montón (heap) el nodo actual
            actual = siguiente;                 // Mueve el puntero auxiliar al nodo guardado en 'siguiente'
        } // Cierre del bucle de liberación de memoria
    } // Cierre del destructor ~ListaSimple
}; // Cierre formal de la estructura de la clase 'ListaSimple' (línea 68 de la imagen original)

// Función principal del programa donde se gestiona el flujo de ejecución
int main() {
    ListaSimple lista; // Declara una instancia de tipo 'ListaSimple' llamada 'lista'

    lista.insertarInicio(5);   // Inserta el valor 5 al inicio de la lista. Estado actual: [5] -> NULL
    lista.insertarInicio(10);  // Inserta el valor 10 al inicio. Estado actual: [10] -> [5] -> NULL
    lista.insertarInicio(15);  // Inserta el valor 15 al inicio. Estado actual: [15] -> [10] -> [5] -> NULL

    cout << "Lista después de inserciones:" << endl; // Muestra un encabezado de texto descriptivo en consola
    lista.imprimir(); // Llama a la función de impresión. Salida esperada: 15 -> 10 -> 5 -> NULL

    lista.eliminar(10); // Busca y remueve el nodo con el valor 10, puenteando el enlace de 15 directamente hacia 5

    cout << "Lista después de eliminar 10:" << endl; // Muestra un texto indicando el nuevo estado del programa
    lista.imprimir(); // Llama a la función de impresión. Salida esperada: 15 -> 5 -> NULL

    return 0; // Finaliza la ejecución del programa de forma exitosa devolviendo 0 al sistema operativo
} // Cierre de la función main