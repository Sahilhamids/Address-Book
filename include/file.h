/*
 * ============================================================
 *  File     : file.h
 *  Author   : Sahil Hamid Shaikh
 *  Batch    : 26022D
 *  Roll No  : 26022_283
 * ============================================================
 *  Description:
 *      Header file for file I/O operations of the Address Book.
 *      Declares functions for loading, initialising, and saving
 *      contacts to/from the persistent CSV data file.
 * ============================================================
 */

#ifndef FILE_H
#define FILE_H

void initializeContacts(void);  /* Load contacts from file into memory at program start */
void loadContacts(void);        /* Read contacts from the CSV data file */
void saveContacts(void);        /* Write all in-memory contacts back to the CSV data file */

#endif