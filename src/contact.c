/*
 * ============================================================
 *  File     : contact.c
 *  Author   : Sahil Hamid Shaikh
 *  Batch    : 26022D
 *  Roll No  : 26022_283
 * ============================================================
 *  Description:
 *      Implements all core Address Book operations:
 *      add, display, search, delete, update, and sort.
 *      Also contains input validation helpers for name,
 *      phone number and email, and a uniqueness checker.
 * ============================================================
 */

#include <stdio.h>
#include <string.h>   // For strcmp
#include <strings.h>  // For strcasecmp
#include "../include/contact.h"
#include "../include/file.h"

/* Forward declarations for sorting helper functions */
int isUpper(int ch);
int lowerToUpper(int ch);

/* Forward declarations for input validation functions */
int validatePhone(char[]);
int validateName(char[]);
int validateEmail(char[]);
int is_unique(char[]);

/* Global array that holds all contacts in memory */
Contact contacts[MAX_CONTACTS];

/* Array that stores array indices of contacts found during a search */
int index_arr[MAX_CONTACTS];

/* Number of contacts currently stored in index_arr */
int size_index_arr;

/* Total number of contacts currently in the address book */
int contactsCount = 0;

/* Global serial counter used by displayContact() for numbered output */
int serial_i = 1;

/* Variable used to consume leftover characters from the input buffer */
char c;

/* ============================================================
 *  addContact
 *  Prompts the user to enter contact details (name, phone,
 *  email, address) one at a time, validates each field, checks
 *  for duplicates, and adds the contact to the global array.
 *  The user can add multiple contacts in one session.
 * ============================================================ */
void addContact(void)
{             
    printf("\n=============================================== ADD CONTACT ==============================================\n\n");
    int run = 1;// For running loop for adding multiple contacts
    char choice; 
    char buffer[100];
    int unique;
    
    while (run)
    { 
        //Get name from user
        for(int i=0; i<3; i++)
        {
            printf("Enter Name: ");
            scanf("%[^\n]",buffer);
            while ((c = getchar()) != '\n' && c != EOF);
            //validate name 
            unique = is_unique(buffer);
            if (validateName(buffer) == 0)
            {
                if(i==2)
                {
                    printf("Error: 3 attempts exausted. Adding contact failed!\n");
                    return;
                }
                printf("Try again\n");
            }
            else if(unique==1)
            {
                //After successful validation add to the list
                strcpy(contacts[contactsCount].name,buffer);
                break;
            }else return;
        }
        //Get phone
        for(int i=0; i<3; i++)
        {
            printf("Enter Phone Number: ");
            scanf("%[^\n]",buffer);
            while ((c = getchar()) != '\n' && c != EOF);
            //validate phone
            unique = is_unique(buffer);
            if (validatePhone(buffer) == 0)
            {
                if(i==2)
                {
                    printf("Error: 3 attempts exausted. Adding contact failed!\n");
                    return;
                }
                printf("Try again, %d attempts left \n",2-i);
            }
            else if (unique == 1)
            {
                //After successful validation add to the list
                strcpy(contacts[contactsCount].phone,buffer);
                break;
            }else return;
        }
        
        //Get email
        for(int i=0; i<3; i++)
        {
            printf("Enter Email ID: ");
            scanf("%[^\n]",buffer);
            while ((c = getchar()) != '\n' && c != EOF);
            //validate name 
            unique = is_unique(buffer);
            if (validateEmail(buffer) == 0)
            {
                if(i==2)
                {
                    printf("Error: 3 attempts exausted. Adding contact failed!\n");
                    return;
                }
                printf("Try again, %d attempts left \n",2-i);
            }
            else if (unique == 1)
            {
                //After successful validation add to the list
                strcpy(contacts[contactsCount].email,buffer);
                break;
            }else return;
        }
        //Get address
        printf("Enter Address: ");
        scanf("%[^\n]",contacts[contactsCount].address);
        while ((c = getchar()) != '\n' && c != EOF);

        //After adding one contact increment contactsCount
        contactsCount++;

        printf(".................  Contact added successfully! .................\n");

        //ask to add more
        printf("Want to add more, Press (y/n) -->");
        scanf("%c",&choice);
        while ((c = getchar()) != '\n' && c != EOF);
        int j=2;
        while (j > 0 && choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N')
        {
            j--;
            printf("Error: Invalid input, try again..\n");
            printf("Want to add more contact ? Press y/n: ");
            scanf("%c",&choice);
            while ((c = getchar()) != '\n' && c != EOF);
        }
        switch(choice)
        {
            case 'y':
            case 'Y': break;
            case 'n':
            case 'N': run=0;
            break;
        }   
    }
}

/* ============================================================
 *  deleteContact
 *  Allows the user to delete a single contact (searched first)
 *  or wipe all contacts after password verification.
 *  Deletion is done by shifting remaining elements left.
 * ============================================================ */
void deleteContact(void)
{
    int choice;
    char contact[30];
    int index;

    printf("============================================== DELETE CONTACTS ==============================================\n");
    printf(
        "\t1. Delete contact\n"
        "\t2. Delete all contacts\n"
        "\t3. Cancle\n");

    printf("Enter choice number: ");
    scanf("%d",&choice);
    while ((c = getchar()) != '\n' && c != EOF);
    char option; // Confirmation yes or no y/n
    int ret;
    switch (choice)
    {
        case 1: ;
            //check if contact exists or not
            ret = searchContact();
            if ( ret == 1)
            {   
                if(size_index_arr==1)
                {
                    // display contact
                    index = index_arr[0];
                    printf("Are you sure you want to delete this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);

                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            //delete
                            for (int i = index; i < contactsCount-1; i++)
                            {
                                contacts[i] = contacts[i+1];
                            }
                            contactsCount--;
                            printf("\n--> Contact deleted successfully.\n");
                            return;
                            break;
                        case 'n':
                        case 'N': 
                            return;
                            break;
                    }
                    
                }
                else
                {
                    /*for(int i=0; i < size_index_arr; i++)
                    {
                        index = index_arr[i];
                        displayContact(index);
                    }*/
                    //Choose which contact to delete with respect to seriar number
                    int sr_no;
                    printf("Enter the Sr.No of the contact you want to delete -->");
                    scanf("%d",&sr_no);
                    while ((c = getchar()) != '\n' && c != EOF);
                    
                    if (sr_no < 1 || sr_no > size_index_arr)
                    {
                        printf("Error: Invalid Sr.No\n");
                        break;
                    }
                    index = index_arr[sr_no - 1]; // use the chosen contact's actual index
                    printf("Are you sure you want to delete this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);
                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            //delete
                            for (int i = index; i < contactsCount-1; i++)
                            {
                                contacts[i] = contacts[i+1];
                            }
                            contactsCount--;
                            printf("\nContact deleted successfully.\n");
                            break;
                        case 'n':
                        case 'N': 
                            printf("Delete operation cancled!\n");
                            break;
                    }
                }
            }
            else if (ret == -1)
            {
                printf("xxxxxxxxxxxx  Delete operation failed  xxxxxxxxxxxxxxx\n");
            }
            else if (ret == 0) //
            {
                printf("...............  Contact not found  ................\n");
            }
            break;
        case 2: int pass;
                printf("PLEASE ENTER PASSWORD TO DELETE ALL CONTACTS: ");
                scanf("%d",&pass);
                while ((c = getchar()) != '\n' && c != EOF);
                short i=1;
                while (i <= 3 && pass != 1234)
                {   
                    printf("\nWrong password, try again\nPassword: ");
                    scanf("%d",&pass);
                    while ((c = getchar()) != '\n' && c != EOF);
                    i++;
                }
                if (pass != 1234)
                {
                    printf("\nAttempts Exausted. Delete Operation Cancled!\n");
                    break;
                }
                contactsCount=0;
                saveContacts();
                printf("\n--> ALL CONTACTS DELETED SUCCESSFULLY\n");
                break;
        case 3: printf("--> Delete Operatation Cancelled\n");
        break;            

    }
}

/* ============================================================
 *  displayContact
 *  Prints a single contact row in a formatted table.
 *  Parameter i : index of the contact in the contacts[] array.
 * ============================================================ */
void displayContact(int i)
{   
    printf("| %-4d | %-25s | %-10s | %-25s | %-30s |\n",serial_i,contacts[i].name,contacts[i].phone,contacts[i].email,contacts[i].address);
    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
}

/* ============================================================
 *  displayContacts
 *  Displays all contacts in a formatted table.
 *  The user chooses whether to view the list sorted (A-Z by
 *  name) or in the original insertion order.
 * ============================================================ */
void displayContacts(void)
{   

    if (contactsCount == 0)
    {
        printf("--> No contacts found, Address book is empty\n");
        return;
    }
    int choice;
    printf("\t1. Display Sorted list\n"
           "\t2. Display Unsorted list\n");
    printf("Enter choice -->");
    scanf("%d",&choice);
     while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
    if (choice == 1) sortContacts();
    printf("\n=============================================== CONTACTS LIST ===============================================\n\n");
    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
    for (int i=0; i< contactsCount; i++)
    {   
        printf("| %-4d | %-25s | %-10s | %-25s | %-30s |\n",i+1,contacts[i].name,contacts[i].phone,contacts[i].email,contacts[i].address);
        printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
    }
}

/* ============================================================
 *  searchContact
 *  Searches contacts by name, phone or email using a prefix
 *  (case-insensitive) match. Fills index_arr[] with the indices
 *  of all matching contacts and sets size_index_arr.
 *
 *  Returns:
 *    1  - one or more contacts found
 *    0  - no contact found or user exited
 *   -1  - validation failed (3 bad attempts)
 * ============================================================ */
int searchContact(void) /* returns 1 if found, 0 if not found, -1 if user input error limit */
{   
    printf("\n===============================================    SEARCH    ===============================================\n\n");
    char contact[40];
    int choice;
    int found=0;
    int n;
    size_index_arr = 0;
    printf("1. Search by Name\n"
           "2. Search by Phone number\n"
           "3. Search by Email ID\n"
           "4. Exit\n");
    printf("Enter choice -> ");
    scanf("%d",&choice);
    while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
    switch(choice)
    {
        case 1:
            //Get name from user
            for(int i=0; i<3; i++)
            {
                printf("Enter the Name: ");
                scanf("%[^\n]",contact);
                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                //validate name 
                if (validateName(contact) == 0)
                {
                    if(i==2)
                    {
                        printf("Error: 3 attempts exausted. Search operation failed!\n");
                        return -1;
                    }
                    printf("Try again\n");
                }
                else
                {
                    break; 
                }
            }
            //After successful validation then only search in the list
            n = strlen(contact);
            printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
            printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
            printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
            for(int i=0; i < contactsCount; i++)
            {
                if ( (strncasecmp(contacts[i].name , contact,n) == 0) )
                { 
                    displayContact(i);
                    serial_i++; // Global variable for printing serial number from display function
                    found = 1;
                    index_arr[size_index_arr] = i;
                    size_index_arr++;
                }
            }
            serial_i = 1; //reset for next use
            break;
        case 2:
            //Get Phone number from user
            for(int i=0; i<3; i++)
            {
                printf("Enter the Phone number: ");
                scanf("%[^\n]",contact);
                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                //validate name 
                if (validatePhone(contact) == 0)
                {
                    if(i==2)
                    {
                        printf("Error: 3 attempts exausted. Search operation failed!\n");
                        return -1;
                    }
                    printf("Try again\n");
                }
                else
                {
                    break; 
                }
            }
            //After successful validation then only search in the list
            n = strlen(contact);
            for(int i=0; i < contactsCount; i++)
            {
                if ( (strncasecmp(contacts[i].phone, contact, n) == 0) )
                {
                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address"); 
                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                    displayContact(i);
                    serial_i++; // Global variable for printing serial number from display function
                    found = 1;
                    index_arr[size_index_arr] = i;
                    size_index_arr++;
                }
            }
            serial_i = 1; //reset for next use
            break;
        case 3:
            //Get Email from user
            for(int i=0; i<3; i++)
            {
                printf("Enter the Email ID: ");
                scanf("%[^\n]",contact);
                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                //validate name 
                if (validateEmail(contact) == 0)
                {
                    if(i==2)
                    {
                        printf("Error: 3 attempts exausted. Search operation failed!\n");
                        return -1;
                    }
                    printf("Try again\n");
                }
                else{
                    break; //break attempt loop
                }
            }
            //After successful validation then only search in the list
            n = strlen(contact);
            for(int i=0; i < contactsCount; i++)
            {
                if ( (strncasecmp(contacts[i].email , contact,n) == 0) )
                { 
                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                    displayContact(i);
                    serial_i++; // Global variable for printing serial number from display function
                    found = 1;
                    index_arr[size_index_arr] = i;
                    size_index_arr++;
                }
            }
            serial_i = 1; //reset for next use
            break;
        case 4:
            return 0;
        default:
            printf("\nError: Invalid choice\n");
            return 0;
            break;
    }

    if (!found)
    {  
        printf("Searched Contact Not Found!\n");
        return 0;
    }
    return 1; //found
}

/* ============================================================
 *  updateContact
 *  Lets the user update a contact's name, phone or email.
 *  First searches for the contact, then validates the new
 *  value before overwriting the stored field.
 * ============================================================ */
void updateContact(void)
{   
    int choice;
    char buffer[50];
    int index;
    printf("============================================== UPDATE CONTACT ==============================================\n");
    printf(
        "\t1. Update Name\n"
        "\t2. Update Phone Number\n"
        "\t3. Update Email\n"
        "\t4. Cancle\n");

    printf("Enter choice number -> ");
    scanf("%d",&choice);
    while ((c = getchar()) != '\n' && c != EOF);
    char option; // Confirmation yes or no y/n
    int ret;
    int unique;
    switch (choice)
    {
        case 1: ;
            //check if contact exists or not
            ret = searchContact();
            if ( ret == 1)
            {   
                if(size_index_arr==1)
                {
                    // display contact
                    index = index_arr[0];
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);

                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Name: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                ret = validateName(buffer);
                        
                                if (ret == 1  )
                                {
                                    //update 
                                    strcpy(contacts[index].name, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Name updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;

                                }
                                else if (ret == 0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                    
                }
                else
                {
                    /*for(int i=0; i < size_index_arr; i++)
                    {
                        index = index_arr[i];
                        displayContact(index);
                    }*/
                    //Choose which contact to delete with respect to seriar number
                    int sr_no;
                    printf("Enter the Sr.No of the contact you want to delete -->");
                    scanf("%d",&sr_no);
                    while ((c = getchar()) != '\n' && c != EOF);
                    
                    if (sr_no < 1 || sr_no > size_index_arr)
                    {
                        printf("Error: Invalid Sr.No\n");
                        break;
                    }
                    index = index_arr[sr_no - 1]; // use the chosen contact's actual index
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);
                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Name: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                ret = validateName(buffer);
                                
                                if (ret == 1)
                                {
                                    //update 
                                    strcpy(contacts[index].name, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Name updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;

                                }
                                else if (ret==0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                }
            }
            else if (ret == -1)
            {
                printf("xxxxxxxxxxxx  Update operation failed  xxxxxxxxxxxxxxx\n");
            }
            else if (ret == 0) //
            {
                printf("...............  Contact not found  ................\n");
            }
            break;
        case 2: ;
            //check if contact exists or not
            ret = searchContact();
            if ( ret == 1)
            {   
                if(size_index_arr==1)
                {
                    // display contact
                    index = index_arr[0];
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);

                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Phone number: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                ret = validatePhone(buffer);
                                unique = is_unique(buffer);
                                if (ret == 1 && unique == 1)
                                {
                                    //update 
                                    strcpy(contacts[index].phone, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Phone number updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;
                                }
                                else if (ret==0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                    
                }
                else
                {
                    //Choose which contact to delete with respect to seriar number
                    int sr_no;
                    printf("Enter the Sr.No of the contact you want to update-->");
                    scanf("%d",&sr_no);
                    while ((c = getchar()) != '\n' && c != EOF);
                    
                    if (sr_no < 1 || sr_no > size_index_arr)
                    {
                        printf("Error: Invalid Sr.No\n");
                        break;
                    }
                    index = index_arr[sr_no - 1]; // use the chosen contact's actual index
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);
                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Phone number: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                ret = validatePhone(buffer);
                                unique = is_unique(buffer);
                                if (ret == 1 && unique == 1)
                                {
                                    //update 
                                    strcpy(contacts[index].phone, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Phone number updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;

                                }
                                else if (ret==0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                }
            }
            else if (ret == -1)
            {
                printf("xxxxxxxxxxxx  Update operation failed  xxxxxxxxxxxxxxx\n");
            }
            else if (ret == 0) //
            {
                printf("...............  Contact not found  ................\n");
            }
            break;
        case 3: ;
            //check if contact exists or not
            ret = searchContact();
            if ( ret == 1)
            {   
                if(size_index_arr==1)
                {
                    // display contact
                    index = index_arr[0];
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);

                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Email id number: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                ret = validateEmail(buffer);
                                unique = is_unique(buffer);
                                if (ret == 1 && unique == 1)
                                {
                                    //update 
                                    strcpy(contacts[index].email, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Email updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;
                                }
                                else if (ret==0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                    
                }
                else
                {
                    //Choose which contact to delete with respect to seriar number
                    int sr_no;
                    printf("Enter the Sr.No of the contact you want to update-->");
                    scanf("%d",&sr_no);
                    while ((c = getchar()) != '\n' && c != EOF);
                    
                    if (sr_no < 1 || sr_no > size_index_arr)
                    {
                        printf("Error: Invalid Sr.No\n");
                        break;
                    }
                    index = index_arr[sr_no - 1]; // use the chosen contact's actual index
                    printf("Are you sure you want to update this contact? (y/n) -->  ");
                    scanf(" %c",&option);
                    while ((c = getchar()) != '\n' && c != EOF);
                    switch(option)
                    {
                        case 'y':
                        case 'Y':
                            {//update
                            int attempt =3;
                            while(attempt > 0)
                            {
                                printf("Enter New Email id number: ");
                                scanf("%[^\n]",buffer);
                                while ((c = getchar()) != '\n' && c != EOF); //clear input buffer
                                unique = is_unique(buffer);
                                if (ret == 1 && unique == 1)
                                {
                                    //update 
                                    strcpy(contacts[index].email, buffer);
                                    contactsCount++;
                                    printf("\n--> Contact Email updated successfully.\n");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
                                    printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
                                    displayContact(index);
                                    
                                    return;

                                }
                                else if (ret==0)
                                {
                                    printf("Try again, attempts left %d\n",attempt--);
                                }
                                else break;
                                if (attempt == 0)
                                {
                                    printf("Error: Attempts exausted, update operation cancled!\n");
                                }
                            }}
                            break;
                        case 'n':
                        case 'N': 
                            printf("Update operation cancled!\n");
                            return;
                            break;
                    }
                }
            }
            else if (ret == -1)
            {
                printf("xxxxxxxxxxxx  Update operation failed  xxxxxxxxxxxxxxx\n");
            }
            else if (ret == 0) //
            {
                printf("...............  Contact not found  ................\n");
            }
            break;
        case 4: printf("--> Update Operatation Cancelled\n");
        break;
    }            
}
/* ============================================================
 *  is_unique
 *  Checks whether the given string (phone or email) already
 *  exists in the contacts array.
 *
 *  Returns:
 *    1 - value is unique (no duplicate found)
 *    0 - duplicate found (prints the conflicting contact)
 * ============================================================ */
int is_unique(char str[])
{
    for (int i=0; i<contactsCount; i++)
    {
        if (strcasecmp(str, contacts[i].email)==0 ||strcasecmp(str, contacts[i].phone)==0 )
        {
            printf("Contact Already Exists\n");
            printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
            printf("| %-4s | %-25s | %-10s | %-25s | %-30s |\n", "No.","Name", "Phone", "Email", "Address");
            printf("-------+---------------------------+------------+---------------------------+---------------------------------\n");
            displayContact(i);
            return 0;
        }
    }
    return 1;
}
/* ============================================================
 *  sortContacts
 *  Sorts the contacts[] array alphabetically (A-Z) by name
 *  using Bubble Sort. Comparison is case-insensitive via the
 *  lowerToUpper() helper.
 * ============================================================ */
void sortContacts(void)
{   
    //loop for running bubble sort
    for(int i=0; i<contactsCount-1; i++)
    {
        for (int j=0; j < contactsCount-1; j++)
        {
            char *curContact  = contacts[j].name;
            char *nextContact = contacts[j+1].name;
            int shouldSwap =0;

            while( *curContact != '\0' &&  *nextContact != '\0')
            {   
                int ch1 = *curContact;
                int ch2 = *nextContact;
                // convert to upper 
                ch1 = lowerToUpper(ch1);
                ch2 = lowerToUpper(ch2);
                if (ch1 > ch2)
                {
                    //swap strings and break
                    shouldSwap = 1;
                    break;
                }
                if(ch1<ch2)
                {
                    //no swap needed
                    break;
                }
                curContact++;
                nextContact++;
            }
            // if curr str is remaining and next is finished then swap
            if (shouldSwap==0 && *nextContact == '\0' && *curContact != '\0')
                {
                    //swap strings and break
                   shouldSwap=1;
                }

            if (shouldSwap)
            {
                Contact  temp = contacts[j];
                contacts[j] = contacts[j+1];
                contacts[j+1] = temp;
            }
        }
    }
}

/* ============================================================
 *  validatePhone
 *  Validates a phone number string:
 *    - Must start with a digit between 6 and 9
 *    - Must contain exactly 10 digits
 *    - Must not contain letters or special characters
 *
 *  Returns 1 if valid, 0 if invalid.
 * ============================================================ */
int validatePhone(char *str)
{
    if(str[0] < '6') 
    {
        printf("Error: Invalid phone number, phone number should start with 6-9.\n");
        return 0; //Should start with 6 to 9
    }
    int i=0;
    while(str[i] != '\0')
    {
        char ch = str[i];
        if (ch <'0' || ch >'9') 
        {
            printf("Error: Name can not contain alphabets or special characters!\n");
            return 0;//Invalid input
        }
        i++;
    }
    if (i != 10) 
    {
        printf("Error: Invalid phone number. Phone number should be 10 digit.\n");
        return 0; //Less than 10 digits
    }
    return 1; //Valid Phone Number
}
/* ============================================================
 *  validateName
 *  Validates a contact name string:
 *    - Must start with an alphabet (a-z / A-Z)
 *    - May contain letters, digits and spaces only
 *
 *  Returns 1 if valid, 0 if invalid.
 * ============================================================ */
int validateName(char *str)
{
    if(!((str[0] >= 'a' && str[0] <='z' )||(str[0] >= 'A' && str[0] <= 'Z') )) 
    {
        printf("Error: Name should not start with a digit or special characters!\n");
        return 0; //Should start with alphabets a-z or A-Z
    }
    //should only contain alphabets and digit
    int i=0;
    while (str[i] != '\0'){
        char ch = str[i];

        if(!((ch >= 'a' && ch <='z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ' ')) 
        {
            printf("Error: Name should not contain special characters!\n");
            return 0; //Invalid name
        }
        i++;
    }
    return 1; //Valid Name
}
/* ============================================================
 *  validateEmail
 *  Validates an email address string:
 *    - Must start with an alphabet
 *    - At least 5 characters before '@'
 *    - Exactly one '@' symbol
 *    - At least 4 characters between '@' and '.'
 *    - Must end with '.com'
 *
 *  Returns 1 if valid, 0 if invalid.
 * ============================================================ */
int validateEmail(char *str)
{
    if(!( (str[0] >= 'a' && str[0] <= 'z') || (str[0] >= 'A' && str[0] <= 'Z'))) 
    {
        printf("Error: Email id Should not start with digit or special character!\n");
        return 0; //invalid email
    }
    int i = 0;
    int at_the_rate_count=0;

    //No special characters should be there before @
    while(str[i] != '\0' && str[i] != '@')
    {
        if(!((str[i] >= 'a' && str[i] <='z' )||(str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= '0' && str[i] <= '9') || str[i] == '_' || str[i] == '.'))
        {
            printf("Error: Should contain letters, digits, '_' or '.'\n");
            return 0;
        }
        i++; 
    }
    //Atleast 5 chars should be there before @
    if (i<5)
    {
        printf("Error: Enter Atleast 5 character before @\n");
        return 0;
    }
    //if @ is not there at i means \0 is at i 
    if (str[i]!='@')
    {
        printf("Error: Email should contain one '@'\n");
        return 0;
    }
    //
    int cnt=0;
    while(str[i]!='\0')
    {
        if(str[i]=='@') 
        {
            at_the_rate_count++;
            if(at_the_rate_count > 1){
                printf("Error: You entered more than one '@'. Only one '@' is allowed\n");
                return 0;
            }
        }
        else if(str[i]=='.')
        {   
            //There should be at least 4 chars in between '@' and '.'
            if(cnt<4){
                printf("Error: There should be at least 4 chars in between '@' and '.'\n");
                return 0; 
            }
            if(strcmp((str+i),".com")!=0)
            {
                printf("Error: Incorrect domain, it should be '.com'\n");
                return 0;
            }
            else return 1;
        }
        else cnt++;

        i++;
    }
    
    printf("Error: Invalid email ID (e.g. user@gmail.com)\n");
    return 0;
}
/* ============================================================
 *  isUpper
 *  Checks whether the given ASCII character code represents
 *  an uppercase letter (A-Z).
 *
 *  Returns 1 if uppercase, 0 otherwise.
 * ============================================================ */
int isUpper(int ch)
{
    //asci value of A is 65 and of a is 97 
    //check if both are uppercase
    if (ch >= 'A' && ch <= 'Z' )
    {
        return 1;
    }
    return 0;

}
/* ============================================================
 *  lowerToUpper
 *  Converts a lowercase letter to its uppercase equivalent
 *  using ASCII arithmetic (lowercase - 32 = uppercase).
 *  Non-alphabetic characters are returned unchanged.
 * ============================================================ */
int lowerToUpper(int ch)
{   
    //check if alnum
    if (!((ch >= 'A' && ch <= 'Z') ||
          (ch >= 'a' && ch <= 'z') ||
          (ch >= '0' && ch <= '9')))
    {
        return ch;
    }
    if(  ! isUpper(ch) )
    {   
        //convert to upper  a=97 , A=65 so 97-32 = 65 =A
        ch = ch-32;  
    }
    return ch;
}
