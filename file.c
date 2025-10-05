#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp;
    fp = fopen("contacts.csv", "w");
    if(fp == NULL)
    {
        perror("Error ");
        return ;
    }
    fprintf(fp, "#%d", addressBook->contactCount);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", 
            addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
  
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp;
    fp = fopen("contacts.csv", "r");
    if(fp == NULL)
    {
        perror("Error : ");
        return ;
    }
    fscanf(fp, "#%d", &addressBook->contactCount);
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n", 
            addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    
}
