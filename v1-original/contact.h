//lib inclusion
#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100
#define SUCCESS 1
#define FAILURE 0

//structure dec
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contact_book[MAX_CONTACTS];
    int contactCount;
} AddressBook;

//function declarations
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveAndExit(AddressBook *addressBook);

int valid_name(char *);
int valid_num(char *);
int valid_email(char *);
int unique(char *, char *);

int editname(char *, char *);
int editnum(char *, char *, AddressBook *addressBook);
int editmail(char *, char *, AddressBook *addressBook);

#endif
