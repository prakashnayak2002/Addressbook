/********************************************************************************************
 *                               ADDRESS BOOK APPLICATION 
 * ------------------------------------------------------------------------------------------
 *  Project Name  : Addressbook         
 *  Description   : This program provides a user-friendly menu-driven interface to:
 *                      ➤ Create new contacts
 *                      ➤ Display existing contacts
 *                      ➤ Search for a contact
 *                      ➤ Delete a contact
 *                      ➤ Edit contact details
 *                      ➤ Save all contacts to a file
 *                      ➤ Exit the application
 *
 *  The program uses a structure 'book' defined in "myheader.h"
 *  to store multiple contact records in memory.
 *  handle permanent storage.
 * ------------------------------------------------------------------------------------------
 ********************************************************************************************/

#include<stdio.h>
#include <string.h>
#include <ctype.h>
#include "myheader.h"   // It Contains structure declarations & function prototypes

int main()
{	
    // ----------------------- INITIALIZATION -----------------------
    book details;                     // Declare the main book structure
    details.contact_count = 0;        // Initialize contact count
    initialization(&details);         // Load existing contacts from file 

    int choice;                      

    // ------------------------- MAIN MENU LOOP -------------------------
    while (1)
    {
        printf("\n================================================================================\n");
        printf("                    WELCOME TO THE ADDRESS BOOK APPLICATION  \n");
        printf("================================================================================\n");
        printf("   [1]  -> Create Contact\n");
        printf("   [2]  -> Display All Contacts\n");
        printf("   [3]  -> Search for a Contact\n");
        printf("   [4]  -> Delete a Contact\n");
        printf("   [5]  -> Edit an Existing Contact\n");
        printf("   [6]  -> Save All Contacts to File\n");
        printf("   [7]  -> Exit Application\n");
        printf("================================================================================\n");
        printf("\nEnter your choice -> ");
        scanf("%d", &choice);
        printf("\n");


        // Exit condition
        if (choice == 7)
        {
            printf("\n Thank you for using the Address Book! \n");
            break;
        }

        // Clear input buffer 
        while (getchar() != '\n');

        switch (choice)
        {
            case 1:     // Create new contact
            {
                char *result = create_contact(&details);
                if (result == NULL)
                    printf("\nContact Created Successfully!\n");
                else
                    printf(" Failed to Create Contact.\n");
                break;
            }

            case 2:     // Display all contacts
            {
                char *result = display_contact(&details);
                if (result == NULL)
                    printf(" Contacts Displayed Successfully!\n");
                break;
            }

            case 3:     // Search for a contact
            {
                int result = search_contact(&details);
                if (result == 0)
                    printf(" Contact Found Successfully!\n");
                else if(result<0)
                    printf(" Contact Not Found!\n");
                break;
            }

            case 4:     // Delete a contact
            {
                int result = delete_contact(&details);
                if (result == 0)
                    printf(" Contact Deleted Successfully!\n");
                else if(result<0)
                    printf(" Failed to Delete Contact.\n");
                break;
            }

            case 5:     // Edit a contact
            {
                int result = edit_contact(&details);
                if (result == 0)
                    printf(" Contact Edited Successfully!\n");
                else if(result<0)
                    printf(" Failed to Edit Contact.\n");
                break;
            }

            case 6:     // Save contacts to file
            {
                int result = save_contact(&details);
                if (result == 0)
                    printf(" Contacts Saved Successfully!\n");
                else
                    printf(" Error Saving Contacts.\n");
                break;
            }

            default:    
                printf(" Invalid Choice! Please Try Again.\n");
                break;
        }
    }

    return 0;
}
