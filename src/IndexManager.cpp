#include "../include/IndexManager.h"

void IndexManager::buildIndex(
    const vector<Listing>& listings
)
{
    for (const Listing& listing : listings)
    {
        indexById[listing.id] = listing;

        indexByHostId[listing.hostId]
            .push_back(listing);

        indexByNeighbourhood[listing.neighbourhood]
            .push_back(listing);

        indexByRoomType[listing.roomType]
            .push_back(listing);
    }
}

vector<Listing> IndexManager::searchById(
    const string& id
)
{
    vector<Listing> result;

    auto it = indexById.find(id);

    if (it != indexById.end())
    {
        result.push_back(it->second);
    }

    return result;
}

vector<Listing> IndexManager::searchByHostId(
    const string& hostId
)
{
    auto it = indexByHostId.find(hostId);

    if (it != indexByHostId.end())
    {
        return it->second;
    }

    return vector<Listing>();
}

vector<Listing> IndexManager::searchByNeighbourhood(
    const string& neighbourhood
)
{
    auto it =
        indexByNeighbourhood.find(
            neighbourhood
        );

    if (it != indexByNeighbourhood.end())
    {
        return it->second;
    }

    return vector<Listing>();
}

vector<Listing> IndexManager::searchByRoomType(
    const string& roomType
)
{
    auto it =
        indexByRoomType.find(
            roomType
        );

    if (it != indexByRoomType.end())
    {
        return it->second;
    }

    return vector<Listing>();
}
