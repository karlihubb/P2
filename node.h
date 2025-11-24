#ifndef NODE_H
#define NODE_H
#define MAX_WORDS 1000

typedef struct Node {
    char* label;
    struct Node* child;
    struct Node* sibling;
    int count;
    char **tokens;
    int tokenCount;
    int tokenCap;
} Node;

Node* getNode(const char* label);

void addChild(Node* parent, Node* child);

void addNodeToken(Node* node, const char* tk);

#endif
