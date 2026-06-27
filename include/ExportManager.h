#pragma once

#include <string>
#include <vector>

#include "Listing.h"

using namespace std;

class ExportManager
{
public:
    static bool exportResults(
        const vector<Listing>& listings,
        const vector<int>& indices,
        const string& filename);
};