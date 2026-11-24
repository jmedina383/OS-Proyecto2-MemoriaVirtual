/**********************
    This file implements the page replacement algorithms
    (FIFO, Optimal, and LRU) and the table that shows their results.
***********************/

#include <iostream>
#include <iomanip>
#include <string>

#include "../headers/PageReplacement.h"
#include "../headers/Frame.h"

using namespace std;

// Represents one processed reference: the requested page,
// whether it caused a page fault, and a copy of the frames.
struct PasoSimulacion {

    int referencia;
    bool fallo;

    DLList<Frame> estado;
};

/*
    guardarPaso(): stores a copy of the current state of the frames
    in the history, together with the page and the fault result.
    The copy keeps the table unchanged when the frames change later.
*/
void guardarPaso(DLList<PasoSimulacion*>& historial,
                 const DLList<Frame*>& marcos,
                 int pagina, bool fallo) {

    PasoSimulacion* paso = new PasoSimulacion();

    paso->referencia = pagina;
    paso->fallo = fallo;

    const IntDLLNode<Frame*>* nodo = marcos.getHead();

    // Copy each frame by value, not the pointer.
    while (nodo != nullptr) {

        paso->estado.addToTail(*(nodo->getInfo()));

        nodo = nodo->getNext();
    }

    historial.addToTail(paso);
}

/*
    imprimirTabla(): prints the horizontal results table of one algorithm.
    Each column is one reference. The rows show the references,
    the content of each frame, and the page faults (X).
    Empty frames are shown as "-".
    Used by the three algorithms.
*/
void imprimirTabla(
    const string& algoritmo,
    const DLList<PasoSimulacion*>& historial,
    int cantidadFrames,
    int fallos) {

    const int anchoNombre = 19;
    const int anchoColumna = 8;

    cout << "\n=== ALGORITMO " << algoritmo << " ===" << endl;

    // First row: the reference string.
    cout << left << setw(anchoNombre) << "Referencias";

    const IntDLLNode<PasoSimulacion*>* nodoPaso =
        historial.getHead();

    while (nodoPaso != nullptr) {

        cout << right << setw(anchoColumna)
             << nodoPaso->getInfo()->referencia;

        nodoPaso = nodoPaso->getNext();
    }

    cout << endl;

    // Print one row for each frame.
    for (int i = 0; i < cantidadFrames; i++) {

        cout << left << setw(anchoNombre)
             << ("FRAME " + to_string(i + 1));

        nodoPaso = historial.getHead();

        while (nodoPaso != nullptr) {

            PasoSimulacion* paso = nodoPaso->getInfo();

            const IntDLLNode<Frame>* nodoFrame =
                paso->estado.getHead();

            // Move to the frame that corresponds to this row.
            for (int j = 0; j < i; j++) {
                nodoFrame = nodoFrame->getNext();
            }

            Frame marco = nodoFrame->getInfo();

            if (marco.ocupado) {

                cout << right << setw(anchoColumna)
                     << marco.pagina;

            } else {

                cout << right << setw(anchoColumna)
                     << "-";
            }

            nodoPaso = nodoPaso->getNext();
        }

        cout << endl;
    }

    // Last row: page faults.
    cout << left << setw(anchoNombre)
         << "FALLOS DE PAGINA";

    nodoPaso = historial.getHead();

    while (nodoPaso != nullptr) {

        cout << right << setw(anchoColumna)
             << (nodoPaso->getInfo()->fallo ? "X" : "-");

        nodoPaso = nodoPaso->getNext();
    }

    cout << "\nTOTAL DE FALLOS DE PAGINA: "
         << fallos << endl;
}

/*
    simularFIFO(): simulates the FIFO algorithm.
    Empty frames are filled first. When memory is full,
    siguienteVictima points to the oldest page and moves
    in a circular way through the frames after each replacement.
    Prints the results table and frees the memory used.
*/
void simularFIFO(const DLList<int>& referencias, int cantidadFrames) {

    // Create the frames and the history.
    DLList<Frame*> marcos;
    DLList<PasoSimulacion*> historial;

    for (int i = 0; i < cantidadFrames; i++) {
        marcos.addToTail(new Frame());
    }

    // First frame that will be replaced.
    const IntDLLNode<Frame*>* siguienteVictima =
        marcos.getHead();

    int fallos = 0;

    const IntDLLNode<int>* nodoReferencia =
        referencias.getHead();

    // Go through all the references.
    while (nodoReferencia != nullptr) {

        int paginaActual = nodoReferencia->getInfo();
        bool encontrada = false;

        // 1. Check whether the page is already in memory.
        const IntDLLNode<Frame*>* nodoMarco =
            marcos.getHead();

        while (nodoMarco != nullptr) {

            Frame* marco = nodoMarco->getInfo();

            if (marco->ocupado &&
                marco->pagina == paginaActual) {

                encontrada = true;
                break;
            }

            nodoMarco = nodoMarco->getNext();
        }

        // 2. If the page is not in memory, a page fault occurs.
        if (!encontrada) {

            fallos++;
            bool cargada = false;

            // Look for an empty frame.
            nodoMarco = marcos.getHead();

            while (nodoMarco != nullptr) {

                Frame* marco = nodoMarco->getInfo();

                if (!marco->ocupado) {

                    marco->pagina = paginaActual;
                    marco->ocupado = true;

                    cargada = true;
                    break;
                }

                nodoMarco = nodoMarco->getNext();
            }

            // 3. Apply FIFO if memory is full.
            if (!cargada) {

                siguienteVictima->getInfo()->pagina =
                    paginaActual;

                siguienteVictima =
                    siguienteVictima->getNext();

                // Return to the first frame after the last one.
                if (siguienteVictima == nullptr) {
                    siguienteVictima = marcos.getHead();
                }
            }
        }

        // 4. Save the state after this reference.
        guardarPaso(historial, marcos,
                    paginaActual, !encontrada);

        nodoReferencia = nodoReferencia->getNext();
    }

    // Show the finished table.
    imprimirTabla("FIFO", historial, cantidadFrames, fallos);

    // Free the Frame objects.
    const IntDLLNode<Frame*>* nodoMarco = marcos.getHead();

    while (nodoMarco != nullptr) {

        delete nodoMarco->getInfo();
        nodoMarco = nodoMarco->getNext();
    }

    // Free the history.
    const IntDLLNode<PasoSimulacion*>* nodoPaso =
        historial.getHead();

    while (nodoPaso != nullptr) {

        delete nodoPaso->getInfo();
        nodoPaso = nodoPaso->getNext();
    }
}


/*
    distanciaProximoUso(): counts how many references ahead the page
    will be used again, starting from futuro (distance 1).
    Returns -1 if the page is not referenced again.
*/
int distanciaProximoUso(
    int pagina,
    const IntDLLNode<int>* futuro) {

    int distancia = 1;

    while (futuro != nullptr) {

        if (futuro->getInfo() == pagina) {
            return distancia;
        }

        futuro = futuro->getNext();
        distancia++;
    }

    return -1;
}


/*
    simularOptimo(): simulates the Optimal algorithm.
    Empty frames are filled first. When memory is full, the victim
    is the page whose next use is the farthest in the future.
    A page that is never used again is replaced immediately.
    Prints the results table and frees the memory used.
*/
void simularOptimo(const DLList<int>& referencias, int cantidadFrames) {

    DLList<Frame*> marcos;
    DLList<PasoSimulacion*> historial;

    // Create the empty frames.
    for (int i = 0; i < cantidadFrames; i++) {
        marcos.addToTail(new Frame());
    }

    int fallos = 0;

    const IntDLLNode<int>* actual =
        referencias.getHead();

    // Go through all the references.
    while (actual != nullptr) {

        int pagina = actual->getInfo();
        bool encontrada = false;

        Frame* libre = nullptr;

        const IntDLLNode<Frame*>* nodo =
            marcos.getHead();

        // Look for the page or the first empty frame.
        while (nodo != nullptr) {

            Frame* marco = nodo->getInfo();

            if (marco->ocupado && marco->pagina == pagina) {

                encontrada = true;
                break;
            }

            if (!marco->ocupado && libre == nullptr) {
                libre = marco;
            }

            nodo = nodo->getNext();
        }

        // The page is not in memory: page fault.
        if (!encontrada) {

            fallos++;

            // An empty frame is available.
            if (libre != nullptr) {

                libre->pagina = pagina;
                libre->ocupado = true;

            } else {

                // Select the victim page.
                Frame* victima = nullptr;
                int mayorDistancia = -1;

                nodo = marcos.getHead();

                while (nodo != nullptr) {

                    Frame* marco = nodo->getInfo();

                    // Look only at the references after the current one.
                    int distancia = distanciaProximoUso(
                        marco->pagina,
                        actual->getNext()
                    );

                    // The page will not be used again.
                    if (distancia == -1) {

                        victima = marco;
                        break;
                    }

                    // Keep the farthest future use.
                    if (distancia > mayorDistancia) {

                        mayorDistancia = distancia;
                        victima = marco;
                    }

                    nodo = nodo->getNext();
                }

                // Replace the selected page.
                victima->pagina = pagina;
            }
        }

        // Save the state of the frames.
        guardarPaso(historial, marcos,
                    pagina, !encontrada);

        actual = actual->getNext();
    }

    // Print the results.
    imprimirTabla("OPTIMO", historial,
                  cantidadFrames, fallos);

    // Free the memory of the frames.
    const IntDLLNode<Frame*>* nodoMarco =
        marcos.getHead();

    while (nodoMarco != nullptr) {

        delete nodoMarco->getInfo();
        nodoMarco = nodoMarco->getNext();
    }

    // Free the memory of the history.
    const IntDLLNode<PasoSimulacion*>* nodoPaso =
        historial.getHead();

    while (nodoPaso != nullptr) {

        delete nodoPaso->getInfo();
        nodoPaso = nodoPaso->getNext();
    }
}



/*
    simularLRU(): simulates the LRU algorithm.
    tiempo is the index of the current reference. Every time a page
    is loaded or used again, its frame stores tiempo in ultimoUso.
    When memory is full, the victim is the frame with the
    smallest ultimoUso (the least recently used page).
    Prints the results table and frees the memory used.
*/
void simularLRU(const DLList<int>& referencias, int cantidadFrames) {

    DLList<Frame*> marcos;
    DLList<PasoSimulacion*> historial;

    // Create the empty frames.
    for (int i = 0; i < cantidadFrames; i++) {
        marcos.addToTail(new Frame());
    }

    int fallos = 0;
    int tiempo = 0;

    const IntDLLNode<int>* actual =
        referencias.getHead();

    // Go through the references.
    while (actual != nullptr) {

        int pagina = actual->getInfo();
        bool encontrada = false;

        Frame* libre = nullptr;

        const IntDLLNode<Frame*>* nodo =
            marcos.getHead();

        // Look for the page or the first empty frame.
        while (nodo != nullptr) {

            Frame* marco = nodo->getInfo();

            if (marco->ocupado &&
                marco->pagina == pagina) {

                encontrada = true;

                // The page was used again: update its last use.
                marco->ultimoUso = tiempo;

                break;
            }

            if (!marco->ocupado && libre == nullptr) {
                libre = marco;
            }

            nodo = nodo->getNext();
        }

        // The page is not in memory: page fault.
        if (!encontrada) {

            fallos++;

            // An empty frame is available.
            if (libre != nullptr) {

                libre->pagina = pagina;
                libre->ocupado = true;
                libre->ultimoUso = tiempo;

            } else {

                // Select the least recently used page.
                Frame* victima =
                    marcos.getHead()->getInfo();

                nodo = marcos.getHead()->getNext();

                while (nodo != nullptr) {

                    Frame* marco = nodo->getInfo();

                    if (marco->ultimoUso <
                        victima->ultimoUso) {

                        victima = marco;
                    }

                    nodo = nodo->getNext();
                }

                // Replace the selected page.
                victima->pagina = pagina;
                victima->ultimoUso = tiempo;
            }
        }

        // Save the state of the memory.
        guardarPaso(historial, marcos,
                    pagina, !encontrada);

        // Move to the next reference.
        actual = actual->getNext();
        tiempo++;
    }

    // Print the results.
    imprimirTabla("LRU", historial,
                  cantidadFrames, fallos);

    // Free the memory of the frames.
    const IntDLLNode<Frame*>* nodoMarco =
        marcos.getHead();

    while (nodoMarco != nullptr) {

        delete nodoMarco->getInfo();
        nodoMarco = nodoMarco->getNext();
    }

    // Free the memory of the history.
    const IntDLLNode<PasoSimulacion*>* nodoPaso =
        historial.getHead();

    while (nodoPaso != nullptr) {

        delete nodoPaso->getInfo();
        nodoPaso = nodoPaso->getNext();
    }
}
