#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

class Fecha {
private:
    int dia;
    int mes;
    int anio;

public:
    Fecha(int d, int m, int a) : dia(d), mes(m), anio(a) {}

    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAnio() const { return anio; }

    string mostrarFecha() const {
        ostringstream ss;
        ss << setfill('0') << setw(2) << dia << "/"
           << setw(2) << mes << "/" << anio;
        return ss.str();
    }
};

class Hora {
private:
    int hora;
    int minuto;

public:
    Hora(int h, int m) : hora(h), minuto(m) {}

    int getHora() const { return hora; }
    int getMinuto() const { return minuto; }

    string mostrarHora() const {
        ostringstream ss;
        ss << setfill('0') << setw(2) << hora << ":"
           << setw(2) << minuto;
        return ss.str();
    }
};

class Examen {
private:
    string asignatura;
    string ciclo;
    Fecha fecha; 
    Hora hora;   

public:
    Examen(string _asignatura, string _ciclo, int d, int m, int a, int h, int min)
        : asignatura(_asignatura), ciclo(_ciclo), fecha(d, m, a), hora(h, min) {}

    Examen(string _asignatura, string _ciclo, Fecha _fecha, Hora _hora)
        : asignatura(_asignatura), ciclo(_ciclo), fecha(_fecha), hora(_hora) {}

    string getAsignatura() const { return asignatura; }
    string getCiclo() const { return ciclo; }
    Fecha getFecha() const { return fecha; }
    Hora getHora() const { return hora; }

    void mostrarExamen() const {
        cout << "-------------------" << endl;
        cout << "Asignatura : " << asignatura << endl;
        cout << "Ciclo      : " << ciclo << endl;
        cout << "Fecha      : " << fecha.mostrarFecha() << endl;
        cout << "Hora       : " << hora.mostrarHora() << endl;
        cout << "-----------------" << endl;
    }
};

int main() {
    Examen examen1("Programacion Avanzada", "Segundo Ciclo", 28, 11, 2026, 9, 30);

    Fecha f2(5, 12, 2026);
    Hora h2(14, 15);
    Examen examen2("Estructura de Datos", "Tercer Ciclo", f2, h2);

    cout << "=== PROGRAMACION DE EXAMENES ===" << endl;
    examen1.mostrarExamen();
    examen2.mostrarExamen();

    return 0;
}
