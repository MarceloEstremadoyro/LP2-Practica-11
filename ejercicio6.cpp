#include <iostream>
#include <string>
using namespace std;

class LibroNoDisponibleException : public exception {
public:
    const char* what() const noexcept override {
        return "Libro no disponible para prestamo";
    }
};

class Libro {
private:
    int codigo;
    string titulo;
    string autor;
    int ejemplares_disponibles;

public:
    Libro(int cod, string tit, string aut, int ej) {
        if (cod <= 0) {
            throw invalid_argument("Codigo debe ser mayor que cero");
        }
        if (tit.empty()) {
            throw invalid_argument("Titulo no debe estar vacio");
        }
        if (aut.empty()) {
            throw invalid_argument("Autor no debe estar vacio");
        }
        if (ej < 0) {
            throw invalid_argument("Ejemplares disponibles no puede ser negativo");
        }
        codigo = cod;
        titulo = tit;
        autor = aut;
        ejemplares_disponibles = ej;
    }

    void prestar() {
        if (ejemplares_disponibles <= 0) {
            throw LibroNoDisponibleException();
        }
        cout << "Ejemplares disponibles antes del prestamo: " << ejemplares_disponibles << endl;
        ejemplares_disponibles--;
        cout << "Ejemplares disponibles despues del prestamo: " << ejemplares_disponibles << endl;
    }

    void devolver() {
        cout << "Ejemplares disponibles antes de la devolucion: " << ejemplares_disponibles << endl;
        ejemplares_disponibles++;
        cout << "Ejemplares disponibles despues de la devolucion: " << ejemplares_disponibles << endl;
    }

    void mostrar() {
        cout << "Codigo: " << codigo << ", Titulo: " << titulo << ", Autor: " << autor 
             << ", Ejemplares: " << ejemplares_disponibles << endl;
    }
};

int main() {
    try {
        Libro libro1(101, "Don Quijote", "Miguel de Cervantes", 3);
        cout << "Libro creado: ";
        libro1.mostrar();
        
        cout << "\n=== Prestamo valido ===" << endl;
        libro1.prestar();
        cout << "Estado del libro: ";
        libro1.mostrar();
        
        cout << "\n=== Segundo prestamo ===" << endl;
        libro1.prestar();
        cout << "Estado del libro: ";
        libro1.mostrar();
        
        cout << "\n=== Devolucion ===" << endl;
        libro1.devolver();
        cout << "Estado del libro: ";
        libro1.mostrar();
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    } catch (LibroNoDisponibleException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        Libro libro2(102, "1984", "George Orwell", 0);
        cout << "\n=== Intentar prestar libro sin ejemplares ===" << endl;
        cout << "Libro creado: ";
        libro2.mostrar();
        libro2.prestar();
    } catch (LibroNoDisponibleException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        cout << "\n=== Crear libro con codigo negativo ===" << endl;
        Libro libro3(-5, "Cien Años de Soledad", "Gabriel Garcia Marquez", 2);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    try {
        cout << "\n=== Crear libro con titulo vacio ===" << endl;
        Libro libro4(103, "", "Autor Prueba", 1);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
