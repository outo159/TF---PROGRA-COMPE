#include "../include/CSVReader.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

namespace
{
    // quita espacios al inicio y al final de un texto
    string trim(const string& value)
    {
        size_t start = 0;
        while (start < value.size() && isspace(static_cast<unsigned char>(value[start])))
        {
            start++;
        }

        size_t end = value.size();
        while (end > start && isspace(static_cast<unsigned char>(value[end - 1])))
        {
            end--;
        }

        return value.substr(start, end - start);
    }

    // separa una fila del csv en columnas
    // tambien considera comillas para no cortar mal textos que tienen comas adentro
    vector<string> splitCsvLine(const string& line)
    {
        vector<string> columns;
        string current;
        bool insideQuotes = false;

        for (size_t i = 0; i < line.size(); i++)
        {
            char ch = line[i];

            if (ch == '"')
            {
                if (insideQuotes && i + 1 < line.size() && line[i + 1] == '"')
                {
                    current += '"';
                    i++;
                }
                else
                {
                    insideQuotes = !insideQuotes;
                }
            }
            else if (ch == ',' && !insideQuotes)
            {
                columns.push_back(trim(current));
                current.clear();
            }
            else
            {
                current += ch;
            }
        }

        columns.push_back(trim(current));
        return columns;
    }

    // limpia numeros que vienen con simbolos, por ejemplo $966
    string cleanNumericText(string value)
    {
        value = trim(value);
        value.erase(
            remove_if(
                value.begin(),
                value.end(),
                [](char ch)
                {
                    return ch == '$' || ch == ',';
                }
            ),
            value.end()
        );
        return trim(value);
    }

    // si el dato esta vacio o viene mal, lo convierto en 0 para que el programa no se caiga
    int toInt(const string& value)
    {
        string cleaned = cleanNumericText(value);
        if (cleaned.empty())
        {
            return 0;
        }

        try
        {
            return stoi(cleaned);
        }
        catch (...)
        {
            return 0;
        }
    }

    // uso long long porque el host id del csv puede ser un numero muy grande
    long long toLongLong(const string& value)
    {
        string cleaned = cleanNumericText(value);
        if (cleaned.empty())
        {
            return 0;
        }

        try
        {
            return stoll(cleaned);
        }
        catch (...)
        {
            return 0;
        }
    }

    // convierte textos numericos con decimales, por ejemplo latitud, longitud o precio
    double toDouble(const string& value)
    {
        string cleaned = cleanNumericText(value);
        if (cleaned.empty())
        {
            return 0.0;
        }

        try
        {
            return stod(cleaned);
        }
        catch (...)
        {
            return 0.0;
        }
    }

    // devuelve una columna si existe, si no existe devuelve texto vacio
    string getColumn(const vector<string>& columns, size_t index)
    {
        if (index >= columns.size())
        {
            return "";
        }

        return columns[index];
    }
}

vector<Listing> CSVReader::loadListings(const string& filePath)
{
    vector<Listing> listings;
    ifstream file(filePath);

    if (!file.is_open())
    {
        cout << "Error al abrir el archivo: " << filePath << endl;
        return listings;
    }

    cout << "Archivo abierto correctamente" << endl;

    string line;
    getline(file, line); // salto la cabecera porque solo tiene los nombres de las columnas

    int invalidRows = 0;

    // leo el archivo fila por fila y cada fila la convierto en un listing
    while (getline(file, line))
    {
        vector<string> columns = splitCsvLine(line);

        // si la fila viene demasiado incompleta, la salto
        if (columns.size() < 24)
        {
            invalidRows++;
            continue;
        }

        Listing listing;

        // aca asigno cada columna del csv al atributo que voy a usar en el programa
        listing.id = toInt(getColumn(columns, 0));
        listing.name = getColumn(columns, 1);
        listing.hostId = toLongLong(getColumn(columns, 2));
        listing.hostIdentityVerified = getColumn(columns, 3);
        listing.hostName = getColumn(columns, 4);
        listing.neighbourhoodGroup = getColumn(columns, 5);
        listing.neighbourhood = getColumn(columns, 6);
        listing.lat = toDouble(getColumn(columns, 7));
        listing.lon = toDouble(getColumn(columns, 8));
        listing.country = getColumn(columns, 9);
        listing.roomType = getColumn(columns, 13);
        listing.price = toDouble(getColumn(columns, 15));
        listing.minimumNights = toInt(getColumn(columns, 17));
        listing.numberOfReviews = toInt(getColumn(columns, 18));
        listing.reviewRateNumber = toInt(getColumn(columns, 21));
        listing.availability365 = toInt(getColumn(columns, 23));
        listing.houseRules = getColumn(columns, 24);

        // si no hay id valido, no puedo indexar bien ese registro
        if (listing.id == 0)
        {
            invalidRows++;
            continue;
        }

        listings.push_back(listing);
    }

    cout << "Registros cargados correctamente: " << listings.size() << endl;
    cout << "Filas omitidas: " << invalidRows << endl;

    file.close();
    return listings;
}
