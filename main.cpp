#include <iostream>
#include <vector>

#include "include/CSVReader.h"
#include "include/IndexManager.h"

using namespace std;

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

    // no muestro todo el texto si es muy largo, solo una parte para que la salida sea mas ordenada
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

int main()
{
    CSVReader reader;

    // primero cargo todos los alojamientos utiles del csv en memoria
    vector<Listing> listings = reader.loadListings("Data/Airbnb_Open_Data.csv");

    // luego construyo los indices para buscar mas rapido
    IndexManager indexManager;
    indexManager.buildIndex(listings);

    // muestro cuantos datos se cargaron y cuantos grupos se pudieron indexar
    cout << endl;
    cout << "Registros cargados: " << listings.size() << endl;
    cout << "IDs indexados: " << indexManager.indexById.size() << endl;
    cout << "Hosts indexados: " << indexManager.indexByHostId.size() << endl;
    cout << "Barrios indexados: " << indexManager.indexByNeighbourhood.size() << endl;
    cout << "Tipos de habitacion indexados: " << indexManager.indexByRoomType.size() << endl;

    cout << endl;
    cout << "Prueba de busqueda por ID" << endl;
    cout << "Ingrese un ID de alojamiento: ";

    int idBuscado;
    cin >> idBuscado;

    // busco el id en el indice, no recorriendo todo el vector
    auto it = indexManager.indexById.find(idBuscado);

    if (it != indexManager.indexById.end())
    {
        size_t posicion = static_cast<size_t>(it->second);

        cout << endl;
        cout << "Alojamiento encontrado:" << endl;
        mostrarListing(listings[posicion]);
    }
    else
    {
        cout << endl;
        cout << "No se encontro un alojamiento con el ID ingresado." << endl;
    }

    return 0;
}
