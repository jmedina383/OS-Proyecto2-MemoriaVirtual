/**********************
    This file contains the console interface of the
    virtual memory page replacement simulator.

    Main menu:
        1. Run a new simulation
        2. Exit the program

    Each simulation asks for a reference string (5 to 25 pages)
    and the number of frames (1 to 7), then runs FIFO, Optimal,
    and LRU with the same data and prints their tables.

    @authors
	Yean G. Bobet Torres
	ID: S01539279
	Jovan Medina Canals
	ID:S01536054
***********************/

#include <iostream>
#include <sstream>
#include <string>

#include "headers/DLList.h"
#include "headers/PageReplacement.h"

using namespace std;

/*
    convertirEntero(): converts text into an integer stored in valor.
    Returns false if the text is not a single integer
    (for example, "12a" or "3 4").
*/
bool convertirEntero(const string& texto, int& valor) {

    stringstream ss(texto);

    if (!(ss >> valor)) {
        return false;
    }

    // Skip trailing spaces; nothing else may follow the number.
    ss >> ws;

    return ss.eof();
}

/*
    leerEntero(): shows mensaje and reads an integer between
    minimo and maximo. Repeats the question until the input is valid.
    Returns false if the input stream closes.
*/
bool leerEntero(const string& mensaje,
                int minimo, int maximo, int& valor) {

    string entrada;

    while (true) {

        cout << mensaje;

        if (!getline(cin, entrada)) {
            return false;
        }

        if (convertirEntero(entrada, valor) &&
            valor >= minimo && valor <= maximo) {

            return true;
        }

        cout << "Error: Ingrese un entero entre "
             << minimo << " y " << maximo << "."
             << endl;
    }
}

/*
    leerReferencias(): reads the reference string in one line,
    with the pages separated by spaces.
    The line must contain between 5 and 25 integers.
    Repeats the question until the input is valid.
    Returns false if the input stream closes.
*/
bool leerReferencias(DLList<int>& referencias) {

    string entrada;
    string dato;
    int pagina;

    while (true) {

        // Discard the data of a previous invalid attempt.
        referencias.clear();

        cout << "\nIngrese las referencias (5 a 25): ";

        if (!getline(cin, entrada)) {
            return false;
        }

        stringstream ss(entrada);

        bool valida = true;

        while (ss >> dato) {

            if (!convertirEntero(dato, pagina)) {
                valida = false;
                break;
            }

            referencias.addToTail(pagina);

            // Stop reading as soon as the limit is exceeded.
            if (referencias.getSize() > 25) {
                valida = false;
                break;
            }
        }

        if (valida && referencias.getSize() >= 5 &&
            referencias.getSize() <= 25) {

            return true;
        }

        cout << "Error: Ingrese entre 5 y 25 "
             << "numeros enteros separados por espacios."
             << endl;
    }
}

/*
    mostrarConfiguracion(): prints the reference string,
    the total number of references, and the number of frames.
*/
void mostrarConfiguracion(
    const DLList<int>& referencias, int frames) {

    cout << "\n=== CONFIGURACION ===" << endl;
    cout << "Referencias: ";

    const IntDLLNode<int>* actual =
        referencias.getHead();

    while (actual != nullptr) {

        cout << actual->getInfo() << " ";
        actual = actual->getNext();
    }

    cout << "\nTotal de referencias: "
         << referencias.getSize() << endl;

    cout << "Numero de frames: " << frames << endl;
}

/*
    main(): displays the main menu until the user exits.
    The program also ends if the input stream closes.
*/
int main() {

    int opcion;

    while (true) {

        cout << "\n====================================="
             << endl;
        cout << "   SIMULADOR DE MEMORIA VIRTUAL"
             << endl;
        cout << "====================================="
             << endl;

        cout << "1. Realizar nueva simulacion" << endl;
        cout << "2. Salir del programa" << endl;

        if (!leerEntero("\nSeleccione una opcion: ",
                        1, 2, opcion)) {

            return 0;
        }

        if (opcion == 2) {

            cout << "\nPrograma finalizado." << endl;
            break;
        }

        DLList<int> referencias;
        int frames;

        // Request the simulation data.
        if (!leerReferencias(referencias)) {
            return 0;
        }

        if (!leerEntero(
            "\nIngrese el numero de frames (1 a 7): ",
            1, 7, frames)) {

            return 0;
        }

        mostrarConfiguracion(referencias, frames);

        // Run the three algorithms with the same data.
        simularFIFO(referencias, frames);
        simularOptimo(referencias, frames);
        simularLRU(referencias, frames);

        // Wait before returning to the menu.
        cout << "\nPresione ENTER para volver al menu...";

        string pausa;

        if (!getline(cin, pausa)) {
            return 0;
        }
    }

    return 0;
}
