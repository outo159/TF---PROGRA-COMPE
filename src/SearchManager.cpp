#include "../include/SearchManager.h"

#include <cctype>
#include <cmath>

using namespace std;

int SearchManager::searchById(const IndexManager &indexManager, int id)
{
    // aca uso el indice hash para encontrar un id sin recorrer todo el vector
    auto it = indexManager.indexById.find(id);

    if (it == indexManager.indexById.end())
    {
        return -1;
    }

    // devuelvo la posicion real del alojamiento dentro del vector principal
    return it->second;
}

int SearchManager::sequentialSearchById(const vector<Listing> &listings, int id)
{
    // esta busqueda recorre uno por uno, sirve como comparacion contra el indice
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        if (listings[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

vector<int> SearchManager::searchPartialRabinKarp(const vector<Listing> &listings, const string &pattern)
{
    vector<int> results;

    if (pattern.empty())
    {
        return results;
    }

    // recorro todos los alojamientos y aplico rabin-karp en campos de texto
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        const Listing &listing = listings[i];

        // busco la palabra en nombre, host y reglas de la casa
        if (rabinKarpContains(listing.name, pattern) ||
            rabinKarpContains(listing.hostName, pattern) ||
            rabinKarpContains(listing.houseRules, pattern))
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::filterByNeighbourhood(const vector<Listing> &listings, const string &neighbourhood)
{
    vector<int> results;
    string target = toLowerText(neighbourhood);

    // filtro por barrio comparando texto en minusculas para evitar errores por mayusculas
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        if (toLowerText(listings[i].neighbourhood) == target)
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::filterByRoomType(const vector<Listing> &listings, const string &roomType)
{
    vector<int> results;
    string target = toLowerText(roomType);

    // filtro por tipo de habitacion, por ejemplo private room o entire home/apt
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        if (toLowerText(listings[i].roomType) == target)
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::filterByCountry(const vector<Listing> &listings, const string &country)
{
    vector<int> results;
    string target = toLowerText(country);

    // filtro por pais usando el campo country del dataset
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        if (toLowerText(listings[i].country) == target)
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::filterByPriceRange(const vector<Listing> &listings, double minPrice, double maxPrice)
{
    vector<int> results;

    // filtro por rango de precio, esto cubre consultas como precio minimo y maximo
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        double price = listings[i].price;

        // ignoro precio 0 porque puede representar dato vacio en el csv
        if (price > 0 && price >= minPrice && price <= maxPrice)
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::filterByMinimumAvailability(const vector<Listing> &listings, int minAvailability)
{
    vector<int> results;

    // filtro alojamientos que tengan al menos cierta disponibilidad anual
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        if (listings[i].availability365 >= minAvailability)
        {
            results.push_back(i);
        }
    }

    return results;
}

vector<int> SearchManager::searchNearby(
    const vector<Listing> &listings,
    double latitude,
    double longitude,
    double radius)
{
    vector<int> results;

    // recorro todos los alojamientos
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        double dx = listings[i].lat - latitude;
        double dy = listings[i].lon - longitude;

        // distancia euclidiana
        double distance = sqrt(dx * dx + dy * dy);

        // si esta dentro del radio solicitado
        if (distance <= radius)
        {
            results.push_back(i);
        }
    }

    return results;
}

string SearchManager::toLowerText(const string &text)
{
    string result = text;

    // convierto a minusculas para que la busqueda no dependa de mayusculas
    for (char &ch : result)
    {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }

    return result;
}

bool SearchManager::rabinKarpContains(const string &text, const string &pattern)
{
    // rabin-karp busca un patron dentro de un texto usando hashes
    string normalizedText = toLowerText(text);
    string normalizedPattern = toLowerText(pattern);

    int n = static_cast<int>(normalizedText.size());
    int m = static_cast<int>(normalizedPattern.size());

    if (m == 0)
    {
        return true;
    }

    if (m > n)
    {
        return false;
    }

    // base y modulo ayudan a calcular hashes de forma controlada
    const long long base = 256;
    const long long mod = 1000000007;

    long long patternHash = 0;
    long long textHash = 0;
    long long highestPower = 1;

    // calculo la potencia mayor para quitar el primer caracter al mover la ventana
    for (int i = 0; i < m - 1; i++)
    {
        highestPower = (highestPower * base) % mod;
    }

    // calculo el hash inicial del patron y de la primera ventana del texto
    for (int i = 0; i < m; i++)
    {
        patternHash = (patternHash * base + normalizedPattern[i]) % mod;
        textHash = (textHash * base + normalizedText[i]) % mod;
    }

    // recorro el texto moviendo una ventana del mismo tamano que el patron
    for (int i = 0; i <= n - m; i++)
    {
        if (patternHash == textHash)
        {
            bool equals = true;

            // verifico caracter por caracter para evitar falsos positivos por colision
            for (int j = 0; j < m; j++)
            {
                if (normalizedText[i + j] != normalizedPattern[j])
                {
                    equals = false;
                    break;
                }
            }

            if (equals)
            {
                return true;
            }
        }

        // actualizo el hash quitando el primer caracter y agregando el siguiente
        if (i < n - m)
        {
            textHash = (textHash - normalizedText[i] * highestPower) % mod;
            if (textHash < 0)
            {
                textHash += mod;
            }

            textHash = (textHash * base + normalizedText[i + m]) % mod;
        }
    }

    return false;
}
