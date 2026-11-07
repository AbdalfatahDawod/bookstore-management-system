/* Name: Abdalfatah Marwan Dawoud
   ID: 1231540
   LS : 6
   Lap : 5L */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXSIZE 100
#define NAMESIZE 50
void displayMainMenu();
void addBook( char names[][NAMESIZE],int bins[],double prices[],int *size);
void removeBook(char names[][NAMESIZE],int bins[],double prices[],int *size);
void searchForBook(char names[][NAMESIZE],int bins[],double prices[],int size);
void printBooks(char names[][NAMESIZE],int bins[],double prices[],int size);
void uploadDataFile(char names[][NAMESIZE],int bins[],double prices[],int *size);
void updateDataFile(char names[][NAMESIZE],int bins[],double prices[],int size);

int main()
{
    int op,bins[MAXSIZE],size=0;
    double prices[MAXSIZE];
    char names[MAXSIZE][NAMESIZE];
    printf("Welcome to the Bookstore Management System!\n\n");
    uploadDataFile(names,bins,prices,&size);
    do
    {
        displayMainMenu();
        scanf("%d",&op);
        switch (op)
        {

        case 1 :
            addBook( names,bins, prices, &size);
            break;
        case 2:
            removeBook( names,bins, prices, &size);
            break;
        case 3:
            searchForBook( names,bins, prices,size);
            break;
        case 4:
            printBooks( names,bins, prices, size);
            break;
        case 5:
            updateDataFile(names, bins, prices, size);
            break;
        default :
            printf("Invalid choice Please enter the number between (1-5)\n\n");
            break;
        }
    }
    while(op !=5);


    return 0;
}
void displayMainMenu()
{

    printf("\n************************************************\n");
    printf("Please Select an Operation (1-5)"
           "\n1- Add a Book:"
           "\n2- Remove a Book:"
           "\n3- Search for a Book:"
           "\n4- Print Book List"
           "\n5- Exit System:\n");
}
void addBook(char names[][NAMESIZE],int bins[],double prices[],int *size)
{


    if (*size>=MAXSIZE)
    {
        printf("Error the book list is Full\n");
    }
    else
    {
        int newBin;
        double newPrice;
        char newName[NAMESIZE];
        printf("Enter the bin number for the new book\n");
        scanf("%d",&newBin);
        int i;
        for ( i=0; i<*size; i++)
        {
            if (newBin == bins[i])
            {

                printf("Error The book with bin number %d actually exists\n",newBin);
                break;
            }
            else if (newBin<bins[i])
            {
                break;
            }
        }
        if (newBin!=bins[i])
        {
            printf("Enter name for the new book\n");
            scanf("%s",newName);
            printf("Enter price for the new book\n");
            scanf("%lf",&newPrice);
            for (int j=*size; j>i; j--)
            {
                bins[j]=bins[j-1];
                prices[j]=prices[j-1];
                strcpy(names[j],names[j-1]);
            }
            bins[i]=newBin;
            prices[i]=newPrice;
            strcpy(names[i],newName);
            printf("Book with bin %d has been added\n",newBin);
            *size+=1;
        }

    }
}

void removeBook(char names[][NAMESIZE],int bins[],double prices[],int *size)
{

    if (*size ==0)
    {
        printf("Error The book list is empty\n");
    }
    else
    {
        int binRemove;
        printf("Enter the bin number for book to remove\n");
        scanf("%d",&binRemove);
        int i,flag=0;

        for (i=0; i<*size; i++)
        {
            if (binRemove == bins[i])
            {

                flag =1;
                break;
            }
        }
        if(flag !=1)
        {
            printf("Error The book with bin# %d does not exist\n",binRemove);
        }
        else
        {
            for (int j =i; j<*size-1; j++)
            {
                strcpy(names[j],names[j+1]);
                bins[j] = bins[j + 1];
                prices[j] = prices[j + 1];
            }
            *size-=1;
            printf("Book with bin# %d has been removed\n",binRemove);
        }
    }
}
void searchForBook(char names[][NAMESIZE],int bins[],double prices[],int size)
{
    if (size == 0)
    {
        printf("Error Book list is empty.\n");
    }
    else
    {
        int searchBin;
        printf("Enter bin number to search for:\n");
        scanf("%d", &searchBin);

        int i, flag = 0;
        for (i = 0; i < size; i++)
        {
            if (bins[i] == searchBin)
            {
                flag=1;
                break;
            }
        }

        if (flag!=1)
        {
            printf("Error Book does not found.\n");
        }
        else
        {

            printf("Book found:\n");
            printf("Names = %s     Bin# = %d    Price = %.2lf\n",names[i],bins[i],prices[i]);
        }
    }

}
void printBooks(char names[][NAMESIZE],int bins[],double prices[],int size)
{
    if (size ==0)
    {
        printf("Book list is empty\n");
    }
    else
    {
        printf("Book List:\n");
        for (int i=0; i<size; i++)
        {

            printf("Name = %-40sBin# = %-10dPrice = %-10.2lf\n",names[i],bins[i],prices[i]);

        }
    }
}
void uploadDataFile(char names[][NAMESIZE],int bins[],double prices[],int *size)
{

    FILE *file = fopen("books.txt","r");

    while((fscanf(file,"%s%d%lf",names[*size],&bins[*size],&prices[*size]))!=EOF)
    {
        *size+=1;
    }
    fclose(file);
    printf("Uploading data File ....\n"
           "Data File Uploading\n");
}

void updateDataFile(char names[][NAMESIZE],int bins[],double prices[],int size)
{

    FILE *file;
    file =fopen("books.txt","w");
    for (int i=0; i<size; i++)
    {
        fprintf(file,"%-30s%-10d%-10.2lf\n",names[i],bins[i],prices[i]);
    }
    fclose(file);
    printf("Updating data File ...\n"
           "Data File Update\n\n"
           "Thank you for using My BookStore Management System GoodBye!\n");


}
