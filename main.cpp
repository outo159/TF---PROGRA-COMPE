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

using namespace std;
using namespace chrono;

// esta funcion solo imprime los datos de un alojamiento encontrado
void mostrarListing(const Listing& listing)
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

void mostrarPrimerosResultados(const vector<Listing>& listings, const vector<int>& positions, int limit)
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

long long elapsedMs(high_resolution_clock::time_point start, high_resolution_clock::time_point end)
{
    // convierto la diferencia de tiempo a milisegundos para las metricas
    return duration_cast<milliseconds>(end - start).count();
}

vector<Listing> crearSubconjunto(const vector<Listing>& listings, int amount)
{
    // tomo los primeros n registros para simular datasets de diferentes tamanos
    int realAmount = min(amount, static_cast<int>(listings.size()));
    return vector<Listing>(listings.begin(), listings.begin() + realAmount);
}

void simularSubconjunto(const vector<Listing>& originalListings, int amount)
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
    cout << "indexacion: " << elapsedMs(indexStart, indexEnd) << " ms, ";
    cout << "busqueda parcial: " << elapsedMs(searchStart, searchEnd) << " ms (" << partialResults.size() << " resultados), ";
    cout << "filtro precio: " << elapsedMs(filterStart, filterEnd) << " ms (" << priceResults.size() << " resultados), ";
    cout << "quicksort: " << elapsedMs(sortStart, sortEnd) << " ms" << endl;
}

void ejecutarBusquedaPorId(const vector<Listing>& listings, const IndexManager& indexManager)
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

    cout << "tiempo busqueda secuencial: " << elapsedMs(seqStart, seqEnd) << " ms" << endl;
    cout << "tiempo busqueda por indice: " << elapsedMs(indexedStart, indexedEnd) << " ms" << endl;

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

void ejecutarBusquedaPorPalabra(const vector<Listing>& listings)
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
    cout << "tiempo busqueda parcial: " << elapsedMs(partialStart, partialEnd) << " ms" << endl;
    mostrarPrimerosResultados(listings, resultados, 5);
}

void ejecutarFiltroPorRango(const vector<Listing>& listings)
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
    cout << "tiempo de filtrado: " << elapsedMs(filterStart, filterEnd) << " ms" << endl;
    cout << "tiempo de ordenamiento quicksort: " << elapsedMs(sortStart, sortEnd) << " ms" << endl;
    mostrarPrimerosResultados(listings, resultados, 5);
}

void mostrarMenu()
{
    cout << endl;
    cout << "===== menu de consultas airbnb =====" << endl;
    cout << "1) busqueda por id" << endl;
    cout << "2) busqueda por palabra clave" << endl;
    cout << "3) busqueda por rango de precio" << endl;
    cout << "4) simulacion con subconjuntos" << endl;
    cout << "0) salir" << endl;
    cout << "seleccione una opcion: ";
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
    cout << "tiempo de carga: " << elapsedMs(loadStart, loadEnd) << " ms" << endl;
    cout << "tiempo de indexacion: " << elapsedMs(indexStart, indexEnd) << " ms" << endl;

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
            ejecutarFiltroPorRango(listings);
        }
        else if (opcion == 4)
        {
            cout << endl;
            cout << "simulacion con subconjuntos de datos" << endl;
            simularSubconjunto(listings, 100);
            simularSubconjunto(listings, 1000);
            simularSubconjunto(listings, 10000);
            simularSubconjunto(listings, static_cast<int>(listings.size()));
        }
        else if (opcion == 0)
        {
            cout << "saliendo del sistema..." << endl;
        }
        else
        {
            cout << "opcion no valida." << endl;
        }
    }

    return 0;
}
