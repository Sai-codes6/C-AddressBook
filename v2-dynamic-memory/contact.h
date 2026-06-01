//lib inclusion
#ifndef CONTACT_H
#define CONTACT_H

#define INITIAL_CAPACITY 8   // starting slots; the book grows with realloc
#define SUCCESS 1
#define FAILURE 0

//structure dec
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact *contact_book;   // heap-allocated array, grows on demand
    int contactCount;        // number of contacts currently stored
    int capacity;            // slots currently allocated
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

void ensureCapacity(AddressBook *addressBook);  // grow storage when full
void clearInputBuffer(void);                    // portable input flush

#endif
