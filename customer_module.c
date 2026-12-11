#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Customer
{
    int id;
    char name[50];
    char phone[20];
};

void login();
void addCustomer();
void viewCustomers();
void searchCustomer();
void updateCustomer();
void deleteCustomer();

void login()
{
    char username[20];
    char password[20];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    if(strcmp(username,"admin")==0 &&
    strcmp(password,"1234")==0)
    {
     printf("\nLogin Successful!\n");
    }
    else
    {
     printf("\nInvalid Username or Password!\n");
     exit(0);
    }
}
void addCustomer()
{
    FILE *fp;
    struct Customer c;

    fp = fopen("customer.txt","a");

    printf("\nEnter Customer ID: ");
    scanf("%d",&c.id);

    printf("Enter Name: ");
    scanf("%s",c.name);

    printf("Enter Phone: ");
    scanf("%s",c.phone);

    fprintf(fp,"%d %s %s\n", c.id, c.name,c.phone);

    fclose(fp);

    printf("\nCustomer Added Successfully!\n");
}
void viewCustomers()
{
    FILE *fp;
    struct Customer c;

    fp = fopen("customer.txt","r");

    if(fp == NULL)
    {
        printf("\nNo Customer Found!\n");
        return;
    }

    printf("\nID\tNAME\tPHONE\n");
    printf("--------------------------------\n");

    while(fscanf(fp,"%d %s %s",&c.id, c.name,c.phone) != EOF)
    {
        printf("%d\t%s\t%s\n", c.id, c.name,c.phone);
    }

    fclose(fp);
}
void searchCustomer()
{
    FILE *fp;
    struct Customer c;
    int searchID;
    int found = 0;

    printf("\nEnter Customer ID: ");
    scanf("%d",&searchID);

    fp = fopen("customer.txt","r");

    if(fp == NULL)
    {
        printf("\nFile Not Found!\n");
        return;
    }

    while(fscanf(fp,"%d %s %s", &c.id, c.name, c.phone)!=EOF)
    {
        if(c.id == searchID)
        {
            printf("\nCustomer Found\n");
            printf("ID    : %d\n",c.id);
            printf("Name  : %s\n",c.name);
            printf("Phone : %s\n",c.phone);
            found = 1;
            break;
        }
    }

    fclose(fp);
    if(found == 0)
    {
        printf("\nCustomer Not Found!\n");
    }
}
void updateCustomer()
{
    FILE *fp,*temp;
    struct Customer c;
    int id;
    int found = 0;
    printf("\nEnter Customer ID to Update: ");
    scanf("%d",&id);
    fp = fopen("customer.txt","r");
    temp = fopen("temp.txt","w");
    while(fscanf(fp,"%d %s %s", &c.id, c.name,c.phone)!=EOF)
    {
        if(c.id == id)
        {
            found = 1;
            printf("New Name: ");
            scanf("%s",c.name);
            printf("New Phone: ");
            scanf("%s",c.phone);
        }

        fprintf(temp,"%d %s %s\n", c.id, c.name, c.phone);
    }
    fclose(fp);
    fclose(temp);
    remove("customer.txt");
    rename("temp.txt","customer.txt");
    if(found)
     printf("\nCustomer Updated Successfully!\n");
    else
     printf("\nCustomer Not Found!\n");
}
void deleteCustomer()
{
    FILE *fp,*temp;
    struct Customer c;
    int id;
    int found = 0;
    printf("\nEnter Customer ID to Delete: ");
    scanf("%d",&id);
    fp = fopen("customer.txt","r");
    temp = fopen("temp.txt","w");
    while(fscanf(fp,"%d %s %s",&c.id, c.name, c.phone)!=EOF)
    {
        if(c.id == id)
        {
            found = 1;
        }
        else
        {
            fprintf(temp,"%d %s %s\n", c.id, c.name,c.phone);
        }
    }
    fclose(fp);
    fclose(temp);
    remove("customer.txt");
    rename("temp.txt","customer.txt");
    if(found)
        printf("\nCustomer Deleted Successfully!\n");
    else
        printf("\nCustomer Not Found!\n");
}
int main()
{
    int choice;
while(1)
    {
    printf("\n1. Add Customer");
    printf("\n2. View Customer");
    printf("\n3. Search Customer");
    printf("\n4. Update Customer");
    printf("\n5. Delete Customer");
    printf("\n6. Exit");

    scanf("%d",&choice);
switch(choice)
{
 case 1:
    addCustomer();
     break;
 case 2:
    viewCustomers();
    break;
  case 3:
    searchCustomer();
    break;
 case 4:
    updateCustomer();
    break;
 case 5:
    deleteCustomer();
    break;
 case 6:
     exit(0);
    }
    }

    return 0;
}