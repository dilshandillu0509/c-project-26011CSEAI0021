#include <stdio.h>

// 1. Store up to 100 contacts
struct Address {
    char street[100], city[100], pin[100];
};

struct Contact {
    char name[100], phone[100], email[100];
    struct Address address;
};

struct Contact contacts[100];
int n = 0;

// 2. Read and write the address book
int load(void) {
    FILE *fp = fopen("address_book.txt", "a+");
    if (fp == NULL) return 0;
    rewind(fp);
    char title[100];
    fgets(title, 100, fp);  // Skip the heading
    int num, result;
    while ((result = fscanf(fp, " Contact %9d", &num)) == 1) {
        if (n == 100 || num != n + 1) break;
        struct Contact c;
        if (fscanf(fp, " Name : %99[^\n] Phone : %99[^\n] Email : %99[^\n]",
                   c.name, c.phone, c.email) != 3) break;
        if (fscanf(fp, " Street : %99[^\n] City : %99[^\n] PIN : %99[^\n]",
                   c.address.street, c.address.city, c.address.pin) != 3) break;
        contacts[n] = c;
        n++;
    }
    int ok = result < 0 && !ferror(fp);
    fclose(fp);
    return ok;
}

void display(FILE *fp) {
    fprintf(fp, "========== ADDRESS BOOK ==========\n");
    for (int i = 0; i < n; i++) {
        struct Contact c = contacts[i];
        fprintf(fp, "\nContact %d\n", i + 1);
        fprintf(fp, "Name   : %s\nPhone  : %s\nEmail  : %s\n", c.name, c.phone, c.email);
        fprintf(fp, "Street : %s\nCity   : %s\nPIN    : %s\n",
                c.address.street, c.address.city, c.address.pin);
    }
}

int ask(char label[], char value[]) {
    printf("%s: ", label);
    if (scanf(" %99[^\n]", value) != 1) return 0;
    if (getchar() == '\n') return 1;
    printf("Limit is 99 characters. Entry cancelled.\n");
    return 0;
}

// 3. Add, view, update or delete a contact
int main(void) {
    if (!load()) {
        printf("Cannot read address_book.txt.\n");
        return 1;
    }
    while (1) {
        int choice, i = n;  // Add uses the next free position
        printf("\n1. Add\n2. View\n3. Update\n4. Delete\n5. Exit\nChoice: ");
        if (scanf("%9d", &choice) != 1 || choice == 5) break;
        if (choice < 1 || choice > 4) {
            printf("Choose 1 to 5.\n");
            continue;
        }
        if (choice != 1 && n == 0) {
            printf("No contacts yet.\n");
            continue;
        }
        if (choice != 1) display(stdout);
        if (choice == 2) continue;
        if (choice == 3 || choice == 4) {
            printf("Contact number: ");
            if (scanf("%9d", &i) != 1) break;
            i--;  // Contact 1 is at index 0
            if (i < 0 || i >= n) {
                printf("Invalid contact number.\n");
                continue;
            }
        }
        if (choice == 4) {
            int confirm;
            printf("Delete %s? Enter 1 for yes or 2 for no: ", contacts[i].name);
            if (scanf("%9d", &confirm) != 1 || confirm != 1) continue;
            for (int j = i; j < n - 1; j++)
                contacts[j] = contacts[j + 1];
            n--;
        } else {
            if (i == 100) {
                printf("Address book is full.\n");
                continue;
            }
            struct Contact c;
            if (ask("Name", c.name) != 1 || ask("Phone", c.phone) != 1 ||
                ask("Email", c.email) != 1 || ask("Street", c.address.street) != 1 ||
                ask("City", c.address.city) != 1 || ask("PIN", c.address.pin) != 1) break;
            contacts[i] = c;
            if (choice == 1) n++;
        }
        FILE *fp = fopen("address_book.txt", "w");
        if (fp == NULL) return 1;
        display(fp);
        int error = ferror(fp);
        if (fclose(fp) != 0 || error) return 1;
        printf("Contacts saved.\n");
    }
    return 0;
}
