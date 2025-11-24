#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)      //To save contacts to file
{
  FILE *my_file=fopen("contact.csv","w+");             //To open contact.csv file in write plus mode

  if (my_file==NULL)                                   //if file is NULL then return
  {
    printf("Error opening file\n");
    return;
  }
  
  for (int i = 0; i < addressBook->contactCount; i++)
  {
    fprintf(my_file,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  }
  fclose(my_file);
  printf("Contact saved successfully...\n");
}

void loadContactsFromFile(AddressBook *addressBook)    //To laod contacts from file
{
  FILE *my_file=fopen("contact.csv","r");              //To open contact.csv file in read mode
  
  if (my_file==NULL)                                   //if file is NULL then return
  {
    printf("Error:No previous contact found\n");
    return;
  }
  int count = 0;
  //fscanf(my_file,"#%d\n",addressBook->contactCount);
    while(fscanf(my_file,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[count].name,addressBook->contacts[count].phone,   
      addressBook->contacts[count].email)==3)                                                   
      {                                                           //While loop to load conatct details from file
        count++;
      }
      addressBook->contactCount = count;          //If contact loaded then contactCount ++
  fclose(my_file);
  printf("Contacts load successful..\n");
 }