# Contacts Export to Address Book File

This C program manages up to 100 contacts. Each contact has a name, phone number, email and a nested address with a street, city and PIN. The program stores contacts in an array of structures. It uses `fprintf()` to write the list to `address_book.txt` after each change and loads it again on startup.

## Compile and run

Install GCC and open a terminal in the folder containing `contacts.c`.

### Windows PowerShell

```powershell
gcc -std=c11 -Wall -Wextra -pedantic contacts.c -o contacts.exe
.\contacts.exe
```

### Linux or macOS

```sh
gcc -std=c11 -Wall -Wextra -pedantic contacts.c -o contacts
./contacts
```

## Using the menu

| Choice | Action |
| --- | --- |
| 1 | Add a contact by entering all six details. |
| 2 | View the address book. |
| 3 | Select a contact number and enter all six updated details. |
| 4 | Select a contact number and enter 1 to confirm deletion or 2 to cancel. |
| 5 | Exit the program. |

Run the program in the same folder each time to reopen the same address book. Use a folder where you can write files. The program rewrites `address_book.txt` after each change, so keep a backup before trying it with an existing file.

## Sample input

Start with an empty address book. Enter each line below and press Enter. This adds one contact, displays the list and exits.

```text
1
Rahul Kumar
9876543210
rahul@example.com
MG Road
Hyderabad
500001
2
5
```

## Sample output

The program prints `Contacts saved.` after adding the contact. Option 2 displays the same text that is saved in `address_book.txt`.

```text
========== ADDRESS BOOK ==========

Contact 1
Name   : Rahul Kumar
Phone  : 9876543210
Email  : rahul@example.com
Street : MG Road
City   : Hyderabad
PIN    : 500001
```
