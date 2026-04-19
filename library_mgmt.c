#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book {
    int isbn;
    char title[100];
    char author[100];
    float price;
    struct Book *left, *right;
} Book;

Book* createBook(int isbn, char *title, char *author, float price) {
    Book *newBook = (Book*)malloc(sizeof(Book));
    newBook->isbn = isbn;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->price = price;
    newBook->left = newBook->right = NULL;
    return newBook;
}

Book* insertBook(Book *root, int isbn, char *title, char *author, float price) {
    if (root == NULL) return createBook(isbn, title, author, price);
    if (isbn < root->isbn)
        root->left = insertBook(root->left, isbn, title, author, price);
    else if (isbn > root->isbn)
        root->right = insertBook(root->right, isbn, title, author, price);
    return root;
}

Book* findMin(Book *root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

Book* deleteBook(Book *root, int isbn) {
    if (root == NULL) return root;
    if (isbn < root->isbn)
        root->left = deleteBook(root->left, isbn);
    else if (isbn > root->isbn)
        root->right = deleteBook(root->right, isbn);
    else {
        if (root->left == NULL) {
            Book *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            Book *temp = root->left;
            free(root);
            return temp;
        }
        Book *temp = findMin(root->right);
        root->isbn = temp->isbn;
        strcpy(root->title, temp->title);
        strcpy(root->author, temp->author);
        root->price = temp->price;
        root->right = deleteBook(root->right, temp->isbn);
    }
    return root;
}

void printBooks(Book *root) {
    if (root == NULL) {
		return;
	}
    printBooks(root->left);
    printf("| %-10d | %-30s | %-30s | %-10.2f |\n", root->isbn, root->title, root->author, root->price);
    printBooks(root->right);
}

void filterBooks(Book *root, char *authorFilter) {
    if (root == NULL) return;
    filterBooks(root->left, authorFilter);
    if (strstr(root->author, authorFilter) != NULL) {
        printf("| %-10d | %-30s | %-30s | %-10.2f |\n", root->isbn, root->title, root->author, root->price);
    }
    filterBooks(root->right, authorFilter);
}

void searchBook(Book *root, int isbn) {
    if (root == NULL) {
        printf("\t\tBook not found.\n");
        system("cls");
        return;
    }
    if (isbn == root->isbn) {
        printf("Book Found:\n");
        printf("| %-10d | %-30s | %-30s | %-10.2f |\n", root->isbn, root->title, root->author, root->price);
        return;
    }
    if (isbn < root->isbn)
        searchBook(root->left, isbn);
    else
        searchBook(root->right, isbn);
}

int main() {
    Book *root = NULL;
    int choice, isbn;
    char title[100], author[100], authorFilter[100];
    float price;

    while (1) {
    	
        printf("\t\t=====================================\n");
	    printf("\t\t|           Library Menu            |\n");
	    printf("\t\t=====================================\n");
	    printf("\t\t| %-2s | %-28s |\n", "1", "Add Book");
	    printf("\t\t| %-2s | %-28s |\n", "2", "Delete Book");
	    printf("\t\t| %-2s | %-28s |\n", "3", "Search Book");
	    printf("\t\t| %-2s | %-28s |\n", "4", "Print All Books");
	    printf("\t\t| %-2s | %-28s |\n", "5", "Filter Books by Author");
	    printf("\t\t| %-2s | %-28s |\n", "6", "Exit");
	    printf("\t\t=====================================\n\n");
	    printf("\t\tEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\n\t\tEnter ISBN: ");
                scanf("%d", &isbn);
                getchar();
                printf("\t\tEnter Title: ");
                fgets(title, 100, stdin);
                title[strcspn(title, "\n")] = 0;
                printf("\t\tEnter Author: ");
                fgets(author, 100, stdin);
                author[strcspn(author, "\n")] = 0;
                printf("\t\tEnter Price: ");
                scanf("%f", &price);
                root = insertBook(root, isbn, title, author, price);
                break;

            case 2:
                printf("\t\tEnter ISBN of the book to delete: ");
                scanf("%d", &isbn);
                root = deleteBook(root, isbn);
                printf("\t\tBook deleted (if it existed).\n");
                break;

            case 3:
                printf("\t\tEnter ISBN to search: ");
                scanf("%d", &isbn);
                searchBook(root, isbn);
                break;

            case 4:
                printf("| %-10s | %-30s | %-30s | %-10s |\n", "ISBN", "Title", "Author", "Price");
                printf("-------------------------------------------------------------------------------\n");
                printBooks(root);
                break;

            case 5:
                printf("Enter author name or partial name to filter: ");
                getchar();
                fgets(authorFilter, 100, stdin);
                authorFilter[strcspn(authorFilter, "\n")] = 0;
                printf("| %-10s | %-30s | %-30s | %-10s |\n", "ISBN", "Title", "Author", "Price");
                printf("-------------------------------------------------------------------------------\n");
                filterBooks(root, authorFilter);
                break;

            case 6:
                printf("\t\tExiting !!!!\n");
                exit(0);

            default:
            	system("cls");
                printf("\t\tInvalid choice !!!\n");
        }
    }

    return 0;
}
