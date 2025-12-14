//Q) Implement a dictionary of word–meaning pairs using Binary Search Tree.
// The program should support the following operations:
// Insert a word and its meaning into the dictionary.
// Search for a word and display its meaning.
// Display all the words in alphabetical order.


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char word[50];
    char meaning[100];
    struct node *left, *right;
};

struct node* createNode(char word[], char meaning[]) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    strcpy(newNode->word, word);
    strcpy(newNode->meaning, meaning);
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct node* insert(struct node* root, char word[], char meaning[]) {
    if (root == NULL)
        return createNode(word, meaning);

    if (strcmp(word, root->word) < 0)
        root->left = insert(root->left, word, meaning);
    else if (strcmp(word, root->word) > 0)
        root->right = insert(root->right, word, meaning);

    return root;
}

void search(struct node* root, char word[]) {
    if (root == NULL) {
        printf("Word not found\n");
        return;
    }

    if (strcmp(word, root->word) == 0) {
        printf("Meaning: %s\n", root->meaning);
    } else if (strcmp(word, root->word) < 0) {
        search(root->left, word);
    } else {
        search(root->right, word);
    }
}

void inorder(struct node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%s : %s\n", root->word, root->meaning);
        inorder(root->right);
    }
}

int main() {
    struct node* root = NULL;
    int choice;
    char word[50], meaning[100];

    while (1) {
        printf("\n1. Insert word\n2. Search word\n3. Display dictionary\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter word: ");
            scanf("%s", word);
            printf("Enter meaning: ");
            scanf(" %[^\n]", meaning);
            root = insert(root, word, meaning);
            break;

        case 2:
            printf("Enter word to search: ");
            scanf("%s", word);
            search(root, word);
            break;

        case 3:
            inorder(root);
            break;

        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}
