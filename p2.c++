#include <iostream>
using namespace std;

// ====================== ESTRUCTURA DEL NODO ======================
struct Nodo {
    int dato;
    Nodo* siguiente;
    
    Nodo(int valor) : dato(valor), siguiente(nullptr) {}
};

// ====================== CLASE LISTA SIMPLE ======================
class ListaSimple {
private:
    Nodo* cabeza;
    
public:
    ListaSimple() : cabeza(nullptr) {}
    
    // Insertar al final
    void insertarAlFinal(int valor) {
        Nodo* nuevo = new Nodo(valor);
        
        if (cabeza == nullptr) {
            cabeza = nuevo;
            return;
        }
        
        Nodo* temp = cabeza;
        while (temp->siguiente != nullptr) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevo;
    }
    
    // Mostrar la lista
    void mostrar() {
        Nodo* temp = cabeza;
        while (temp != nullptr) {
            cout << temp->dato;
            if (temp->siguiente != nullptr) cout << " -> ";
            temp = temp->siguiente;
        }
        cout << " -> NIL" << endl;
    }
    
    Nodo* obtenerCabeza() {
        return cabeza;
    }
    
    // Función principal que pide el problema
    void completarLista() {
        if (cabeza == nullptr) {
            cout << "La lista está vacía." << endl;
            return;
        }
        
        // Encontrar el primer y último valor
        int primero = cabeza->dato;
        Nodo* temp = cabeza;
        while (temp->siguiente != nullptr) {
            temp = temp->siguiente;
        }
        int ultimo = temp->dato;
        
        cout << "\nLista original: ";
        mostrar();
        
        // Ahora completamos los números que faltan
        Nodo* actual = cabeza;
        
        while (actual != nullptr && actual->siguiente != nullptr) {
            int valorActual = actual->dato;
            int valorSiguiente = actual->siguiente->dato;
            
            // Si faltan números entre actual y siguiente
            while (valorActual + 1 < valorSiguiente) {
                // Insertar el número que falta
                Nodo* nuevo = new Nodo(valorActual + 1);
                
                // Insertarlo entre actual y siguiente
                nuevo->siguiente = actual->siguiente;
                actual->siguiente = nuevo;
                
                // Actualizar para seguir revisando
                valorActual = nuevo->dato;
                actual = nuevo;
            }
            
            actual = actual->siguiente;
        }
        
        cout << "Lista completada: ";
        mostrar();
    }
};

// ====================== PROGRAMA PRINCIPAL ======================
int main() {
    ListaSimple miLista;
    
    cout << "=== PROYECTO PARCIAL 1 - UNIVERSIDAD DE PANAMA ===" << endl;
    cout << "PROBLEMA 2 - Completar lista simplemente ligada" << endl << endl;
    
    // Insertamos los datos del ejemplo
    miLista.insertarAlFinal(12);
    miLista.insertarAlFinal(13);
    miLista.insertarAlFinal(15);
    miLista.insertarAlFinal(18);
    
    cout << "Lista inicial cargada." << endl;
    
    miLista.completarLista();
    
    cout << "\n¡Programa terminado!" << endl;
    
    return 0;
}