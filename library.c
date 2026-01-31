#include <stdio.h>
#include <string.h>

#define MAX 100


//    STRUCTURE DEFINITION

struct Book {
    int id;
    char title[50];
    char author[50];
    char status[15];   // Available or Borrowed
};


//    GLOBAL VARIABLES

struct Book books[MAX];
int count = 0;


//    FUNCTION DECLARATIONS
 
void loadFromFile();
void saveToFile();
void displayMenu();
void addBook();
void borrowBook();
void returnBook();


//    MAIN FUNCTION
   
int main() {
    int choice;

    loadFromFile();   // Load data when program starts

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                borrowBook();
                break;
            case 3:
                returnBook();
                break;
            case 4:
                saveToFile();
                printf("\nProgram exited successfully.\n");
                break;
            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

//    DISPLAY MENU
  
void displayMenu() {
    printf("\n==============================\n");
    printf(" LIBRARY MANAGEMENT SYSTEM\n");
    printf("==============================\n");
    printf("1. Add Book\n");
    printf("2. Borrow Book\n");
    printf("3. Return Book\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}


//    LOAD DATA FROM FILE

void loadFromFile() {
    FILE *fp = fopen("library.txt", "r");

    if (fp == NULL) {
        // File does not exist yet
        return;
    }

    while (fscanf(fp, "%d %s %s %s",
           &books[count].id,
           books[count].title,
           books[count].author,
           books[count].status) != EOF) {
        count++;
    }

    fclose(fp);
}


//    SAVE DATA TO FILE
  
void saveToFile() {
    FILE *fp = fopen("library.txt", "w");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %s\n",
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].status);
    }

    fclose(fp);
}


//    ADD BOOK

void addBook() {
    if (count >= MAX) {
        printf("\nLibrary is full!\n");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &books[count].id);

    printf("Enter Book Title (use _ instead of space): ");
    scanf("%s", books[count].title);

    printf("Enter Author Name (use _ instead of space): ");
    scanf("%s", books[count].author);

    strcpy(books[count].status, "Available");

    count++;
    saveToFile();

    printf("\nBook added successfully!\n");
}

//    BORROW BOOK

void borrowBook() {
    int id, found = 0;

    printf("\nEnter Book ID to borrow: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            found = 1;
            if (strcmp(books[i].status, "Available") == 0) {
                strcpy(books[i].status, "Borrowed");
                printf("\nBook borrowed successfully!\n");
            } else {
                printf("\nBook is already borrowed!\n");
            }
            break;
        }
    }

    if (!found) {
        printf("\nBook not found!\n");
    }

    saveToFile();
}

//    RETURN BOOK
  
void returnBook() {
    int id, found = 0;

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            found = 1;
            if (strcmp(books[i].status, "Borrowed") == 0) {
                strcpy(books[i].status, "Available");
                printf("\nBook returned successfully!\n");
            } else {
                printf("\nThis book was not borrowed!\n");
            }
            break;
        }
    }

    if (!found) {
        printf("\nBook not found!\n");
    }

    saveToFile();
}