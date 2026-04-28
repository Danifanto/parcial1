#include <iostream>
#include <string>
using namespace std;

// Nodo para los ingredientes (lista enlazada)
struct NodoIngrediente {
    string ingrediente;
    NodoIngrediente* sig;
};

// Estructura del postre
struct Postre {
    string nombre;
    NodoIngrediente* primerIng;
};

// ------------------- Funciones de la lista enlazada -------------------

// Agregar ingrediente al final
void agregarIng(NodoIngrediente*& cabeza, string ing) {
    NodoIngrediente* nuevo = new NodoIngrediente();
    nuevo->ingrediente = ing;
    nuevo->sig = NULL;
    
    if (cabeza == NULL) {
        cabeza = nuevo;
        return;
    }
    
    NodoIngrediente* temp = cabeza;
    while (temp->sig != NULL) {
        temp = temp->sig;
    }
    temp->sig = nuevo;
}

// Mostrar ingredientes
void mostrarIng(NodoIngrediente* cabeza) {
    if (cabeza == NULL) {
        cout << "No tiene ingredientes" << endl;
        return;
    }
    
    NodoIngrediente* temp = cabeza;
    while (temp != NULL) {
        cout << temp->ingrediente;
        if (temp->sig != NULL) cout << ", ";
        temp = temp->sig;
    }
    cout << endl;
}

// Buscar si ya existe un ingrediente
bool existeIng(NodoIngrediente* cabeza, string ing) {
    NodoIngrediente* temp = cabeza;
    while (temp != NULL) {
        if (temp->ingrediente == ing) {
            return true;
        }
        temp = temp->sig;
    }
    return false;
}

// Eliminar un ingrediente
bool eliminarIng(NodoIngrediente*& cabeza, string ing) {
    if (cabeza == NULL) return false;
    
    // Si es el primero
    if (cabeza->ingrediente == ing) {
        NodoIngrediente* temp = cabeza;
        cabeza = cabeza->sig;
        delete temp;
        return true;
    }
    
    // Buscar en el resto
    NodoIngrediente* actual = cabeza;
    while (actual->sig != NULL && actual->sig->ingrediente != ing) {
        actual = actual->sig;
    }
    
    if (actual->sig != NULL) {
        NodoIngrediente* temp = actual->sig;
        actual->sig = actual->sig->sig;
        delete temp;
        return true;
    }
    
    return false;
}

// Liberar memoria de una lista
void liberarLista(NodoIngrediente*& cabeza) {
    while (cabeza != NULL) {
        NodoIngrediente* temp = cabeza;
        cabeza = cabeza->sig;
        delete temp;
    }
}

// ------------------- Funciones del arreglo de postres -------------------

// Buscar postre por nombre (devuelve la posicion, -1 si no existe)
int buscarPostre(Postre postres[], int n, string nombre) {
    for (int i = 0; i < n; i++) {
        if (postres[i].nombre == nombre) {
            return i;
        }
    }
    return -1;
}

// a) Mostrar ingredientes de un postre
void verIngredientes(Postre postres[], int n, string nombre) {
    int pos = buscarPostre(postres, n, nombre);
    
    if (pos == -1) {
        cout << "Ese postre no existe" << endl;
        return;
    }
    
    cout << "Ingredientes de " << nombre << ": ";
    mostrarIng(postres[pos].primerIng);
}

// a) Agregar un ingrediente a un postre
void agregarIngAPostre(Postre postres[], int n, string nombrePostre, string nuevoIng) {
    int pos = buscarPostre(postres, n, nombrePostre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    // Verificar que no esté repetido
    if (existeIng(postres[pos].primerIng, nuevoIng)) {
        cout << "Ese ingrediente ya existe" << endl;
        return;
    }
    
    agregarIng(postres[pos].primerIng, nuevoIng);
    cout << "Ingrediente agregado" << endl;
}

// b) Eliminar un ingrediente de un postre
void eliminarIngAPostre(Postre postres[], int n, string nombrePostre, string ing) {
    int pos = buscarPostre(postres, n, nombrePostre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    if (eliminarIng(postres[pos].primerIng, ing)) {
        cout << "Ingrediente eliminado" << endl;
    } else {
        cout << "Ese ingrediente no existe" << endl;
    }
}

// c) Dar de alta un nuevo postre
void altaPostre(Postre postres[], int& n, string nombre, NodoIngrediente* listaIng) {
    // Verificar si ya existe
    if (buscarPostre(postres, n, nombre) != -1) {
        cout << "El postre ya existe" << endl;
        liberarLista(listaIng);
        return;
    }
    
    // Agregar al final (no ordenamos, el profe no pidió orden)
    postres[n].nombre = nombre;
    postres[n].primerIng = listaIng;
    n++;
    
    cout << "Postre agregado con exito" << endl;
}

// d) Dar de baja un postre
void bajaPostre(Postre postres[], int& n, string nombre) {
    int pos = buscarPostre(postres, n, nombre);
    
    if (pos == -1) {
        cout << "El postre no existe" << endl;
        return;
    }
    
    // Liberar memoria de los ingredientes
    liberarLista(postres[pos].primerIng);
    
    // Mover los postres (corrimiento)
    for (int i = pos; i < n - 1; i++) {
        postres[i] = postres[i + 1];
    }
    
    n--;
    cout << "Postre eliminado" << endl;
}

// Mostrar todos los postres (opcional, para facilitar)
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

// ------------------- Main -------------------
int main() {
    // Arreglo fijo de máximo 50 postres
    Postre postres[50];
    int cantidad = 3;
    
    // Inicializar Flan
    postres[0].nombre = "Flan";
    postres[0].primerIng = NULL;
    agregarIng(postres[0].primerIng, "leche");
    agregarIng(postres[0].primerIng, "huevos");
    agregarIng(postres[0].primerIng, "caramelo");
    
    // Inicializar Pastel
    postres[1].nombre = "Pastel";
    postres[1].primerIng = NULL;
    agregarIng(postres[1].primerIng, "harina");
    agregarIng(postres[1].primerIng, "mantequilla");
    agregarIng(postres[1].primerIng, "huevos");
    
    // Inicializar Tarta
    postres[2].nombre = "Tarta";
    postres[2].primerIng = NULL;
    agregarIng(postres[2].primerIng, "manzanas");
    agregarIng(postres[2].primerIng, "azucar");
    
    int opcion;
    string nombre, ing;
    
    do {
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
        cin.ignore();
        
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
                if (temp != "") agregarIng(nuevosIngs, temp);
                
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
    
    // Limpiar memoria antes de salir
    for (int i = 0; i < cantidad; i++) {
        liberarLista(postres[i].primerIng);
    }
    
    return 0;
}