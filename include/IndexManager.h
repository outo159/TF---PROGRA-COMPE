#pragma once

#include <unordered_map>
#include <map>
#include <vector>

#include "Listing.h"

using namespace std;

class IndexManager
{
public:

    unordered_map<string, Listing> indexById;
    unordered_map<string, vector<Listing>> indexByHostId;
    map<string, vector<Listing>> indexByNeighbourhood;
    map<string, vector<Listing>> indexByRoomType;

    void buildIndex(
        const vector<Listing>& listings
    );

    vector<Listing> searchById(const string& id);
    vector<Listing> searchByHostId(const string& hostId);
    vector<Listing> searchByNeighbourhood(const string& neighbourhood);
    vector<Listing> searchByRoomType(const string& roomType);
};
