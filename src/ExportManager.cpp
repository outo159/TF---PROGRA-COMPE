#include "../include/ExportManager.h"

#include <fstream>
#include <iostream>

using namespace std;

bool ExportManager::exportResults(
    const vector<Listing>& listings,
    const vector<int>& indices,
    const string& filename)
{
    // creo el archivo donde se guardaran los resultados
    ofstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    // escribo la cabecera del archivo csv
    file << "ID,Nombre,Host,Barrio,Pais,Tipo,Precio,Disponibilidad\n";

    // recorre todos los resultados encontrados
    for (int index : indices)
    {
        const Listing& listing = listings[index];

        file
            << listing.id << ","
            << "\"" << listing.name << "\"" << ","
            << "\"" << listing.hostName << "\"" << ","
            << "\"" << listing.neighbourhood << "\"" << ","
            << "\"" << listing.country << "\"" << ","
            << "\"" << listing.roomType << "\"" << ","
            << listing.price << ","
            << listing.availability365
            << "\n";
    }

    file.close();

    return true;
}