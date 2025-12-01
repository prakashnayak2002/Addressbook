#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "myheader.h"

// ========================== SAVE CONTACTS TO CSV ==========================
int save_contact(book *details)
{
    FILE *fp;

    // Open file in write mode to store contacts
    fp = fopen("backup.csv", "w");
    if (fp == NULL)
    {
        perror("Error opening file"); // display error if file cannot be opened
        return -1;
    }

    // Write total contact count 
    fprintf(fp, "#%d\n", details->contact_count);

    // Write each contact in CSV format: Name,Mobile,Email
    for (int i = 0; i < details->contact_count; i++)
    {
        fprintf(fp, "%s,%s,%s\n",details->arr[i].name,details->arr[i].mobile,details->arr[i].mail);
    }

    fclose(fp); // close file
    return 0;   
}

// ========================== INITIALIZE CONTACTS FROM CSV ==========================
int initialization(book *details)
{
    FILE *fp;

    // Open file in read mode to load contacts
    fp = fopen("backup.csv", "r");
    if (fp == NULL)
    {
        perror("Error opening file"); // display error if file cannot be opened
        return -1;
    }

    // Read total contact count from first line
    fscanf(fp, "#%d\n", &details->contact_count);

    // Read each contact in CSV format: Name,Mobile,Email
    for (int i = 0; i < details->contact_count; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",details->arr[i].name,details->arr[i].mobile,details->arr[i].mail);
    }

    fclose(fp); // close file

    //printf("Contacts loaded successfully\n"); // success message
    return 0;   // success
}
