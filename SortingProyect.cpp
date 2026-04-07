/*
 * ST0245 - ESTRUCTURAS DE DATOS Y ALGORITMOS
 * Práctica I – Ordenamiento de grandes conjuntos de datos
 * Universidad EAFIT
 *
 * Implementa:
 *   1. QuickSort sobre vector<string>
 *   2. HeapSort usando un montículo binario
 *   3. Árbol AVL (inserción + recorrido inorden)
 *
 * Lee dataset.txt directamente (sin etapa de generación).
 * Maneja archivos UTF-16 LE eliminando la marca BOM y los caracteres \r.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>

using namespace std;

// ============================================================
//  UTILIDADES
// ============================================================

/**
 * Carga palabras desde un archivo hacia un vector.
 * Funciona con archivos UTF-8 y UTF-16 LE
 * (elimina la marca BOM y los caracteres \r).
 */
vector<string> loadDataset(const string& path)
{
    ifstream f(path, ios::binary);
    if (!f.is_open()) {
        cerr << "[ERROR] No se puede abrir: " << path << "\n";
        return {};
    }

    // Leer el archivo completo en un búfer de bytes.
    f.seekg(0, ios::end);
    streamsize size = f.tellg();
    f.seekg(0, ios::beg);
    vector<char> buf(size);
    f.read(buf.data(), size);
    f.close();

    // Detectar BOM UTF-16 LE: FF FE.
    bool utf16le = (size >= 2 &&
                    (unsigned char)buf[0] == 0xFF &&
                    (unsigned char)buf[1] == 0xFE);

    string text;
    if (utf16le) {
        // Cada unidad UTF-16 LE ocupa 2 bytes.
        // En palabras ASCII, el byte alto es 0; por ello se toma solo el byte bajo.
        text.reserve(size / 2);
        for (streamsize i = 2; i + 1 < size; i += 2) {
            unsigned char lo = (unsigned char)buf[i];
            unsigned char hi = (unsigned char)buf[i + 1];
            if (hi == 0 && lo != 0)
                text += (char)lo;
            else if (lo == '\n')
                text += '\n';
        }
    } else {
        text.assign(buf.begin(), buf.end());
    }

    // Separar por cualquier espacio en blanco o por terminadores CRLF.
    vector<string> words;
    words.reserve(100000);
    string word;
    for (char c : text) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            if (!word.empty()) {
                words.push_back(word);
                word.clear();
            }
        } else {
            word += c;
        }
    }
    if (!word.empty()) words.push_back(word);

    return words;
}

/**
 * Guarda un vector ordenado en un archivo de texto,
 * escribiendo una palabra por línea.
 */
void saveResult(const vector<string>& v, const string& path)
{
    ofstream f(path);
    if (!f.is_open()) {
        cerr << "[ERROR] No se puede escribir el archivo: " << path << "\n";
        return;
    }
    for (const auto& w : v) f << w << "\n";
    cout << "  Resultado guardado en: " << path << "\n";
}

/**
 * Verifica si un vector está ordenado en forma ascendente.
 */
bool isSorted(const vector<string>& v)
{
    for (size_t i = 1; i < v.size(); ++i)
        if (v[i] < v[i - 1]) return false;
    return true;
}

// ============================================================
//  1. QUICKSORT
//  Fuente: github.com/codigo404/Cpp-Data-structures-and-algorithms
//  Adaptado de int a string para ordenamiento alfabético.
// ============================================================

/**
 * Realiza la partición usando el primer elemento como pivote.
 * Los elementos menores que el pivote se desplazan hacia la izquierda.
 * Retorna la posición final del pivote.
 */
int particion(vector<string>& array, int inicio, int fin)
{
    string pivote = array[inicio];
    int i = inicio + 1;
    for (int j = i; j <= fin; j++) {
        if (array[j] < pivote) {
            swap(array[i], array[j]);
            i++;
        }
    }
    swap(array[inicio], array[i - 1]);
    return i - 1;
}

/**
 * Implementación recursiva de QuickSort.
 * Complejidad promedio: O(n log n)
 * Peor caso: O(n^2)
 */
void quickSort(vector<string>& arreglo, int inicio, int fin)
{
    if (inicio < fin) {
        int pivote = particion(arreglo, inicio, fin);
        quickSort(arreglo, inicio, pivote - 1);
        quickSort(arreglo, pivote + 1, fin);
    }
}

// ============================================================
//  2. HEAPSORT
// ============================================================

/**
 * Mantiene la propiedad de montículo máximo para el subárbol
 * cuya raíz se encuentra en el índice i.
 * tamanho representa el número de elementos activos en el montículo.
 */
void heapify(vector<string>& arreglo, int tamanho, int i)
{
    int largest = i;
    int left    = 2 * i + 1;
    int right   = 2 * i + 2;

    if (left  < tamanho && arreglo[left]  > arreglo[largest]) largest = left;
    if (right < tamanho && arreglo[right] > arreglo[largest]) largest = right;

    if (largest != i) {
        swap(arreglo[i], arreglo[largest]);
        heapify(arreglo, tamanho, largest);
    }
}

/**
 * HeapSort: construye un montículo máximo y extrae los elementos
 * uno a uno hasta completar el ordenamiento.
 * Complejidad: O(n log n) en todos los casos.
 */
void heapSort(vector<string>& arreglo)
{
    int tamanho = (int)arreglo.size();

    // Construir el montículo máximo. Complejidad: O(n).
    for (int i = tamanho / 2 - 1; i >= 0; i--)
        heapify(arreglo, tamanho, i);

    // Extraer los elementos del montículo uno por uno. Complejidad: O(n log n).
    for (int i = tamanho - 1; i > 0; i--) {
        swap(arreglo[0], arreglo[i]);
        heapify(arreglo, i, 0);
    }
}

// ============================================================
//  3. ÁRBOL AVL
// ============================================================

struct Nodo {
    string palabra;
    int    altura;
    Nodo*  izquierdo;
    Nodo*  derecho;

    explicit Nodo(const string& p)
        : palabra(p), altura(1), izquierdo(nullptr), derecho(nullptr) {}
};

int obtenerAltura(Nodo* nodo)
{
    return nodo ? nodo->altura : 0;
}

int obtenerBalance(Nodo* nodo)
{
    return nodo ? obtenerAltura(nodo->izquierdo) - obtenerAltura(nodo->derecho) : 0;
}

void actualizarAltura(Nodo* nodo)
{
    if (nodo)
        nodo->altura = 1 + max(obtenerAltura(nodo->izquierdo),
                               obtenerAltura(nodo->derecho));
}

Nodo* rotarDerecha(Nodo* y)
{
    Nodo* x  = y->izquierdo;
    Nodo* aux = x->derecho;
    x->derecho   = y;
    y->izquierdo = aux;
    actualizarAltura(y);
    actualizarAltura(x);
    return x;
}

Nodo* rotarIzquierda(Nodo* x)
{
    Nodo* y  = x->derecho;
    Nodo* aux = y->izquierdo;
    y->izquierdo = x;
    x->derecho   = aux;
    actualizarAltura(x);
    actualizarAltura(y);
    return y;
}

Nodo* insertar(Nodo* nodo, const string& palabra)
{
    // 1. Realizar la inserción normal de un árbol binario de búsqueda.
    if (!nodo) return new Nodo(palabra);
    if (palabra < nodo->palabra)
        nodo->izquierdo = insertar(nodo->izquierdo, palabra);
    else if (palabra > nodo->palabra)
        nodo->derecho = insertar(nodo->derecho, palabra);
    else
        return nodo;   // Si está duplicada, se ignora.

    // 2. Actualizar la altura del nodo actual.
    actualizarAltura(nodo);

    // 3. Rebalancear el árbol si es necesario.
    int balance = obtenerBalance(nodo);

    if (balance > 1  && palabra < nodo->izquierdo->palabra)   // Caso izquierda-izquierda.
        return rotarDerecha(nodo);
    if (balance < -1 && palabra > nodo->derecho->palabra)     // Caso derecha-derecha.
        return rotarIzquierda(nodo);
    if (balance > 1  && palabra > nodo->izquierdo->palabra) { // Caso izquierda-derecha.
        nodo->izquierdo = rotarIzquierda(nodo->izquierdo);
        return rotarDerecha(nodo);
    }
    if (balance < -1 && palabra < nodo->derecho->palabra) {   // Caso derecha-izquierda.
        nodo->derecho = rotarDerecha(nodo->derecho);
        return rotarIzquierda(nodo);
    }
    return nodo;
}

void recorridoInorden(Nodo* nodo, vector<string>& resultado)
{
    if (!nodo) return;
    recorridoInorden(nodo->izquierdo, resultado);
    resultado.push_back(nodo->palabra);
    recorridoInorden(nodo->derecho, resultado);
}

void liberarArbol(Nodo* nodo)
{
    if (!nodo) return;
    liberarArbol(nodo->izquierdo);
    liberarArbol(nodo->derecho);
    delete nodo;
}

// ============================================================
//  ESTIMACIÓN DE MEMORIA
// ============================================================

void imprimirMemoria(size_t n, size_t nUnicos)
{
    const size_t bytesString  = sizeof(string);
    const size_t memVector    = n * bytesString + sizeof(vector<string>);
    const size_t tamNodo      = sizeof(Nodo);
    const size_t memArbol     = nUnicos * tamNodo;

    cout << "\n--- Estimacion de memoria ---\n";
    cout << left
              << setw(30) << "QuickSort (vector)"
              << memVector / 1024 << " KB"
              << "  (" << bytesString << " B/string, " << n << " elementos)\n"
              << setw(30) << "HeapSort  (vector)"
              << memVector / 1024 << " KB"
              << "  (" << bytesString << " B/string, " << n << " elementos)\n"
              << setw(30) << "Arbol AVL (nodos)"
              << memArbol / 1024 << " KB"
              << "  (" << tamNodo << " B/nodo, " << nUnicos << " palabras unicas)\n";
}

// ============================================================
//  ANÁLISIS COMPARATIVO
// ============================================================

void imprimirAnalisis(double tQuick, double tHeap, double tAVL)
{
    double      tiempos[3] = { tQuick, tHeap, tAVL };
    const char* nombres[3] = { "QuickSort", "HeapSort", "Arbol AVL" };
    int         orden[3]   = { 0, 1, 2 };

    // Ordenar los índices por tiempo (tres elementos, método burbuja).
    if (tiempos[orden[0]] > tiempos[orden[1]]) swap(orden[0], orden[1]);
    if (tiempos[orden[1]] > tiempos[orden[2]]) swap(orden[1], orden[2]);
    if (tiempos[orden[0]] > tiempos[orden[1]]) swap(orden[0], orden[1]);

    cout << "\n========================================\n";
    cout << "        ANALISIS COMPARATIVO\n";
    cout << "========================================\n";

    cout << "\n[Complejidad algoritmica]\n";
    cout << "  QuickSort  : Promedio O(n log n) | Peor caso O(n^2) | Espacio O(log n)\n";
    cout << "  HeapSort   : Siempre O(n log n)                       | Espacio O(1)\n";
    cout << "  Arbol AVL  : Insercion O(n log n) | Inorden O(n)      | Espacio O(n)\n";

    cout << "\n[Tiempos de ejecucion reales]\n";
    cout << fixed << setprecision(4);
    cout << "  QuickSort  : " << tQuick << " ms\n";
    cout << "  HeapSort   : " << tHeap  << " ms\n";
    cout << "  Arbol AVL  : " << tAVL   << " ms\n";

    cout << "\n  Clasificacion (mas rapido a mas lento):\n";
    for (int k = 0; k < 3; ++k)
        cout << "    " << (k + 1) << ". " << nombres[orden[k]]
             << "  (" << tiempos[orden[k]] << " ms)\n";

    cout << "\n[Discusion]\n"
"  * QuickSort suele ser el mas rapido debido a su excelente localidad de cache:\n"
"    accede al vector de forma secuencial, aprovechando eficientemente la cache del CPU.\n"
"    Su debilidad es el peor caso O(n^2) cuando los datos ya estan ordenados, pero en\n"
"    un conjunto de datos aleatorio predomina el comportamiento promedio.\n\n"
"  * HeapSort garantiza O(n log n) en todos los casos, sin entradas desfavorables.\n"
"    Sin embargo, heapify salta entre los indices i -> 2i+1 -> 2i+2, que se encuentran\n"
"    alejados en memoria para n grande, ocasionando fallos de cache con frecuencia.\n"
"    Por ello, en la practica suele ser entre 2 y 3 veces mas lento que QuickSort.\n\n"
"  * El arbol AVL presenta una mayor sobrecarga por operacion: cada insercion reserva\n"
"    un nodo en el heap, recorre punteros y puede desencadenar rotaciones. Su principal\n"
"    ventaja consiste en mantener el orden de forma dinamica, sin requerir una etapa\n"
"    separada de ordenamiento cuando los datos llegan de manera incremental.\n\n"
"  * La notacion Big-O oculta constantes y efectos de la jerarquia de memoria.\n"
"    Dos algoritmos O(n log n) pueden diferir considerablemente en tiempo real debido\n"
"    al comportamiento de la cache y a la prediccion de saltos del hardware.\n";

    cout << "\n[Conclusion]\n"
"  Para ordenar 100.000 palabras en una sola ejecucion:\n"
"    -> QuickSort sobre un vector es la mejor opcion practica.\n"
"  HeapSort es recomendable cuando se requiere una cota garantizada en el peor caso.\n"
"  El arbol AVL es adecuado cuando los datos se insertan y consultan dinamicamente\n"
"  (por ejemplo: diccionarios en tiempo real, motores de autocompletado o mapas ordenados).\n";

    cout << "========================================\n\n";
}

// ============================================================
//  EJECUCIÓN INDIVIDUAL
// ============================================================

void ejecutarQuickSort(const vector<string>& base)
{
    using Clock = chrono::high_resolution_clock;
    using Ms    = chrono::duration<double, milli>;

    cout << "\n========================================\n";
    cout << "             QUICKSORT\n";
    cout << "========================================\n";

    vector<string> qs = base;
    auto t0 = Clock::now();
    quickSort(qs, 0, (int)qs.size() - 1);
    auto t1 = Clock::now();
    double t = Ms(t1 - t0).count();

    cout << "  Palabras ordenadas : " << qs.size() << "\n";
    cout << "  Orden correcto     : " << (isSorted(qs) ? "SI" : "NO") << "\n";
    cout << fixed << setprecision(4);
    cout << "  Tiempo             : " << t << " ms\n";

    const size_t mem = qs.size() * sizeof(string) + sizeof(vector<string>);
    cout << "  Memoria (est.)     : " << mem / 1024 << " KB"
         << "  (" << sizeof(string) << " B/string)\n";

    saveResult(qs, "resultado_quicksort.txt");

    cout << "\n[Complejidad]\n"
            "  Promedio  : O(n log n)\n"
            "  Peor caso : O(n^2)  -- ocurre con entrada ya ordenada\n"
            "  Espacio   : O(log n) en la pila de llamadas\n";
    cout << "\n[Conclusion]\n"
            "  QuickSort es, en la practica, el metodo mas rapido para datos aleatorios\n"
            "  gracias a su excelente localidad de cache (acceso secuencial al vector).\n"
            "  En esta implementacion, el pivote se toma en la primera posicion, lo cual\n"
            "  resulta eficiente con datos desordenados, pero puede degradarse a O(n^2)\n"
            "  cuando el arreglo ya se encuentra ordenado.\n";
    cout << "========================================\n";
}

void ejecutarHeapSort(const vector<string>& base)
{
    using Clock = chrono::high_resolution_clock;
    using Ms    = chrono::duration<double, milli>;

    cout << "\n========================================\n";
    cout << "             HEAPSORT\n";
    cout << "========================================\n";

    vector<string> hs = base;
    auto t0 = Clock::now();
    heapSort(hs);
    auto t1 = Clock::now();
    double t = Ms(t1 - t0).count();

    cout << "  Palabras ordenadas : " << hs.size() << "\n";
    cout << "  Orden correcto     : " << (isSorted(hs) ? "SI" : "NO") << "\n";
    cout << fixed << setprecision(4);
    cout << "  Tiempo             : " << t << " ms\n";

    const size_t mem = hs.size() * sizeof(string) + sizeof(vector<string>);
    cout << "  Memoria (est.)     : " << mem / 1024 << " KB"
         << "  (" << sizeof(string) << " B/string, en sitio)\n";

    saveResult(hs, "resultado_heapsort.txt");

    cout << "\n[Complejidad]\n"
            "  Todos los casos : O(n log n)  -- garantizado, sin entradas desfavorables\n"
            "  Espacio         : O(1)        -- ordena en sitio dentro del vector\n";
    cout << "\n[Conclusion]\n"
            "  HeapSort garantiza O(n log n) sin importar el orden de entrada, lo que\n"
            "  lo hace confiable en sistemas de tiempo real o contextos criticos.\n"
            "  Su principal desventaja es el comportamiento desfavorable de la cache:\n"
            "  heapify recorre posiciones alejadas en memoria, lo que incrementa los\n"
            "  fallos de cache cuando el numero de elementos es grande.\n";
    cout << "========================================\n";
}

void ejecutarArbolAVL(const vector<string>& base)
{
    using Clock = chrono::high_resolution_clock;
    using Ms    = chrono::duration<double, milli>;

    cout << "\n========================================\n";
    cout << "             ARBOL AVL\n";
    cout << "========================================\n";

    Nodo* raiz = nullptr;
    auto t0 = Clock::now();
    for (const auto& w : base)
        raiz = insertar(raiz, w);

    vector<string> resultado;
    resultado.reserve(base.size());
    recorridoInorden(raiz, resultado);
    auto t1 = Clock::now();
    double t = Ms(t1 - t0).count();

    cout << "  Palabras insertadas : " << base.size() << "\n";
    cout << "  Palabras unicas     : " << resultado.size() << "\n";
    cout << "  Orden correcto      : " << (isSorted(resultado) ? "SI" : "NO") << "\n";
    cout << fixed << setprecision(4);
    cout << "  Tiempo              : " << t << " ms\n";

    const size_t mem = resultado.size() * sizeof(Nodo);
    cout << "  Memoria (est.)      : " << mem / 1024 << " KB"
         << "  (" << sizeof(Nodo) << " B/nodo)\n";

    saveResult(resultado, "resultado_avl.txt");
    liberarArbol(raiz);

    cout << "\n[Complejidad]\n"
            "  Insercion de n palabras : O(n log n)\n"
            "  Recorrido inorden       : O(n)\n"
            "  Espacio                 : O(n) -- un nodo por palabra unica\n";
    cout << "\n[Conclusion]\n"
            "  El arbol AVL es el mas lento para ordenamiento por lotes debido a la\n"
            "  sobrecarga asociada a la reserva de memoria por nodo, al recorrido de\n"
            "  punteros y a las rotaciones necesarias para mantener el balance.\n"
            "  Su principal fortaleza es conservar el orden de forma dinamica, lo cual\n"
            "  resulta util en diccionarios en tiempo real, motores de autocompletado\n"
            "  y estructuras de mapa ordenado.\n";
    cout << "========================================\n";
}

// ============================================================
//  FUNCIÓN PRINCIPAL
// ============================================================

int main()
{
    const string DATASET = "dataset.txt";

    cout << "=== Cargando dataset ===\n";
    vector<string> base = loadDataset(DATASET);

    if (base.empty()) {
        cerr << "[ERROR] dataset.txt esta vacio o no se pudo leer.\n";
        return 1;
    }
    cout << "[INFO] " << base.size() << " palabras cargadas.\n";

    // ---- Menú principal ----
    cout << "\n----------------------------------------\n";
    cout << "  Selecciona el modo de ejecucion:\n";
    cout << "  1. Solo QuickSort\n";
    cout << "  2. Solo HeapSort\n";
    cout << "  3. Solo Arbol AVL\n";
    cout << "  4. Ejecutar todos (con analisis comparativo)\n";
    cout << "----------------------------------------\n";
    cout << "  Opcion: ";

    int opcion;
    cin >> opcion;

    if (opcion == 1) {
        ejecutarQuickSort(base);

    } else if (opcion == 2) {
        ejecutarHeapSort(base);

    } else if (opcion == 3) {
        ejecutarArbolAVL(base);

    } else if (opcion == 4) {
        using Clock = chrono::high_resolution_clock;
        using Ms    = chrono::duration<double, milli>;

        // Ejecutar QuickSort.
        cout << "\n=== QuickSort ===\n";
        vector<string> qs = base;
        auto t0 = Clock::now();
        quickSort(qs, 0, (int)qs.size() - 1);
        auto t1 = Clock::now();
        double tQuick = Ms(t1 - t0).count();
        cout << "  Orden correcto: " << (isSorted(qs) ? "SI" : "NO")
             << "  |  Tiempo: " << fixed << setprecision(4) << tQuick << " ms\n";
        saveResult(qs, "resultado_quicksort.txt");

        // Ejecutar HeapSort.
        cout << "\n=== HeapSort ===\n";
        vector<string> hs = base;
        auto t2 = Clock::now();
        heapSort(hs);
        auto t3 = Clock::now();
        double tHeap = Ms(t3 - t2).count();
        cout << "  Orden correcto: " << (isSorted(hs) ? "SI" : "NO")
             << "  |  Tiempo: " << fixed << setprecision(4) << tHeap << " ms\n";
        saveResult(hs, "resultado_heapsort.txt");

        // Ejecutar Árbol AVL.
        cout << "\n=== Arbol AVL ===\n";
        Nodo* raiz = nullptr;
        auto t4 = Clock::now();
        for (const auto& w : base)
            raiz = insertar(raiz, w);
        vector<string> palabrasOrdenadas;
        palabrasOrdenadas.reserve(base.size());
        recorridoInorden(raiz, palabrasOrdenadas);
        auto t5 = Clock::now();
        double tAVL = Ms(t5 - t4).count();
        cout << "  Orden correcto: " << (isSorted(palabrasOrdenadas) ? "SI" : "NO")
             << "  |  Tiempo: " << fixed << setprecision(4) << tAVL << " ms"
             << "  |  Palabras unicas: " << palabrasOrdenadas.size() << "\n";
        saveResult(palabrasOrdenadas, "resultado_avl.txt");
        liberarArbol(raiz);

        imprimirMemoria(base.size(), palabrasOrdenadas.size());
        imprimirAnalisis(tQuick, tHeap, tAVL);

    } else {
        cerr << "[ERROR] Opcion invalida. Elige 1, 2, 3 o 4.\n";
        return 1;
    }

    return 0;
}
