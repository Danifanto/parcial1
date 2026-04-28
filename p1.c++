#include <iostream>
#include <string>
using namespace std;
// Librerías básicas: la primera pa hablar con el usuario, la segunda pa manejar texto

// ------------------------------------------------------------
// ESTRUCTURAS:
// ------------------------------------------------------------

struct NodoIngrediente {
    string ingrediente;      // Acá va el nombre del ingrediente (ej: "leche")
    NodoIngrediente* sig;    // Puntero al siguiente nodo, o NULL si es el último
};
// Cada ingrediente es un eslabón de una cadena.

struct Postre {
    string nombre;                  // Nombre del postre ,ej: "Flan"
    NodoIngrediente* primerIng;    // Apunta al primer ingrediente de la lista
};
// Un postre tiene su nombre y un gancho pa agarrar toda su lista de ingredientes

// ------------------------------------------------------------
// FUNCIONES DE LISTA ENLAZADA 
// ------------------------------------------------------------

// Agrega un ingrediente al final de la lista
void agregarIng(NodoIngrediente*& cabeza, string ing) {
    NodoIngrediente* nuevo = new NodoIngrediente(); // Pido memoria pa'l nuevo nodo
    nuevo->ingrediente = ing;   // Guardo el dato
    nuevo->sig = NULL;          // Por ahora es el último
    
    if (cabeza == NULL) {       // Si la lista está vacía...
        cabeza = nuevo;         // ...este es el primero y único
        return;//se imprime
    }
    
    // Si no está vacía, busco el último nodo
    NodoIngrediente* temp = cabeza;
    while (temp->sig != NULL) { // Mientras haya un siguiente...
        temp = temp->sig;       // ...avanzo
    }
    temp->sig = nuevo;          // El último ahora apunta al nuevo
}

// Recorre la lista e imprime cada ingrediente
void mostrarIng(NodoIngrediente* cabeza) {
    if (cabeza == NULL) {                       // Si no hay nada...
        cout << "No tiene ingredientes" << endl;// imprime ingredientes
        return;
    }
    
    NodoIngrediente* temp = cabeza;
    while (temp != NULL) {                      // Mientras no sea el final...
        cout << temp->ingrediente;
        if (temp->sig != NULL) cout << ", ";    // Si hay más, pongo coma
        temp = temp->sig;                       // Paso al siguiente
    }
    cout << endl;
}

// Verifica si un ingrediente ya existe en la lista (pa' no duplicar)
bool existeIng(NodoIngrediente* cabeza, string ing) {
    NodoIngrediente* temp = cabeza;
    while (temp != NULL) {
        if (temp->ingrediente == ing) return true;  // Lo encontré
        temp = temp->sig;
    }
    return false;   // Recorrí toda la lista y nada
}

// Elimina un ingrediente específico de la lista
bool eliminarIng(NodoIngrediente*& cabeza, string ing) {
    if (cabeza == NULL) return false;   // Lista vacía, nada que hacer
    
    // Caso 1: El ingrediente está en el primer nodo
    if (cabeza->ingrediente == ing) {
        NodoIngrediente* temp = cabeza; // Guardo el nodo a eliminar
        cabeza = cabeza->sig;           // La cabeza salta al siguiente
        delete temp;                    // Libero la memoria del viejo
        return true;
    }
    
    // Caso 2: Buscar en el resto de la lista
    NodoIngrediente* actual = cabeza;
    // Me detengo cuando el siguiente es NULL o cuando el siguiente es el que busco
    while (actual->sig != NULL && actual->sig->ingrediente != ing) {
        actual = actual->sig;           // Avanzo mientras no encuentre
    }
    
    if (actual->sig != NULL) {          // Si lo encontré...
        NodoIngrediente* temp = actual->sig;        // Nodo a eliminar
        actual->sig = actual->sig->sig;             // Lo salto en la cadena
        delete temp;                                // Libero memoria
        return true;
    }
    
    return false;   // No lo encontré en toda la lista
}

// Libera TODA la memoria de una lista entera (cuando se elimina un postre)
void liberarLista(NodoIngrediente*& cabeza) {
    while (cabeza != NULL) {            // Mientras queden nodos...
        NodoIngrediente* temp = cabeza; // Guardo el actual
        cabeza = cabeza->sig;           // La cabeza avanza al siguiente
        delete temp;                    // Borro el que guardé
    }
}

// ------------------------------------------------------------
// FUNCIONES DEL ARREGLO DE POSTRES
// ------------------------------------------------------------

// Busca un postre por nombre y devuelve su posición (-1 si no existe)
int buscarPostre(Postre postres[], int n, string nombre) {
    for (int i = 0; i < n; i++) {
        if (postres[i].nombre == nombre) return i;   // Lo encontré
    }
    return -1;   // Búsqueda lineal, simple y funcional
}

// Punto A: Mostrar ingredientes de un postre
void verIngredientes(Postre postres[], int n, string nombre) {
    int pos = buscarPostre(postres, n, nombre);
    
    if (pos == -1) {
        cout << "Ese postre no existe" << endl;
        return;
    }
    
    cout << "Ingredientes de " << nombre << ": ";
    mostrarIng(postres[pos].primerIng);   // Delego a la función de lista enlazada
}

// Punto A: Agregar un nuevo ingrediente a un postre
void agregarIngAPostre(Postre postres[], int n, string nombrePostre, string nuevoIng) {
    int pos = buscarPostre(postres, n, nombrePostre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    // Validación para no duplicar ingredientes
    if (existeIng(postres[pos].primerIng, nuevoIng)) {
        cout << "Ese ingrediente ya existe" << endl;
        return;
    }
    
    agregarIng(postres[pos].primerIng, nuevoIng);   // Agrego al final de la lista
    cout << "Ingrediente agregado" << endl;
}

// Punto B: Eliminar un ingrediente de un postre
void eliminarIngAPostre(Postre postres[], int n, string nombrePostre, string ing) {
    int pos = buscarPostre(postres, n, nombrePostre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    // eliminarIng devuelve true si logró borrar, false si no existía
    if (eliminarIng(postres[pos].primerIng, ing)) {
        cout << "Ingrediente eliminado" << endl;
    } else {
        cout << "Ese ingrediente no existe" << endl;
    }
}

// Punto C: Dar de alta un nuevo postre
void altaPostre(Postre postres[], int& n, string nombre, NodoIngrediente* listaIng) {
    // Validación: no permitir duplicados
    if (buscarPostre(postres, n, nombre) != -1) {
        cout << "El postre ya existe" << endl;
        liberarLista(listaIng);   // Limpio la memoria de la lista que me pasaron
        return;
    }
    
    // Agrego en la primera posición disponible (al final)
    postres[n].nombre = nombre;
    postres[n].primerIng = listaIng;   // La lista ya viene construida desde el main
    n++;   // Aumento el contador
    
    cout << "Postre agregado con exito" << endl;
}

// Punto D: Dar de baja un postre
void bajaPostre(Postre postres[], int& n, string nombre) {
    int pos = buscarPostre(postres, n, nombre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    // Primero, liberar toda la memoria de los ingredientes
    liberarLista(postres[pos].primerIng);
    
    // Segundo, hacer corrimiento para tapar el hueco
    for (int i = pos; i < n - 1; i++) {
        postres[i] = postres[i + 1];   // El de atrás ocupa el lugar del eliminado
    }
    
    n--;   // Disminuyo el contador
    cout << "Postre eliminado" << endl;
}

// Utilidad: Mostrar todos los postres (pa' que el usuario sepa qué hay)
void mostrarPostres(Postre postres[], int n) {
    if (n == 0) {
        cout << "No hay postres" << endl;
        return;
    }
    
    cout << "\n=== Lista de postres ===" << endl;
    for (int i = 0; i < n; i++) {
        cout << "- " << postres[i].nombre << endl;
    }
}

// ------------------------------------------------------------
// MAIN: El corazón del programa
// ------------------------------------------------------------
int main() {
    // Arreglo fijo de máximo 50 postres (tamaño elegido al ojo, suficiente)
    Postre postres[50];
    int cantidad = 3;   // Empezamos con 3 postres
    
    // ---------- Inicialización de los 3 postres de ejemplo ----------
    
    // Postre 0: Flan
    postres[0].nombre = "Flan";
    postres[0].primerIng = NULL;
    agregarIng(postres[0].primerIng, "leche");
    agregarIng(postres[0].primerIng, "huevos");
    agregarIng(postres[0].primerIng, "caramelo");
    
    // Postre 1: Pastel
    postres[1].nombre = "Pastel";
    postres[1].primerIng = NULL;
    agregarIng(postres[1].primerIng, "harina");
    agregarIng(postres[1].primerIng, "mantequilla");
    agregarIng(postres[1].primerIng, "huevos");
    
    // Postre 2: Tarta
    postres[2].nombre = "Tarta";
    postres[2].primerIng = NULL;
    agregarIng(postres[2].primerIng, "manzanas");
    agregarIng(postres[2].primerIng, "azucar");
    
    // ---------- Variables del menú ----------
    int opcion;
    string nombre, ing;
    
    do {
        // Dibujar el menú en pantalla
        cout << "\n=== MENU ===" << endl;
        cout << "1. Ver todos los postres" << endl;
        cout << "2. Ver ingredientes de un postre" << endl;
        cout << "3. Agregar ingrediente a un postre" << endl;
        cout << "4. Eliminar ingrediente de un postre" << endl;
        cout << "5. Agregar nuevo postre" << endl;
        cout << "6. Eliminar postre" << endl;
        cout << "7. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();   // Limpiar el buffer pa' que getline funcione bien
        
        switch(opcion) {
            case 1:
                mostrarPostres(postres, cantidad);
                break;
                
            case 2:
                cout << "Nombre del postre: ";
                getline(cin, nombre);
                verIngredientes(postres, cantidad, nombre);
                break;
                
            case 3:
                cout << "Nombre del postre: ";
                getline(cin, nombre);
                cout << "Ingrediente a agregar: ";
                getline(cin, ing);
                agregarIngAPostre(postres, cantidad, nombre, ing);
                break;
                
            case 4:
                cout << "Nombre del postre: ";
                getline(cin, nombre);
                cout << "Ingrediente a eliminar: ";
                getline(cin, ing);
                eliminarIngAPostre(postres, cantidad, nombre, ing);
                break;
                
            case 5: {
                cout << "Nombre del nuevo postre: ";
                getline(cin, nombre);
                cout << "Ingredientes separados por coma: ";
                string linea;
                getline(cin, linea);
                
                // Parsear la línea: separar por comas y crear lista enlazada
                NodoIngrediente* nuevosIngs = NULL;
                string temp = "";
                for (int i = 0; i < linea.length(); i++) {
                    if (linea[i] == ',') {
                        if (temp != "") agregarIng(nuevosIngs, temp);
                        temp = "";
                    } else {
                        temp += linea[i];
                    }
                }
                if (temp != "") agregarIng(nuevosIngs, temp);   // El último ingrediente
                
                altaPostre(postres, cantidad, nombre, nuevosIngs);
                break;
            }
                
            case 6:
                cout << "Nombre del postre a eliminar: ";
                getline(cin, nombre);
                bajaPostre(postres, cantidad, nombre);
                break;
                
            case 7:
                cout << "Adios" << endl;
                break;
                
            default:
                cout << "Opcion no valida" << endl;
        }
    } while (opcion != 7);
    
    // ---------- Limpieza final ----------
    // Recorro los postres que quedan y libero sus listas de ingredientes
    for (int i = 0; i < cantidad; i++) {
        liberarLista(postres[i].primerIng);
    }
    
    return 0;   // Todo bien, hasta luego
}
