#include "../include/IndexManager.h"

void IndexManager::buildIndex(const vector<Listing>& listings)
{
    // limpio los indices por si se vuelve a cargar el archivo
    indexById.clear();
    indexByHostId.clear();
    indexByNeighbourhood.clear();
    indexByRoomType.clear();
    indexByCountry.clear();

    // recorro todos los alojamientos ya cargados en memoria
    for (int i = 0; i < static_cast<int>(listings.size()); i++)
    {
        const Listing& listing = listings[i];

        // guardo la posicion del alojamiento en el vector, no una copia completa
        indexById[listing.id] = i;

        // en estos casos uso vector porque puede haber varios alojamientos con el mismo dato
        indexByHostId[listing.hostId].push_back(i);
        indexByNeighbourhood[listing.neighbourhood].push_back(i);
        indexByRoomType[listing.roomType].push_back(i);
        indexByCountry[listing.country].push_back(i);
    }
}
