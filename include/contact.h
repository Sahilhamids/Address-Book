/*
 * ============================================================
 *  File     : contact.h
 *  Author   : Sahil Hamid Shaikh
 *  Batch    : 26022D
 *  Roll No  : 26022_283
 * ============================================================
 *  Description:
 *      Header file for the Address Book project.
 *      Defines the Contact structure, the maximum contact
 *      capacity, and declares all public functions used
 *      across source files.
 * ============================================================
 */

#ifndef CONTACT_H
#define MAX_CONTACTS 100    /* Maximum number of contacts the address book can hold */

/* Structure representing a single contact entry */
typedef struct
{
    char name[100];         /* Contact's full name */
    char phone[100];        /* Contact's 10-digit phone number */
    char email[100];        /* Contact's email address */
    char address[150];      /* Contact's physical address */
} Contact;

/* Shared globals - defined in contact.c, accessible via extern */
extern Contact contacts[MAX_CONTACTS];  /* Array storing all loaded contacts */
extern int contactsCount;               /* Number of contacts currently stored */

/* ---- Function Prototypes ---- */

void addContact(void);          /* Add one or more new contacts */
void displayContacts(void);     /* Display all contacts in a table */
void displayContact(int index); /* Display a single contact row by array index */
int  searchContact(void);       /* Search contacts; returns 1=found, 0=not found, -1=error */
void deleteContact(void);       /* Delete a contact or all contacts */
void updateContact(void);       /* Update a field of an existing contact */
void sortContacts(void);        /* Sort contacts alphabetically by name (A-Z) */

#endif

