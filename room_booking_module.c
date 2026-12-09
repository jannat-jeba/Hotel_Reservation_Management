#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Room
{
    int roomNo;
    char type[30];
    float rent;
};

struct Booking
{
    int customerID;
    int roomNo;
    int days;
};

void addRoom();
void viewRooms();
void updateRoom();
void deleteRoom();
void bookRoom();
void cancelBooking();