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
void viewRooms()
{
    FILE *fp;
    struct Room r;

    fp=fopen("room.txt","r");

    if(fp==NULL)
    {
        printf("No Room Found!\n");
        return;
    }

    printf("\nRoomNo\tType\tRent\n");

    while(fscanf(fp,"%d %s %f",
                 &r.roomNo,
                 r.type,
                 &r.rent)!=EOF)
    {
        printf("%d\t%s\t%.2f\n",
               r.roomNo,
               r.type,
               r.rent);
    }

    fclose(fp);
}
void updateRoom()
{
    FILE *fp,*temp;
    struct Room r;

    int roomNo;
    int found = 0;

    printf("Enter Room Number: ");
    scanf("%d",&roomNo);

    fp=fopen("room.txt","r");
    temp=fopen("temp.txt","w");

    while(fscanf(fp,"%d %s %f",
                 &r.roomNo,
                 r.type,
                 &r.rent)!=EOF)
    {
        if(r.roomNo==roomNo)
        {
            found=1;

            printf("New Type: ");
            scanf("%s",r.type);

            printf("New Rent: ");
            scanf("%f",&r.rent);
        }

        fprintf(temp,"%d %s %.2f\n",
                r.roomNo,
                r.type,
                r.rent);
    }

    fclose(fp);
    fclose(temp);

    remove("room.txt");
    rename("temp.txt","room.txt");

    if(found)
        printf("Room Updated Successfully!\n");
    else
        printf("Room Not Found!\n");
}
void deleteRoom()
{
    FILE *fp,*temp;
    struct Room r;

    int roomNo;
    int found=0;

    printf("Enter Room Number: ");
    scanf("%d",&roomNo);

    fp=fopen("room.txt","r");
    temp=fopen("temp.txt","w");

    while(fscanf(fp,"%d %s %f",
                 &r.roomNo,
                 r.type,
                 &r.rent)!=EOF)
    {
        if(r.roomNo==roomNo)
        {
            found=1;
        }
        else
        {
            fprintf(temp,"%d %s %.2f\n",
                    r.roomNo,
                    r.type,
                    r.rent);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("room.txt");
    rename("temp.txt","room.txt");

    if(found)
        printf("Room Deleted Successfully!\n");
    else
        printf("Room Not Found!\n");
}
void bookRoom()
{
    FILE *fp;
    struct Booking b;

    fp=fopen("booking.txt","a");

    printf("Customer ID: ");
    scanf("%d",&b.customerID);

    printf("Room Number: ");
    scanf("%d",&b.roomNo);

    printf("Days: ");
    scanf("%d",&b.days);

    fprintf(fp,"%d %d %d\n",
            b.customerID,
            b.roomNo,
            b.days);

    fclose(fp);

    printf("Room Booked Successfully!\n");
}
void cancelBooking()
{
    FILE *fp,*temp;

    int cid,rno,days;
    int roomNo;
    int found=0;

    printf("Enter Room Number: ");
    scanf("%d",&roomNo);

    fp=fopen("booking.txt","r");
    temp=fopen("temp.txt","w");

    while(fscanf(fp,"%d %d %d",
                 &cid,
                 &rno,
                 &days)!=EOF)
    {
        if(rno==roomNo)
        {
            found=1;
        }
        else
        {
            fprintf(temp,"%d %d %d\n",
                    cid,
                    rno,
                    days);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("booking.txt");
    rename("temp.txt","booking.txt");

    if(found)
        printf("Booking Cancelled!\n");
    else
        printf("Booking Not Found!\n");
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n1. Add Room");
        printf("\n2. View Rooms");
        printf("\n3. Update Room");
        printf("\n4. Delete Room");
        printf("\n5. Book Room");
        printf("\n6. Cancel Booking");
        printf("\n7. Exit");

        printf("\nEnter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addRoom();
                break;

            case 2:
                viewRooms();
                break;

            case 3:
                updateRoom();
                break;

            case 4:
                deleteRoom();
                break;

            case 5:
                bookRoom();
                break;

            case 6:
                cancelBooking();
                break;

            case 7:
                exit(0);

            default:
                printf("\nInvalid Choice!");
        }
    }

    return 0;
}
