#include <algorithm>
#include <chrono>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "include/CSVReader.h"
#include "include/IndexManager.h"
#include "include/SearchManager.h"
#include "include/SortManager.h"
#include "include/ExportManager.h"

using namespace std;
using namespace chrono;

// esta funcion solo imprime los datos de un alojamiento encontrado
void mostrarListing(const Listing &listing)
{
    cout << "ID: " << listing.id << endl;
    cout << "Nombre: " << listing.name << endl;
    cout << "Host ID: " << listing.hostId << endl;
    cout << "Host verificado: " << listing.hostIdentityVerified << endl;
    cout << "Host: " << listing.hostName << endl;
    cout << "Zona: " << listing.neighbourhoodGroup << endl;
    cout << "Barrio: " << listing.neighbourhood << endl;
    cout << "Pais: " << listing.country << endl;
    cout << "Tipo: " << listing.roomType << endl;
    cout << "Precio: " << listing.price << endl;
    cout << "Noches minimas: " << listing.minimumNights << endl;
    cout << "Numero de resenas: " << listing.numberOfReviews << endl;
    cout << "Calificacion: " << listing.reviewRateNumber << endl;
    cout << "Disponibilidad: " << listing.availability365 << endl;
    cout << "Coordenadas: " << listing.lat << ", " << listing.lon << endl;

    // muestro solo una parte de las reglas para que la consola no se llene demasiado
    if (!listing.houseRules.empty())
    {
        cout << "Reglas: " << listing.houseRules.substr(0, 120);

        if (listing.houseRules.size() > 120)
        {
            cout << "...";
        }

        cout << endl;
    }
    else
    {
        cout << "Reglas: sin datos" << endl;
    }
}

void mostrarPrimerosResultados(const vector<Listing> &listings, const vector<int> &positions, int limit)
{
    // muestro solo algunos resultados para que la salida sea facil de leer
    int total = min(limit, static_cast<int>(positions.size()));

    for (int i = 0; i < total; i++)
    {
        cout << endl;
        cout << "Resultado " << i + 1 << ":" << endl;
        mostrarListing(listings[static_cast<size_t>(positions[i])]);
    }
}

long long elapsedUs(high_resolution_clock::time_point start,
                    high_resolution_clock::time_point end)
{
    // convierto la diferencia de tiempo a microsegundos
    return duration_cast<microseconds>(end - start).count();
}

vector<Listing> crearSubconjunto(const vector<Listing> &listings, int amount)
{
    // tomo los primeros n registros para simular datasets de diferentes tamanos
    int realAmount = min(amount, static_cast<int>(listings.size()));
    return vector<Listing>(listings.begin(), listings.begin() + realAmount);
}

void simularSubconjunto(const vector<Listing> &originalListings, int amount)
{
    // esta simulacion sirve para comparar tiempos con 100, 1000, 10000 y todos los registros
    vector<Listing> subset = crearSubconjunto(originalListings, amount);

    auto indexStart = high_resolution_clock::now();
    IndexManager subsetIndex;
    subsetIndex.buildIndex(subset);
    auto indexEnd = high_resolution_clock::now();

    auto searchStart = high_resolution_clock::now();
    vector<int> partialResults = SearchManager::searchPartialRabinKarp(subset, "park");
    auto searchEnd = high_resolution_clock::now();

    auto filterStart = high_resolution_clock::now();
    vector<int> priceResults = SearchManager::filterByPriceRange(subset, 100, 300);
    auto filterEnd = high_resolution_clock::now();

    auto sortStart = high_resolution_clock::now();
    SortManager::quickSort(priceResults, subset, SortManager::PRICE, true);
    auto sortEnd = high_resolution_clock::now();

    cout << "Subconjunto " << subset.size() << " registros -> ";
    cout << "indexacion: " << elapsedUs(indexStart, indexEnd) << " us, ";
    cout << "busqueda parcial: " << elapsedUs(searchStart, searchEnd) << " us (" << partialResults.size() << " resultados), ";
    cout << "filtro precio: " << elapsedUs(filterStart, filterEnd) << " us (" << priceResults.size() << " resultados), ";
    cout << "quicksort: " << elapsedUs(sortStart, sortEnd) << " us" << endl;
}

void ejecutarBusquedaPorId(const vector<Listing> &listings, const IndexManager &indexManager)
{
    cout << endl;
    cout << "busqueda por id" << endl;
    cout << "ingrese un id de alojamiento: ";

    int idBuscado;
    cin >> idBuscado;

    // comparo busqueda secuencial contra busqueda con indice
    auto seqStart = high_resolution_clock::now();
    int posicionSecuencial = SearchManager::sequentialSearchById(listings, idBuscado);
    auto seqEnd = high_resolution_clock::now();

    auto indexedStart = high_resolution_clock::now();
    int posicionIndexada = SearchManager::searchById(indexManager, idBuscado);
    auto indexedEnd = high_resolution_clock::now();

    cout << "tiempo busqueda secuencial: " << elapsedUs(seqStart, seqEnd) << " us" << endl;
    cout << "tiempo busqueda por indice: " << elapsedUs(indexedStart, indexedEnd) << " us" << endl;

    if (posicionSecuencial == -1)
    {
        cout << "resultado secuencial: no encontrado" << endl;
    }

    if (posicionIndexada != -1)
    {
        cout << endl;
        cout << "alojamiento encontrado con indice:" << endl;
        mostrarListing(listings[static_cast<size_t>(posicionIndexada)]);
    }
    else
    {
        cout << endl;
        cout << "no se encontro un alojamiento con el id ingresado." << endl;
    }
}

void ejecutarBusquedaPorPalabra(const vector<Listing> &listings)
{
    cout << endl;
    cout << "busqueda por palabra clave con rabin-karp" << endl;
    cout << "ingrese palabra clave: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string palabraClave;
    getline(cin, palabraClave);

    // busco la palabra en nombre, host y reglas usando rabin-karp
    auto partialStart = high_resolution_clock::now();
    vector<int> resultados = SearchManager::searchPartialRabinKarp(listings, palabraClave);
    auto partialEnd = high_resolution_clock::now();

    cout << "resultados encontrados: " << resultados.size() << endl;
    cout << "tiempo busqueda parcial: " << elapsedUs(partialStart, partialEnd) << " us" << endl;
    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

void ejecutarFiltroPorRango(const vector<Listing> &listings)
{
    cout << endl;
    cout << "filtro por rango de precio" << endl;
    cout << "ingrese precio minimo: ";

    double precioMinimo;
    cin >> precioMinimo;

    cout << "ingrese precio maximo: ";

    double precioMaximo;
    cin >> precioMaximo;

    // filtro por precio y luego ordeno los resultados con quicksort
    auto filterStart = high_resolution_clock::now();
    vector<int> resultados = SearchManager::filterByPriceRange(listings, precioMinimo, precioMaximo);
    auto filterEnd = high_resolution_clock::now();

    auto sortStart = high_resolution_clock::now();
    SortManager::quickSort(resultados, listings, SortManager::PRICE, true);
    auto sortEnd = high_resolution_clock::now();

    cout << "alojamientos encontrados en el rango: " << resultados.size() << endl;
    cout << "tiempo de filtrado: " << elapsedUs(filterStart, filterEnd) << " us" << endl;
    cout << "tiempo de ordenamiento quicksort: " << elapsedUs(sortStart, sortEnd) << " us" << endl;
    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

void ejecutarBusquedaGeografica(const vector<Listing>& listings)
{
    double latitud;
    double longitud;
    double radio;

    cout << endl;
    cout << "===== CONSULTA GEOGRAFICA =====" << endl;

    cout << "Ingrese la latitud: ";
    cin >> latitud;

    cout << "Ingrese la longitud: ";
    cin >> longitud;

    cout << "Ingrese el radio: ";
    cin >> radio;

    vector<int> resultados =
        SearchManager::searchNearby(
            listings,
            latitud,
            longitud,
            radio);

    cout << endl;
    cout << "Se encontraron "
         << resultados.size()
         << " alojamientos." << endl;

    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_geografico.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}


void mostrarMenu()
{
    cout << endl;
    cout << "===== MENU DE CONSULTAS AIRBNB =====" << endl;
    cout << "1) Busqueda por ID" << endl;
    cout << "2) Busqueda por palabra clave" << endl;
    cout << "3) Busqueda por barrio" << endl;
    cout << "4) Busqueda por tipo de habitacion" << endl;
    cout << "5) Busqueda por pais" << endl;
    cout << "6) Busqueda por rango de precio" << endl;
    cout << "7) Busqueda por disponibilidad" << endl;
    cout << "8) Simulacion con subconjuntos" << endl;
    cout << "9) Comparacion de estructuras de datos" << endl;
    cout << "10) Consulta geografica" << endl;
    cout << "0) Salir" << endl;
    cout << "Seleccione una opcion: ";
}

// funcion para la comparacion de estructuras

void ejecutarComparacionEstructuras(
    const vector<Listing> &listings,
    const IndexManager &indexManager)
{
    cout << endl;
    cout << "===== COMPARACION DE ESTRUCTURAS =====" << endl;

    int id;

    cout << "Ingrese un ID para comparar: ";
    cin >> id;

    // Busqueda secuencia

    const int REPETICIONES = 100000;

    cout << endl;
    cout << "Numero de busquedas realizadas: "
         << REPETICIONES << endl
         << endl;

    int posSec = -1;

    auto inicioSec = high_resolution_clock::now();

    for (int i = 0; i < REPETICIONES; i++)
    {
        posSec = SearchManager::sequentialSearchById(listings, id);
    }

    auto finSec = high_resolution_clock::now();

    // Busqueda indexada

    int posHash = -1;

    auto inicioHash = high_resolution_clock::now();

    for (int i = 0; i < REPETICIONES; i++)
    {
        posHash = SearchManager::searchById(indexManager, id);
    }

    auto finHash = high_resolution_clock::now();

    cout << endl;

    cout << "Busqueda secuencial (vector<Listing>)" << endl;

    if (posSec != -1)
        cout << "Registro encontrado." << endl;
    else
        cout << "Registro no encontrado." << endl;

    cout << "Tiempo: "
         << elapsedUs(inicioSec, finSec)
         << " us" << endl;

    cout << endl;

    cout << "Busqueda indexada (unordered_map)" << endl;

    if (posHash != -1)
    {
        cout << "Registro encontrado." << endl;
        cout << "ID: " << listings[posHash].id << endl;
        cout << "Nombre: " << listings[posHash].name << endl;
        cout << "Barrio: " << listings[posHash].neighbourhood << endl;
        cout << "Pais: " << listings[posHash].country << endl;
        cout << "Precio: $" << listings[posHash].price << endl;
    }
    else
    {
        cout << "Registro no encontrado." << endl;
    }

    cout << "Tiempo: "
         << elapsedUs(inicioHash, finHash)
         << " us" << endl;

    cout << endl;

    cout << "Conclusion:" << endl;
    cout << "- vector<Listing>: requiere recorrer los registros (O(n))." << endl;
    cout << "- unordered_map: acceso promedio O(1) mediante indice hash." << endl;
}

// funcion para la busqueda por barrio, tipo, pais y disponibilidad

void ejecutarBusquedaPorBarrio(const vector<Listing> &listings)
{
    cout << endl;
    cout << "Busqueda por barrio" << endl;
    cout << "Ingrese el barrio: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string barrio;
    getline(cin, barrio);

    auto inicio = high_resolution_clock::now();

    vector<int> resultados =
        SearchManager::filterByNeighbourhood(listings, barrio);

    auto fin = high_resolution_clock::now();

    cout << "Resultados encontrados: "
         << resultados.size() << endl;

    cout << "Tiempo: "
         << elapsedUs(inicio, fin)
         << " us" << endl;

    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

void ejecutarBusquedaPorTipo(const vector<Listing> &listings)
{
    cout << endl;
    cout << "Busqueda por tipo de habitacion" << endl;
    cout << "Ingrese el tipo: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string tipo;
    getline(cin, tipo);

    auto inicio = high_resolution_clock::now();

    vector<int> resultados =
        SearchManager::filterByRoomType(listings, tipo);

    auto fin = high_resolution_clock::now();

    cout << "Resultados encontrados: "
         << resultados.size() << endl;

    cout << "Tiempo: "
         << elapsedUs(inicio, fin)
         << " us" << endl;

    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

void ejecutarBusquedaPorPais(const vector<Listing> &listings)
{
    cout << endl;
    cout << "Busqueda por pais" << endl;
    cout << "Ingrese el pais: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string pais;
    getline(cin, pais);

    auto inicio = high_resolution_clock::now();

    vector<int> resultados =
        SearchManager::filterByCountry(listings, pais);

    auto fin = high_resolution_clock::now();

    cout << "Resultados encontrados: "
         << resultados.size() << endl;

    cout << "Tiempo: "
         << elapsedUs(inicio, fin)
         << " us" << endl;

    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

void ejecutarBusquedaPorDisponibilidad(const vector<Listing> &listings)
{
    cout << endl;
    cout << "Busqueda por disponibilidad" << endl;
    cout << "Ingrese la disponibilidad minima: ";

    int disponibilidad;
    cin >> disponibilidad;

    auto inicio = high_resolution_clock::now();

    vector<int> resultados =
        SearchManager::filterByMinimumAvailability(listings, disponibilidad);

    auto fin = high_resolution_clock::now();

    cout << "Resultados encontrados: "
         << resultados.size() << endl;

    cout << "Tiempo: "
         << elapsedUs(inicio, fin)
         << " us" << endl;

    mostrarPrimerosResultados(listings, resultados, 5);

    char opcion;

    cout << endl;
    cout << "Desea exportar los resultados? (S/N): ";
    cin >> opcion;

    if (toupper(opcion) == 'S')
    {
        if (ExportManager::exportResults(
                listings,
                resultados,
                "resultado_busqueda.csv"))
        {
            cout << "Resultados exportados correctamente." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo." << endl;
        }
    }
}

int main()
{
    CSVReader reader;

    // paso 1: cargo el csv y mido cuanto tarda la carga
    auto loadStart = high_resolution_clock::now();
    vector<Listing> listings = reader.loadListings("Data/Airbnb_Open_Data.csv");
    auto loadEnd = high_resolution_clock::now();

    // paso 2: construyo indices en memoria para acelerar busquedas y filtros
    auto indexStart = high_resolution_clock::now();
    IndexManager indexManager;
    indexManager.buildIndex(listings);
    auto indexEnd = high_resolution_clock::now();

    // paso 3: muestro resumen de carga e indexacion
    cout << endl;
    cout << "registros cargados: " << listings.size() << endl;
    cout << "ids indexados: " << indexManager.indexById.size() << endl;
    cout << "hosts indexados: " << indexManager.indexByHostId.size() << endl;
    cout << "barrios indexados: " << indexManager.indexByNeighbourhood.size() << endl;
    cout << "tipos de habitacion indexados: " << indexManager.indexByRoomType.size() << endl;
    cout << "paises indexados: " << indexManager.indexByCountry.size() << endl;
    cout << "tiempo de carga: " << elapsedUs(loadStart, loadEnd) << " us" << endl;
    cout << "tiempo de indexacion: " << elapsedUs(indexStart, indexEnd) << " us" << endl;

    int opcion = -1;

    while (opcion != 0)
    {
        mostrarMenu();
        cin >> opcion;

        if (opcion == 1)
        {
            ejecutarBusquedaPorId(listings, indexManager);
        }
        else if (opcion == 2)
        {
            ejecutarBusquedaPorPalabra(listings);
        }
        else if (opcion == 3)
        {
            ejecutarBusquedaPorBarrio(listings);
        }
        else if (opcion == 4)
        {
            ejecutarBusquedaPorTipo(listings);
        }
        else if (opcion == 5)
        {
            ejecutarBusquedaPorPais(listings);
        }
        else if (opcion == 6)
        {
            ejecutarFiltroPorRango(listings);
        }
        else if (opcion == 7)
        {
            ejecutarBusquedaPorDisponibilidad(listings);
        }
        else if (opcion == 8)
        {
            cout << endl;
            cout << "Simulacion con subconjuntos de datos" << endl;

            simularSubconjunto(listings, 100);
            simularSubconjunto(listings, 1000);
            simularSubconjunto(listings, 10000);
            simularSubconjunto(listings, static_cast<int>(listings.size()));
        }
        else if (opcion == 9)
        {
            ejecutarComparacionEstructuras(listings, indexManager);
        }
        else if (opcion == 10)
        {
            ejecutarBusquedaGeografica(listings);
        }
        else if (opcion == 0)
        {
            cout << "Saliendo del sistema..." << endl;
        }
        else
        {
            cout << "Opcion no valida." << endl;
        }
    }

    return 0;
}
