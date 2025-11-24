#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)                  //For listing and sorting in alphabetical order
{
    Contact temp;
    for (int i = 0; i < addressBook->contactCount-1; i++)
    {
        for (int j = i+1; j  < addressBook->contactCount; j++)
        {
            if(strcmp(addressBook->contacts[i].name,addressBook->contacts[j].name)>0)
            {
                temp=addressBook->contacts[i];
                addressBook->contacts[i]=addressBook->contacts[j];            //Sorting of contacts in alphabetical order
                addressBook->contacts[j]=temp;
            }
        }
    }
    printf("\nNo  Name    Mobile no\t Email\n\n");
    for (int i = 0; i < addressBook -> contactCount; i++)                    //Printing after sorting in alphabetical order
    {
        printf("%d  %s  %s  %s\n",i+1,addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
    }
    printf("\n-----------------------------------------------\n");
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

int validate_name(char name[],AddressBook *addressBook)                     //validation of name
{
    int len=strlen(name);
    for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].name,name)==0)             //Comparion between directory names and name if both are same then return
            {
                printf("\n->->!!Name is already present in directory,Try again!!<-<-");
                return 0;
            }
        }
    for (int i = 0; i < len; i++)
    {
        if (!isalpha(name[i]) && name[i]!=' ')                            //To check all characters are alphabates or not if not then return
        {
            printf("\n\t->->->!!Invalid name,Try again!!<-<-<-\n");
            return 0;
        }
    }
    return 1;
}
int validate_phone(AddressBook *addressBook,char phone[])                //validation of phone number
{
    int len=strlen(phone);
    if(len!=10)                                                          // To check length of phone number if it's not 10 then return
    {
        printf("\n\t->->->!!Phone number should contains only 10 digits,Try again!!<-<-<-\n\n");
        return 0;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(phone[i]))                                          //To check all all numbers are digit or not if not then return
        {
            printf("\n\t->->->!!Invalid phone number,Try again!!<-<-<-\n");
            return 0;
        }
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)              //Comparion between directory phone numbers and phone number if both are same then return
        {
            printf("\n->->->!!phone no is already present in directory,Try again!!<-<-<-\n");
            return 0;
        }
    }
    return 1;
}
int validate_email(char *email,AddressBook *addressBook)                //validation of Email
{
    const char *at=strchr(email,'@');
    const char *dot=strchr(email,'.');
    if (!at || !dot || dot<at)                                           //To check '@','.' are present or not and if '.' occurs before '@' then return
    {
        printf("\n\t->->->!!Invalid email,Try again!!<-<-<-\n\n");
        return 0;
    }  
    for (int i = 0;email[i] != '\0'; i++)
    {
        if (email[i]>='A' && email[i]<='Z')                           //To check any uppercase character is present or not if present then return
        {
            printf("\n\t->->->!!UPPER CASE FOUND,Try again!!<-<-<-\n\n");
            return 0;
        } 
    }
    if (dot - at <= 1)                                               //To check there is atleast one word between at and dot if not then return
    {
        printf("\n->->->!!There must be at least one word between '@' and '.',Try again!!<-<-<-\n\n");
        return 0;
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email,email)==0)        //Comparion between directory Emails and email if both are same then return
        {
            printf("\n->->->!!Email is already present in directory,Try again!!<-<-<-\n\n");
            return 0;
        }
    }
    return 1;
}

void createContact(AddressBook *addressBook)                       //To create new contact
{
    char name[50];
    char phone[50];
    char email[50];

    while (1)
    {
        printf("Enter name : ");
        scanf(" %[^\n]",name);
       
        if(validate_name(name,addressBook))                       //Function call to validate name
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);   //if validated then create contact
            break;
        }
    }    
    while (1)
    {
        printf("Enter phone number : ");
        scanf(" %[^\n]",phone);

        if(validate_phone(addressBook,phone))                    //Function call to validate phone number
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone); //if validated then create contact
            break;
        }
    }
    while (1)
    {
        printf("Enter email : ");
        scanf(" %[^\n]",email);

        int len2=strlen(email);
        if(validate_email(email,addressBook))                   //Function call to validate email
        {
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);  //if validated then create contact
            break;
        }
    }  
    addressBook->contactCount++;                               //Contact count increase if contact is created
    printf("\n->->->!!Contact added successfully!!<-<-<-\n");
}

void searchContact(AddressBook *addressBook)                   //To search contact
{
    char store[50];
    int option,flag=0;;
    
    printf("\n[1].Search by name\n[2].Search by phone number\n[3].Search by mail\n");
    printf("Enter option : ");
    scanf("%d",&option);
    switch (option)
    {
        case 1:
        while (1)
        {
        printf("Enter name : ");
        scanf(" %[^\n]", store);
    
        for (int i = 0; i<addressBook -> contactCount; i++)
        {
            if (strcmp(addressBook-> contacts[i].name,store)==0)  //Comparion between directory name and name if both are same then print contact details
            {                                                          
                printf("\n  ->->->!!CONTACT FOUND!!<-<-<-\n\n");
                printf("Name      Phone       Email\n\n");
                printf("%s  %s  %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                printf("\n\n-----------------------------------------------\n");
                flag=1;
                break;
            }
        }
        if (flag==1)
        {
            break;
        }
        printf("\n->->->!!Name not found,Try again!!<-<-<-\n\n");     //if not same then try again 
        }
        break;

        case 2:
        while (1)
        {
        printf("Enter Phone Number : ");
        scanf(" %[^\n]", store);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone,store)==0)   //Comparion between directory phone no's and phone no if both are same then print contact details
            {
                printf("\n  ->->->!!CONTACT FOUND!!<-<-<-\n\n");
                printf("Name      Phone       Email\n\n");
                printf("%s  %s  %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                printf("\n\n-----------------------------------------------\n");
                flag=1;
                break;
            }
        }
        if (flag==1) 
        
        {
            break;
        }
        printf("\n->->->!!Phone number not found,Try again!!<-<-<-\n\n");  //if not same then try again 
        }
        break;
    
        case 3:
        while(1)
        {
        printf("Enter email : ");
        scanf(" %[^\n]", store);
    
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email,store)==0)  //Comparion between directory Emails and email if both are same then print contact details
            {
                printf("\n  ->->->!!CONTACT FOUND!!<-<-<-\n\n");
                printf("Name      Phone       Email\n\n");
                printf("%s  %s  %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                printf("\n\n-----------------------------------------------\n");
                flag=1;
                break;
            }  
        }
        if (flag==1)
        {
           break;
        }
        
        printf("\n->->->!!Email not found,Try again!!<-<-<-\n\n");     //if not same then try again 
        }
        break;

        default:
        printf("Invalid input");    //else print invalid input
        break;
    }
}
int val_name(char new_name[],AddressBook *addressBook)                //Validation of new_name
{
    int len=strlen(new_name);
    for (int i = 0; i < len; i++)
    {
        if (!isalpha(new_name[i]) && new_name[i]!=' ')               //To check all characters are alphabates or not if not then return
        {
            printf("\n\t->->->!!Name should only contains alphabates,Try again!!<-<-<-\n\n");
            return 0;
        }
        if (strcmp(addressBook->contacts[i].name,new_name)==0)       //Comparion between directory names and new_name if both are same then return
        {
            printf("\n->->->!!Duplicate name found,Try again!!<-<-<-\n\n");
            return 0;
        }
    }
    return 1;
}
int val_phone(char new_phone[],AddressBook*addressBook)              //Validation of new_phone number
{
    int len=strlen(new_phone);
    for (int i = 0; i < len; i++)
    {
        if (len!=10)                                                //To check mobile number is of 10 digit or not if not then return
        {
           printf("\n\t->->->!!New_phone number should contains only 10 digits,Try again!!<-<-<-\n\n");
           return 0;
        }
        if (!isdigit(new_phone[i]))                                 //To check all are digit or not if not then return
        {
            printf("\n\t->->->!!Non Digit string,Try again!!<-<-<-\n\n");
            return 0;
        }   
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone,new_phone)==0)    //Comparion between directory phone numbers and new_phone number if both are same then return
            {
                printf("\n\t->->->!!Duplicate number found,Try again!!<-<-<-\n\n");
                return 0;
            } 
        }
    }
    return 1;
}
int val_email(char new_email[],AddressBook *addressBook)             //Validation of new_email number
{
    const char *at=strchr(new_email,'@');
    const char *dot=strchr(new_email,'.');
    if (!at || !dot || dot<at)                                      //To check '@','.' are present or not and if '.' occurs before '@' then return
    {
        printf("\n\t->->->!!Invalid Email!!<-<-<-\n\n");
        return 0;
    }  
    for (int i = 0; new_email[i] != '\0'; i++)
    {
        if (new_email[i]>='A' && new_email[i]<='Z')                //To check any uppercase character is present or not if present then return
        {
            printf("\n\t->->->!!UPPER CASE FOUND!!<-<-<-\n\n");
            return 0;
        } 
    }
    if (dot - at <= 1)                                               //To check there is atleast one word between at and dot if not then return
    {
        printf("\n->->->!!There must be at least one word between '@' and '.',Try again!!<-<-<-\n\n");
        return 0;
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email,new_email)==0)     //Comparion between directory email and new_email if both are same then return
        {
            printf("\n\t->->->!!Duplicate email found!!<-<-<-\n\n");
            return 0;
        }
    }
    return 1;
}
void editContact(AddressBook *addressBook)           //To edit contact present in directory
{
    int option,found=0;
    char store[50],new_name[50];
    char new_phone[12],new_email[30];
    printf("\n[1] Search by name\n[2] Search by phone\n[3] Search by email\n");
    printf("Enter option : ");
    scanf("%d",&option);
    getchar();
    switch (option)
    {
        case 1:
        while (1)
        {
            printf("Enter name to search : ");
            scanf(" %[^\n]",store);
    
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].name,store)==0)    //Comparion between directory name and name if both are same then edit
                {
                    found=1;
                    while (1)
                    {
                        printf("Enter new name to edit : ");
                        scanf(" %[^\n]",new_name);
                    
                        if(val_name(new_name,addressBook))                               //Function call to validate new_name
                        {
                            strcpy(addressBook->contacts[i].name,new_name);             //If validated then edit contact 
                            printf("\n\t->->->!!Name updated successfully!!<-<-<-\n");
                            break;
                        }
                    }
                }
            }
            if (found==1)
            {
               break;
            } 
            printf("\n\t->->->!!Name not found!!<-<-<-\n\n");     //If name not found then try again
        }
        break;
    
        case 2:
        while(1)
        {
            printf("Enter phone number to search : ");
            scanf(" %[^\n]",store);

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone,store)== 0)   //Comparion between directory phone numbers and new_phone no if both are same then edit
                {
                    found=1;
                    while(1)
                    {
                    printf("Enter new phone number to edit : ");
                    scanf(" %[^\n]",new_phone);
                    if(val_phone(new_phone,addressBook))                                  //Function call to validate new_phone number
                    {
                    strcpy(addressBook->contacts[i].phone,new_phone);                     //If validated then edit contact
                    printf("\n\t->->->!!Phone number updated successfully!!<-<-<-\n\n");
                    break;
                    }
                    }
                }
            }
            if (found==1)
            {
                break;
            }
            printf("\n\t->->->!!Phone no not found!!<-<-<-\n\n");      //If phone no not found then try again
        }
        break;

        case 3:
        while (1)
        {
           printf("Enter email to search : ");
           scanf(" %[^\n]",store);

           for(int i = 0; i < addressBook->contactCount; i++)
           {
                if (strcmp(addressBook->contacts[i].email,store)==0)    //Comparion between directory email and email if both are same then edit
                {
                    found=1;
                    while (1)
                    {
                        printf("Enter new email to edit : ");
                        scanf(" %[^\n]",new_email);
                        if(val_email(new_email,addressBook))                                  //Function call to validate new_email
                        {
                        strcpy(addressBook->contacts[i].email,new_email);                    //If validated then edit contact
                        printf("\n\t->->->!!Email updated successfully!!<-<-<-\n\n");
                        break;
                        }
                    }
                }   
            }
            if (found==1)
            {
                break;
            }
            printf("\n\t->->->!!Email not found!!<-<-<-\n\n");   //If Email not found then try again
        }
        break;
    } 
}

void deleteContact(AddressBook *addressBook)                 //To deletetion of contact
{
    if (addressBook->contactCount==0)                        //If no contact found then return
    {
        printf("\n\t->->->!!No contacts found!!<-<-<-\n");
        return;
    }
    
	int index;
    printf("Enter index number to delete the contact : ");
    scanf("%d",&index);

    if (index > addressBook->contactCount || index < 1)              //If index number not found then return
    {
        printf("\n\t->->->!!Index number not present!!<-<-<-\n\n");
        return;
    }
    
   for (int i = index; i < addressBook->contactCount; i++)
   {
      addressBook->contacts[i]=addressBook->contacts[i+1];
   }
   addressBook->contactCount --;                                    //Contact count decreases by one if contact is deleted
   printf("\n\t->->->!!Conatct deleted successfully!!<-<-<-\n\n");
}