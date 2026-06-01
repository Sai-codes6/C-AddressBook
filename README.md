# 📇 Console Address Book (C)

![Language](https://img.shields.io/badge/Language-C-00599C?logo=c&logoColor=white)
![Build](https://img.shields.io/badge/Build-gcc-4EAA25?logo=gnu&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A menu-driven Address Book I wrote in C. It manages contacts (name, phone, email) from the
terminal, validates every entry, keeps phone numbers and emails unique, and saves the book
to a file so the data is still there next time.

I kept this repository as **three versions** so the progress is visible — from the first
working build to a cleaner, more capable one. Each version lives in its own folder and
compiles and runs on its own.

## 🗂 Versions

| Folder | What it is | Key changes |
|--------|------------|-------------|
| [`v1-original/`](v1-original/) | The first working version | Fixed-size array (`MAX_CONTACTS` = 100), single phone + single email per contact, input cleared with glibc's `__fpurge` (Linux-only) |
| [`v2-dynamic-memory/`](v2-dynamic-memory/) | Dynamic + portable | Heap array that grows with `malloc`/`realloc` (no fixed cap), portable line-flush so it builds on any OS |
| [`v3-multi-field/`](v3-multi-field/) | Multi-field + cleaned up | **Multiple phone numbers and emails per contact**, line-based (`fgets`) input, a new save format, and a warning-free `-Wall -Wextra` build |

Reading them in order shows how the data model and code quality improved while the feature
set stayed familiar.

## ✨ Features (all versions)

- Full CRUD — create, search, edit, delete, and list contacts.
- Search and edit by name, phone number, or email.
- Input validation — alphabetic names, 10-digit phones, sensibly-formatted emails.
- Duplicate detection — phone numbers and emails stay unique across the book.
- File persistence — the whole book is written to and read back from `contacts.csv`.

`v3` adds storing **several** phones and emails on a single contact.

## 🔧 Build & Run

Pick a version's folder and compile its three source files with `gcc`:

```bash
cd v3-multi-field
gcc main.c contact.c populate.c -o addressbook
./addressbook
```

> `v2` and `v3` use only standard C, so they build on Linux, macOS, and Windows.
> `v1` uses `__fpurge` from glibc and is intended for Linux.

## 🧾 Data Format

- **v1 / v2** (single phone + email):
  ```
  <count>
  Name,Phone,Email
  ```
- **v3** (multiple phones + emails, grouped by `;`, listed by `,`):
  ```
  <count>
  Name;phone1,phone2;email1,email2
  ```

## 🛠 Skills Demonstrated

C programming, structures, pointers, string handling, input validation, dynamic memory
management (`malloc`/`realloc`/`free`), and file I/O — plus refactoring a working program
into a cleaner, more capable design.

## 📝 License

Released under the [MIT License](LICENSE).
