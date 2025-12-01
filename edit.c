#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "myheader.h"
// ========================== EDIT CONTACT MENU ==========================
int edit_contact(book *details)
{
    while (1)
    {
        printf("\n//////////////////////// SEARCH MENU ////////////////////////\n");
        printf("1) Search By Name\n2) Search By Mobile\n3) Search By Mail\n4) Exit\n");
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
                if (search_byname2(details) == 1) 
                    printf("Contact Not Found.\n");
                continue;

            case 2:
                if (search_bynumber2(details) == 1) // if not found
                    printf("Contact Not Found.\n");
                continue;

            case 3:
                if (search_byemail2(details) == 1) // if not found
                    printf("Contact Not Found.\n");
                continue;

            case 4:
                return 5; // exit menu

            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}

// ========================== DISPLAY FUNCTION ==========================
void displayedit(book *details, int *indices, int count)
{
    printf("===============================================================================================\n");
    printf("| %-5s | %-30s | %-15s | %-30s |\n", "S.No", "Name", "Mobile", "Mail");
    printf("===============================================================================================\n");

    for (int k = 0; k < count; k++)
    {
        int idx = indices[k];
        printf("| %-5d | %-30s | %-15s | %-30s |\n", k + 1,details->arr[idx].name,details->arr[idx].mobile,details->arr[idx].mail);
    }
    printf("===============================================================================================\n");
}

// ========================== SEARCH BY NAME ==========================
int search_byname2(book *details)
{
    char str[50];
    printf("Enter the name to search: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // remove newline

    int found = 0;
    int indices[100];

    // Case-insensitive partial match
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcasestr(details->arr[i].name, str))
            indices[found++] = i;
    }

    if (found == 0)
        return 1; // not found

    if(found==1)
    {
        printf("\nMatching contacts found:\n");
        displayedit(details, indices, found); //Function call for display
        edit_existing_contact(details, indices[0]); //Function call for edit
        return 0;
    }
    printf("\nMatching contacts found:\n");
    displayedit(details, indices, found); 

    int sel;
    printf("Enter the serial number of the contact to edit: ");
    scanf("%d", &sel);
    getchar(); // clear buffer

    if (sel < 1 || sel > found)
    {
        printf("Invalid selection.\n");
        return -1;
    }

    edit_existing_contact(details, indices[sel - 1]); // edit selected contact
    return 0;
}

// ========================== SEARCH BY MOBILE ==========================
int search_bynumber2(book *details)
{
    char str1[50];
    printf("Enter the Mobile No.: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0';

    int idx = -1;
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcmp(details->arr[i].mobile, str1) == 0)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
        return 1; // not found

    int indices[1] = {idx};
    displayedit(details, indices, 1); // display single match
    edit_existing_contact(details, idx);
    return 0;
}

// ========================== SEARCH BY EMAIL ==========================
int search_byemail2(book *details)
{
    char str2[50];
    printf("Enter the email id: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    int idx = -1;
    for (int i = 0; i < details->contact_count; i++)
    {
        if (strcmp(details->arr[i].mail, str2) == 0)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
        return 1; // not found

    int indices[1] = {idx};
    displayedit(details, indices, 1); // display single match
    edit_existing_contact(details, idx);
    return 0;
}

// ========================== EDIT EXISTING CONTACT ==========================
void edit_existing_contact(book *details, int index)
{
    int choice;

    while (1)
    {
        printf("\n//////////////////////// EDIT MENU ////////////////////////\n");
        printf("1) Name\n2) Mobile\n3) Email\n4) Exit editing\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        if (choice == 1)
        {
            ///////////////////////// NAME VALIDATION ///////////////////////////
            char str[50];
            while (1)
            {
                printf("Enter the new name:\n");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0';
                int valid = 1, space_count = 0;

                if (strlen(str) == 0)
                {
                    printf("Name cannot be empty. Please try again.\n");
                    continue;
                }

                for (int i = 0; str[i] != '\0'; i++)
                {
                    if (isalpha(str[i])) continue;
                    else if (isspace(str[i]))
                    {
                        space_count++;
                        if (space_count > 2 || i == 0 || str[i + 1] == '\0' || str[i + 1] == ' ')
                        {
                            valid = 0;
                            break;
                        }
                    }
                    else
                    {
                        valid = 0;
                        break;
                    }
                }

                if (valid)
                {
                    strcpy(details->arr[index].name, str);
                    printf("Name updated successfully!\n");
                    break;
                }
                else
                    printf("Entered name is invalid. Please try again.\n");
            }
        }
        else if (choice == 2)
        {
            ///////////////////////// MOBILE VALIDATION ///////////////////////////
            char str1[20];
            while (1)
            {
                printf("Enter the new mobile number:\n");
                fgets(str1, sizeof(str1), stdin);
                str1[strcspn(str1, "\n")] = '\0';
                int len = strlen(str1), invalid = 0;

                if (len != 10)
                {
                    printf("Mobile number must be 10 digits.\n");
                    continue;
                }

                for (int i = 0; i < len; i++)
                {
                    if (!isdigit(str1[i]))
                    {
                        invalid = 1;
                        break;
                    }
                }

                if (invalid)
                {
                    printf("Mobile number must contain digits only.\n");
                    continue;
                }

                int duplicate = 0;
                for (int i = 0; i < details->contact_count; i++)
                {
                    if (i != index && strcmp(details->arr[i].mobile, str1) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("This mobile number already exists. Try again.\n");
                    continue;
                }

                strcpy(details->arr[index].mobile, str1);
                printf("Mobile number updated successfully!\n");
                break;
            }
        }
        else if (choice == 3)
        {
            ///////////////////////// EMAIL VALIDATION ///////////////////////////
            char str2[50];
            while (1)
            {
                printf("Enter the new email ID:\n");
                fgets(str2, sizeof(str2), stdin);
                str2[strcspn(str2, "\n")] = '\0';
                int len1 = strlen(str2);

                if (len1 < 6)
                {
                    printf("Email too short. Try again.\n");
                    continue;
                }

                char *at_ptr = strchr(str2, '@');
                if (at_ptr == NULL)
                {
                    printf("Email must contain '@'. Try again.\n");
                    continue;
                }

                int has_alpha = 0;
                for (char *p = str2; p < at_ptr; p++)
                {
                    if (isalpha(*p))
                    {
                        has_alpha = 1;
                        break;
                    }
                }

                if (!has_alpha)
                {
                    printf("Email must have at least one alphabet before '@'. Try again.\n");
                    continue;
                }

                char *dot_ptr = strstr(str2, ".com");
                if (dot_ptr == NULL || dot_ptr != str2 + len1 - 4)
                {
                    printf("Email must end with '.com'. Try again.\n");
                    continue;
                }

                int valid = 1;
                for (int i = 0; i < len1; i++)
                {
                    if (!(islower(str2[i]) || isdigit(str2[i]) || str2[i] == '.' || str2[i] == '@'))
                    {
                        valid = 0;
                        break;
                    }
                }

                if (!valid)
                {
                    printf("Invalid email format. Try again.\n");
                    continue;
                }

                int duplicate = 0;
                for (int i = 0; i < details->contact_count; i++)
                {
                    if (i != index && strcmp(details->arr[i].mail, str2) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("This email already exists. Try again.\n");
                    continue;
                }

                strcpy(details->arr[index].mail, str2);
                printf("Email updated successfully!\n");
                break;
            }
        }
        else if (choice == 4)
        {
            printf("Exiting edit menu.\n");
            break;
        }
        else
        {
            printf("Invalid choice. Try again.\n");
        }
    }
}
