// myheader.h
// Address Book Project — Header File

#ifndef MYHEADER_H
#define MYHEADER_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Structure for single contact
struct contact {
    char name[50];
    char mobile[11];
    char mail[50];
};

// Structure for address book
typedef struct addressbook {
    struct contact arr[100];
    int contact_count;
} book;

// Function declarations
char *create_contact(book *details);
char *display_contact(book *details);
int search_contact(book *details);
int delete_contact(book *details);
int edit_contact(book *details);
int save_contact(book *details);
int initialization(book *details);
int search_byemail2(book *details);
int search_byname2(book *details);
int search_bynumber2(book *details);
void displayedit(book*details,int *index,int found);
void edit_existing_contact(book *details, int index);
void delete_contact_entry(book *details, int index);
void display_matched_contacts(book *details, int *indices, int count);
// Function declarations(for Search Contact)
void display(book *details, int *indices, int count); // Display search results
char *search_byemail(book *details);                  // Search contact by email
char *search_byname(book *details);                   // Search contact by name
char *search_bynumber(book *details);                 // Search contact by mobile


#endif
