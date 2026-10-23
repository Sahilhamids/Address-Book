#include<stdio.h>
#include "../include/contact.h"
#include "../include/file.h"
#define DATA_FILE "data/contacts.csv"



void loadContacts(void)
{
    FILE *fp;
    fp = fopen(DATA_FILE,"r");
    //File doesn't exist
    if (fp == NULL)
    {   
        printf("Error: File does not exist!\n");
        contactsCount=0;
        return;
    }

    //read contacts count
    if (fscanf(fp, "#%d\n", &contactsCount) != 1)
    {
        printf("Error: Invalid header format, '#count'\n");\
        fclose(fp);
        return;
    }

    //Read contacts from the file into array
    for (int i = 0; i < contactsCount; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^,],%[^\n]\n", 
            contacts[i].name, 
            contacts[i].phone, 
            contacts[i].email, 
            contacts[i].address);
    }

    fclose(fp);
}
void initializeContacts(void)
{
    loadContacts();
}
void saveContacts(void)
{
    FILE *fp;
    fp = fopen(DATA_FILE,"w");
    if (fp == NULL)
    {
        printf("Error opening file\n");
        contactsCount=0;
        return;
    }
    fprintf(fp, "#%d\n", contactsCount);
    for (int i = 0; i < contactsCount; i++)
    {
        fprintf(fp, "%s,%s,%s,%s\n", 
            contacts[i].name, 
            contacts[i].phone, 
            contacts[i].email, 
            contacts[i].address);
    }
    fclose(fp);
}