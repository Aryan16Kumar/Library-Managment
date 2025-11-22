#ifndef BOOK_H
#define BOOK_H

//structure to store book information 
typedef struct 
{
    int id;
    char title[100];
    char author[100];
    int year;
    char isbn[20];
    int totalCopies;
    int availableCopies;
} Book;

// Core Logic Functions (Return 0 for success, -1 for failure/not found)
void loadBooks();
void saveBooks();
int addBookLogic(int id, char *title, char *author, int year, char *isbn, int totalCopies);
int deleteBookLogic(int id);
int issueBookLogic(int id);
int returnBookLogic(int id);
char* getAllBooksJSON(); // Returns a dynamically allocated JSON string

// Console UI Functions
void addBook();
void viewBooks();
void issueBook();
void returnBook();
void deleteBook();

#endif