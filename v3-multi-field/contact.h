//lib inclusion guard
#ifndef CONTACT_H
#define CONTACT_H

#define INITIAL_CAPACITY 8     // starting slots; the book grows with realloc
#define MAX_PHONES 5           // max phone numbers per contact
#define MAX_EMAILS 5           // max emails per contact
#define NAME_LEN  50
#define PHONE_LEN 20
#define EMAIL_LEN 50
#define LINE_LEN  512          // buffer size for a line of input / file
#define SUCCESS 1
#define FAILURE 0

// A single contact: one name, but now several phones and several emails.
typedef struct {
    char name[NAME_LEN];
    char phones[MAX_PHONES][PHONE_LEN];
    int  phoneCount;
    char emails[MAX_EMAILS][EMAIL_LEN];
    int  emailCount;
} Contact;

// The whole book: a heap array of contacts that grows on demand.
typedef struct {
    Contact *contact_book;
    int contactCount;
    int capacity;
} AddressBook;

// menu operations
void initialize(AddressBook *addressBook);
void saveAndExit(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);

// memory + input helpers
void ensureCapacity(AddressBook *addressBook);
void readLine(char *buffer, int size);
int  readMenuChoice(void);

// validation + uniqueness
int valid_name(const char *str);
int valid_phone(const char *str);
int valid_email(const char *str);
int phoneExists(AddressBook *addressBook, const char *phone);
int emailExists(AddressBook *addressBook, const char *email);

#endif
