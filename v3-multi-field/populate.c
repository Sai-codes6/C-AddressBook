#include <string.h>
#include "contact.h"

// Dummy contact data (name, one phone, one email each)
static const struct {
    const char *name;
    const char *phone;
    const char *email;
} dummyContacts[] = {
    {"Prafulla",     "1234567890", "john@example.com"},
    {"Alice Smith",  "0987654321", "alice@example.com"},
    {"Bob Johnson",  "1112223333", "bob@company.com"},
    {"Carol White",  "4445556666", "carol@company.com"},
    {"David Brown",  "7778889999", "david@example.com"},
    {"Eve Davis",    "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis",    "8889990000", "ian@example.com"}
};

//func definition
void populateAddressBook(AddressBook *addressBook)
{
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts; ++i)
    {
        ensureCapacity(addressBook); // grow the array if it is full
        Contact *c = &addressBook->contact_book[addressBook->contactCount];

        strncpy(c->name, dummyContacts[i].name, NAME_LEN - 1);
        c->name[NAME_LEN - 1] = '\0';

        strncpy(c->phones[0], dummyContacts[i].phone, PHONE_LEN - 1);
        c->phones[0][PHONE_LEN - 1] = '\0';
        c->phoneCount = 1;

        strncpy(c->emails[0], dummyContacts[i].email, EMAIL_LEN - 1);
        c->emails[0][EMAIL_LEN - 1] = '\0';
        c->emailCount = 1;

        addressBook->contactCount++;
    }
}
