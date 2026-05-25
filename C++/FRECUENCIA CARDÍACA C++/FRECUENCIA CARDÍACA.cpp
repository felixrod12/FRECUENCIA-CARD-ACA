#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Paciente {
    string nombre;
    vector<int> lecturas;
};

void evaluarPaciente(const Paciente& p) {
    cout << "\n=== Reporte Medico: " << p.nombre << " ===" << endl;

    // 1. Validacion de Taquicardia Sostenida
    bool taquicardiaDetectada = false;
    int consecutivos = 0;
    int minutoInicio = 0;

    for (size_t i = 0; i < p.lecturas.size(); ++i) {
        if (p.lecturas[i] > 100) {
            if (consecutivos == 0) {
                minutoInicio = i + 1;
            }
            consecutivos++;
        }
        else {
            if (consecutivos > 5) {
                int minutoFin = i;
                cout << "Taquicardia Sostenida: Detectada entre los minutos " << minutoInicio << " y " << minutoFin << "." << endl;
                taquicardiaDetectada = true;
            }
            consecutivos = 0;
        }
    }
    if (consecutivos > 5) {
        cout << "Taquicardia Sostenida: Detectada entre los minutos " << minutoInicio << " y 60." << endl;
        taquicardiaDetectada = true;
    }

    // 2. Validacion de Fatiga por Esfuerzo
    double sumaPrimero = 0, sumaUltimo = 0;
    for (int i = 0; i < 10; ++i) sumaPrimero += p.lecturas[i];
    for (int i = 50; i < 60; ++i) sumaUltimo += p.lecturas[i];

    double promPrimero = sumaPrimero / 10.0;
    double promUltimo = sumaUltimo / 10.0;
    bool fatigaDetectada = false;

    if (promUltimo > (promPrimero * 1.20)) {
        cout << fixed << setprecision(2);
        cout << "Fatiga por Esfuerzo: El promedio final (" << promUltimo << " LPM) supero en mas del 20% al inicial (" << promPrimero << " LPM)." << endl;
        fatigaDetectada = true;
    }

    if (!taquicardiaDetectada && !fatigaDetectada) {
        cout << "Paciente sin complicaciones cardiacas." << endl;
    }
}

int main() {
    string nombreArchivo = "PACIENTES.txt";
    char continuar;

    do {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "❌ Error: No se encontro el archivo '" << nombreArchivo << "'." << endl;
            break;
        }

        vector<Paciente> listaPacientes;
        string linea;

        while (getline(archivo, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            Paciente p;
            getline(ss, p.nombre, ',');

            string valor;
            while (getline(ss, valor, ',')) {
                if (!valor.empty()) p.lecturas.push_back(stoi(valor));
            }
            listaPacientes.push_back(p);
        }
        archivo.close();

        cout << "\n" << endl;
        cout << "     DETECTOR DE ARRITMIA UNMSM" << endl;
        cout << "========================================" << endl;
        cout << "Pacientes disponibles:" << endl;
        for (size_t i = 0; i < listaPacientes.size(); ++i) {
            cout << i + 1 << ". " << listaPacientes[i].nombre << endl;
        }

        int opcion;
        cout << "\nSeleccione el numero del paciente a evaluar: ";
        cin >> opcion;

        if (opcion >= 1 && opcion <= static_cast<int>(listaPacientes.size())) {
            evaluarPaciente(listaPacientes[opcion - 1]);
        }
        else {
            cout << "❌ Opcion fuera de rango." << endl;
        }

        cout << "\n------------------------------------" << endl;
        cout << "Desea volver a evaluar otro paciente? (S/N): ";
        cin >> continuar;

    } while (continuar == 'S' || continuar == 's');

    cout << "Programa C++ finalizado." << endl;
    return 0;
}
