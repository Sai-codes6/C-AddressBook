//library inclusion
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "populate.h"

// Portable replacement for glibc's __fpurge(stdin): discard the rest of the
// current input line so a stray newline doesn't get read by the next scanf.
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ; // keep discarding
}

// Make sure there is room for at least one more contact. When the array is
// full, double its capacity with realloc. This is what makes the book
// dynamic instead of capped at a fixed size.
void ensureCapacity(AddressBook *addressBook)
{
    if (addressBook->contactCount >= addressBook->capacity)
    {
        int newCapacity = addressBook->capacity * 2;
        Contact *resized = realloc(addressBook->contact_book,
                                   newCapacity * sizeof(Contact));
        if (resized == NULL)
        {
            printf("ERROR: out of memory while growing the address book.\n");
            return;
        }
        addressBook->contact_book = resized;
        addressBook->capacity = newCapacity;
    }
}

void listContacts(AddressBook *addressBook)
{
    // list all the contacts..
    printf("-------------------------------------------------------------------------------------------------\n");
    printf("   Name           phone.num           email\n");
    for (int i = 0; i < addressBook->contactCount; i++)            //loop till contactCount
    {
        printf("%s        %s        %s\n", addressBook->contact_book[i].name, addressBook->contact_book[i].phone, addressBook->contact_book[i].email);
    }
    printf("-------------------------------------------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    addressBook->capacity = INITIAL_CAPACITY;
    addressBook->contact_book = malloc(addressBook->capacity * sizeof(Contact));
    if (addressBook->contact_book == NULL)
    {
        printf("ERROR: out of memory.\n");
        exit(EXIT_FAILURE);
    }
    // if (addressBook->contactCount == 0)
    // {
    //     populateAddressBook(addressBook); // func call for dummy contacts
    // }

    FILE *fptr = fopen("contacts.csv","r");   //open the file
    if(fptr == NULL)    //if file pointer is null -> error opening file
	{
		printf("ERROR: FAILURE\n");
        return;
	}
    //read a contactCount from the file & store it
    int fileCount = 0;
    fscanf(fptr,"%d", &fileCount);
    //loop for fileCount times, growing storage as needed
    for (int i = 0; i < fileCount; i++)
    {
        ensureCapacity(addressBook);
        fscanf(fptr,"%[^,], %[^,], %[^\n]\n", addressBook->contact_book[i].name, addressBook->contact_book[i].phone, addressBook->contact_book[i].email);
        addressBook->contactCount++;
    }
    fclose(fptr);
    // printf("%d\n",addressBook->contactCount);
}

void saveAndExit(AddressBook *AddressBook)
{
    FILE *fp = fopen("contacts.csv", "w");     //open contact.csv file in write mode

    if (fp == NULL)
    {
        printf("Error opening file\n");          //error opening file if file pointer is null
        return;
    }

    fprintf(fp,"%d\n",AddressBook->contactCount);   //write the contactCount into the file
    
    for (int i = 0; i < AddressBook->contactCount; i++)    //loop for contactCount times
    {
        fprintf(fp,"%s,%s,%s\n", AddressBook->contact_book[i].name, AddressBook->contact_book[i].phone, AddressBook->contact_book[i].email);
    }

    fclose(fp);
    free(AddressBook->contact_book);   // release the dynamic array
    AddressBook->contact_book = NULL;
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    int isvalid, isunique;
    ensureCapacity(addressBook); // grow the array if it is full
    // Name
    char name[20];
    isvalid = 0;
    while (!isvalid)
    {
        printf("Enter name : ");
        clearInputBuffer();
        scanf("%20[^\n]", name); // read a name
        // remove trailing newline char
        // name[strcspn(name, "\n")] = 0;      //needed only when using fgets

        // len of name > 0
        if (strlen(name) == 0)
        {
            printf("Name cannot be empty.\n");
        }
        else
        {
            isvalid = valid_name(name); // validate name
        }
        // store name if valid
        if (isvalid)
        {
            strcpy(addressBook->contact_book[addressBook->contactCount].name, name);
        }
        else
        {
            printf("Error! Invalid name. Please try again.\n");
        }
    }

    // phone num
    char phone_num[11];
    isvalid = 0, isunique = 0;
    while (!isvalid || !isunique)
    {
        printf("Enter Phone number : ");
        clearInputBuffer();
        scanf("%s", phone_num); // read a phone num

        // remove trailing newline char
        // phone_num[strcspn(phone_num, "\n")] = 0;

        if (strlen(phone_num) != 10)
        {
            printf("Error! Invalid number. Please enter a 10 digit num.\n");
        }
        else
        {
            isvalid = valid_num(phone_num); // func call to validate a num
            if (isvalid == 0)
            {
                printf("Error! Invalid number. Please try again.\n");
            }
            else
            {
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    isunique = unique(addressBook->contact_book[i].phone, phone_num); // func call to see if num is unique
                    if (isunique == 0)
                    {
                        break;
                    }
                }
                if (isvalid && isunique) // store num if valid & unique
                {
                    strcpy(addressBook->contact_book[addressBook->contactCount].phone, phone_num);
                }
            }
        }
    }

    // email id
    char email[50];
    isvalid = 0, isunique = 0;
    while (!isvalid || !isunique)
    {
        printf("Enter email id : ");
        clearInputBuffer();
        scanf("%s", email); // read an email id
        // Remove trailing newline character if present
        // int len = strlen(email);
        // if (len > 0 && email[len - 1] == '\n')
        // {
        //     email[len - 1] = '\0';
        // }

        isvalid = valid_email(email); // func call to validate an email id
        if (email == NULL || strlen(email) == 0 || isvalid == 0)
        {
            printf("Error! Invalid email. Please try again.\n");
        }
        else
        {
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                isunique = unique(addressBook->contact_book[i].email, email); // func call to see if the email is unique
                if (isunique == 0)
                {
                    break;
                }
            }

            if (isvalid && isunique) // store email if it's valid & unique
            {
                strcpy(addressBook->contact_book[addressBook->contactCount].email, email);
            }
        }
    }
    addressBook->contactCount++; // increment contact count
}

void searchContact(AddressBook *addressBook)
{
    /* Define the logic to search a Contacts */
    int choice, found = 0, flag = 1, ind = 0, index[20], i, j, k;
    i = j = k = 0;
    while (flag)
    {
        printf("Search by:\n");
        printf("1. Name\n");
        printf("2. Phone_number\n");
        printf("3. Email_id\n");
        clearInputBuffer();
        printf("Enter your choice : ");
        scanf("%d", &choice); // read choice to search by
        switch (choice)
        {
        case 1:
            char n[20];
            printf("Enter a name : ");
            clearInputBuffer();
            scanf("%20[^\n]", n); // enter a name
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(n, addressBook->contact_book[i].name) == 0) // compare entered name with the stored names
                {
                    found = 1;
                    ind = i; // store the index when a silngle found is made
                    printf("%d %s      %s      %s\n", found, addressBook->contact_book[ind].name, addressBook->contact_book[ind].phone, addressBook->contact_book[ind].email);
                    break;
                }
            }
            // if a name is found more than once
            index[j] = ind;
            for (i = ind + 1; i < addressBook->contactCount; i++)
            {
                if (strcmp(n, addressBook->contact_book[i].name) == 0) // compare entered name with the stored names
                {
                    found++;
                }
                if (found > 1)
                {
                    index[++j] = i;
                    printf("%d %s      %s      %s\n", found, addressBook->contact_book[index[j]].name, addressBook->contact_book[index[j]].phone, addressBook->contact_book[index[j]].email);
                }
            }
            if (!found)
            {
                printf("Name is not present in the contact book\n");
            }
            flag = 0;
            break;
        case 2:
            char pn[20];
            printf("Enter a phone number : ");
            clearInputBuffer();
            scanf("%s", pn); // read a phone number
            found = 0;
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(pn, addressBook->contact_book[i].phone) == 0) // compare entered num with the stored nums
                {
                    found = 1;
                    printf("%s        %s        %s\n", addressBook->contact_book[i].name, addressBook->contact_book[i].phone, addressBook->contact_book[i].email);
                    break;
                }
            }
            if (!found)
            {
                printf("phone number is not present in the contact book\n");
            }
            flag = 0;
            break;
        case 3:
            char e[20];
            printf("Enter an email id : ");
            clearInputBuffer();
            scanf("%s", e); // read an email
            found = 0;
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(e, addressBook->contact_book[i].email) == 0) // compare entered email with the stored emails
                {
                    found = 1;
                    printf("%s        %s        %s\n", addressBook->contact_book[i].name, addressBook->contact_book[i].phone, addressBook->contact_book[i].email);
                    break;
                }
            }
            if (!found)
            {
                printf("Email is not present in the contact book\n");
            }
            flag = 0;
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            flag = 1;
        }
    }
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    int choice, opt, found, flag1 = 0, i, ind = 0;
    char str[20];
    while (!flag1)
    {
        printf("Search for : \n");
        printf("1. Name\n");
        printf("2. Phone_number\n");
        printf("3. Email_id\n");
        printf("Enter your choice : ");
        clearInputBuffer();
        scanf("%d", &choice); // by which you want to search

        switch (choice)
        {
        case 1:
            char name[20];
            found = 0;
            while (!found)
            {
                int index[10], j = 0;
                printf("Enter a name : ");
                clearInputBuffer();
                scanf("%20[^\n]", name); // read a name
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(name, addressBook->contact_book[i].name) == 0) // if num is in list
                    {
                        found++;
                        ind = i;
                        break;
                    }
                }
                // if a name is found more than once
                index[j] = ind;
                for (i = ind + 1; i < addressBook->contactCount; i++)
                {
                    if (strcmp(name, addressBook->contact_book[i].name) == 0) // if num is in list
                    {
                        found++;
                    }
                    if (found > 1)
                    {
                        index[++j] = i;
                    }
                }
                // print the index arr
                if (found > 1)
                {
                    for (int k = 0; k <= j; k++)
                    {
                        printf("%d %s            %s            %s\n", k + 1, addressBook->contact_book[index[k]].name, addressBook->contact_book[index[k]].phone, addressBook->contact_book[index[k]].email);
                    }

                    int sn;
                    printf("Enter a serial number : ");
                    clearInputBuffer();
                    scanf("%d", &sn);    //read a serial number
                    j = index[sn - 1];
                }

                if (found)
                {
                    printf("Select which option to edit : \n");
                    printf("1. Name\n");
                    printf("2. Phone_number\n");
                    printf("3. Email_id\n");
                    printf("Enter your option : ");
                    clearInputBuffer();
                    scanf("%d", &opt); // which opt do you want to edit
                    switch (opt)
                    {
                    case 1:
                        char new_name[20];
                        int flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new name : ");
                            clearInputBuffer();
                            scanf("%20[^\n]", new_name); // enter a new name
                            if (found == 1)
                            {
                                flag = editname(addressBook->contact_book[ind].name, new_name); // func call to edit the name
                            }
                            else if (found > 1)
                            {
                                flag = editname(addressBook->contact_book[j].name, new_name); // func call to edit the name
                            }
                        }
                        flag1 = 1;
                        break;
                    case 2:
                        char new_num[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new number : ");
                            clearInputBuffer();
                            scanf("%s", new_num); // read a new num
                            if (j == 0)
                            {
                                flag = editnum(addressBook->contact_book[ind].phone, new_num, addressBook); // func call to edit the num
                            }
                            else
                            {
                                flag = editnum(addressBook->contact_book[j].phone, new_num, addressBook); // func call to edit the num
                            }
                        }
                        flag1 = 1;
                        break;
                    case 3:
                        char new_email[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new email id : ");
                            clearInputBuffer();
                            scanf("%s", new_email); // read a new email
                            if (j == 0)
                            {
                                flag = editmail(addressBook->contact_book[ind].email, new_email, addressBook); // func call to edit the email
                            }
                            else
                            {
                                flag = editmail(addressBook->contact_book[j].email, new_email, addressBook); // func call to edit the email
                            }
                        }
                        flag1 = 1;
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                        flag = 0;
                    }
                }
                else
                {
                    printf("Name is not found in the list");
                }
            }
            flag1 = 1;
            break;
        case 2:
            char num[20];
            found = 0;
            while (!found)
            {
                printf("Enter a num : ");
                clearInputBuffer();
                scanf("%s", num); // enter a num
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(num, addressBook->contact_book[i].phone) == 0) // compare num with nums in list
                    {
                        found = 1;
                        ind = i;
                        break;
                    }
                }
                if (found)
                {
                    printf("Select which option to edit : \n");
                    printf("1. Name\n");
                    printf("2. Phone_number\n");
                    printf("3. Email_id\n");
                    printf("Enter the option : ");
                    clearInputBuffer();
                    scanf("%d", &opt); // read a option that to be edited

                    switch (opt)
                    {
                    case 1:
                        char new_name[20];
                        int flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new name :");
                            clearInputBuffer();
                            scanf("%20[^\n]", new_name);                                    // read a new name
                            flag = editname(addressBook->contact_book[ind].name, new_name); // func call to edit the name
                        }
                        flag1 = 1;
                        break;
                    case 2:
                        char new_num[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new number : ");
                            clearInputBuffer();
                            scanf("%s", new_num);                                                       // read a new num
                            flag = editnum(addressBook->contact_book[ind].phone, new_num, addressBook); // func call to edit the num
                        }
                        flag1 = 1;
                        break;
                    case 3:
                        char new_email[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new email id : ");
                            clearInputBuffer();
                            scanf("%s", new_email);                                                        // read a new email
                            flag = editmail(addressBook->contact_book[ind].email, new_email, addressBook); // func call to edit the email
                        }
                        flag1 = 1;
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                        flag = 0;
                    }
                }
                else
                {
                    printf("Phone number is not found in the list");
                }
            }
            flag1 = 1;
            break;
        case 3:
            char email[20];
            found = 0;
            while (!found)
            {
                printf("Enter an email : ");
                clearInputBuffer();
                scanf("%s", email); // read an email
                /*found = ispresent(AddressBook, email);*/
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(email, addressBook->contact_book[i].email) == 0) // compare email with the store emails in the list
                    {
                        found = 1;
                        ind = i;
                        break;
                    }
                }
                if (found)
                {
                    printf("Select which option to edit : \n");
                    printf("1. Name\n");
                    printf("2. Phone_number\n");
                    printf("3. Email_id\n");
                    printf("Enter your option : ");
                    clearInputBuffer();
                    scanf("%d", &opt); // read option that to be edited

                    switch (opt)
                    {
                    case 1:
                        char new_name[20];
                        int flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new name : ");
                            clearInputBuffer();
                            scanf("%20[^\n]", new_name);                                    // read a new name
                            flag = editname(addressBook->contact_book[ind].name, new_name); // func call to edit the name
                        }
                        flag1 = 1;
                        break;
                    case 2:
                        char new_num[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new number : ");
                            clearInputBuffer();
                            scanf("%s", new_num);                                                       // read a new num
                            flag = editnum(addressBook->contact_book[ind].phone, new_num, addressBook); // func call to edit the num
                        }
                        flag1 = 1;
                        break;
                    case 3:
                        char new_email[20];
                        flag = 0;
                        while (!flag)
                        {
                            printf("Enter a new email id : ");
                            clearInputBuffer();
                            scanf("%s", new_email);                                                        // read a new email
                            flag = editmail(addressBook->contact_book[ind].email, new_email, addressBook); // func call to edit the email
                        }
                        flag1 = 1;
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                        flag = 0;
                    }
                }
                else
                {
                    printf("Email is not found in the list");
                }
            }
            flag1 = 1;
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            flag1 = 0;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    int flag1 = 0;
    while (!flag1)
    {
        printf("Search by:\n");
        printf("1. Name\n");
        printf("2. Phone_number\n");
        printf("3. Email_id\n");
        int search, found = 0, ind = 0;
        printf("Enter choice : ");
        clearInputBuffer();
        scanf("%d", &search); // read a choice to search by
        switch (search)
        {
        case 1:
            char name[20];
            found = 0;
            while (!found)
            {
                int index[10], i, j = 0, k;
                printf("Enter a name: ");
                clearInputBuffer();
                scanf("%20[^\n]", name); // read a name
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contact_book[i].name, name) == 0) // compare it with the stored list
                    {
                        found++;
                        ind = i; // store the index when the name is found once
                        break;
                    }
                }
                index[j] = ind;
                // loop to check whether a name is found more than once
                for (i = ind + 1; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contact_book[i].name, name) == 0)
                    {
                        found++;
                    }
                    if (found > 1)
                    {
                        index[++j] = i;
                    }
                }
                // print the index arr
                if (found > 1)
                {
                    for (k = 0; k <= j; k++)
                    {
                        printf("%d %s            %s            %s\n", k + 1, addressBook->contact_book[index[k]].name, addressBook->contact_book[index[k]].phone, addressBook->contact_book[index[k]].email);
                    }

                    int sn;
                    printf("Enter a serial number : ");
                    clearInputBuffer();
                    scanf("%d", &sn);    //read a serial number
                    j = index[sn - 1];
                }
                // replace the name, num & email at the found index with the next ones till the contactCount
                if (found)
                {
                    if (j == 0)
                    {
                        for (k = ind; k < addressBook->contactCount - 1; k++)
                        {
                            strcpy(addressBook->contact_book[k].name, addressBook->contact_book[k + 1].name);
                            strcpy(addressBook->contact_book[k].phone, addressBook->contact_book[k + 1].phone);
                            strcpy(addressBook->contact_book[k].email, addressBook->contact_book[k + 1].email);
                        }
                    }
                    else
                    {
                        for (k = j; k < addressBook->contactCount - 1; k++)
                        {
                            strcpy(addressBook->contact_book[k].name, addressBook->contact_book[k + 1].name);
                            strcpy(addressBook->contact_book[k].phone, addressBook->contact_book[k + 1].phone);
                            strcpy(addressBook->contact_book[k].email, addressBook->contact_book[k + 1].email);
                        }
                    }
                    addressBook->contactCount--;
                }
                else
                {
                    printf("Name is not found in the list.\n");
                }
            }
            flag1 = 1;
            break;
        case 2:
            char num[20];
            found = ind = 0;
            int i, j;
            while (!found)
            {
                printf("Enter a phone number: ");
                clearInputBuffer();
                scanf("%s", num); // read a num
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contact_book[i].phone, num) == 0) // compare the num with the remaining nums from the list
                    {
                        found = 1;
                        ind = i; // store the index when the num is found once
                    }
                }
                // replace the name, num & email at the found index with the next ones till the contactCount
                if (found)
                {
                    for (j = ind; j < addressBook->contactCount - 1; j++)
                    {
                        strcpy(addressBook->contact_book[j].name, addressBook->contact_book[j + 1].name);
                        strcpy(addressBook->contact_book[j].phone, addressBook->contact_book[j + 1].phone);
                        strcpy(addressBook->contact_book[j].email, addressBook->contact_book[j + 1].email);
                    }
                    addressBook->contactCount--;
                }
                else
                {
                    printf("Phone number is not found in the list.\n");
                }
            }
            flag1 = 1;
            break;
        case 3:
            char email[20];
            found = ind = 0;
            while (!found)
            {
                printf("Enter an email: ");
                clearInputBuffer();
                scanf("%s", email); // read an email id
                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contact_book[i].email, email) == 0) // compare the email with the remaining emails from the list
                    {
                        found = 1;
                        ind = i; // store the index when the name is found once
                    }
                }
                // replace the name, num & email at the found index with the next ones till the contactCount
                if (found)
                {
                    for (j = ind; j < addressBook->contactCount - 1; j++)
                    {
                        strcpy(addressBook->contact_book[j].name, addressBook->contact_book[j + 1].name);
                        strcpy(addressBook->contact_book[j].phone, addressBook->contact_book[j + 1].phone);
                        strcpy(addressBook->contact_book[j].email, addressBook->contact_book[j + 1].email);
                    }
                    addressBook->contactCount--;
                }
                else
                {
                    printf("Name is not found in the list.\n");
                }
            }
            flag1 = 1;
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            flag1 = 0;
            break;
        }
    }
}

// func to check a name is a valid name or not
int valid_name(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isalpha(str[i]) && !isspace(str[i])) // allow spaces, only check for letters
        {
            return 0;
        }
    }
    return 1;
}

// func to check a num is a valid num or not
int valid_num(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit(str[i])) // only check for numbers
        {
            return 0;
        }
    }
    return 1;
}

// func to check an email id is a valid email or not
int valid_email(char *str)
{
    int i, j;
    int len = strlen(str);
    // Check for @ symbol
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '@')
        {
            // Check for '.' symbol after '@'
            for (j = i + 1; str[j] != '\0'; j++)
            {
                if (str[j] == '.')
                {
                    if (j != i + 1 && j + 1 < len) // check for a char b/w @ and .
                    {
                        return 1;
                    }
                }
            }
        }
        if (str[i] == ' ' || str[i] == '\t')
        {
            return 0; // fail if whitespace found
        }
    }
    return 0; // fail
}

// function to check whether entered string is unique or not
int unique(char *str1, char *str2)
{
    // check if str is already present or not
    if (strcmp(str1, str2) == 0)
    {
        printf("Error! Already present. Please try again.\n");
        return 0;
    }
    else
    {
        return 1;
    }
}

// function to a editname
int editname(char *name, char *new_name)
{
    // check if new_name is a valid name
    int isvalid = 0, isunique = 0;
    // remove trailing newline char
    // new_name[strcspn(new_name, "\n")] = 0;
    if (strlen(new_name) == 0) // len of name > 0
    {
        printf("Name cannot be empty.\n");
    }
    else
    {
        isvalid = valid_name(new_name);
    }

    if (isvalid) // store new_name if valid
    {
        strcpy(name, new_name);
        return 1;
    }
    else
    {
        printf("Error! Invalid number. Please try again.\n");
    }
}

// function to edit num
int editnum(char *num, char *new_num, AddressBook *addressBook)
{
    // check if new_num is valid or not
    int isvalid = 0, isunique = 0;
    while (!isvalid)
    {
        // remove trailing newline char
        // new_num[strcspn(new_num, "\n")] = 0;

        isvalid = valid_num(new_num);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            isunique = unique(addressBook->contact_book[i].phone, new_num);
            if (isunique == 0)
            {
                break;
            }
        }

        if (isvalid && isunique) // store new_num if valid
        {
            strcpy(num, new_num);
            return 1;
        }
        else if (strlen(new_num) != 10)
        {
            printf("Error! Invalid number. Please enter a 10 digit num.\n");
        }
        else if (isvalid == 0)
        {
            printf("Error! Invalid number. Please try again.\n");
        }
    }
}

// function to edit mail
int editmail(char *email, char *new_email, AddressBook *addressBook)
{
    int isvalid = 0, isunique = 0;
    while (!isvalid)
    {
        // Remove trailing newline character if present
        // int len = strlen(new_email);
        // if (len > 0 && new_email[len - 1] == '\n')
        // {
        //     new_email[len - 1] = '\0';
        // }

        isvalid = valid_email(new_email);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            isunique = unique(addressBook->contact_book[i].email, new_email);
            if (isunique == 0)
            {
                break;
            }
        }

        if (isvalid && isunique)
        {
            strcpy(email, new_email); // store new_email if valid
            return 1;
        }
        else if (new_email == NULL || strlen(new_email) == 0 || isvalid == 0) // Empty or NULL string is invalid
        {
            printf("Error! Invalid email. Please try again.\n");
        }
    }
}