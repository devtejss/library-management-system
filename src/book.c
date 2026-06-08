#include <stdio.h>
#include <string.h>
#include "../include/book.h"

#define FILE_NAME "data/books.dat"

void addBook() {
    FILE *fp = fopen(FILE_NAME, "ab");
    Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    printf("Enter Book Name: ");
    scanf(" %[^\n]", b.name);
    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    b.isIssued = 0;

    fwrite(&b, sizeof(Book), 1, fp);
    fclose(fp);

    printf("Book Added Successfully!\n");
}

void viewBooks() {
    FILE *fp = fopen(FILE_NAME, "rb");
    Book b;

    while (fread(&b, sizeof(Book), 1, fp)) {
        printf("\nID: %d\nName: %s\nAuthor: %s\nStatus: %s\n",
               b.id, b.name, b.author,
               b.isIssued ? "Issued" : "Available");
    }

    fclose(fp);
}

void searchBook() {
    FILE *fp = fopen(FILE_NAME, "rb");
    Book b;
    int id, found = 0;

    printf("Enter Book ID: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id == id) {
            printf("Found: %s by %s\n", b.name, b.author);
            found = 1;
        }
    }

    if (!found) printf("Book Not Found\n");

    fclose(fp);
}

void issueBook() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    Book b;
    int id;

    printf("Enter Book ID to Issue: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id == id) {
            if (b.isIssued) {
                printf("Already Issued!\n");
            } else {
                b.isIssued = 1;
                fseek(fp, -sizeof(Book), SEEK_CUR);
                fwrite(&b, sizeof(Book), 1, fp);
                printf("Book Issued!\n");
            }
            fclose(fp);
            return;
        }
    }

    printf("Book Not Found\n");
    fclose(fp);
}

void returnBook() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    Book b;
    int id;

    printf("Enter Book ID to Return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id == id) {
            if (!b.isIssued) {
                printf("Book already available!\n");
            } else {
                b.isIssued = 0;
                fseek(fp, -sizeof(Book), SEEK_CUR);
                fwrite(&b, sizeof(Book), 1, fp);
                printf("Book Returned!\n");
            }
            fclose(fp);
            return;
        }
    }

    printf("Book Not Found\n");
    fclose(fp);
}