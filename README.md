# Simulador de algoritmos de reemplazo de páginas

**Proyecto #2 — CPEN-452 Sistemas Operativos**
Universidad Ana G. Méndez, Recinto de Gurabo

**Autores:** Jovan Medina Canals · Yean G. Bobet Torres

Simulador de consola en C++ que compara tres algoritmos de reemplazo de páginas de memoria virtual: **FIFO**, **Óptimo (OPT)** y **LRU**. Los tres se ejecutan con la misma cadena de referencias y la misma cantidad de marcos, y muestran el estado de la memoria después de cada referencia junto con el total de fallos de página.

---

## Contenido

- [Descripción](#descripción)
- [Algoritmos implementados](#algoritmos-implementados)
- [Estructura del repositorio](#estructura-del-repositorio)
- [Compilación y ejecución](#compilación-y-ejecución)
- [Ejemplo de ejecución](#ejemplo-de-ejecución)
- [Resultados](#resultados)
- [Diagramas de flujo](#diagramas-de-flujo)

---

## Descripción

Cuando un proceso solicita una página que no está en memoria física ocurre un **fallo de página**. Si no quedan marcos libres, el sistema operativo debe escoger una página víctima para reemplazarla. El criterio que use para escogerla determina cuántos fallos se producen.

El simulador:

- Recibe una cadena de **5 a 25 referencias** en una sola línea, separadas por espacios.
- Permite escoger entre **1 y 7 marcos** de memoria.
- Valida cada entrada y repite la pregunta si el dato no es válido.
- Ejecuta FIFO, Óptimo y LRU de forma independiente, cada uno comenzando con los marcos vacíos.
- Imprime una tabla horizontal por algoritmo con el contenido de cada marco, los fallos (`X`) y el total de fallos.

Todas las estructuras de almacenamiento (referencias, marcos e historial) usan una **lista doblemente enlazada genérica** (`DLList<T>`), sin `vector` ni `set`.

## Algoritmos implementados

| Algoritmo | Página que reemplaza | Cómo se implementó |
|---|---|---|
| **FIFO** | La que lleva más tiempo en memoria | Un puntero `siguienteVictima` recorre los marcos de forma circular y avanza solo cuando hay un reemplazo. |
| **Óptimo** | La que tardará más en volver a usarse (o que no se vuelve a usar) | `distanciaProximoUso()` recorre las referencias futuras; una página que no vuelve a aparecer se reemplaza de inmediato. |
| **LRU** | La que lleva más tiempo sin usarse | Cada marco guarda `ultimoUso`; se reemplaza el marco con el valor más bajo. Los aciertos actualizan ese valor. |

## Estructura del repositorio

```
OS-Proyecto2-MemoriaVirtual/
├── main.cpp                      # Menú, lectura y validación de datos
├── headers/
│   ├── DLList.h                  # Lista doblemente enlazada genérica
│   ├── IntDLLNode.h              # Nodo de la lista
│   ├── Frame.h                   # Marco de memoria (pagina, ocupado, ultimoUso)
│   └── PageReplacement.h         # Declaración de FIFO, Óptimo y LRU
├── Implementations/
│   ├── DLList.tpp
│   ├── IntDLLNode.tpp
│   └── PageReplacement.cpp       # Algoritmos, historial y tabla de resultados
└── Flowcharts/
    ├── pdf/                      # Diagramas de flujo en PDF
    └── svg/                      # Diagramas de flujo en SVG
```

## Compilación y ejecución

Requiere un compilador de C++ (probado con `g++`). No usa bibliotecas externas.

```bash
mkdir -p output
g++ -Wall -Wextra -g3 main.cpp Implementations/PageReplacement.cpp -o output/main
./output/main
```

## Ejemplo de ejecución

Entrada: referencias `0 1 2 3 0 1 4 0 1 2 3 4` con **3 marcos**.

```
=== CONFIGURACION ===
Referencias: 0 1 2 3 0 1 4 0 1 2 3 4
Total de referencias: 12
Numero de frames: 3

=== ALGORITMO FIFO ===
Referencias               0       1       2       3       0       1       4       0       1       2       3       4
FRAME 1                   0       0       0       3       3       3       4       4       4       4       4       4
FRAME 2                   -       1       1       1       0       0       0       0       0       2       2       2
FRAME 3                   -       -       2       2       2       1       1       1       1       1       3       3
FALLOS DE PAGINA          X       X       X       X       X       X       X       -       -       X       X       -
TOTAL DE FALLOS DE PAGINA: 9
```

El programa imprime a continuación las tablas de Óptimo y LRU con el mismo formato.

## Resultados

Con la cadena `0 1 2 3 0 1 4 0 1 2 3 4`:

| Algoritmo | 3 marcos | 4 marcos |
|---|:---:|:---:|
| FIFO | 9 | **10** |
| Óptimo | 7 | 6 |
| LRU | 10 | 8 |

- **Óptimo** obtiene la menor cantidad de fallos en ambos casos. Sirve como referencia teórica porque requiere conocer las referencias futuras.
- **FIFO** aumenta de 9 a 10 fallos al pasar de 3 a 4 marcos: es la **anomalía de Belady**. Óptimo y LRU no la presentan.

## Diagramas de flujo

Cada diagrama tiene su versión en PDF en [`Flowcharts/pdf`](Flowcharts/pdf).

**Símbolos:** óvalo = inicio/fin · paralelogramo = entrada/salida · rectángulo = proceso · rombo = decisión · rectángulo con barras laterales = llamada a otra función (tiene su propio diagrama).

### Programa principal

#### `main()`
Muestra el menú, pide los datos, ejecuta los tres algoritmos y vuelve al menú hasta que el usuario sale.

![main](Flowcharts/svg/01_main.svg)

### Entrada y validación

#### `leerEntero()`
Pide un entero dentro de un rango y repite la pregunta hasta que el dato sea válido.

![leerEntero](Flowcharts/svg/02_leerEntero.svg)

#### `convertirEntero()`
Convierte el texto a entero y rechaza entradas como `12a` o `3 4`.

![convertirEntero](Flowcharts/svg/03_convertirEntero.svg)

#### `leerReferencias()`
Lee la cadena completa en una línea y acepta solo de 5 a 25 enteros.

![leerReferencias](Flowcharts/svg/04_leerReferencias.svg)

### Algoritmos de reemplazo

#### `simularFIFO()`
![simularFIFO](Flowcharts/svg/05_simularFIFO.svg)

#### `simularOptimo()`
![simularOptimo](Flowcharts/svg/06_simularOptimo.svg)

#### `distanciaProximoUso()`
Función auxiliar de Óptimo: cuenta cuántas referencias faltan para el próximo uso de una página, o retorna −1 si no se vuelve a usar.

![distanciaProximoUso](Flowcharts/svg/07_distanciaProximoUso.svg)

#### `simularLRU()`
![simularLRU](Flowcharts/svg/08_simularLRU.svg)

### Registro y presentación de resultados

#### `guardarPaso()`
Guarda una copia por valor del estado de los marcos después de cada referencia.

![guardarPaso](Flowcharts/svg/09_guardarPaso.svg)

#### `imprimirTabla()`
Recorre el historial e imprime la tabla de resultados de cada algoritmo.

![imprimirTabla](Flowcharts/svg/10_imprimirTabla.svg)

---

## Referencias

- A. Silberschatz, P. B. Galvin y G. Gagne, *Operating System Concepts*, 10.ª ed. Wiley, 2018, cap. 10.
- R. H. Arpaci-Dusseau y A. C. Arpaci-Dusseau, *Operating Systems: Three Easy Pieces*. Arpaci-Dusseau Books, 2018, cap. 22. https://www.ostep.org
- L. A. Belady, R. A. Nelson y G. S. Shedler, "An anomaly in space-time characteristics of certain programs running in a paging machine," *Communications of the ACM*, vol. 12, no. 6, pp. 349–353, 1969.
