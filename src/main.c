/*
 * ============================================================
 *  Project  : Address Book
 *  File     : main.c
 *  Author   : Sahil Hamid Shaikh
 *  Batch    : 26022D
 *  Roll No  : 26022_283
 * ============================================================
 *  Description:
 *      A console-based Address Book application written in C.
 *      It allows the user to add, display, search, delete and
 *      update contacts. All contacts are persisted to a CSV
 *      file so data is retained between program runs.
 *
 *  Features:
 *      - Add new contacts (name, phone, email, address)
 *      - Display all contacts (sorted / unsorted)
 *      - Search contacts by name, phone or email
 *      - Delete a single contact or all contacts
 *      - Update name, phone or email of an existing contact
 *      - Auto-save contacts on exit
 * ============================================================
 */

#include<stdio.h>
#include "../include/contact.h"
#include "../include/file.h"

int main()
{   
    int c;

    /* Load existing contacts from the CSV file before showing the menu */
    initializeContacts();

    int choice = -1;

    do
    {   
        /* Display the application banner */
        printf("\n============================================================================================================\n"
                "=============================================== ADDRESS BOOK ===============================================\n"
                "============================================================================================================\n");

        /* Display the main menu */
        printf("\n===============================================     MENU     ===============================================\n");
        printf(
            "1. Add contacts\n"
            "2. Display contacts\n"
            "3. Search contact\n"
            "4. Delete contacts\n"
            "5. Update contact\n"
            "6. Save & Exit\n\n");

        printf("Enter choice: ");
        scanf("%d",&choice);
        while ((c = getchar()) != '\n' && c != EOF); /* clear input buffer after reading integer */

        /* Validate the menu choice; keep prompting until a valid option (1-6) is entered */
        while ( !(choice > 0 && choice <=6) )
        {
            printf("Error: Invalid input, try again\n");
            printf("Enter choice: ");
            scanf("%d",&choice);
            while ((c = getchar()) != '\n' && c != EOF);
        }

        /* Execute the selected menu option */
        switch(choice)
        {
            case 1:
            addContact();                       /* Add one or more new contacts */
            printf("Press ENTER for MENU: ");
            getchar();
            break;

            case 2:
            displayContacts();                  /* Show all stored contacts */
            printf("Press ENTER for MENU: ");
            getchar();
            break;

            case 3: 
            searchContact();                    /* Search contacts by name, phone or email */
            printf("Press ENTER for MENU: ");
            getchar(); 
            break;

            case 4: 
            deleteContact();                    /* Delete a single contact or wipe all contacts */
            printf("Press ENTER for MENU: ");
            getchar();
            break;

            case 5:
            updateContact();                    /* Update name, phone or email of a contact */
            printf("Press ENTER for MENU: ");
            getchar();
            break;

            case 6:
            /* Save all contacts to file and exit the application */
            saveContacts();
            printf("\n.............  Have a Good Day! ..............\n\n");
            saveContacts();
            break;
        }

    }while(choice != 6); /* Repeat menu until user selects Exit */

    /* Final save to ensure no data loss on exit */
    saveContacts();
    return 0;
}