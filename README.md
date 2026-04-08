# 📊 Sorting Large Dataset — ST0245
**Estructuras de Datos y Algoritmos · Universidad EAFIT · Feb 2026**

Implementación en C++ de tres estrategias de ordenamiento aplicadas sobre un dataset de **100,000 palabras en inglés**, con análisis comparativo de tiempo de ejecución, uso de memoria y complejidad algorítmica.

---

## 📋 Tabla de Contenidos

- [Descripción](#descripción)
- [Algoritmos Implementados](#algoritmos-implementados)
- [Estructura del Proyecto](#estructura-del-proyecto)
- [Requisitos](#requisitos)
- [Compilación y Ejecución](#compilación-y-ejecución)
- [Análisis de Complejidad](#análisis-de-complejidad)
- [Análisis de Memoria](#análisis-de-memoria)
- [Resultados y Conclusiones](#resultados-y-conclusiones)

---

## Descripción

El programa ordena alfabéticamente una colección de 100,000 palabras en inglés usando tres estrategias distintas, cada una basada en una estructura de datos diferente. El objetivo es comparar el comportamiento práctico de los algoritmos frente a grandes volúmenes de datos y contrastar los resultados con la teoría de complejidad algorítmica (Big O).

El dataset (`dataset.txt`) fue derivado del archivo `words_alpha.txt` con palabras aleatorias seleccionadas aleatoriamente. El programa maneja archivos en codificación **UTF-8** y **UTF-16 LE** (incluyendo la detección y eliminación del BOM).

---

## Algoritmos Implementados

### 1. QuickSort sobre `std::vector<string>`

QuickSort es un algoritmo de ordenamiento basado en la estrategia **divide y vencerás**. Funciona eligiendo un elemento llamado **pivote** y reorganizando el arreglo de forma que todos los elementos menores queden a su izquierda y los mayores a su derecha. Luego se repite el proceso recursivamente sobre cada mitad.

**Decisiones de implementación:**
- El pivote se toma como el **primer elemento** del segmento actual.
- La partición usa dos índices (`i` y `j`) para mover los elementos menores hacia la izquierda en una sola pasada.
- Se implementó desde cero sin usar `std::sort`.

**Ventaja:** Excelente localidad de caché — accede al vector de forma secuencial, aprovechando eficientemente la memoria caché del CPU.

**Desventaja:** Si el arreglo ya está ordenado, el pivote siempre será el menor o mayor elemento, degenerando a O(n²).

---

### 2. HeapSort usando un montículo binario

HeapSort se basa en una estructura llamada **max-heap** — un árbol binario donde cada nodo es mayor que sus hijos. El árbol se representa directamente dentro del `vector` usando aritmética de índices:

```
hijo izquierdo de i  →  2i + 1
hijo derecho de i    →  2i + 2
```

El algoritmo opera en dos fases:
1. **Construcción del heap** — convierte el vector desordenado en un max-heap válido. O(n).
2. **Extracción repetida** — intercambia la raíz (el mayor) con el último elemento, reduce el heap en 1 y repara la raíz con `heapify`. O(n log n).

**Ventaja:** Garantiza O(n log n) en **todos** los casos, sin entradas desfavorables.

**Desventaja:** `heapify` accede a posiciones `i → 2i+1 → 2i+2` que están alejadas en memoria para n grande, ocasionando más fallos de caché que QuickSort.

---

### 3. Árbol AVL (inserción + recorrido inorden)

El AVL es un **árbol binario de búsqueda autobalanceado**. A diferencia de un BST normal, el AVL garantiza que la diferencia de alturas entre el subárbol izquierdo y derecho de cualquier nodo nunca supere 1, mediante **rotaciones** automáticas después de cada inserción.

**Factor de balance:**
```
balance = altura(izquierdo) - altura(derecho)
Válido:   -1, 0, 1
Inválido: ≤ -2 o ≥ 2  →  se aplica rotación
```

**Cuatro casos de rotación:**

| Caso | Condición | Solución |
|---|---|---|
| Izquierda-Izquierda (LL) | balance > 1 y palabra < hijo izquierdo | Rotar derecha |
| Derecha-Derecha (RR) | balance < -1 y palabra > hijo derecho | Rotar izquierda |
| Izquierda-Derecha (LR) | balance > 1 y palabra > hijo izquierdo | Rotar izq. + der. |
| Derecha-Izquierda (RL) | balance < -1 y palabra < hijo derecho | Rotar der. + izq. |

El ordenamiento se obtiene mediante un **recorrido inorden** (izquierda → raíz → derecha), que en un BST siempre produce los elementos en orden ascendente.

**Nota:** El AVL elimina palabras duplicadas — solo almacena palabras únicas.

**Ventaja:** Mantiene el orden de forma dinámica. Ideal para inserciones y consultas intercaladas.

**Desventaja:** Mayor sobrecarga por operación — cada inserción reserva memoria dinámica (`new Nodo`), recorre punteros y puede desencadenar rotaciones.

---

## Estructura del Proyecto

```
📁 proyecto/
├── SortingProyect.cpp     # Código fuente principal
├── dataset.txt            # Dataset de 100,000 palabras (requerido)
├── resultado_quicksort.txt  # Generado al ejecutar
├── resultado_heapsort.txt   # Generado al ejecutar
├── resultado_avl.txt        # Generado al ejecutar
└── README.md
```

---

## Requisitos

- Compilador C++17 o superior (`g++`, `clang++`, MSVC)
- Archivo `dataset.txt` en el mismo directorio que el ejecutable

---

## Compilación y Ejecución

```bash
# Compilar
g++ -std=c++17 -O2 -o sorting SortingProyect.cpp

# Ejecutar
./sorting
```

Al ejecutar, el programa muestra un menú:

```
----------------------------------------
  Selecciona el modo de ejecucion:
  1. Solo QuickSort
  2. Solo HeapSort
  3. Solo Arbol AVL
  4. Ejecutar todos (con analisis comparativo)
----------------------------------------
```

La opción **4** ejecuta los tres algoritmos y muestra un análisis comparativo completo de tiempos, memoria y complejidad.

---

## Análisis de Complejidad

| Algoritmo | Caso promedio | Peor caso | Espacio extra |
|---|---|---|---|
| QuickSort | O(n log n) | O(n²) — entrada ya ordenada | O(log n) en la pila |
| HeapSort | O(n log n) | O(n log n) — siempre garantizado | O(1) — en sitio |
| Árbol AVL | O(n log n) inserción + O(n) inorden | O(n log n) — siempre garantizado | O(n) — un nodo por palabra única |

**¿Por qué la teoría a veces difiere de la práctica?**

La notación Big-O oculta constantes y efectos de la jerarquía de memoria. Dos algoritmos O(n log n) pueden diferir considerablemente en tiempo real debido al comportamiento de la caché y a la predicción de saltos del hardware. QuickSort suele superar a HeapSort en la práctica precisamente por su mejor localidad de caché, aunque ambos tengan la misma complejidad teórica promedio.

---

## Análisis de Memoria

La estimación de memoria se basa en el tamaño de las estructuras usadas:

| Estructura | Estimación |
|---|---|
| `vector<string>` (QuickSort / HeapSort) | `n × sizeof(string)` bytes |
| Árbol AVL | `n_únicos × sizeof(Nodo)` bytes |

`sizeof(Nodo)` incluye: `string palabra` + `int altura` + dos punteros (`Nodo* izquierdo`, `Nodo* derecho`).

QuickSort y HeapSort operan **en sitio** sobre el mismo vector — no requieren estructuras adicionales significativas. El AVL en cambio reserva memoria dinámica individual para cada nodo, lo que incrementa la fragmentación de memoria y los fallos de caché.

---

## Resultados y Conclusiones

**¿Qué algoritmo fue el más rápido?**

En la práctica, QuickSort fue el más rápido para ordenar el dataset de 100,000 palabras, seguido por HeapSort y finalmente el AVL.

**Conclusiones por algoritmo:**

**QuickSort** es la mejor opción para ordenamiento por lotes de datos aleatorios. Su ventaja principal es la excelente localidad de caché. Su riesgo es el peor caso O(n²) con datos ya ordenados, mitigable con estrategias como pivote aleatorio o mediana de tres.

**HeapSort** es recomendable cuando se requiere una cota garantizada en el peor caso, por ejemplo en sistemas de tiempo real o contextos críticos donde O(n²) es inaceptable.

**Árbol AVL** es el más adecuado cuando los datos se insertan y consultan dinámicamente — diccionarios en tiempo real, motores de autocompletado o estructuras de mapa ordenado. Para ordenamiento puro por lotes es la opción menos eficiente debido a la sobrecarga de memoria dinámica y rotaciones.

---

*ST0245 — Estructuras de Datos y Algoritmos · Universidad EAFIT · 2026*
