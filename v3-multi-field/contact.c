//library inclusion
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "populate.h"

// file-local helpers
static void printContact(const Contact *c);
static int  findOneIndex(AddressBook *addressBook);

// ----------------------------------------------------------------------------
// Input helpers (line-based, portable: no scanf leftovers, no __fpurge)
// ----------------------------------------------------------------------------

// Read one line from stdin and strip the trailing newline.
void readLine(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

// Read a menu line and turn it into an int (non-numeric input becomes 0).
int readMenuChoice(void)
{
    char line[LINE_LEN];
    readLine(line, sizeof(line));
    return atoi(line);
}

// ----------------------------------------------------------------------------
// Dynamic storage
// ----------------------------------------------------------------------------

// Grow the contact array (double it) when it is full.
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

// ----------------------------------------------------------------------------
// Validation + uniqueness
// ----------------------------------------------------------------------------

int valid_name(const char *str)
{
    if (str[0] == '\0')
        return 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)str[i]) && !isspace((unsigned char)str[i]))
            return 0;
    }
    return 1;
}

int valid_phone(const char *str)
{
    if (strlen(str) != 10)
        return 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)str[i]))
            return 0;
    }
    return 1;
}

// Valid if there is an '@', then a '.' after it with a character between them
// and at least one character after the dot, and no whitespace anywhere.
int valid_email(const char *str)
{
    const char *at = strchr(str, '@');
    if (at == NULL || at == str)
        return 0;

    const char *dot = strchr(at + 1, '.');
    if (dot == NULL || dot == at + 1 || *(dot + 1) == '\0')
        return 0;

    for (const char *p = str; *p != '\0'; p++)
    {
        if (isspace((unsigned char)*p))
            return 0;
    }
    return 1;
}

// Is this phone already stored against any contact?
int phoneExists(AddressBook *addressBook, const char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        for (int p = 0; p < addressBook->contact_book[i].phoneCount; p++)
        {
            if (strcmp(addressBook->contact_book[i].phones[p], phone) == 0)
                return 1;
        }
    }
    return 0;
}

// Is this email already stored against any contact?
int emailExists(AddressBook *addressBook, const char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        for (int e = 0; e < addressBook->contact_book[i].emailCount; e++)
        {
            if (strcmp(addressBook->contact_book[i].emails[e], email) == 0)
                return 1;
        }
    }
    return 0;
}

// ----------------------------------------------------------------------------
// Display
// ----------------------------------------------------------------------------

static void printContact(const Contact *c)
{
    printf("  Name   : %s\n", c->name);
    printf("  Phones :");
    for (int i = 0; i < c->phoneCount; i++)
        printf(" %s", c->phones[i]);
    printf("\n  Emails :");
    for (int i = 0; i < c->emailCount; i++)
        printf(" %s", c->emails[i]);
    printf("\n");
}

void listContacts(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("The address book is empty.\n");
        return;
    }
    printf("-------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printContact(&addressBook->contact_book[i]);
        printf("-------------------------------------------------\n");
    }
}

// ----------------------------------------------------------------------------
// File I/O  (format:  name;phone1,phone2;email1,email2 )
// ----------------------------------------------------------------------------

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

    FILE *fp = fopen("contacts.csv", "r");
    if (fp == NULL)
    {
        printf("No saved data found; starting with an empty book.\n");
        return;
    }

    char line[LINE_LEN];
    if (fgets(line, sizeof(line), fp) == NULL) // first line: the count
    {
        fclose(fp);
        return;
    }
    int count = atoi(line);

    for (int i = 0; i < count && fgets(line, sizeof(line), fp) != NULL; i++)
    {
        line[strcspn(line, "\n")] = '\0';
        ensureCapacity(addressBook);
        Contact *c = &addressBook->contact_book[addressBook->contactCount];
        c->phoneCount = 0;
        c->emailCount = 0;

        // split the line into the three ';'-separated groups
        char *namePart  = strtok(line, ";");
        char *phonePart = strtok(NULL, ";");
        char *emailPart = strtok(NULL, ";");

        if (namePart != NULL)
        {
            strncpy(c->name, namePart, NAME_LEN - 1);
            c->name[NAME_LEN - 1] = '\0';
        }
        else
        {
            c->name[0] = '\0';
        }

        if (phonePart != NULL)
        {
            char *tok = strtok(phonePart, ",");
            while (tok != NULL && c->phoneCount < MAX_PHONES)
            {
                strncpy(c->phones[c->phoneCount], tok, PHONE_LEN - 1);
                c->phones[c->phoneCount][PHONE_LEN - 1] = '\0';
                c->phoneCount++;
                tok = strtok(NULL, ",");
            }
        }

        if (emailPart != NULL)
        {
            char *tok = strtok(emailPart, ",");
            while (tok != NULL && c->emailCount < MAX_EMAILS)
            {
                strncpy(c->emails[c->emailCount], tok, EMAIL_LEN - 1);
                c->emails[c->emailCount][EMAIL_LEN - 1] = '\0';
                c->emailCount++;
                tok = strtok(NULL, ",");
            }
        }

        addressBook->contactCount++;
    }
    fclose(fp);
}

void saveAndExit(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.csv", "w");
    if (fp == NULL)
    {
        printf("Error opening file for writing.\n");
    }
    else
    {
        fprintf(fp, "%d\n", addressBook->contactCount);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            Contact *c = &addressBook->contact_book[i];
            fprintf(fp, "%s;", c->name);
            for (int p = 0; p < c->phoneCount; p++)
                fprintf(fp, "%s%s", c->phones[p], (p < c->phoneCount - 1) ? "," : "");
            fprintf(fp, ";");
            for (int e = 0; e < c->emailCount; e++)
                fprintf(fp, "%s%s", c->emails[e], (e < c->emailCount - 1) ? "," : "");
            fprintf(fp, "\n");
        }
        fclose(fp);
    }

    free(addressBook->contact_book); // release the dynamic array
    addressBook->contact_book = NULL;
    printf("Saved. Goodbye.\n");
    exit(EXIT_SUCCESS);
}

// ----------------------------------------------------------------------------
// Create
// ----------------------------------------------------------------------------

void createContact(AddressBook *addressBook)
{
    ensureCapacity(addressBook);
    Contact *c = &addressBook->contact_book[addressBook->contactCount];
    c->phoneCount = 0;
    c->emailCount = 0;

    char buf[LINE_LEN];

    // name
    while (1)
    {
        printf("Enter name: ");
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0')
        {
            printf("Name cannot be empty.\n");
            continue;
        }
        if (!valid_name(buf))
        {
            printf("Invalid name (letters and spaces only).\n");
            continue;
        }
        strncpy(c->name, buf, NAME_LEN - 1);
        c->name[NAME_LEN - 1] = '\0';
        break;
    }

    // phones: at least one, up to MAX_PHONES
    printf("Enter phone numbers (10 digits each). Leave blank to stop.\n");
    while (c->phoneCount < MAX_PHONES)
    {
        printf("  Phone %d: ", c->phoneCount + 1);
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0')
        {
            if (c->phoneCount == 0)
            {
                printf("  Please add at least one phone number.\n");
                continue;
            }
            break;
        }
        if (!valid_phone(buf))
        {
            printf("  Invalid: enter exactly 10 digits.\n");
            continue;
        }
        if (phoneExists(addressBook, buf))
        {
            printf("  That number is already in use.\n");
            continue;
        }
        strncpy(c->phones[c->phoneCount], buf, PHONE_LEN - 1);
        c->phones[c->phoneCount][PHONE_LEN - 1] = '\0';
        c->phoneCount++;
    }

    // emails: at least one, up to MAX_EMAILS
    printf("Enter email ids. Leave blank to stop.\n");
    while (c->emailCount < MAX_EMAILS)
    {
        printf("  Email %d: ", c->emailCount + 1);
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0')
        {
            if (c->emailCount == 0)
            {
                printf("  Please add at least one email.\n");
                continue;
            }
            break;
        }
        if (!valid_email(buf))
        {
            printf("  Invalid email. Please try again.\n");
            continue;
        }
        if (emailExists(addressBook, buf))
        {
            printf("  That email is already in use.\n");
            continue;
        }
        strncpy(c->emails[c->emailCount], buf, EMAIL_LEN - 1);
        c->emails[c->emailCount][EMAIL_LEN - 1] = '\0';
        c->emailCount++;
    }

    addressBook->contactCount++;
    printf("Contact added.\n");
}

// ----------------------------------------------------------------------------
// Find (shared by edit + delete): returns an index or -1
// ----------------------------------------------------------------------------

static int findOneIndex(AddressBook *addressBook)
{
    printf("Find by:\n  1. Name\n  2. Phone\n  3. Email\nEnter choice: ");
    int ch = readMenuChoice();

    char buf[LINE_LEN];
    printf("Enter value: ");
    readLine(buf, sizeof(buf));

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        Contact *c = &addressBook->contact_book[i];
        if (ch == 1 && strcmp(c->name, buf) == 0)
            return i;
        if (ch == 2)
        {
            for (int p = 0; p < c->phoneCount; p++)
                if (strcmp(c->phones[p], buf) == 0)
                    return i;
        }
        if (ch == 3)
        {
            for (int e = 0; e < c->emailCount; e++)
                if (strcmp(c->emails[e], buf) == 0)
                    return i;
        }
    }
    return -1;
}

// ----------------------------------------------------------------------------
// Search (prints every match)
// ----------------------------------------------------------------------------

void searchContact(AddressBook *addressBook)
{
    printf("Search by:\n  1. Name\n  2. Phone\n  3. Email\nEnter choice: ");
    int ch = readMenuChoice();

    char buf[LINE_LEN];
    printf("Enter value: ");
    readLine(buf, sizeof(buf));

    int found = 0;
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        Contact *c = &addressBook->contact_book[i];
        int match = 0;
        if (ch == 1 && strcmp(c->name, buf) == 0)
            match = 1;
        if (ch == 2)
            for (int p = 0; p < c->phoneCount; p++)
                if (strcmp(c->phones[p], buf) == 0)
                    match = 1;
        if (ch == 3)
            for (int e = 0; e < c->emailCount; e++)
                if (strcmp(c->emails[e], buf) == 0)
                    match = 1;
        if (match)
        {
            printContact(c);
            found++;
        }
    }
    if (!found)
        printf("No matching contact found.\n");
}

// ----------------------------------------------------------------------------
// Edit
// ----------------------------------------------------------------------------

void editContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to edit.\n");
        return;
    }

    int idx = findOneIndex(addressBook);
    if (idx < 0)
    {
        printf("Contact not found.\n");
        return;
    }

    Contact *c = &addressBook->contact_book[idx];
    printf("Editing:\n");
    printContact(c);

    printf("1. Edit name\n2. Add phone\n3. Remove phone\n4. Add email\n5. Remove email\n");
    printf("Enter option: ");
    int opt = readMenuChoice();

    char buf[LINE_LEN];
    switch (opt)
    {
    case 1:
        while (1)
        {
            printf("New name: ");
            readLine(buf, sizeof(buf));
            if (buf[0] == '\0' || !valid_name(buf))
            {
                printf("Invalid name. Please try again.\n");
                continue;
            }
            strncpy(c->name, buf, NAME_LEN - 1);
            c->name[NAME_LEN - 1] = '\0';
            break;
        }
        printf("Name updated.\n");
        break;

    case 2:
        if (c->phoneCount >= MAX_PHONES)
        {
            printf("This contact already has the maximum number of phones.\n");
            break;
        }
        while (1)
        {
            printf("New phone (10 digits): ");
            readLine(buf, sizeof(buf));
            if (!valid_phone(buf))
            {
                printf("Invalid: enter exactly 10 digits.\n");
                continue;
            }
            if (phoneExists(addressBook, buf))
            {
                printf("That number is already in use.\n");
                continue;
            }
            strncpy(c->phones[c->phoneCount], buf, PHONE_LEN - 1);
            c->phones[c->phoneCount][PHONE_LEN - 1] = '\0';
            c->phoneCount++;
            break;
        }
        printf("Phone added.\n");
        break;

    case 3:
        if (c->phoneCount <= 1)
        {
            printf("A contact must keep at least one phone number.\n");
            break;
        }
        for (int i = 0; i < c->phoneCount; i++)
            printf("  %d. %s\n", i + 1, c->phones[i]);
        printf("Remove which? ");
        int pr = readMenuChoice();
        if (pr >= 1 && pr <= c->phoneCount)
        {
            for (int j = pr - 1; j < c->phoneCount - 1; j++)
                strcpy(c->phones[j], c->phones[j + 1]);
            c->phoneCount--;
            printf("Phone removed.\n");
        }
        else
        {
            printf("Invalid selection.\n");
        }
        break;

    case 4:
        if (c->emailCount >= MAX_EMAILS)
        {
            printf("This contact already has the maximum number of emails.\n");
            break;
        }
        while (1)
        {
            printf("New email: ");
            readLine(buf, sizeof(buf));
            if (!valid_email(buf))
            {
                printf("Invalid email. Please try again.\n");
                continue;
            }
            if (emailExists(addressBook, buf))
            {
                printf("That email is already in use.\n");
                continue;
            }
            strncpy(c->emails[c->emailCount], buf, EMAIL_LEN - 1);
            c->emails[c->emailCount][EMAIL_LEN - 1] = '\0';
            c->emailCount++;
            break;
        }
        printf("Email added.\n");
        break;

    case 5:
        if (c->emailCount <= 1)
        {
            printf("A contact must keep at least one email.\n");
            break;
        }
        for (int i = 0; i < c->emailCount; i++)
            printf("  %d. %s\n", i + 1, c->emails[i]);
        printf("Remove which? ");
        int er = readMenuChoice();
        if (er >= 1 && er <= c->emailCount)
        {
            for (int j = er - 1; j < c->emailCount - 1; j++)
                strcpy(c->emails[j], c->emails[j + 1]);
            c->emailCount--;
            printf("Email removed.\n");
        }
        else
        {
            printf("Invalid selection.\n");
        }
        break;

    default:
        printf("Invalid option.\n");
        break;
    }
}

// ----------------------------------------------------------------------------
// Delete
// ----------------------------------------------------------------------------

void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printf("No contacts to delete.\n");
        return;
    }

    int idx = findOneIndex(addressBook);
    if (idx < 0)
    {
        printf("Contact not found.\n");
        return;
    }

    // shift every later contact one slot back to close the gap
    for (int j = idx; j < addressBook->contactCount - 1; j++)
        addressBook->contact_book[j] = addressBook->contact_book[j + 1];

    addressBook->contactCount--;
    printf("Contact deleted.\n");
}
