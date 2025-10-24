#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ====== Data Structures ======

typedef struct Book {
    int id;
    char title[50];
    char author[50];
    int isIssued; // 0 = available, 1 = issued
    struct Book* next;
} Book;

typedef struct Request {
    int bookId;
    char user[50];
    struct Request* next;
} Request;

typedef struct ReturnedBook {
    int bookId;
    struct ReturnedBook* next;
} ReturnedBook;

// ====== Global Pointers ======

Book* head = NULL;           // linked list of books
Request* front = NULL;       // queue front
Request* rear = NULL;        // queue rear
ReturnedBook* top = NULL;    // stack top

// ====== Functions ======

void addBook(int id, char title[], char author[]) {
    Book* newBook = (Book*)malloc(sizeof(Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->isIssued = 0;
    newBook->next = head;
    head = newBook;
    printf("Book added: %s\n", title);
}

void displayBooks() {
    Book* temp = head;
    if (!temp) { printf("No books.\n"); return; }
    printf("\nBooks in Library:\n");
    while (temp) {
        printf("ID:%d | Title:%s | Author:%s | %s\n",
               temp->id, temp->title, temp->author,
               temp->isIssued ? "Issued" : "Available");
        temp = temp->next;
    }
}

void requestBook(int bookId, char user[]) {
    Request* newReq = (Request*)malloc(sizeof(Request));
    newReq->bookId = bookId;
    strcpy(newReq->user, user);
    newReq->next = NULL;
    if (!rear) front = rear = newReq;
    else { rear->next = newReq; rear = newReq; }
    printf("Borrow request added for Book ID %d by %s\n", bookId, user);
}

void issueBook() {
    if (!front) { printf("No pending requests.\n"); return; }
    int id = front->bookId;
    Request* tempReq = front;
    front = front->next;
    if (!front) rear = NULL;

    Book* temp = head;
    while (temp && temp->id != id) temp = temp->next;

    if (temp && !temp->isIssued) {
        temp->isIssued = 1;
        printf("Book '%s' issued.\n", temp->title);
    } else printf("Book unavailable.\n");
    free(tempReq);
}

void returnBook(int id) {
    Book* temp = head;
    while (temp && temp->id != id) temp = temp->next;

    if (temp && temp->isIssued) {
        temp->isIssued = 0;
        ReturnedBook* newReturn = (ReturnedBook*)malloc(sizeof(ReturnedBook));
        newReturn->bookId = id;
        newReturn->next = top;
        top = newReturn;
        printf("Book '%s' returned.\n", temp->title);
    } else printf("Invalid ID or not issued.\n");
}

void viewReturnedBooks() {
    ReturnedBook* temp = top;
    if (!temp) { printf("No returned books.\n"); return; }
    printf("\nRecently Returned Books:\n");
    while (temp) {
        printf("Book ID: %d\n", temp->bookId);
        temp = temp->next;
    }
}

// ====== Main Program ======

int main() {
    int choice, id;
    char title[50], author[50], user[50];

    do {
        printf("\n--- Library Management ---\n");
        printf("1.Add Book  2.Display  3.Request  4.Issue  5.Return  6.View Returned  0.Exit\n");
        printf("Choice: "); scanf("%d", &choice); getchar();

        switch(choice){
            case 1:
                printf("Book ID: "); scanf("%d", &id); getchar();
                printf("Title: "); fgets(title, 50, stdin); title[strcspn(title,"\n")]=0;
                printf("Author: "); fgets(author, 50, stdin); author[strcspn(author,"\n")]=0;
                addBook(id, title, author);
                break;
            case 2: displayBooks(); break;
            case 3:
                printf("Book ID to request: "); scanf("%d", &id); getchar();
                printf("User: "); fgets(user,50,stdin); user[strcspn(user,"\n")]=0;
                requestBook(id,user); break;
            case 4: issueBook(); break;
            case 5:
                printf("Book ID to return: "); scanf("%d",&id);
                returnBook(id); break;
            case 6: viewReturnedBooks(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while(choice != 0);

    return 0;
}

