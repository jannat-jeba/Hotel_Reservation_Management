#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct {
    int roomNumber;
    char roomType[30];
    float price;
    int isBooked;
    char guestName[50];
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void addRoom();
void viewRooms();
void updateRoom();
void deleteRoom();
void bookRoom();
void cancelBooking();
int findRoomIndex(int roomNumber);
void clearInputBuffer();