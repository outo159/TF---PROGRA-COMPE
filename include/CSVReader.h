#pragma once

#include <string>
#include <vector>

#include "Listing.h"

using namespace std;

class CSVReader
{
    public:
        vector<Listing> loadListings(
            const string& filename
        );
};
