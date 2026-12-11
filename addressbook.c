#include "addressbook.h"       
#include<stdio.h>
#include <string.h>
#include <ctype.h>

// Validates the phone number and checks whether it already exists in the address book.
int validate_phone(char phone[], struct AddressBook *addressbook)
{
    int i;      // Variable used for loop iteration

    // Check whether the phone number contains exactly 10 digits
    if (strlen(phone) != 10)
    {
        // Display error message if phone number is not 10 digits
        printf("Invalid phone number. It must contain 10 digits.\n");
        
        return 0;
    }

    // Check whether the first digit is between 6 and 9
    if (phone[0] < '6' || phone[0] > '9')
    {
        // Display error message if first digit is invalid
        printf("Invalid phone number. It must start with 6, 7, 8, or 9.\n");
        return 0;
    }

   // Loop through every character of the phone number
    for (i = 0; phone[i] != '\0'; i++)
    {
         // Check whether the current character is not a digit
        if (!isdigit(phone[i]))
        {
            // Display error message if a non-digit is found
            printf("Invalid phone number. Only digits are allowed.\n");
            return 0;
        }
    }

    // Check whether the phone number already exists
    for (i = 0; i < addressbook->contactCount; i++)
    {
        // Compare entered phone number with existing phone numbers
        if (strcmp(addressbook->contacts[i].phone, phone) == 0)
        {
            // Compare entered phone number with existing phone numbers
            printf("Phone number already exists.\n");
            return 0;
        }
    }

    return 1;  // Valid phone number
}

// Function to validate email address.

int validate_email(char email[], struct AddressBook *addressbook)
{
    int i, at_count = 0;
    int at_position = -1;
    int dot_position = -1;
    int no_count = 0;

    if(email[0] == '\0')
    {
        printf("Invalid email address.\n");
        return 0;
    }

    for(i = 0; email[i] != '\0'; i++)
    {
        // Check whether the current character is '@'
        if(email[i] == '@')
        {
            at_count++;
            at_position = i;
        }

        // Check whether the current character is '.'
        if(email[i] == '.')
        {
            dot_position = i;
        }

        // Reject uppercase letters and spaces
        if(isupper((unsigned char)email[i]) ||
           isspace((unsigned char)email[i]))
        {
            printf("Invalid email address.\n");
            return 0;
        }

        // Count numbers only before '@'
        if(isdigit((unsigned char)email[i]) &&
           at_position == -1)
        {
            no_count++;
        }
    }

    // Check whether at least one number exists before '@'
    if(no_count == 0)
    {
        printf("Invalid email. At least one number is required before @.\n");
        return 0;
    }

    // Check whether '@' appears exactly once
    if(at_count != 1 || at_position <= 0)
    {
        printf("Invalid email address. It should contain exactly one @.\n");
        return 0;
    }

    // Check whether email ends with .com
    if(dot_position == -1 ||
       strcmp(&email[dot_position], ".com") != 0)
    {
        printf("Invalid email address. Email must end with .com.\n");
        return 0;
    }

    // Check whether '.' comes after '@'
    if(dot_position <= at_position + 1)
    {
        printf("Invalid email address.\n");
        return 0;
    }

    // Check invalid dot positions
    if(email[at_position + 1] == '.' ||
       email[dot_position - 1] == '.')
    {
        printf("Invalid email address.\n");
        return 0;
    }

    // Check whether the email already exists
    for(i = 0; i < addressbook->contactCount; i++)
    {
        if(strcmp(email, addressbook->contacts[i].email) == 0)
        {
            printf("Invalid email address. It should be unique.\n");
            return 0;
        }
    }

    return 1;
}


// Function to add a new contact
void add_contact(struct AddressBook *addressBook)
{
    // Declare character array to store name
    char name[50];
    printf("Enter the name: ");         // Ask the user to enter name
    scanf(" %[^\n]",name);              // Read the name from the user

    char phone[15];
    int attempts = 3;

    // Repeat until valid phone number is entered or attempts become zero
    while(attempts > 0)
    {
        printf("Enter the phone number: ");
        scanf(" %[^\n]",phone);

        // Validate the entered phone number
        if(validate_phone(phone, addressBook))
        {
            break;
        }
        // Decrease the number of remaining attempts
        attempts--;

        // Check whether all attempts are used
        if(attempts == 0)
        {
            // Display maximum attempts message
            printf("Maximum attempts reached.contact not added.");
            return;
        }
    }
    char email[50];
    attempts = 3;           // Reset attempts to 3 for email validation
    
    // Repeat until valid email is entered or attempts become zero
    while(attempts > 0)
    {
        printf("Enter email address: ");
        scanf("%s",email);
        // Validate the entered email
        if(validate_email(email, addressBook))
        {
            break;
        }
        attempts--;         // Decrease the number of remaining attempts

         // Check whether all attempts are used
        if(attempts == 0)
        {
             // Display maximum attempts message
            printf("Maximum attempts reached.Contact not added.");
            return;
        }
    }
    // Copy entered name into the current contact
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);

    // Copy entered phone number into the current contact
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);

    // Copy entered email into the current contact
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    // Increase contact count after successfully adding the contact
    addressBook->contactCount++;                
    printf("contact added sucessfully\n");
}

// Function to search for a contact
void search_contact(struct AddressBook *addressBook)
{
    int choice;
    printf("Display a menu: \n");
    printf("1. Name: \n");
    printf("2. Phone:\n");
    printf("3. Email id: \n");

    printf("Enter your choice: ");
    scanf("%d",&choice);

    int s_no;
    char s_name[50];
    char s_phone[15];
    char s_email[20];
    int found = 0;
    
    // Select the search operation according to user's choice
    switch(choice)
    {
        // Search contact by name
        case 1:
        {
            int s_no = 1;
            printf("enter name to search: ");
            scanf(" %[^\n]",s_name);

            // Print the table separator
            printf("\n----------------------------------------------------------------------------------------------------------------------\n");
            printf("S.No\t%-20s\t%-15s\t%-20s\n","Name","Phone","Email");
            printf("\n----------------------------------------------------------------------------------------------------------------------\n");
            
            // Loop through all contacts
            for(int i = 0;i < addressBook->contactCount;i++)
            {
                // Compare entered name with current contact name
                if(strcmp(addressBook->contacts[i].name,s_name) == 0)
                {
                    // Display the matching contact
                    printf("%d\t%-20s\t%-15s\t%-20s\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    found = 1;
                }
            }

            // Set found to 1 because contact was found
            if(found == 0)
            {
                printf("Contcat not found.\n");
            }
            // Print the table separator
            printf("\n----------------------------------------------------------------------------------------------------------------------\n");
            break;
        }
        
        // Search contact by phone number
        case 2:
        {
            
            printf("\nEnter the phone to search: ");
            scanf("%s",s_phone);
            // Loop through all contacts
            for(int i = 0;i < addressBook->contactCount;i++)
            {
                // Compare entered phone with current contact phone
                if(strcmp(addressBook->contacts[i].phone,s_phone) == 0)
                {
                    // Display the matching contact details
                    printf("%s\t%s\t%s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    found = 1;
                }
            }
            break;
        }
        case 3:
        // Search contact by email
        {
            printf("\nEnter the email address to search: ");
            scanf("%s",s_email);
            // Loop through all contacts
            for(int i = 0; i < addressBook->contactCount;i++)
            {
                // Compare entered email with current contact email
                if(strcmp(addressBook->contacts[i].email,s_email) == 0)
                {
                    // Display the matching contact details
                    printf("%s\t%s\t%s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    found = 1;
                }
            }
            break;
        }
        // Execute when the user enters an invalid choice
        default:
        {
            printf("Invalid Choice\n");
            return;
        }
    }
    // Check whether no contact was found
    if(!found)
    {
        printf("Not found\n");
    }
    return;
}

// Function to edit an existing contact
void edit_contact(struct AddressBook *addressBook)
{
    // Check whether there are any contacts
    if(addressBook->contactCount == 0)
    {
        // Display message when there are no contacts
        printf("No contacts available to edit.\n");
        return;
    }
    search_contact(addressBook);
    int selected_Snum;
    printf("\nplease select contact to edit(S.no)-> ");
    scanf("%d",&selected_Snum);

    int index = selected_Snum - 1;
    // Check whether the selected index is valid
    if(index < 0 || index >= addressBook->contactCount)
    {
        // Display invalid selection message
        printf("Invalid selection!\n");
        return;
    }

    // Display the selected contact details
    printf("\nSelected Contact Details: \n");
    printf("Name : %s\n",addressBook->contacts[index].name);
    printf("Phone : %s\n",addressBook->contacts[index].phone);
    printf("Email : %s\n",addressBook->contacts[index].email);

    int edit_option;
    printf("Seleted option to edit\n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");
    printf("4.Exit\n");


    scanf("%d",&edit_option);
    // Select the editing operation
    switch(edit_option)
    {
        // Edit name
        case 1:
        {
            char new_name[50];
            printf("Enter new name: ");
            scanf(" %[^\n]s",new_name);
            // Copy new name into the selected contact
            strcpy(addressBook->contacts[index].name,new_name);
            printf("Name updated successfully!\n");
            break;
        }
        // Edit phone number
        case 2:
        {
            char new_phone[15];
            // Keep asking until a valid phone number is entered
            while(1)
            {
                printf("Enter new phone number: ");
                scanf("%s",new_phone);
                // Validate the new phone number
                if(validate_phone(new_phone,addressBook))
                {
                    // Copy new phone number into selected contact
                    strcpy(addressBook->contacts[index].phone,new_phone);
                    printf("Phone number updated successfully");
                    break;
                }
                // Display invalid phone message
                printf("Invalid! please enter a valid number.\n");
            }
            break;
        }
        // Edit email address
        case 3:
        {
            char new_email[50];
            // Keep asking until a valid email is entered
            while(1)
            {
                printf("Enter new email address: ");
                scanf("%s",new_email);
                // Validate the new email
                if(validate_email(new_email,addressBook))
                {
                    // Copy new email into selected contact
                    strcpy(addressBook->contacts[index].email,new_email);
                    printf("Email address updated successfully!\n");
                    break;
                }
                // Display invalid email message
                printf("Invalid! please enter a valid email id.\n");
            }
            break;
        }
        // Exit case 3
        case 4:
        {
            printf("Exiting edit menu.\n");
            break;
        }
        default:
        {
            printf("Invaild Choice!\n");
            break;
        }
    }

}

// Function to delete a contact
void delete_contact(struct AddressBook *addressBook)
{
    int index[100];
    int ir_size = 0;
    int choice;

    // Check whether the address book contains contacts
    if(addressBook->contactCount == 0)
    {
        printf("No contacts available to delete.\n");
        return;
    }
    // Display delete search menu
    printf("\nDelete contact by: \n");
    printf("1.Name\n");
    printf("2.Phone\n");
    printf("3.Email\n");

    printf("Enter the choice: ");
    scanf("%d",&choice);

    // Check whether choice is outside the valid range
    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }
    char search[50];

    printf("Enter search value: ");

    // If searching by name
    if(choice == 1)
    {
        scanf(" %[^\n]",search);
    }
    else{
        scanf(" %[^\n]",search);
    }

    // Loop through all contacts
    for(int i = 0;i < addressBook->contactCount;i++)
    {
        if(choice == 1)
        {
            // Check whether search is by name
            if(strcmp(search,addressBook->contacts[i].name) == 0)
            {
                index[ir_size] = i;
                ir_size++;
            }
        }
        else if(choice == 2)
        {
            // Compare search value with contact name
            if(strcmp(search,addressBook->contacts[i].phone) == 0)
            {
                // Store the matching contact index
                index[ir_size] = i;
                ir_size++;
            }
        }
        // Check whether search is by phone
        else if(choice == 3)
        {
            // Compare search value with contact phone
            if(strcmp(search, addressBook->contacts[i].email) == 0)
            {
                index[ir_size] = i;
                ir_size++;
            }
            
        }
    }

    // Check whether search is by email
    if(ir_size == 0)
    {
        printf("No matching contact found.\n");
        return;
    }
    
   // Print table separator
    printf("\n--------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("\nS.No\t%-20s\t%-15s\t%-25s\n","Name","Phone","Email");
    printf("\n--------------------------------------------------------------------------------------------------------------------------------------\n");

    int i;
    // Loop through all matching contacts
    for(i = 0;i < ir_size;i++)
    {
        int idx = index[i];
        // Display matching contact details
        printf("%d\t%-20s\t%-15s\t%-20s\n",i + 1,addressBook->contacts[idx].name,addressBook->contacts[idx].phone,addressBook->contacts[idx].email);
        printf("------------------------------------------------------------------------------------------------------------------------------------\n");
    }
    int select;
    printf("\nSelect one contact to delete: ");
    scanf("%d",&select);
    if(select < 1 || select > ir_size)
    {
        printf("Invalid selection.\n");
        return;
    }

    int target_index = index[select - 1];
    // Display selected contact details
    printf("\nSelected Contact Details: \n");
    printf("Name : %s\n",addressBook->contacts[target_index].name);
    printf("Phone : %s\n",addressBook->contacts[target_index].phone);
    printf("Email : %s\n",addressBook->contacts[target_index].email);

    char ch;
    
    printf("Do you want to delete (y/n)?");
    scanf(" %c",&ch);

    // Check whether user selected yes
    if(ch  == 'y' || ch == 'Y')
    {
        // Shift all contacts after the deleted contact one position left
        for(int i = target_index;i < addressBook->contactCount - 1;i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];

        }
        addressBook->contactCount--;
        printf("Contact deleted sucessfull.\n");
    }
    else if(ch == 'n' || ch == 'N')
    {
        printf("Deletion cancelled.\n");
    }
    else{
        printf("Invalid character entered.\n");
    }
}

// Function to display all contacts
void list_contacts(struct AddressBook *addressBook)
{
    // Check whether there are no contacts
    if(addressBook->contactCount == 0)
    {
        printf("No contact available.\n");
        return;
    }
    // Print table separator
    printf("\n------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("\nS.no\t%-20s\t%-15s\t%-20s\n","Name", "Phone","Email_id");
    printf("\n------------------------------------------------------------------------------------------------------------------------------------------\n");

    // Loop through every contact
    for(int i = 0; i < addressBook->contactCount;i++)
    {
        // Display contact serial number, name, phone, and email
        printf("%d\t%-20s\t%-15s\t%-20s\n",i + 1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    // Print final table separator
    printf("\n-------------------------------------------------------------------------------------------------------------------------------------------\n");
}

// Function to save contacts into database file
void save_contacts(struct AddressBook *addressBook)
{
    // Open database.csv in write mode
    FILE *fp = fopen("database.csv","w");

    // Check whether the file was opened successfully
    if(fp == NULL)
    {
        printf("Error opening file for writing.\n");
        return;
    }
    // Write the number of contacts into the file
    fprintf(fp, "#%d\n",addressBook->contactCount);

    // Loop through all contacts
    for(int i = 0;i < addressBook->contactCount;i++)
    {
        fprintf(fp, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp);         // Close the database file

    printf("Contacts saved to database.csv.\n");
}

// Function to initialize the address book
void intialize(struct AddressBook *addressBook)
{
    // Initially set contact count to zero
    addressBook->contactCount = 0;
    
    load_contacts(addressBook);         // Load previously saved contacts from the database

}

// Function to load contacts from database file
void load_contacts(struct AddressBook *addressBook)
{
    // Open database.csv in read mode
    FILE *fp = fopen("database.csv","r");

    // Check whether the file was opened successfully
    if(fp == NULL)
    {
        printf("Error opening file for reading.\n");
        return;
    }
    // Read the number of contacts from the file
    fscanf(fp, "%d\n", &addressBook->contactCount);

    // Loop through all contacts stored in the file
    for(int i = 0;i < addressBook->contactCount;i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp);         // Close the database file

    printf("Contcats loaded from database.csv.\n");
}