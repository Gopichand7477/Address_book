#include "addressbook.h"

int main()
{
    struct AddressBook addressBook;

    /* Initialize address book and load saved contacts */
    intialize(&addressBook);

    int choice;

    while (1)
    {
        printf("\n========== ADDRESS BOOK ==========\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List Contacts\n");
        printf("6. Save Contacts\n");
        printf("7. Exit\n");
        printf("==================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                add_contact(&addressBook);
                save_contacts(&addressBook);
                break;

            case 2:
                search_contact(&addressBook);
                break;

            case 3:
                edit_contact(&addressBook);
                save_contacts(&addressBook);
                break;

            case 4:
                delete_contact(&addressBook);
                save_contacts(&addressBook);
                break;

            case 5:
                list_contacts(&addressBook);
                break;

            case 6:
                save_contacts(&addressBook);
                break;

            case 7:
                save_contacts(&addressBook);
                printf("Exiting Address Book...\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}