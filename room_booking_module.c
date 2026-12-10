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
void addRoom()
{
    FILE *fp;
    struct Room r;

    fp = fopen("room.txt","a");

    printf("Room Number: ");
    scanf("%d",&r.roomNo);

    printf("Room Type: ");
    scanf("%s",r.type);

    printf("Room Rent: ");
    scanf("%f",&r.rent);

    fprintf(fp,"%d %s %.2f\n",
            r.roomNo,
            r.type,
            r.rent);

    fclose(fp);

    printf("Room Added Successfully!\n");
}