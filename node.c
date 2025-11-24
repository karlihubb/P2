#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"

// allocate a new node and label it with its label
Node* getNode(const char* label) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "ERROR: unable to allocate Node\n");
        exit(EXIT_FAILURE);
    }

    n->count = 0;
    n->tokens = NULL;
    n->tokenCount = 0;
    n->tokenCap = 0;

    if (label != NULL) {
        size_t len = strlen(label) + 1;
        n->label = (char*)malloc(len);
        if (n->label == NULL) {
            fprintf(stderr, "ERROR: unable to allocate Node label\n");
            free(n);
            exit(EXIT_FAILURE);
        }
        memcpy(n->label, label, len);
    } else {
        n->label = NULL;
    }

    n->child = NULL;
    n->sibling = NULL;

    return n;
}

// add a token to node, makes a copy
void addNodeToken(Node* node, const char* tk) {
    if (node == NULL || tk == NULL) 
        return;
    if (node->tokenCount + 1 > node->tokenCap) {

        int newCap = node->tokenCap == 0 ? 4 : node->tokenCap * 2;
        char **newArr = realloc(node->tokens, newCap * sizeof(char*));

        if (!newArr)
            // allocation error so skip 
            return;

        node->tokens = newArr;
        node->tokenCap = newCap;
    }

    size_t len = strlen(tk) + 1;
    char *copy = malloc(len);

    if (!copy) 
        return;
    memcpy(copy, tk, len);
    node->tokens[node->tokenCount++] = copy;
}

// add child node to parent node
void addChild(Node* parent, Node* child) {
    if (parent == NULL || child == NULL) 
        return;
    if (parent->child == NULL) {
        parent->child = child;
        return;
    }
    Node* cur = parent->child;
    while (cur->sibling != NULL) 
        cur = cur->sibling;
    cur->sibling = child;
}
