#include <iostream>
#include <vector>

#include "../include/CSVReader.h"
#include "../include/IndexManager.h"

using namespace std;

int main()
{
    CSVReader reader;

    vector<Listing> listings =
        reader.loadListings(
            "Data/Airbnb_Open_Data.csv"
        );

    IndexManager indexManager;

    indexManager.buildIndex(
        listings
    );

    cout << endl;

    cout << "Registros cargados: "
         << listings.size()
         << endl;

    cout << "Elementos indexados: "
         << indexManager.indexById.size()
         << endl;

    return 0;
}