#include "../include/IndexManager.h"

void IndexManager::buildIndex(
    const vector<Listing>& listings
)
{
    for (const Listing& listing : listings)
    {
        indexById[listing.id] = listing;
    }
}
