#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

class Punto {
private:
    double x;
    double y;

public:
    Punto(double _x = 0.0, double _y = 0.0) : x(_x), y(_y) {}

    double getX() const { return x; }
    double getY() const { return y; }

    void setX(double _x) { x = _x; }
    void setY(double _y) { y = _y; }

    double distancia(const Punto& otro) const{
        double dx = otro.x - x;
        double dy = otro.y - y;
        return sqrt(dx * dx + dy * dy);
    }

    void mostrarPunto() const{
        cout << "(" << x << ", " << y << ")";
    }
};

class Poligono{
private:
    Punto* vertices;   
    int cantidad;      

public:
    Poligono(Punto arreglo[], int n){
        if (n < 3) {
            cout << "Advertencia: Un poligono debe tener al menos 3 vertices." << endl;
            cantidad = 0;
            vertices = nullptr;
        } else {
            cantidad = n;
            vertices = new Punto[cantidad];
            for (int i = 0; i < cantidad; i++) {
                vertices[i] = arreglo[i];
            }
        }
    }

    ~Poligono() {
        delete[] vertices;
    }

    int numVertices() const{
        return cantidad;
    }

    void trasladar(double dx, double dy){
        for (int i = 0; i < cantidad; i++) {
            vertices[i].setX(vertices[i].getX() + dx);
            vertices[i].setY(vertices[i].getY() + dy);
        }
    }

    void escalar(double factorX, double factorY) {
        for (int i = 0; i < cantidad; i++) {
            vertices[i].setX(vertices[i].getX() * factorX);
            vertices[i].setY(vertices[i].getY() * factorY);
        }
    }

    double perimetro() const {
        if (cantidad < 3) return 0.0;

        double suma = 0.0;
        for (int i = 0; i < cantidad - 1; i++) {
            suma += vertices[i].distancia(vertices[i + 1]);
        }
        suma += vertices[cantidad - 1].distancia(vertices[0]);
        return suma;
    }

    void mostrarPoligono() const {
        if (cantidad < 3) {
            cout << "Poligono invalido (sin vertices suficientes)." << endl;
            return;
        }
        cout << "Vertices (" << cantidad << "): ";
        for (int i = 0; i < cantidad; i++) {
            vertices[i].mostrarPunto();
            if (i < cantidad - 1) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    Punto puntosInvalidos[] = { Punto(0, 0), Punto(2, 2) };
    Poligono poliInvalido(puntosInvalidos, 2);

    cout << "\n=== CREACION DE POLIGONO VALIDO (Rectangulo 4x3) ===" << endl;
    Punto puntosRectangulo[] = {
        Punto(0, 0),
        Punto(4, 0),
        Punto(4, 3),
        Punto(0, 3)
    };

    Poligono rect(puntosRectangulo, 4);
    rect.mostrarPoligono();
    cout << "Numero de vertices: " << rect.numVertices() << endl;
    cout << "Perimetro inicial: " << rect.perimetro() << endl;

    cout << "\n=== TRASLADANDO (+2, +5) ===" << endl;
    rect.trasladar(2, 5);
    rect.mostrarPoligono();
    cout << "Perimetro tras trasladar: " << rect.perimetro() << " (se mantiene igual)" << endl;

    cout << "\n=== ESCALANDO (x2, x2) ===" << endl;
    rect.escalar(2, 2);
    rect.mostrarPoligono();
    cout << "Perimetro tras escalar: " << rect.perimetro() << endl;

    return 0;
}
