#pragma once

#include <string>

using namespace std;

// aca defino los datos principales que voy a usar de cada alojamiento
// no cargo todas las columnas del csv, solo las que sirven para buscar, filtrar, ordenar y mostrar resultados utiles
struct Listing
{
    int id;                         // id unico del alojamiento
    string name;                    // nombre del alojamiento
    long long hostId;               // id del anfitrion, es long long porque el numero es grande
    string hostIdentityVerified;    // indica si el host esta verificado o no
    string hostName;                // nombre del anfitrion
    string neighbourhoodGroup;      // zona general donde esta el alojamiento
    string neighbourhood;           // barrio especifico
    double lat;                     // latitud para ubicarlo geograficamente
    double lon;                     // longitud para ubicarlo geograficamente
    string country;                 // pais del alojamiento
    string roomType;                // tipo de habitacion o alojamiento
    double price;                   // precio por noche
    int minimumNights;              // cantidad minima de noches
    int numberOfReviews;            // cantidad de resenas
    int reviewRateNumber;           // calificacion del alojamiento
    int availability365;            // dias disponibles durante el ano
    string houseRules;              // reglas del alojamiento, sirve como texto extra para busquedas
};
