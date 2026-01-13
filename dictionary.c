#include "dictionary.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

unsigned int wordcount = 0;
// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26 * 26;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int n = hash(word);
    node *search = table[n];
    while (search != NULL)
    {

        if (strcasecmp(search->word, word) == 0)
        {
            return true;
        }
        else
            search = search->next;
    }

    // TODO
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int index = 0;
    if (word[0] != '\0')
    {
        index = (toupper(word[0]) - 'A') * 26;
    }
    if (word[1] != '\0')
    {
        index = index + toupper(word[1]) - 'A';
    }
    return index;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }
    FILE *ref = fopen(dictionary, "r");

    if (ref == NULL)
    {
        printf("could not open \n");
        return false;
    }
    char inter[45];
    while (fscanf(ref, "%s", inter) != EOF)
    {
        node *n = malloc(sizeof(node));
        strcpy(n->word, inter);
        int index = hash(n->word);
        n->next = table[index];
        table[index] = n;
        wordcount++;
    }
    fclose(ref);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return wordcount;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    int n = 0;

    for (int i = 0; i < N; i++)
    {
        node *tmp = table[i], *cursor = table[i];
        while (cursor != NULL)
        {
            cursor = cursor->next;
            free(tmp);
            tmp = cursor;
        }
    }
    if (n == 0)
    {
        return true;
    }
    return false;
}
