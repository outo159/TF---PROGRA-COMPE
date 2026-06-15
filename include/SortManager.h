#pragma once

#include <vector>

#include "Listing.h"

using namespace std;

// campos por los que se pueden ordenar los resultados
// esto ayuda a reutilizar el mismo quicksort para varios criterios
class SortManager
{
public:
    enum SortField
    {
        PRICE,
        REVIEWS,
        RATING,
        AVAILABILITY
    };

    static void quickSort(vector<int>& positions, const vector<Listing>& listings, SortField field, bool ascending = true);

private:
    static void quickSortRecursive(vector<int>& positions, const vector<Listing>& listings, int left, int right, SortField field, bool ascending);
    static int partition(vector<int>& positions, const vector<Listing>& listings, int left, int right, SortField field, bool ascending);
    static double getValue(const Listing& listing, SortField field);
    static bool goesBefore(double a, double b, bool ascending);
};
