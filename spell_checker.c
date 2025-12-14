// Q) Implement a spell checker using a hash table to store a dictionary of words for fast lookup.
// The program should:
// Check whether a given word is valid or not.
// Suggest possible corrections for misspelled words.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 101
#define MAX 100

/* Hash table node */
struct node {
    char word[50];
    struct node *next;
};

struct node *table[SIZE] = {NULL};

/* Dictionary array (for suggestions) */
char dict[MAX][50];
int dictCount = 0;

/* Hash function */
int hash(char word[]) {
    int sum = 0;
    for (int i = 0; word[i] != '\0'; i++)
        sum += word[i];
    return sum % SIZE;
}

/* Insert word into hash table */
void insert(char word[]) {
    int index = hash(word);

    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    strcpy(newNode->word, word);
    newNode->next = table[index];
    table[index] = newNode;

    /* Also store in dictionary list */
    strcpy(dict[dictCount++], word);
}

/* Check exact word */
int check(char word[]) {
    int index = hash(word);
    struct node *temp = table[index];

    while (temp != NULL) {
        if (strcmp(temp->word, word) == 0)
            return 1;
        temp = temp->next;
    }
    return 0;
}

/* Minimum of three values */
int min(int a, int b, int c) {
    if (a <= b && a <= c) return a;
    if (b <= c) return b;
    return c;
}

/* Edit Distance */
int editDistance(char a[], char b[]) {
    int dp[50][50];
    int n = strlen(a);
    int m = strlen(b);

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            if (i == 0)
                dp[i][j] = j;
            else if (j == 0)
                dp[i][j] = i;
            else if (a[i - 1] == b[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min(
                    dp[i - 1][j],     // deletion
                    dp[i][j - 1],     // insertion
                    dp[i - 1][j - 1]  // substitution
                );
        }
    }
    return dp[n][m];
}

/* Suggest words */
void suggest(char word[]) {
    int found = 0;
    printf("Suggestions:\n");

    for (int i = 0; i < dictCount; i++) {
        if (editDistance(word, dict[i]) <= 2) {
            printf("%s\n", dict[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No suggestions found\n");
}

int main() {
    /* Dictionary words */
    char words[][20] = {
        "computer", "notebook", "note", "tree",
        "school", "hello", "phone", "goal",
        "fresh", "data", "science", "structure"
    };

    int n = 12;

    for (int i = 0; i < n; i++)
        insert(words[i]);

    while (1) {
        char word[50];
        printf("\nEnter word to check (or exit to quit): ");
        scanf("%s", word);

        if (strcmp(word, "exit") == 0)
            break;

        if (check(word))
            printf("Word is correct\n");
        else {
            printf("Word is incorrect\n");
            suggest(word);
        }
    }

    return 0;
}


