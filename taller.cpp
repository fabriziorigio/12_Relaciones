#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Cliente{
private:
    string nombre;
    string direccion;
    string telefono;

public:
    Cliente(string _nombre, string _direccion, string _telefono)
        : nombre(_nombre), direccion(_direccion), telefono(_telefono) {}

    string getNombre() const{ return nombre; }
    string getDireccion() const { return direccion; }
    string getTelefono() const { return telefono; }

    void setDireccion(string _direccion){ direccion = _direccion; }
    void setTelefono(string _telefono) { telefono = _telefono; }

    void mostrarCliente() const{
        cout << "Cliente   : " << nombre << endl;
        cout << "Direccion : " << direccion << endl;
        cout << "Telefono  : " << telefono << endl;
    }
};

class Auto{
private:
    string marca;
    string modelo;
    string color;
    string placa;

public:
    Auto(string _marca, string _modelo, string _color, string _placa)
        : marca(_marca), modelo(_modelo), color(_color), placa(_placa) {}

    string getMarca() const { return marca; }
    string getModelo() const { return modelo; }
    string getColor() const { return color; }
    string getPlaca() const { return placa; }

    void mostrarAuto() const{
        cout << "Vehiculo  : " << marca << " " << modelo << " (" << color << ")" << endl;
        cout << "Placa     : " << placa << endl;
    }
};

class OrdenTrabajo{
private:
    int idOrden;
    Cliente cliente;          
    Auto vehiculo;            
    string descripcionFalla;  

public:
    OrdenTrabajo(int _id, const Cliente& _cliente, const Auto& _vehiculo, string _falla = "Revision general")
        : idOrden(_id), cliente(_cliente), vehiculo(_vehiculo), descripcionFalla(_falla) {}

    int getIdOrden() const { return idOrden; }
    Cliente getCliente() const { return cliente; }
    Auto getVehiculo() const { return vehiculo; }

    void mostrarOrden() const {
        cout << "==========================================" << endl;
        cout << " ORDEN DE TRABAJO Nro: #" << idOrden << endl;
        cout << "==========================================" << endl;
        cliente.mostrarCliente();
        cout << "------------------------------------------" << endl;
        vehiculo.mostrarAuto();
        cout << "------------------------------------------" << endl;
        cout << "Trabajo   : " << descripcionFalla << endl;
        cout << "==========================================" << endl;
    }
};

int main(){
    vector<OrdenTrabajo> ordenes;
    int contadorId = 1001; 
    int opcion;

    Cliente c1("Carlos Mendoza", "Av. Bolognesi 450, Tacna", "952147896");
    Auto a1("Toyota", "Corolla", "Gris", "Z4A-512");
    ordenes.push_back(OrdenTrabajo(contadorId++, c1, a1, "Cambio de embrague y afinamiento"));

    do {
        cout << "\n=== TALLER MECANICO - ORDENES DE TRABAJO ===" << endl;
        cout << "1. Registrar nueva orden de trabajo" << endl;
        cout << "2. Listar todas las ordenes" << endl;
        cout << "3. Buscar orden por ID" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore(); 

        switch (opcion){
            case 1: {
                string nombre, direccion, telefono;
                string marca, modelo, color, placa, falla;

                cout << "\n--- Datos del Cliente ---" << endl;
                cout << "Nombre completo: "; getline(cin, nombre);
                cout << "Direccion: "; getline(cin, direccion);
                cout << "Telefono: "; getline(cin, telefono);

                cout << "\n--- Datos del Auto ---" << endl;
                cout << "Marca: "; getline(cin, marca);
                cout << "Modelo: "; getline(cin, modelo);
                cout << "Color: "; getline(cin, color);
                cout << "Numero de placa: "; getline(cin, placa);

                cout << "\n--- Detalle de Reparacion ---" << endl;
                cout << "Descripcion del trabajo: "; getline(cin, falla);

                Cliente nuevoCliente(nombre, direccion, telefono);
                Auto nuevoAuto(marca, modelo, color, placa);
                OrdenTrabajo nuevaOrden(contadorId, nuevoCliente, nuevoAuto, falla);

                ordenes.push_back(nuevaOrden);
                cout << "\nOrden registrada con exito. ID asignado: #" << contadorId++ << endl;
                break;
            }

            case 2:{
                cout << "\n--- LISTADO DE ORDENES REGISTRADAS ---" << endl;
                if (ordenes.empty()) {
                    cout << "No hay ordenes registradas." << endl;
                } else {
                    for (const auto& orden : ordenes) {
                        orden.mostrarOrden();
                    }
                }
                break;
            }

            case 3:{
                int idBuscado;
                cout << "Ingrese el ID numerico de la orden: ";
                cin >> idBuscado;
                bool encontrado = false;

                for (const auto& orden : ordenes){
                    if (orden.getIdOrden() == idBuscado) {
                        orden.mostrarOrden();
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado){
                    cout << "No se encontro ninguna orden con el ID #" << idBuscado << "." << endl;
                }
                break;
            }

            case 4:
                cout << "Saliendo del sistema del taller..." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
        }
    } while (opcion != 4);

    return 0;
}
