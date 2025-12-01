#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "myheader.h"

/* ==========================================================
   FUNCTION : delete_contact
   PURPOSE  : Delete a contact by searching via name, mobile, or email.
   ========================================================== */
int delete_contact(book *details)
{
    while (1)
    {
        printf("\n=================== DELETE CONTACT ===================\n");
        printf("1) Search by Name\n");
        printf("2) Search by Mobile\n");
        printf("3) Search by Email\n");
        printf("4) Exit\n");
        printf("------------------------------------------------------\n");
        printf("Enter your choice: ");

        int choice;
        int result = scanf("%d", &choice);

        if (result != 1)
        {
            printf("Invalid input! Please enter a valid number (1–4).\n");
            while (getchar() != '\n'); // remove if the input buffer contains the character like alpha
            continue;
        }
        while (getchar() != '\n'); // clear newline if enter character is digit

        if (choice == 4)
            return 5; // exit delete menu

        char input[100];
        int indices[100];
        int found = 0;

        printf("Enter the search term: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline

        //  Search logic
        for (int i = 0; i < details->contact_count; i++)
        {
            switch (choice)
            {
                case 1:
                    if (strcasestr(details->arr[i].name, input))
                        indices[found++] = i;
                    break;
                case 2:
                    if (strcmp(details->arr[i].mobile, input) == 0)
                        indices[found++] = i;
                    break;
                case 3:
                    if (strcmp(details->arr[i].mail, input) == 0)
                        indices[found++] = i;
                    break;
                default:
                    printf("Invalid choice. Try again.\n");
                    found = -1;
                    break;
            }
        }

        if (found <= 0)
        {
            printf("\nNo matching contact found.\n");
            continue;
        }

        //  Display matched contacts
        printf("\nMatched Contacts:\n");
        display_matched_contacts(details, indices, found);

        char confirm;
        int delIndex = -1;

        //  Case 1: Only one contact found
        if (found == 1)
        {
            printf("\nAre you sure you want to delete this contact? (Y/N): ");
            scanf(" %c", &confirm);

            if (confirm == 'Y' || confirm == 'y')
                delIndex = indices[0];
            else
            {
                printf("Deletion cancelled.\n");
                continue;
            }
        }
        else
        {
            //  Case 2: Multiple contacts found
            int sel;
            printf("Enter the serial number to delete: ");
            if (scanf("%d", &sel) != 1 || sel < 1 || sel > found)
            {
                printf("Invalid selection.\n");
                while (getchar() != '\n');
                continue;
            }

            while (getchar() != '\n'); // clear newline

            printf("\nAre you sure you want to delete '%s'? (Y/N): ",details->arr[indices[sel - 1]].name);
            scanf(" %c", &confirm);

            if (confirm == 'Y' || confirm == 'y')
                delIndex = indices[sel - 1];
            else
            {
                printf("Deletion cancelled.\n");
                continue;
            }
        }

        // Perform deletion
        if (delIndex != -1)
        {
            delete_contact_entry(details, delIndex);
            printf("\n Contact deleted successfully!\n");
        }
    }

    return 0;
}

void delete_contact_entry(book *details, int index)
{
    for (int i = index; i < details->contact_count - 1; i++)
        details->arr[i] = details->arr[i + 1];

    details->contact_count--;
}

void display_matched_contacts(book *details, int *indices, int count)
{
    printf("=========================================================================================================\n");
    printf("| S.No | %-35s | %-15s | %-38s |\n", "Name", "Mobile", "Email");
    printf("=========================================================================================================\n");

    for (int i = 0; i < count; i++)
    {
        int idx = indices[i];
        printf("| %-4d | %-35s | %-15s | %-38s |\n",i + 1,details->arr[idx].name,details->arr[idx].mobile,details->arr[idx].mail);
    }

    printf("---------------------------------------------------------------------------------------------------------\n\n");
}
