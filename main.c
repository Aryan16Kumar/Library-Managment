#include<stdio.h>
#include<stdlib.h>
#include "book.h"

int main() {
    int choice;

    loadBooks();

    while (1){
        printf("\n==== Library Managment System ====\n");
        printf("1. Add Book\n");
        printf("2. View all Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Delete Book\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);    
        
        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            viewBooks();
            break;
        case 3:
            issueBook();
            break;
        case 4:
            returnBook();
            break;
        case 5:
            deleteBook();
            break;
        case 6:
            saveBook();
            printf("\nAll data saved. Exiting...\n");
            exit(0);

        default:
            printf("\nInvalid choice! Please try again.\n");
        
        }
    
    }

    return 0;

    
}