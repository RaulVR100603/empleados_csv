#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

struct Empleado {
    string nombre_empresa;
    string periodo;
    int codigo_empleado;
    string nombre_empleado;
    string departamento;
    double sueldo;
    double bonos;
    double servicio_medico;
    double impuestos;
    double total_percepciones;
    double total_deducciones;
    double sueldo_neto;
};

void calcularDeducciones(Empleado &emp) {
    emp.servicio_medico = emp.sueldo * 0.02;
    emp.impuestos = emp.sueldo * 0.06;
    emp.total_percepciones = emp.sueldo + emp.bonos;
    emp.total_deducciones = emp.servicio_medico + emp.impuestos;
    emp.sueldo_neto = emp.total_percepciones - emp.total_deducciones;
}

void altaEmpleado() {
    Empleado emp;
    cin.ignore(); // Limpiar buffer antes de getline
    cout << "Ingrese el nombre de la empresa: ";
    getline(cin, emp.nombre_empresa);
    cout << "Ingrese el periodo: ";
    getline(cin, emp.periodo);
    cout << "Ingrese el codigo del empleado: ";
    while (!(cin >> emp.codigo_empleado)) {
        cout << "Entrada invalida. Ingrese un numero para el codigo del empleado: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore();
    cout << "Ingrese el nombre del empleado: ";
    getline(cin, emp.nombre_empleado);
    cout << "Ingrese el departamento: ";
    getline(cin, emp.departamento);
    cout << "Ingrese el sueldo: ";
    while (!(cin >> emp.sueldo)) {
        cout << "Entrada invalida. Ingrese un numero para el sueldo: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Ingrese los bonos: ";
    while (!(cin >> emp.bonos)) {
        cout << "Entrada invalida. Ingrese un numero para los bonos: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    calcularDeducciones(emp);

    ofstream archivo("nomina.txt", ios::app);
    if (archivo.is_open()) {
        archivo << emp.nombre_empresa << endl;
        archivo << emp.periodo << endl;
        archivo << emp.codigo_empleado << endl;
        archivo << emp.nombre_empleado << endl;
        archivo << emp.departamento << endl;
        archivo << emp.sueldo << endl;
        archivo << emp.bonos << endl;
        archivo << emp.servicio_medico << endl;
        archivo << emp.impuestos << endl;
        archivo << emp.total_percepciones << endl;
        archivo << emp.total_deducciones << endl;
        archivo << emp.sueldo_neto << endl;
        archivo.close();
        cout << "Empleado agregado exitosamente." << endl;
    } else {
        cout << "No se pudo abrir el archivo." << endl;
    }
}

void consultaEmpleados() {
    ifstream archivo("nomina.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    Empleado emp;
    int contador = 0;
    cout << fixed << setprecision(2);

    while (getline(archivo, emp.nombre_empresa)) {
        getline(archivo, emp.periodo);
        archivo >> emp.codigo_empleado;
        archivo.ignore();
        getline(archivo, emp.nombre_empleado);
        getline(archivo, emp.departamento);
        archivo >> emp.sueldo >> emp.bonos >> emp.servicio_medico >> emp.impuestos
                >> emp.total_percepciones >> emp.total_deducciones >> emp.sueldo_neto;
        archivo.ignore();

        cout << "Empleado #" << ++contador << endl;
        cout << "Empresa: " << emp.nombre_empresa << endl;
        cout << "Periodo: " << emp.periodo << endl;
        cout << "Codigo: " << emp.codigo_empleado << endl;
        cout << "Nombre: " << emp.nombre_empleado << endl;
        cout << "Departamento: " << emp.departamento << endl;
        cout << "Sueldo: " << emp.sueldo << endl;
        cout << "Bonos: " << emp.bonos << endl;
        cout << "Servicio Medico: " << emp.servicio_medico << endl;
        cout << "Impuestos: " << emp.impuestos << endl;
        cout << "Total Percepciones: " << emp.total_percepciones << endl;
        cout << "Total Deducciones: " << emp.total_deducciones << endl;
        cout << "Sueldo Neto: " << emp.sueldo_neto << endl;
        cout << "------------------------------" << endl;
    }

    archivo.close();
}

void eliminarEmpleado(int codigo) {
    ifstream archivo("nomina.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    vector<Empleado> empleados;
    Empleado emp;
    bool encontrado = false;

    while (getline(archivo, emp.nombre_empresa)) {
        getline(archivo, emp.periodo);
        archivo >> emp.codigo_empleado;
        archivo.ignore();
        getline(archivo, emp.nombre_empleado);
        getline(archivo, emp.departamento);
        archivo >> emp.sueldo >> emp.bonos >> emp.servicio_medico >> emp.impuestos
                >> emp.total_percepciones >> emp.total_deducciones >> emp.sueldo_neto;
        archivo.ignore();

        if (emp.codigo_empleado != codigo) {
            empleados.push_back(emp);
        } else {
            encontrado = true;
        }
    }
    archivo.close();

    if (encontrado) {
        ofstream archivoSalida("nomina.txt");
        for (size_t i = 0; i < empleados.size(); ++i) {
   		    Empleado e = empleados[i];
            archivoSalida << e.nombre_empresa << endl;
            archivoSalida << e.periodo << endl;
            archivoSalida << e.codigo_empleado << endl;
            archivoSalida << e.nombre_empleado << endl;
            archivoSalida << e.departamento << endl;
            archivoSalida << e.sueldo << endl;
            archivoSalida << e.bonos << endl;
            archivoSalida << e.servicio_medico << endl;
            archivoSalida << e.impuestos << endl;
            archivoSalida << e.total_percepciones << endl;
            archivoSalida << e.total_deducciones << endl;
            archivoSalida << e.sueldo_neto << endl;
        }
        archivoSalida.close();
        cout << "Empleado eliminado exitosamente." << endl;
    } else {
        cout << "Empleado no encontrado." << endl;
    }
}

int main() {
    int opcion;
    do {
        cout << "Menu de opciones:" << endl;
        cout << "1. Alta de empleado" << endl;
        cout << "2. Consulta de empleados" << endl;
        cout << "3. Eliminar empleado" << endl;
        cout << "4. Salir" << endl;
        cout << "Ingrese una opcion: ";
        while (!(cin >> opcion)) {
            cout << "Entrada invalida. Ingrese un numero para la opcion: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (opcion) {
            case 1:
                altaEmpleado();
                break;
            case 2:
                consultaEmpleados();
                break;
            case 3: {
                int codigo;
                cout << "Ingrese el codigo del empleado a eliminar: ";
                while (!(cin >> codigo)) {
                    cout << "Entrada invalida. Ingrese un numero para el codigo del empleado: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                eliminarEmpleado(codigo);
                break;
            }
            case 4:
                cout << "Saliendo..." << endl;
                break;
            default:
                cout << "Opcion no valida" << endl;
                break;
        }
    } while (opcion != 4);

    return 0;
}
