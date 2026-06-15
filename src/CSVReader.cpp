#include "../include/CSVReader.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

string trim(const string& str)
{
    size_t first = str.find_first_not_of(" \t\r\n");

    if (first == string::npos)
    {
        return "";
    }

    size_t last = str.find_last_not_of(" \t\r\n");

    return str.substr(
        first,
        (last - first + 1)
    );
}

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

        stringstream ss(line);

        string field;

        vector<string> fields;

        while (getline(ss, field, ','))
        {
            fields.push_back(trim(field));
        }

        if (fields.size() < 24)
        {
            continue;
        }

        Listing listing;

        listing.id = fields[0];
        listing.name = fields[1];
        listing.hostId = fields[2];
        listing.hostName = fields[4];
        listing.neighbourhood = fields[6];
        listing.roomType = fields[13];
        listing.price = fields[15];
        listing.minimumNights = fields[17];
        listing.numberOfReviews = fields[18];
        listing.availability365 = fields[23];

        listings.push_back(listing);

        if (count <= 5)
        {
            cout
                << listing.id
                << " | "
                << listing.name
                << " | "
                << listing.hostId
                << " | "
                << listing.roomType
                << endl;
        }
    }

    cout << endl;

    cout << "Total de registros cargados: "
         << listings.size()
         << endl;

    file.close();

    return listings;
}
