#include<stdio.h>
#include "book.h"
#include<stdlib.h>
#include<string.h>

Book books[100]; 
int totalBooks = 0; 

//load books from file
void loadBooks() {
    FILE *f = fopen("books.txt","r");
    if (f == NULL){
        return;
    }

    while (!feof(f)){
        Book b;
        if (fscanf(f, "%d|%[^|]|%[^|]|%d|%[^|]|%d|%d\n",
                    &b.id,
                    b.title,
                    b.author,
                    &b.year,
                    b.isbn,
                    &b.totalCopies,
                    &b.availableCopies) == 7)
        {
            books[totalBooks++] = b;
        }
    }
    fclose(f);
}

//save Book to File
void saveBooks() {
    FILE *f = fopen("book.txt", "w");
    Book b;
    for (int i = 0; i < totalBooks; i++) {
        fprintf(f, "%d|%s|%s|%d|%s|%d|%d\n",
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].year,
                books[i].isbn,
                books[i].totalCopies,
                books[i].availableCopies);
    }
    fclose(f);
}

// --- Core Logic Functions ---

int addBookLogic(int id, char *title, char *author, int year, char *isbn, int totalCopies) {
    if (totalBooks >= 100) return -1; // Full
    
    Book b;
    b.id = id;
    strcpy(b.title, title);
    strcpy(b.author, author);
    b.year = year;
    strcpy(b.isbn, isbn);
    b.totalCopies = totalCopies;
    b.availableCopies = totalCopies;

    books[totalBooks++] = b;
    saveBooks(); // Auto-save
    return 0;
}

int deleteBookLogic(int id) {
    for (int i = 0; i < totalBooks; i++) {
        if (books[i].id == id) {
            // Shift all books left
            for (int j = i; j < totalBooks - 1; j++) {
                books[j] = books[j+1];
            }
            totalBooks--;
            saveBooks();
            return 0;
        }
    }
    return -1; // Not found
}

int issueBookLogic(int id) {
    for (int i = 0; i < totalBooks; i++) {
        if (books[i].id == id) {
            if (books[i].availableCopies > 0) {
                books[i].availableCopies--;
                saveBooks();
                return 0;
            } else {
                return -2; // No copies
            }
        }
    }
    return -1; // Not found
}

int returnBookLogic(int id) {
    for (int i = 0; i < totalBooks; i++) {
        if (books[i].id == id) {
            if (books[i].availableCopies < books[i].totalCopies) {
                books[i].availableCopies++;
                saveBooks();
                return 0;
            } else {
                return -2; // Already full?
            }
        }
    }
    return -1; // Not found
}

char* getAllBooksJSON() {
    char *json = (char*)malloc(20000); 
    if (!json) return NULL;

    strcpy(json, "[");
    for (int i = 0; i < totalBooks; i++) {
        char buffer[512];
        sprintf(buffer, "{\"id\":%d, \"title\":\"%s\", \"author\":\"%s\", \"year\":%d, \"isbn\":\"%s\", \"available\":%d, \"total\":%d}",
            books[i].id, books[i].title, books[i].author, books[i].year, books[i].isbn, books[i].availableCopies, books[i].totalCopies);
        
        strcat(json, buffer);
        if (i < totalBooks - 1) {
            strcat(json, ",");
        }
    }
    strcat(json, "]");
    return json;
}

// --- Console UI Wrappers ---

void addBook() {
    int id, year, totalCopies;
    char title[100], author[100], isbn[100];

    printf("\nEnter Book ID: ");
    scanf("%d", &id);

    printf("Enter Title: ");
    getchar();
    fgets(title, 100, stdin);
    title[strcspn(title, "\n")] = 0;

    printf("Enter Author: ");
    fgets(author, 100, stdin);
    author[strcspn(author, "\n")] = 0;

    printf("Enter Year: ");
    scanf("%d", &year);

    printf("Enter ISBN: ");
    scanf("%s", isbn);

    printf("Enter Total Copies: ");
    scanf("%d", &totalCopies);

    addBookLogic(id, title, author, year, isbn, totalCopies);
    printf("\nBook added Successfully!\n");
}

void viewBooks() {
    printf("\n==== All Books ====\n");

    for (int i = 0; i < totalBooks; i++){
        Book b = books[i];

        printf("\nID: %d\n", b.id);
        printf("Title: %s\n", b.title);
        printf("Author: %s\n", b.author);
        printf("Year: %d\n", b.year);
        printf("ISBN: %s\n", b.isbn);
        printf("Available Copies: %d\n", b.availableCopies);
    }
    if (totalBooks == 0){
        printf("\nNo books available!\n");
    }
}

void issueBook() {
    int id;
    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    int res = issueBookLogic(id);
    if (res == 0) printf("\nBook issued successfully!\n");
    else if (res == -2) printf("\nNo copies available!\n");
    else printf("\nBook not found\n");
}

void returnBook() {
    int id;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    int res = returnBookLogic(id);
    if (res == 0) printf("\nBook returned successfully!\n");
    else printf("\nBook not found or error!\n");
}

void deleteBook() {
    int id;
    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);

    int res = deleteBookLogic(id);
    if (res == 0) printf("\nBook deleted successfully!\n");
    else printf("\nBook not found!\n");
}