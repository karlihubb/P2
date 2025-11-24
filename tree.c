#include <stdio.h>
#include <stdlib.h>
#include "node.h"
#include "tree.h"

// print node label and stored tokens with indentation
static void printNodeLine(Node *n, int indent) {
    for (int i = 0; i < indent; ++i) 
        putchar(' ');

    // print label
    if (n->label)
        printf("%s", n->label);
    else
        printf("(null)");

    // print stored tokens if present
    if (n->tokenCount > 0 && n->tokens != NULL) {
        printf(" ->");
        for (int t = 0; t < n->tokenCount; ++t) {
            if (n->tokens[t]) {
                printf(" %s", n->tokens[t]);
                if (t < n->tokenCount - 1) 
                    printf(" ");
            }
        }
    }
    printf("\n");
}

// pre order traversal to print the tree
static void printPreOrder(Node *n, int indent) {
    if (n == NULL) 
        return;
    
    printNodeLine(n, indent);

    // traverse children using sibling link 
    for (Node *c = n->child; c != NULL; c = c->sibling) {
        printPreOrder(c, indent + 5);
    }
}

// tst tree function called from main
void testTree(Node* root) {
    printf("Printing Parse Tree... \n\n");
    printPreOrder(root, 0);
}
