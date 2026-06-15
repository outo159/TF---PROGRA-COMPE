#include <iostream>
#include <vector>

#include "./include/CSVReader.h"
#include "./include/IndexManager.h"

using namespace std;

int main()
{
    CSVReader reader;

    vector<Listing> listings =
        reader.loadListings(
            "Data/Airbnb_Open_Data.csv");

    IndexManager indexManager;

    indexManager.buildIndex(
        listings);

    cout << endl;

    cout << "=== ESTADISTICAS ===" << endl;
    cout << "Registros cargados: "
         << listings.size()
         << endl;

    cout << "Elementos indexados por ID: "
         << indexManager.indexById.size()
         << endl;

    cout << "Hosts unicos: "
         << indexManager.indexByHostId.size()
         << endl;

    cout << "Vecindarios unicos: "
         << indexManager.indexByNeighbourhood.size()
         << endl;

    cout << "Tipos de habitacion: "
         << indexManager.indexByRoomType.size()
         << endl;

    cout << endl;
    cout << "=== EJEMPLO DE BUSQUEDAS ===" << endl;

    
    if (!listings.empty())
    {
        string firstId = listings[0].id;

        auto byId = indexManager.searchById(firstId);

        if (!byId.empty())
        {
            cout << "Listing ID "
                 << firstId
                 << ": "
                 << byId[0].name
                 << endl;
        }
    }

   
    auto apartments = indexManager.searchByRoomType("Entire home/apt");
    cout << "Apartamentos completos: " << apartments.size() << endl;

    cout << endl;

    return 0;
}