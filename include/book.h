#ifndef BOOK_H
#define BOOK_H

typedef struct {
    int id;
    char name[50];
    char author[50];
    int isIssued;
} Book;

void addBook();
void viewBooks();
void searchBook();
void issueBook();
void returnBook();

#endif