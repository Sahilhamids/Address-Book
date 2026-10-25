/*
 * ============================================================
 *  File     : file.c
 *  Author   : Sahil Hamid Shaikh
 *  Batch    : 26022D
 *  Roll No  : 26022_283
 * ============================================================
 *  Description:
 *      Handles all file I/O for the Address Book.
 *      Contacts are stored in a CSV file with a count header
 *      in the format:  #<count>\nname,phone,email,address\n...
 * ============================================================
 */

#include<stdio.h>
#include "../include/contact.h"
#include "../include/file.h"

/* Path to the CSV data file used for persistent storage */
#define DATA_FILE "data/contacts.csv"

/* ============================================================
 *  loadContacts
 *  Reads contacts from the CSV data file into the global
 *  contacts[] array. The first line of the file contains the
 *  number of contacts in the format '#<count>'.
 *  If the file does not exist, contactsCount is set to 0.
 * ============================================================ */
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

/* ============================================================
 *  initializeContacts
 *  Called once at program start to load saved contacts from
 *  the data file into memory via loadContacts().
 * ============================================================ */
void initializeContacts(void)
{
    loadContacts();
}

/* ============================================================
 *  saveContacts
 *  Writes all contacts currently in the global contacts[]
 *  array to the CSV data file, overwriting any previous data.
 *  The first line written is the contact count header '#<n>'.
 * ============================================================ */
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