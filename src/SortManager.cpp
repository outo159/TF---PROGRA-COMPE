#include "../include/SortManager.h"

using namespace std;

void SortManager::quickSort(vector<int>& positions, const vector<Listing>& listings, SortField field, bool ascending)
{
    // ordeno posiciones, no copias de alojamientos, para ahorrar memoria
    if (positions.empty())
    {
        return;
    }

    quickSortRecursive(positions, listings, 0, static_cast<int>(positions.size()) - 1, field, ascending);
}

void SortManager::quickSortRecursive(vector<int>& positions, const vector<Listing>& listings, int left, int right, SortField field, bool ascending)
{
    // caso base: si el rango tiene 0 o 1 elemento ya esta ordenado
    if (left >= right)
    {
        return;
    }

    // separo los menores y mayores usando un pivote
    int pivotIndex = partition(positions, listings, left, right, field, ascending);

    // ordeno recursivamente los dos lados del pivote
    quickSortRecursive(positions, listings, left, pivotIndex - 1, field, ascending);
    quickSortRecursive(positions, listings, pivotIndex + 1, right, field, ascending);
}

int SortManager::partition(vector<int>& positions, const vector<Listing>& listings, int left, int right, SortField field, bool ascending)
{
    // tomo como pivote el ultimo elemento del rango
    double pivot = getValue(listings[positions[right]], field);
    int smallerIndex = left - 1;

    for (int current = left; current < right; current++)
    {
        double currentValue = getValue(listings[positions[current]], field);

        // comparo segun el campo elegido: precio, resenas, calificacion o disponibilidad
        if (goesBefore(currentValue, pivot, ascending))
        {
            smallerIndex++;
            int temp = positions[smallerIndex];
            positions[smallerIndex] = positions[current];
            positions[current] = temp;
        }
    }

    // coloco el pivote en su posicion final
    int temp = positions[smallerIndex + 1];
    positions[smallerIndex + 1] = positions[right];
    positions[right] = temp;

    return smallerIndex + 1;
}

double SortManager::getValue(const Listing& listing, SortField field)
{
    // devuelvo el valor numerico que se usara para comparar en quicksort
    switch (field)
    {
    case PRICE:
        return listing.price;
    case REVIEWS:
        return listing.numberOfReviews;
    case RATING:
        return listing.reviewRateNumber;
    case AVAILABILITY:
        return listing.availability365;
    default:
        return listing.price;
    }
}

bool SortManager::goesBefore(double a, double b, bool ascending)
{
    // esta funcion decide si ordeno de menor a mayor o al reves
    if (ascending)
    {
        return a <= b;
    }

    return a >= b;
}
