 #pragma once 

 #include <string>

 using namespace std;

 struct Listing
{
    int id;
    string name;
    int hostId;
    string hostName;
    string neighbourhood;
    string roomType;
    double price;
    int minimumNights;
    int numberOfReviews;
    int availability365;
};
