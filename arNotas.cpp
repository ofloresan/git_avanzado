#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

bool procesarArchivo(string nombreArchivo, int cantPorCiclo[], int sumaPorCiclo[], int &totalEstudiantes, int &sumaGeneral, int &aprobados, int &desaprobados, int &notaMaxima, string codigosMaximos[], int &cantMaximos) {
    ifstream archivo(nombreArchivo);
    if (!archivo) {
        return false;
    }
    string linea, codigo, nombres, txtCiclo, txtNota;
    int ciclo, nota;

    while (getline(archivo, linea)) {
        stringstream registro(linea);
        if (getline(registro, codigo, ';') && getline(registro, nombres, ';') && getline(registro, txtCiclo, ';') && getline(registro, txtNota)) {
            ciclo = stoi(txtCiclo);
            nota = stoi(txtNota);
            if (nota > notaMaxima) {
                notaMaxima = nota;
                cantMaximos = 0;
                codigosMaximos[cantMaximos] = codigo;
                cantMaximos++;
            } else if (nota == notaMaxima) {
                codigosMaximos[cantMaximos] = codigo;
                cantMaximos++;
            }
            if (ciclo >= 1 && ciclo <= 10) {
                cantPorCiclo[ciclo]++;
                sumaPorCiclo[ciclo] += nota;
            }
            totalEstudiantes++;
            sumaGeneral += nota;
            if (nota >= 11) {
                aprobados++;
            } else {
                desaprobados++;
            }
        }
    }
    archivo.close();
    return true;
}

void mostrarResultados(int cantPorCiclo[], int sumaPorCiclo[], int totalEstudiantes, int sumaGeneral, int aprobados, int desaprobados, int notaMaxima, string codigosMaximos[], int cantMaximos) {
    cout << "\n===== REPORTE DE NOTAS - INGENIERIA EN INFORMATICA Y SISTEMAS =====\n";
    cout << "a. Nota mas alta: " << notaMaxima << endl;
    cout << "   Codigo(s) del estudiante(s): ";
    for (int i = 0; i < cantMaximos; i++) {
        cout << codigosMaximos[i];
        if (i < cantMaximos - 1) cout << ", ";
    }

    cout << "\nb y c. Resumen por ciclo de estudios:";
    cout << left << setw(10) << "Ciclo" << setw(15) << "Estudiantes" << "Promedio" << endl;
    cout << string(40, '-') << endl;

    for (int c = 1; c <= 10; c++) {
        cout << left << setw(10) << c;
        if (cantPorCiclo[c] > 0) {
            double promCiclo = (double)sumaPorCiclo[c] / cantPorCiclo[c];
            cout << setw(15) << cantPorCiclo[c]
                 << fixed << setprecision(2) << promCiclo << endl;
        } else {
            cout << "No existen datos" << endl;
        }
    }
    cout << endl;

    double promGeneral = (double)sumaGeneral / totalEstudiantes;
    cout << "d. Promedio general de la Escuela Profesional: " << fixed << setprecision(2) << promGeneral;

    cout << "\ne. Estado academico:";
    cout << "   - Aprobados (>= 11): " << aprobados << endl;
    cout << "   - Desaprobados (< 11) : " << desaprobados << endl;
}

int main() {
    int cantPorCiclo[11] = {0};
    int sumaPorCiclo[11] = {0};
    int totalEstudiantes = 0, sumaGeneral = 0;
    int aprobados = 0, desaprobados = 0;
    int notaMaxima = -1, cantMaximos = 0;
    string codigosMaximos[100];

    if (!procesarArchivo("notas.txt", cantPorCiclo, sumaPorCiclo, totalEstudiantes, sumaGeneral, aprobados, desaprobados, notaMaxima, codigosMaximos, cantMaximos)) {
        cout << "Error al abrir el archivo notas.txt." << endl;
        return 1;
    }

    if (totalEstudiantes == 0) {
        cout << "El archivo no contiene registros." << endl;
        return 0;
    }

    mostrarResultados(cantPorCiclo, sumaPorCiclo, totalEstudiantes, sumaGeneral, aprobados, desaprobados, notaMaxima, codigosMaximos, cantMaximos);
    return 0;
}
