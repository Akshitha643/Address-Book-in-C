#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
	printf("\n-----------------------------------------\n");
	for(int i = 0; i < addressBook->contactCount; i++)
	{
	printf("%s\t",addressBook->contacts[i].name);
	printf("%s\t",addressBook->contacts[i].phone);
	printf("%s\n",addressBook->contacts[i].email); 
	}
	printf("\n------------------------------------------\n");
}

void initialize(AddressBook *addressBook) 
{
   //load addressbook with contact saved in file contact.txt
  // loadContactsFromFile(addressBook);
   FILE *file = fopen("contact.txt", "r");
    addressBook->contactCount = 0;

    if (file != NULL) 
    {
        while (fscanf(file, "%49[^,],%19[^,],%49[^\n]\n",
                      addressBook->contacts[addressBook->contactCount].name,
                      addressBook->contacts[addressBook->contactCount].phone,                              addressBook->contacts[addressBook->contactCount].email) == 3) {
		addressBook->contactCount++;
        }
        fclose(file);
        printf("Contacts loaded successfully from contact.txt\n");
    }
    else 
    {
        printf("No existing contact file found. Starting with an empty address book.\n");
    }
}

void saveAndExit(AddressBook *addressBook) {
  
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
	//read name and store in address book
    char Phone[20], Email[50];

    printf("Enter Name:\n");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

    // Validate phone number
    while (1) 
    {
        printf("Enter Phone Number (10 digits):\n");
        scanf(" %[^\n]", Phone);
        if (ValidPhone(Phone)) 
	{
            strcpy(addressBook->contacts[addressBook->contactCount].phone, Phone);
            break;
        } 
	else 
	{
            printf("Invalid phone number! Try again.\n");
        }
    }

    // Validate email address
    while (1) 
    {
        printf("Enter Email (must be in format something@gmail.com):\n");
        scanf(" %[^\n]", Email);
        if (ValidEmail(Email)) {
            strcpy(addressBook->contacts[addressBook->contactCount].email, Email);
            break;
        }
       	else 
	{
            printf("Invalid email! Try again.\n");
        }
    }

    addressBook->contactCount++;
    printf("Contact created successfully.\n");
}

void searchContact(AddressBook *addressBook) 
{
   /* Define the logic for search */
   //read name from user to search in addressboo
   char searchName[100];
   int found = 0;

   printf("Enter Name:\n");
   scanf(" %[^\n]",searchName);

   int index = find_contact(addressBook, searchName);

   if (index != -1) {
        printf("\nContact Found at index %d:\n",index);
        printf("Name : %s\n", addressBook->contacts[index].name);
        printf("Phone: %s\n", addressBook->contacts[index].phone);
        printf("Email: %s\n", addressBook->contacts[index].email);
    }
    else 
    {
        printf("\nContact Not Found\n");
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
   //read name form user to edit
    char searchName[50];
    char Phone[20], Email[50];
    int found = 0;
    printf("Enter the name of the contact to edit:\n");
    scanf(" %[^\n]", searchName);

    //search contact index no where the contact is found
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, searchName) == 0) 
	{
           
	    //enter new name, new number, new mail id and update the addressbook
	    printf("Enter new name: ");
            scanf(" %[^\n]", addressBook->contacts[i].name);

	     while (1)
	     {
                printf("Enter new phone number (10 digits): ");
                scanf(" %[^\n]", Phone);
                if (ValidPhone(Phone)) 
		{
                    strcpy(addressBook->contacts[i].phone, Phone);
                    break;
                } 
		else 
		{
                    printf("Invalid phone number! Try again.\n");
                }
            }
	     while (1) 
	     {
                printf("Enter new email (must end with @gmail.com): ");
                scanf(" %[^\n]", Email);
                if (ValidEmail(Email)) 
		{
                    strcpy(addressBook->contacts[i].email, Email);
                    break;
                }
	       	else 
		{
                    printf("Invalid email! Try again.\n");
                }
            }

            printf("Contact updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) 
    {
            
       printf("Contact not found.\n");
    }
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    //read name form user to delete
    char searchName[50];
    int found = 0;

    printf("Enter the name of the contact to delete:\n");
    scanf(" %[^\n]", searchName);

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, searchName) == 0) 
	{
            // Shift all contacts after i to the left
            for (int j = i; j < addressBook->contactCount - 1; j++) 
	    {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            printf("Contact deleted successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }
   
}

int find_contact(AddressBook *addressBook, char *str)
{
   // search contact str in addressbook
//   return index;
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, str) == 0 ||
            strcmp(addressBook->contacts[i].phone, str) == 0 ||
            strcmp(addressBook->contacts[i].email, str) == 0) 
	{
            return i;  // Match found, return index
        }
    }
    return -1;  // Not found
}

// Validate 10-digit phone number
int ValidPhone(char phone[]) 
{
    if (strlen(phone) != 10)
	return 0;
    for (int i = 0; i < 10; i++) 
    {
        if (!isdigit(phone[i])) 
	return 0;
    }
    return 1;
}

// Validate email ends with @gmail.com
int ValidEmail(char email[]) 
{
    int len = strlen(email);
    char *at = strchr(email, '@');
    if (at == NULL)
	    return 0;
    if (len >= 10 && strcmp(&email[len - 10], "@gmail.com") == 0)
	    return 1;
    return 0;
}
