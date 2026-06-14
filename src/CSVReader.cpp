#include "../include/CSVReader.h"

#include <fstream>
#include <iostream>

using namespace std;

vector<Listing> CSVReader::loadListings(
    const string& filePath
)
{
    vector<Listing> listings;

    ifstream file(filePath);

    if (!file.is_open())
    {
        cout << "Error al abrir el archivo: "
             << filePath
             << endl;

        return listings;
    }

    cout << "Archivo abierto correctamente"
         << endl;

    string line;

    // Saltar cabecera
    getline(file, line);

    int count = 0;

    while (getline(file, line))
    {
        count++;

        Listing listing;

        // ID temporal para pruebas
        listing.id = count;

        listings.push_back(listing);

        if (count <= 5)
        {
            cout << "Registro "
                 << count
                 << endl;
        }
    }

    cout << endl;

    cout << "Total de lineas leidas: "
         << count
         << endl;

    file.close();

    return listings;
}
