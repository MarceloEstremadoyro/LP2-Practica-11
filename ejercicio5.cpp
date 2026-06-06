#include <iostream>
#include <string>
using namespace std;

class CuposInsuficientesException : public exception {
public:
    const char* what() const noexcept override {
        return "Cupos insuficientes para la reserva";
    }
};

class Evento {
private:
    string nombre;
    int capacidad_maxima;
    int cupos_disponibles;

public:
    Evento(string nom, int cap, int cupos) {
        if (nom.empty()) {
            throw invalid_argument("El nombre no debe estar vacio");
        }
        if (cap <= 0) {
            throw invalid_argument("La capacidad debe ser mayor que cero");
        }
        if (cupos < 0 || cupos > cap) {
            throw invalid_argument("Los cupos no deben ser negativos ni superar la capacidad");
        }
        nombre = nom;
        capacidad_maxima = cap;
        cupos_disponibles = cupos;
    }

    void reservarCupos(int cantidad) {
        if (cantidad <= 0) {
            throw invalid_argument("La cantidad debe ser mayor que cero");
        }
        if (cantidad > cupos_disponibles) {
            throw CuposInsuficientesException();
        }
        
        cout << "Cupos disponibles antes de reserva: " << cupos_disponibles << endl;
        cupos_disponibles -= cantidad;
        cout << "Cupos disponibles despues de reserva: " << cupos_disponibles << endl;
    }

    void mostrar() {
        cout << "Evento: " << nombre << ", Capacidad: " << capacidad_maxima 
             << ", Cupos disponibles: " << cupos_disponibles << endl;
    }
};

int main() {
    try {
        Evento evento("Conferencia de Programacion", 100, 100);
        cout << "Evento creado: ";
        evento.mostrar();
        
        cout << "\n=== Reserva valida de 30 cupos ===" << endl;
        evento.reservarCupos(30);
        cout << "Estado del evento: ";
        evento.mostrar();
        
        cout << "\n=== Intentar reservar con cantidad negativa ===" << endl;
        evento.reservarCupos(-5);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    } catch (CuposInsuficientesException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        Evento evento2("Seminario", 50, 50);
        cout << "\n=== Reservar 30 cupos ===" << endl;
        evento2.reservarCupos(30);
        cout << "Estado del evento: ";
        evento2.mostrar();
        
        cout << "\n=== Intentar reservar 25 cupos (solo quedan 20) ===" << endl;
        evento2.reservarCupos(25);
    } catch (CuposInsuficientesException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        cout << "\n=== Crear evento con nombre vacio ===" << endl;
        Evento evento3("", 100, 100);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
