#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "myheader.h"

// ========================== SEARCH CONTACT ==========================
int search_contact(book *details)
{
    while (1)
    {
        // Display search menu
        printf("\n//////////////////////// Select the choice to search ////////////////////////\n");
        printf("1. Search by Name\n2. Search by Mobile\n3. Search by Mail\n4. Exit\n");
        printf("Enter your choice: ");

        int choice;
        int result;
        result = scanf("%d", &choice);

        if (result != 1) 
        { 
            printf("Invalid input! Please enter a valid number (1–4).\n");
            while (getchar() != '\n'); // to clear the input buffer
            continue; 
        }
        while (getchar() != '\n'); // to clear the \n in input buffer
        switch (choice)
        {
            case 1:
                if (search_byname(details) == NULL) // search by name
                    printf("Contact Not Found.\n");
                continue;

            case 2:
                if (search_bynumber(details) == NULL) // search by mobile
                    printf("Contact Not Found.\n");
                continue;

            case 3:
                if (search_byemail(details) == NULL) // search by email
                    printf("Contact Not Found.\n");
                continue;

            case 4:
                return 5; // exit search menu

            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}

// ========================== SEARCH BY NAME ==========================
char *search_byname(book *details)
{
    char str[50];
    printf("Enter the name to search: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // remove newline

    int indices[100];
    int found = 0;

    // Check each contact for partial case-insensitive match
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcasestr(details->arr[i].name, str))
            indices[found++] = i;
    }

    // If found, display the results
    if (found > 0)
    {
        display(details, indices, found);
        return (char *)1; // found
    }
    else
    {
        return NULL; // not found
    }
}

// ========================== SEARCH BY MOBILE ==========================
char *search_bynumber(book *details)
{
    char str1[15];
    printf("Enter the mobile number: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0'; // remove newline

    int indices[100];
    int found = 0;

    // Compare input with each contact's mobile
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcmp(details->arr[i].mobile, str1) == 0)
            indices[found++] = i;
    }

    // Display results if found
    if (found > 0)
    {
        display(details, indices, found);
        return (char *)1;
    }
    else
    {
        return NULL;
    }
}

// ========================== SEARCH BY EMAIL ==========================
char *search_byemail(book *details)
{
    char str2[50];
    printf("Enter the email id: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0'; // remove newline

    int indices[100];
    int found = 0;

    // Compare input with each contact's email
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcmp(details->arr[i].mail, str2) == 0)
            indices[found++] = i;
    }

    // Display results if found
    if (found > 0)
    {
        display(details, indices, found);
        return (char *)1;
    }
    else
    {
        return NULL;
    }
}

// ========================== DISPLAY FUNCTION ==========================
void display(book *details, int *indices, int count)
{
    // Print top border
    for (int i = 0; i < 100; i++) printf("="); // wider for column borders
    printf("\n%53s\n", "CONTACT DETAILS"); // centered title
    for (int i = 0; i < 100; i++) printf("=");
    printf("\n");

    // Print column headers
    printf("| %-4s | %-35s | %-14s | %-35s |\n", "S.No", "Name", "Mobile", "Email");
    
    // Print header separator
    for (int i = 0; i < 100; i++) printf("-");
    printf("\n");

    // Print each contact in the search results
    for (int k = 0; k < count; k++)
    {
        int idx = indices[k];
        printf("| %-4d | %-35s | %-14s | %-35s |\n", k + 1,details->arr[idx].name,details->arr[idx].mobile,details->arr[idx].mail);
    }

    // Print bottom border
    for (int i = 0; i < 100; i++) printf("-");
    printf("\n\n");
}

