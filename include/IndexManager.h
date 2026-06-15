#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "Listing.h"

using namespace std;

// aca manejo los indices para no buscar recorriendo todo el vector cada vez
class IndexManager
{
public:
    // este indice me permite encontrar rapido un alojamiento por su id
    unordered_map<int, int> indexById;

    // estos indices agrupan varias posiciones porque un host, barrio, tipo o pais puede tener muchos alojamientos
    unordered_map<long long, vector<int>> indexByHostId;
    unordered_map<string, vector<int>> indexByNeighbourhood;
    unordered_map<string, vector<int>> indexByRoomType;
    unordered_map<string, vector<int>> indexByCountry;

    // construye los indices usando las posiciones del vector principal
    void buildIndex(const vector<Listing>& listings);
};
