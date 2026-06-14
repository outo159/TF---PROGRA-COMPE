#pragma once

#include <unordered_map>
#include <vector>

#include "Listing.h"

using namespace std;

class IndexManager
{
public:

    unordered_map<int, Listing> indexById;

    void buildIndex(
        const vector<Listing>& listings
    );
};
