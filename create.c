#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "myheader.h"

char *create_contact(book *details)
{
    // Check if address book is full
    if (details->contact_count >= 100)
    {
        printf("Address Book is full! Cannot add more contacts.\n");
        return "Full";
    }

    // -------------------- NAME VALIDATION --------------------
    char str[50];
    while (1)
    {
        printf("Enter the name:\n");
        fgets(str, sizeof(str), stdin);
        str[strcspn(str, "\n")] = '\0'; // remove newline from the input buffer

        int valid = 1, space_count = 0;

        if (strlen(str) == 0)
        {
            printf("Name cannot be empty. Please try again.\n");
            continue;
        }

        // Check if name contains only alphabets and limited spaces
        for (int i = 0; str[i] != '\0'; i++)
        {
            if (isalpha(str[i]))
                continue;
            else if (isspace(str[i]))
            {
                space_count++;
                if (space_count > 2 || i == 0 || str[i + 1] == '\0' || str[i] == ' ' && str[i + 1] == ' ')
                {
                    valid = 0;
                    break;
                }
            }
            else //for spacial character
            {
                valid = 0;
                break;
            }
        }

        if (valid)
        {
            strcpy(details->arr[details->contact_count].name, str);
            break;
        }
        else
            printf("Entered name is invalid. Please try again.\n");
    }

    // -------------------- MOBILE NUMBER VALIDATION --------------------
    char str1[20];
    while (1)
    {
        printf("Enter the mobile number:\n");
        fgets(str1, sizeof(str1), stdin);
        str1[strcspn(str1, "\n")] = '\0';

        int len = strlen(str1), invalid = 0;

        if (len != 10)
        {
            printf("Mobile number must be 10 digits.\n");
            continue;
        }

        // Check for digits only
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

        // Check for duplicates
        int duplicate = 0;
        for (int i = 0; i < details->contact_count; i++)
        {
            if (strcmp(details->arr[i].mobile, str1) == 0)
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

        strcpy(details->arr[details->contact_count].mobile, str1);
        break;
    }

    // -------------------- EMAIL VALIDATION --------------------
    char str2[50];
    while (1)
    {
        printf("Enter the email ID:\n");
        fgets(str2, sizeof(str2), stdin);
        str2[strcspn(str2, "\n")] = '\0';

        int len1 = strlen(str2);
        if (len1 < 6)
        {
            printf("Email too short. Try again.\n");
            continue;
        }

        // Must contain '@'
        char *at_ptr = strchr(str2, '@');
        if (at_ptr == NULL)
        {
            printf("Email must contain '@'. Try again.\n");
            continue;
        }

        // At least one alphabet before '@'
        int has_alpha_before = 0;
        for (char *p = str2; p < at_ptr; p++)
        {
            if (isalpha(*p))
            {
                has_alpha_before = 1;
                break;
            }
        }
        if (!has_alpha_before)
        {
            printf("Email must have at least one alphabet before '@'. Try again.\n");
            continue;
        }

        // Must end with ".com"
        char *dot_ptr = strstr(str2, ".com");
        if (dot_ptr == NULL || dot_ptr != str2 + len1 - 4)
        {
            printf("Email must end with '.com'. Try again.\n");
            continue;
        }

        // Check characters between '@' and '.com'
        int has_alpha_after = 0, invalid_after = 0;
        for (char *p = at_ptr + 1; p < dot_ptr; p++)
        {
            if (!islower(*p))
            {
                invalid_after = 1;
                break;
            }
            has_alpha_after = 1;
        }

        if (!has_alpha_after || invalid_after)
        {
            printf("After '@', only lowercase letters allowed (no digits/symbols). Try again.\n");
            continue;
        }

        // Ensure all characters are valid overall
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

        // Check for duplicate email
        int duplicate = 0;
        for (int i = 0; i < details->contact_count; i++)
        {
            if (strcmp(details->arr[i].mail, str2) == 0)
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

        //if  All validations passed than store
        strcpy(details->arr[details->contact_count].mail, str2);
        break;
    }

    details->contact_count++;
    return NULL; // indicates success
}
