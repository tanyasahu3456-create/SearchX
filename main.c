
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 26
#define MAX_WORDS 1000
#define MAX_LEN 100

typedef struct TrieNode {
    struct TrieNode* children[SIZE];
    int isEnd;
    int frequency;
} TrieNode;

typedef struct {
    char word[MAX_LEN];
    int frequency;
} Suggestion;

TrieNode* createNode() {
    TrieNode* node = malloc(sizeof(TrieNode));

    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    for (int i = 0; i < SIZE; i++)
        node->children[i] = NULL;

    node->isEnd = 0;
    node->frequency = 0;

    return node;
}

void insert(TrieNode* root, const char* word, int frequency) {
    TrieNode* current = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if (index < 0 || index >= SIZE)
            return;

        if (!current->children[index])
            current->children[index] = createNode();

        current = current->children[index];
    }

    current->isEnd = 1;
    current->frequency += frequency;
}

TrieNode* findPrefix(TrieNode* root, const char* prefix) {
    TrieNode* current = root;

    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = prefix[i] - 'a';

        if (index < 0 || index >= SIZE ||
            !current->children[index])
            return NULL;

        current = current->children[index];
    }

    return current;
}

void collect(
    TrieNode* node,
    char* word,
    int level,
    Suggestion results[],
    int* count
) {
    if (!node || *count >= MAX_WORDS || level >= MAX_LEN - 1)
        return;

    if (node->isEnd) {
        word[level] = '\0';

        strcpy(results[*count].word, word);
        results[*count].frequency = node->frequency;
        (*count)++;
    }

    for (int i = 0; i < SIZE; i++) {
        if (node->children[i]) {
            word[level] = 'a' + i;
            collect(node->children[i], word, level + 1,
                    results, count);
        }
    }
}

int compare(const void* a, const void* b) {
    const Suggestion* x = a;
    const Suggestion* y = b;

    if (x->frequency != y->frequency)
        return y->frequency - x->frequency;

    return strcmp(x->word, y->word);
}

int validWord(char* word) {
    int length = strlen(word);

    if (length == 0 || length >= MAX_LEN)
        return 0;

    for (int i = 0; i < length; i++) {
        if (!isalpha((unsigned char)word[i]))
            return 0;

        word[i] = (char)tolower((unsigned char)word[i]);
    }

    return 1;
}

void freeTrie(TrieNode* root) {
    if (!root) return;

    for (int i = 0; i < SIZE; i++)
        freeTrie(root->children[i]);

    free(root);
}

int main(int argc, char* argv[]) {
    TrieNode* root = createNode();

    // Search database
    
    // Search database - Expanded dictionary

    // A
    insert(root, "apple", 10);
    insert(root, "application", 8);
    insert(root, "apply", 6);
    insert(root, "app", 4);
    insert(root, "algorithm", 9);
    insert(root, "artificial", 7);
    insert(root, "analytics", 6);
    insert(root, "android", 8);

    // B
    insert(root, "banana", 9);
    insert(root, "ball", 7);
    insert(root, "bat", 5);
    insert(root, "basket", 3);
    insert(root, "binary", 9);
    insert(root, "browser", 8);
    insert(root, "backend", 7);
    insert(root, "blockchain", 6);

    // C
    insert(root, "computer", 10);
    insert(root, "coding", 9);
    insert(root, "code", 8);
    insert(root, "college", 5);
    insert(root, "cloud", 8);
    insert(root, "compiler", 7);
    insert(root, "cybersecurity", 9);

    // D
    insert(root, "database", 10);
    insert(root, "developer", 9);
    insert(root, "development", 8);
    insert(root, "data", 10);
    insert(root, "design", 7);
    insert(root, "digital", 8);

    // E
    insert(root, "education", 8);
    insert(root, "engineering", 10);
    insert(root, "environment", 7);
    insert(root, "email", 9);
    insert(root, "encryption", 8);

    // F
    insert(root, "function", 9);
    insert(root, "frontend", 8);
    insert(root, "framework", 7);
    insert(root, "file", 8);
    insert(root, "future", 6);

    // G
    insert(root, "google", 10);
    insert(root, "github", 9);
    insert(root, "graphics", 7);
    insert(root, "generative", 8);
    insert(root, "game", 6);

    // H
    insert(root, "hardware", 8);
    insert(root, "hashing", 9);
    insert(root, "html", 10);
    insert(root, "history", 7);

    // I
    insert(root, "internet", 10);
    insert(root, "information", 9);
    insert(root, "interface", 8);
    insert(root, "intelligence", 9);

    // J
    insert(root, "javascript", 10);
    insert(root, "java", 9);
    insert(root, "json", 8);

    // K
    insert(root, "keyboard", 8);
    insert(root, "kernel", 9);
    insert(root, "knowledge", 7);

    // L
    insert(root, "language", 9);
    insert(root, "learning", 10);
    insert(root, "linux", 8);
    insert(root, "logic", 7);

    // M
    insert(root, "machine", 10);
    insert(root, "management", 8);
    insert(root, "mobile", 9);
    insert(root, "memory", 7);
    insert(root, "model", 8);

    // N
    insert(root, "network", 10);
    insert(root, "node", 9);
    insert(root, "navigation", 8);
    insert(root, "natural", 7);

    // O
    insert(root, "operating", 10);
    insert(root, "optimization", 9);
    insert(root, "object", 8);
    insert(root, "output", 7);

    // P
    insert(root, "program", 10);
    insert(root, "programming", 8);
    insert(root, "programmer", 6);
    insert(root, "python", 10);
    insert(root, "project", 9);
    insert(root, "processor", 8);
    insert(root, "problem", 7);

    // Q
    insert(root, "query", 9);
    insert(root, "queue", 10);
    insert(root, "quality", 7);

    // R
    insert(root, "recursion", 9);
    insert(root, "robotics", 8);
    insert(root, "research", 10);
    insert(root, "runtime", 7);

    // S
    insert(root, "search", 10);
    insert(root, "software", 9);
    insert(root, "system", 10);
    insert(root, "security", 8);
    insert(root, "sorting", 7);
    insert(root, "stack", 8);

    // T
    insert(root, "technology", 10);
    insert(root, "testing", 9);
    insert(root, "terminal", 8);
    insert(root, "tree", 7);

    // U
    insert(root, "university", 8);
    insert(root, "user", 9);
    insert(root, "upload", 7);

    // V
    insert(root, "variable", 9);
    insert(root, "visual", 8);
    insert(root, "virtual", 7);

    // W
    insert(root, "website", 10);
    insert(root, "web", 9);
    insert(root, "window", 8);
    insert(root, "workflow", 7);

    // X
    insert(root, "xray", 7);
    insert(root, "xml", 8);

    // Y
    insert(root, "youtube", 9);
    insert(root, "year", 7);

    // Z
    insert(root, "zero", 8);
    insert(root, "zone", 7);


    // API mode: receive query from Node.js
    if (argc >= 3 && strcmp(argv[1], "--suggest") == 0) {
        char query[MAX_LEN];

        snprintf(query, sizeof(query), "%s", argv[2]);

        if (!validWord(query)) {
            printf("[]");
            freeTrie(root);
            return 0;
        }

        TrieNode* prefixNode = findPrefix(root, query);

        if (!prefixNode) {
            printf("[]");
            freeTrie(root);
            return 0;
        }

        Suggestion results[MAX_WORDS];
        int count = 0;

        char word[MAX_LEN];
        strcpy(word, query);

        collect(prefixNode, word, (int)strlen(query),
                results, &count);

        qsort(results, count, sizeof(Suggestion), compare);

        printf("[");

        for (int i = 0; i < count; i++) {
            if (i > 0) printf(",");

            printf(
                "{\"word\":\"%s\",\"frequency\":%d}",
                results[i].word,
                results[i].frequency
            );
        }

        printf("]");

        freeTrie(root);
        return 0;
    }

    // Interactive mode
    char query[MAX_LEN];

    printf("\n===== SearchX C Engine =====\n");
    printf("Enter a prefix: ");

    if (scanf("%99s", query) == 1 && validWord(query)) {
        TrieNode* prefixNode = findPrefix(root, query);

        if (prefixNode) {
            Suggestion results[MAX_WORDS];
            int count = 0;
            char word[MAX_LEN];

            strcpy(word, query);

            collect(prefixNode, word, (int)strlen(query),
                    results, &count);

            qsort(results, count, sizeof(Suggestion), compare);

            for (int i = 0; i < count; i++)
                printf("%s (Popularity: %d)\n",
                       results[i].word, results[i].frequency);
        } else {
            printf("No suggestions found.\n");
        }
    } else {
        printf("Invalid input.\n");
    }

    freeTrie(root);
    return 0;
}
