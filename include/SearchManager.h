#pragma once

#include <string>
#include <vector>

#include "IndexManager.h"
#include "Listing.h"

using namespace std;

// aca agrupo las busquedas y filtros del sistema
class SearchManager
{
public:
    // busqueda exacta usando el indice por id
    static int searchById(const IndexManager& indexManager, int id);

    // busqueda secuencial por id para comparar contra la busqueda indexada
    static int sequentialSearchById(const vector<Listing>& listings, int id);

    // busqueda parcial con rabin-karp en name, hostName y houseRules
    static vector<int> searchPartialRabinKarp(const vector<Listing>& listings, const string& pattern);

    // filtros simples recorriendo el vector principal
    static vector<int> filterByNeighbourhood(const vector<Listing>& listings, const string& neighbourhood);
    static vector<int> filterByRoomType(const vector<Listing>& listings, const string& roomType);
    static vector<int> filterByCountry(const vector<Listing>& listings, const string& country);
    static vector<int> filterByPriceRange(const vector<Listing>& listings, double minPrice, double maxPrice);
    static vector<int> filterByMinimumAvailability(const vector<Listing>& listings, int minAvailability);
    static vector<int> searchNearby(const vector<Listing>& listings, double latitude, double longitude, double radius);

private:
    static string toLowerText(const string& text);
    static bool rabinKarpContains(const string& text, const string& pattern);
};
