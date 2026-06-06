#include <iostream>
#include <string>
using namespace std;

class SaldoInsuficienteException : public exception {
public:
    const char* what() const noexcept override {
        return "Saldo insuficiente";
    }
};

class CuentaBancaria {
private:
    string titular;
    int numero_cuenta;
    double saldo;

public:
    CuentaBancaria(string t, int num, double sal) {
        if (t.empty()) {
            throw invalid_argument("El titular no debe estar vacio");
        }
        if (num <= 0) {
            throw invalid_argument("El numero de cuenta debe ser mayor que cero");
        }
        if (sal < 0) {
            throw invalid_argument("El saldo inicial no debe ser negativo");
        }
        titular = t;
        numero_cuenta = num;
        saldo = sal;
    }

    void retirar(double monto) {
        if (monto <= 0) {
            throw invalid_argument("El monto debe ser mayor que cero");
        }
        if (monto > saldo) {
            throw SaldoInsuficienteException();
        }
        
        cout << "Saldo antes del retiro: $" << saldo << endl;
        saldo -= monto;
        cout << "Saldo despues del retiro: $" << saldo << endl;
    }

    void mostrar() {
        cout << "Titular: " << titular << ", Cuenta: " << numero_cuenta 
             << ", Saldo: $" << saldo << endl;
    }
};

int main() {
    try {
        CuentaBancaria cuenta("Juan Perez", 12345, 1000);
        cout << "Cuenta creada: ";
        cuenta.mostrar();
        cout << "\n=== Retiro valido ===" << endl;
        cuenta.retirar(300);
        cout << "Cuenta actualizada: ";
        cuenta.mostrar();
        
        cout << "\n=== Intentar retiro con monto negativo ===" << endl;
        cuenta.retirar(-100);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    } catch (SaldoInsuficienteException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        CuentaBancaria cuenta2("Ana", 54321, 500);
        cout << "\n=== Intentar retiro sin saldo suficiente ===" << endl;
        cuenta2.retirar(2000);
    } catch (SaldoInsuficienteException& e) {
        cout << "Excepcion capturada: " << e.what() << endl;
    }

    try {
        cout << "\n=== Crear cuenta con titular vacio ===" << endl;
        CuentaBancaria cuenta3("", 99999, 500);
    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
