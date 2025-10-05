#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
void print()
{
    for(int i = 0; i < 72; i++)
        printf("-");
    printf("\n");
}
void listContacts(AddressBook *addressBook) 
{
    print();
    printf("%-5s %-18s %-18s %-30s\n", "S.No", "Name", "Mobile Number", "Email Id");
    print();
    AddressBook temp;
    int count = (addressBook -> contactCount) - 1;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        for(int j = 0; j < (addressBook -> contactCount) - i - 1; j++)
        {
            if(addressBook -> contacts[j].name[0] < addressBook -> contacts[j + 1].name[0])
            {
                temp.contacts[0] = addressBook -> contacts[j];
                addressBook -> contacts[j] = addressBook -> contacts[j + 1];
                addressBook -> contacts[j + 1] = temp.contacts[0];
            }
        }
        printf("%-5d %-18s %-18s %-30s\n",
                    i + 1, addressBook->contacts[count].name, addressBook->contacts[count].phone, addressBook->contacts[count].email);
        count--;
    }
    print();
    /* Define the logic for print the contacts */
    //printf("%s\n", addressBook->contacts[addressBook->contactCount].name);
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//function to check a number is valid or not
int is_valid_number(char *number, AddressBook *addressBook)
{
    //check is 10 digits are present or not
    if(strlen(number) != 10)
    {
        printf("Enter 10 digits!\n");
        return 0;
    }
    //check if all are digits or not
    for(int i = 0; number[i] != '\0'; i++)
    {
        if(number[i] >= '0' && number[i] <= '9')
            continue;
        else
        {
            printf("Enter only digits!\n");
            return 0;
        }
    }
    //check if the number is already existing
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(number, addressBook->contacts[i].phone) == 0)
        {
            printf("Enter a non-existing number!\n");
            return 0;
        }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].phone, number);
    return 1;
}

//function decleration and definition to check the validation of email
int is_valid_email(char *mail, AddressBook *addressBook)
{
    int a_count = 0;
    int s_count = 0;
    int len = strlen(mail);
    for(int i = 0; i < len - 4; i++)
    {
        if(mail[i] >= 'a' && mail[i] <= 'z')
            a_count++;
        else if(mail[i] >= '0' && mail[i] <= '9')
            continue;
        else if(mail[i] == '@')
            s_count++;
        else
        {
            printf("Enter a valid Mail Id\n");
            return 0;
        }
    }
    if((strcmp(".com", mail + (len - 4)) != 0))
    {
        printf("Enter a valid Email Id\n");
        return 0;
    }
    if(s_count != 1)
    {
        printf("Enter a valid Email Id\n");
        return 0;
    }
    if(a_count <= 0)
    {
        printf("Enter a valid Email Id\n");
        return 0;
    }

    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(mail, addressBook->contacts[i].email) == 0)
        {
            printf("Enter a non-existing Mail Id\n");
            return 0;
        }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].email, mail);
    return 1;
}

void createContact(AddressBook *addressBook)
{
    //Read the name, Name can be duplicate
    printf("Enter the Name : ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

    //Read and Validate the mobile number
    char number[11];
    do
    {
        printf("Enter Phone Number : ");
        scanf("%s", number);
    }while(is_valid_number(number, addressBook) == 0);

    //Read and Validate the mail id
    char mail[50];
    do
    {
        printf("Enter the Email ID : ");
        scanf("%s", mail);
    }while(is_valid_email(mail, addressBook) == 0);

    // Increment the contact count after validation
    printf("Contact Created Successfully!\n");
    addressBook->contactCount++;
}

int check_through_name(AddressBook *addressBook, char *name)
{
    int count = 0;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(name, addressBook->contacts[i].name) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    if(count == 0)
        printf("Entered name is not found\n");
    return count;
}

int check_through_phone(AddressBook *addressBook, char *call)
{
    int count = 0;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(call, addressBook->contacts[i].phone) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    if(count == 0)
        printf("Entered Contact Number is not found\n");
    return count;
}

int check_through_email(AddressBook *addressBook, char *common)
{
    int count = 0;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(common, addressBook->contacts[i].email) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    if(count == 0)
        printf("Entered email ID is not found\n");
    return count;
}

void searchContact(AddressBook *addressBook) 
{
    int choice;
    int count = 0;
    do{
    printf("\nSearch Through!\n");
	printf("1. Name\n");
	printf("2. Mobile Number\n");
	printf("3. Email ID\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
	scanf("%d", &choice);
	switch (choice) 
	{
	    case 1:
        {
            char name[20];
            printf("Enter a name : ");
            scanf(" %[^\n]", name);
            if(check_through_name(addressBook, name) != 0)
                count++;
            break;
        }
	    case 2:
		{
            char phone[11];
            printf("Enter a phone number : ");
            scanf(" %[^\n]", phone);
            if(check_through_phone(addressBook, phone) != 0)
                count++;
            break;
        }
	    case 3:
		{
            char mail[50];
            printf("Enter an Email Id : ");
            scanf(" %[^\n]", mail);
            if(check_through_email(addressBook, mail) != 0)
                count++;
            break;
        }
        case 4 :
            count++;
            break;
        default:
            printf("Invalid Option!\n");
            break;
    }
    }while(count != 1);
}

//edit contact
void check_name(AddressBook *addressBook, char *name)
{
    int count = 0;
    int index[100] = {0};
    int size = 0;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(name, addressBook->contacts[i].name) == 0)
        {
            index[size++] = i;
            printf("%d. Name : %s\nMobile Number : %s\nEmail ID : %s\n\n", size,
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    if(size == 0)
    {
        printf("The entered name is not found!\n");
        return ;
    }
    int option;
    if(size == 1)
    {
        option = 1;
    }
    else
    {
        printf("Enter the option to edit : ");
        scanf("%d", &option);
    }
    printf("Enter the new name : ");
    scanf(" %[^\n]", addressBook->contacts[index[option - 1]].name);
    printf("The Name Edited Succesfully\n");
}

int check_phone(AddressBook *addressBook, char *call)
{
    int count = 0;
    int index = 0;
    char contact[20];
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(call, addressBook->contacts[i].phone) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            index = i;
            break;
        }
        
    }
    if(count == 0)
    {
        printf("Entered Contact Number is not found\n");
        return 0;
    }
    else
    {
        do
        {
            printf("\nEnter the number to edit: ");
            scanf("%s", contact);
        }while(is_valid_number(contact, addressBook) == 0);
    }
    strcpy(addressBook->contacts[index].phone, contact);
    printf("The mobile number saved successfully\n");
    return 1;
}

int check_email(AddressBook *addressBook, char *mail)
{
    int count = 0;
    int index = 0;
    char mailid[50];
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(mail, addressBook->contacts[i].email) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            index = i;
            break;
        }
        
    }
    if(count == 0)
    {
        printf("Entered Email Id is not found\n");
        return 0;
    }
    else
    {
        do
        {
            printf("Enter the email to edit: ");
            scanf("%s", mailid);
        }while(is_valid_email(mailid, addressBook) == 0);
    }
    strcpy(addressBook->contacts[index].email, mailid);
    printf("The EMAIL ID saved successfully\n");
    return 1;
}

void editContact(AddressBook *addressBook)
{
    int choice;
    int count = 0;
    do{
    printf("\nEdit Through!\n");
	printf("1. Name\n");
	printf("2. Mobile Number\n");
	printf("3. Email ID\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
	scanf("%d", &choice);
	switch (choice)
	{
	    case 1:
        {
            char name[20];
            printf("Enter a name : ");
            scanf(" %[^\n]", name);
            check_name(addressBook, name);
            count++;
            break;
        }
	    case 2:
		{
            char phone[11];
            printf("Enter a phone number : ");
            scanf(" %[^\n]", phone);
            check_phone(addressBook, phone);
            count++;
            break;
        }
	    case 3:
		{
            char mail[50];
            printf("Enter an Email Id : ");
            scanf(" %[^\n]", mail);
            check_email(addressBook, mail);
            count++;
            break;
        }
        case 4 :
            count++;
            break;
        default:
            printf("Invalid Option!\n");
            break;
    }
    }while(count != 1);
}

//delete contact
void delete_name(AddressBook *addressBook, char *name)
{
    int count = 0;
    int index[100] = {0};
    int size = 0;
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(name, addressBook->contacts[i].name) == 0)
        {
            index[size++] = i;
            printf("%d. Name : %s\nMobile Number : %s\nEmail ID : %s\n", size,
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    if(size == 0)
    {
        printf("The entered name is not found!\n");
        return ;
    }
    int option;
    if(size == 1)
    {
        option = 1;
    }
    else
    {
        printf("Enter the option to edit\n");
        scanf("%d", &option);
    }
    //delete the contact by left shift
    for(int i = index[option - 1]; i < (addressBook -> contactCount) - 1; i++)
    {
        strcpy(addressBook->contacts[i].name, addressBook->contacts[i + 1].name);
    }
    addressBook->contactCount--;
    printf("Contact Deleted Successfully!\n");
}

int delete_phone(AddressBook *addressBook, char *call)
{
    int count = 0;
    int index = 0;
    int contact[20];
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(call, addressBook->contacts[i].phone) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            index = i;
            break;
        }
    }
    if(count == 0)
    {
        printf("Entered Contact Number is not found\n");
        return 0;
    }
    //delete the contact by left shift
    for(int i = index; (addressBook -> contactCount) - 1; i++)
    {
        strcpy(addressBook->contacts[i].phone, addressBook->contacts[i + 1].phone);
    }
    addressBook->contactCount--;
    printf("Contact Deleted Successfully!\n");
    return 1;
    
}

int delete_email(AddressBook *addressBook, char *mail)
{
    int count = 0;
    int index = 0;
    int mailid[50];
    for(int i = 0; i < (addressBook -> contactCount); i++)
    {
        if(strcmp(mail, addressBook->contacts[i].email) == 0)
        {
            count++;
            printf("Name : %s\nMobile Number : %s\nEmail ID : %s\n", 
                    addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            index = i;
            break;
        }
        
    }
    if(count == 0)
    {
        printf("Entered Email Id is not found\n");
        return 0;
    }
    //delete the contact by left shift
    for(int i = index; (addressBook -> contactCount) - 1; i++)
    {
        strcpy(addressBook->contacts[i].email, addressBook->contacts[i + 1].email);
    }
    addressBook->contactCount--;
    printf("Contact Deleted Successfully!\n");
    return 1;
}

void deleteContact(AddressBook *addressBook)
{
    int choice;
    int count = 0;
    do{
    printf("\nDelete Contact through!\n");
	printf("1. Name\n");
	printf("2. Mobile Number\n");
	printf("3. Email ID\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
	scanf("%d", &choice);
	switch (choice)
	{
	    case 1:
        {
            char name[20];
            printf("Enter a name : ");
            scanf(" %[^\n]", name);
            delete_name(addressBook, name);
            count++;
            break;
        }
	    case 2:
		{
            char phone[11];
            printf("Enter a phone number : ");
            scanf(" %[^\n]", phone);
            delete_phone(addressBook, phone);
            count++;
            break;
        }
	    case 3:
		{
            char mail[50];
            printf("Enter an Email Id : ");
            scanf(" %[^\n]", mail);
            delete_email(addressBook, mail);
            count++;
            break;
        }
        case 4 :
            count++;
            break;
        default:
            printf("Invalid Option!\n");
            break;
    }
    }while(count != 1);
}