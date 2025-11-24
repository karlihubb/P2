#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scanner.h"
#include "parser.h"
#include "node.h"

// prototypes
Node* parser();
Node* program();
Node* vars();
Node* varList();
Node* block();
Node* stats();
Node* mStat();
Node* stat();
Node* read();
Node* print();
Node* cond();
Node* loop();
Node* assign();
Node* relational();
Node* exp();
Node* M();
Node* N();
Node* R();

// global lookahead token
static Token token;

// auxillary parser function
Node* parser() {

    printf("\n\nParsing...\n");
    
    Node* root; // create root node

    token = scanner(); // get first token

    // call first nonterminal program
    root = program(); 

    // check for EOF token at end
    if (token.type == TK_EOF) {
        printf("\nSUCCESS: parsing completed successfully\n\n");
        return root;
    } else {
        fprintf(stderr, "ERROR: (line %d) eofTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// non terminal program function
Node* program() {

    // label the node the same as the function
    Node* p = getNode("program"); 

    if (strcmp(token.instance, "start") == 0) {
        token = scanner();
    } else {
        fprintf(stderr, "ERROR: (line %d) startTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }

    // call nonterminal vars function
    addChild(p, vars());

    // call nonterminal block function
    addChild(p, block());

    // check for trats terminal
    if (strcmp(token.instance, "trats") == 0) {
        token = scanner();
        return p;
    } else {
        fprintf(stderr, "ERROR: (line %d) tratsTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

Node* vars() {

    // label the node the same as the function
    Node* p = getNode("vars"); 

    // check for var terminal
    if (strcmp(token.instance, "var") == 0) {
        token = scanner();

        // check for identifier token
        if (token.type == TK_IDENTIFIER) {

            // store identifier token in node
            addNodeToken(p, token.instance);

            token = scanner();
                
            // check for tilde terminal
            if (strcmp(token.instance, "~") == 0) {

                // store tilde token in node
                addNodeToken(p, token.instance);

                token = scanner();

                // check for number token
                if (token.type == TK_NUMBER) {

                    // store number token in node
                    addNodeToken(p, token.instance);

                    token = scanner();

                    // call varList nonterminal function
                    addChild(p, varList());

                    // check for colon terminal
                    if (strcmp(token.instance, ":") == 0) {
                        
                        // store colon token in node
                        addNodeToken(p, token.instance);

                        token = scanner();
                        return p;
                    } else {
                        fprintf(stderr, "ERROR: (line %d) :Tk expected but %s token received\n", token.lineNumber, token.instance);
                        printf("\nPROGRAM EXIT FAILURE\n");
                        exit(EXIT_FAILURE);
                    }
                } else {
                    fprintf(stderr, "ERROR: (line %d) numberTk expected but %s token received\n", token.lineNumber, token.instance);
                    printf("\nPROGRAM EXIT FAILURE\n");
                    exit(EXIT_FAILURE);
                }
            } else {
                fprintf(stderr, "ERROR: (line %d) ~Tk expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
            return p;
        } else {
            fprintf(stderr, "ERROR: (line %d) identifierTk expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        return NULL; // empty production
    }
}

// non terminal varList function
Node* varList() {

    // label the node the same as the function
    Node* p = getNode("varList"); 

    // check for identifier token
    if (token.type == TK_IDENTIFIER) {

        // store identifier token in varList node
        addNodeToken(p, token.instance);

        token = scanner();

        // check for tilde terminal
        if (strcmp(token.instance, "~") == 0) {

            // store tilde token in varList node
            addNodeToken(p, token.instance);

            token = scanner();

            // check for number token
            if (token.type == TK_NUMBER) {

                // store number token in varList node
                addNodeToken(p, token.instance);

                token = scanner();

                // call varList nonterminal function (recursion)
                addChild(p, varList());

                // return current node after successful production
                return p;
            } else {
                fprintf(stderr, "ERROR: (line %d) numberTk expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "ERROR: (line %d) ~Tk expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        // empty production: no identifier => varList -> empty
        return NULL;
    }
}

// non terminal block function
Node* block() {

    // label the node the same as the function
    Node* p = getNode("block"); 

    if (strcmp(token.instance, "{") == 0) {
        token = scanner();
    } else {
        fprintf(stderr, "ERROR: (line %d) {TK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }

    // call vars nonterminal function
    addChild(p, vars());

    // call stats nonterminal function
    addChild(p, stats());

    if (strcmp(token.instance, "}") == 0) {
        token = scanner();
        return p;
    } else {
        fprintf(stderr, "ERROR: (line %d) }TK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// non terminal stats function
Node* stats() {

    // label the node the same as the function
    Node* p = getNode("stats"); 

    // call stat non terminal function
    addChild(p, stat());

    // call mStat non terminal function
    addChild(p, mStat());

    return p;
}

// non terminal mStat function
Node* mStat() {

    // label the node the same as the function
    Node* p = getNode("mStat"); 

    // check if token can start a statement
    if (token.type == TK_KEYWORD ||
        strcmp(token.instance, "read") == 0 ||
        strcmp(token.instance, "print") == 0 ||
        strcmp(token.instance, "{") == 0 ||
        strcmp(token.instance, "if") == 0 ||
        strcmp(token.instance, "while") == 0 ||
        strcmp(token.instance, "set") == 0 ) {

        // call stat non terminal function
        addChild(p, stat());

        // call mStat non terminal function (recursion)
        addChild(p, mStat());
        
        // return current node after successful production
        return p;
    } else {
        // empty production
        return NULL;
    }
}

// non terminal stat function
Node* stat() {

    // label the node the same as the function
    Node* p = getNode("stat"); 

    if (strcmp(token.instance, "read") == 0) {
        // call read nonterminal function
        addChild(p, read());
    } else if (strcmp(token.instance, "print") == 0) {
        // call print nonterminal function
        addChild(p, print());
    } else if (strcmp(token.instance, "{") == 0) {
        // call block nonterminal function
        addChild(p, block());
    } else if (strcmp(token.instance, "if") == 0) {
        // call cond nonterminal function
        addChild(p, cond());
    } else if (strcmp(token.instance, "while") == 0) {
        // call loop nonterminal function
        addChild(p, loop());
    } else if (strcmp(token.instance, "set") == 0) {
        // call set nonterminal function
        addChild(p, assign());
    } else {
        fprintf(stderr, "ERROR: (line %d) invalid start of statement: %s\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

// read non terminal function
Node* read() {

    // label the node the same as the function
    Node* p = getNode("read"); 

    if (strcmp(token.instance, "read") == 0) {

        token = scanner();

        // check for identifier token
        if (token.type == TK_IDENTIFIER) {

            // store identifier token in node
            addNodeToken(p, token.instance);

            token = scanner();

            // check for colon terminal
            if (strcmp(token.instance, ":") == 0) {

                // store colon token in node
                addNodeToken(p, token.instance);

                token = scanner();
                return p;
            } else {
                fprintf(stderr, "ERROR: (line %d) :Tk expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "ERROR: (line %d) identifierTk expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "ERROR: (line %d) readTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// print non terminal function
Node* print() {

    // label the node the same as the function
    Node* p = getNode("print"); 

    if (strcmp(token.instance, "print") == 0) {

        token = scanner();

        // call exp non terminal function
        addChild(p, exp());

        // check for colon terminal
        if (strcmp(token.instance, ":") == 0) {

            // store colon token in print node
            addNodeToken(p, token.instance);

            token = scanner();

            return p;
        } else {
            fprintf(stderr, "ERROR: (line %d) :Tk expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "ERROR: (line %d) printTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// cond non terminal function
Node* cond() {

    // label the node the same as the function
    Node* p = getNode("cond"); 

    if (strcmp(token.instance, "if") == 0) {
        token = scanner();

        // check for open bracket terminal
        if (strcmp(token.instance, "[") == 0) {
            token = scanner();

            // check for identifier token
            if (token.type == TK_IDENTIFIER) {

                // store identifier used in condition
                addNodeToken(p, token.instance);

                token = scanner();

                // call relational non terminal function
                addChild(p, relational());

                // call exp non terminal function
                addChild(p, exp());

                // check for close bracket terminal
                if (strcmp(token.instance, "]") == 0) {
                    token = scanner();

                    // call stat non terminal function
                    addChild(p, stat());

                    return p;
                } else {
                    fprintf(stderr, "ERROR: (line %d) ]TK expected but %s token received\n", token.lineNumber, token.instance);
                    printf("\nPROGRAM EXIT FAILURE\n");
                    exit(EXIT_FAILURE);
                }
            } else {
                fprintf(stderr, "ERROR: (line %d) identifierTk expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "ERROR: (line %d) [TK expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "ERROR: (line %d) ifTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// loop non terminal function
Node* loop() {

    // label the node the same as the function
    Node* p = getNode("loop"); 

    if (strcmp(token.instance, "while") == 0) {
        token = scanner();

        // check for open bracket terminal
        if (strcmp(token.instance, "[") == 0) {
            token = scanner();

            // check for identifier token
            if (token.type == TK_IDENTIFIER) {

                // store identifier token in loop node
                addNodeToken(p, token.instance);

                token = scanner();

                // call relational non terminal function
                addChild(p, relational());

                // call exp non terminal function
                addChild(p, exp());

                // check for close bracket terminal
                if (strcmp(token.instance, "]") == 0) {
                    token = scanner();

                    // call stat non terminal function
                    addChild(p, stat());
                    
                    return p;
                } else {
                    fprintf(stderr, "ERROR: (line %d) ]TK expected but %s token received\n", token.lineNumber, token.instance);
                    printf("\nPROGRAM EXIT FAILURE\n");
                    exit(EXIT_FAILURE);
                }
            } else {
                fprintf(stderr, "ERROR: (line %d) identifierTk expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "ERROR: (line %d) [TK expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "ERROR: (line %d) whileTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// assign non terminal function
Node* assign() {

    // label the node the same as the function
    Node* p = getNode("assign"); 

    if (strcmp(token.instance, "set") == 0) {
        token = scanner();

        // check for identifier token
        if (token.type == TK_IDENTIFIER) {

            // store identifier token for assign node
            addNodeToken(p, token.instance);

            token = scanner();

            // check for tilde terminal
            if (strcmp(token.instance, "~") == 0) {

                // store tilde token in assign node
                addNodeToken(p, token.instance);

                token = scanner();

                // call exp non terminal function
                addChild(p, exp());

                // check for colon terminal
                if (strcmp(token.instance, ":") == 0) {

                    // store colon token for print node
                    addNodeToken(p, token.instance);
                
                    token = scanner();
                    return p;
                } else {
                    fprintf(stderr, "ERROR: (line %d) :Tk expected but %s token received\n", token.lineNumber, token.instance);
                    printf("\nPROGRAM EXIT FAILURE\n");
                    exit(EXIT_FAILURE);
                }
            } else {
                fprintf(stderr, "ERROR: (line %d) ~TK expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
            }
        } else {
            fprintf(stderr, "ERROR: (line %d) identifierTk expected but %s token received\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "ERROR: (line %d) setTK expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// relational non terminal function
Node* relational() {

    // label the node the same as the function
    Node* p = getNode("relational"); 

    if (strcmp(token.instance, ">") == 0 ||
        strcmp(token.instance, ">=") == 0 ||
        strcmp(token.instance, "<") == 0 ||
        strcmp(token.instance, "<=") == 0 ||
        strcmp(token.instance, "eq") == 0 ||
        strcmp(token.instance, "neq") == 0 ) {

        // store identifier token in cond node
        addNodeToken(p, token.instance);

        token = scanner();
        
        return p;
    } else {
        fprintf(stderr, "ERROR: (line %d) relational operator expected but %s token received\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// exp non terminal function
Node* exp() {

    // label the node the same as the function
    Node* p = getNode("exp"); 

    // call M non terminal function
    addChild(p, M());

    // check for + or - terminals
    if (strcmp(token.instance, "+") == 0 ||
        strcmp(token.instance, "-") == 0 ) {

                // store identifier token in loop node
                addNodeToken(p, token.instance);

                token = scanner();

        // call exp non terminal function (recursion)
        addChild(p, exp());

        return p;
    } else {
        // empty production: still return the exp node (with M child)
        return p;
    }
}

// M non terminal function
Node* M() {

    // label the node the same as the function
    Node* p = getNode("M"); 

    // call N non terminal function
    addChild(p, N());

    // check for * terminal
    if (strcmp(token.instance, "*") == 0) {

        // store'* token in M node
        addNodeToken(p, token.instance);

        token = scanner();

        // call M non terminal function (recursion)
        addChild(p, M());
        
        return p;
    } else {
        // empty production: M -> N
        return p;
    }
}

// N non terminal function
Node* N() {

    // label the node the same as the function
    Node* p = getNode("N"); 

    // check for firsts in R
    if (strcmp(token.instance, "(") == 0 ||
        token.type == TK_IDENTIFIER ||
        token.type == TK_NUMBER ) {

        // call R non terminal function
        addChild(p, R());

        // check for % terminal
        if (strcmp(token.instance, "%") == 0) {

            // store % token in N node
            addNodeToken(p, token.instance);

            token = scanner();

            // call N non terminal function (recursion)
            addChild(p, N());

            return p;
        } else {
            // empty production: N -> R
            return p;
        }
    } else if (strcmp(token.instance, "-") == 0) {

        // store unary - token in N node
        addNodeToken(p, token.instance);

        token = scanner();

        // call N non terminal function (recursion)
        addChild(p, N());

        return p;
    } else {
        fprintf(stderr, "ERROR: (line %d) invalid start of N: %s\n", token.lineNumber, token.instance);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }
}

// R non terminal function
Node* R() {

    // label the node the same as the function
    Node* p = getNode("R"); 

    if (strcmp(token.instance, "(") == 0) {
        token = scanner();

        // call exp non terminal function
        addChild(p, exp());

        // check for close parenthesis terminal
        if (strcmp(token.instance, ")") == 0) {
            token = scanner();
            return p;
        } else {
                fprintf(stderr, "ERROR: (line %d) )TK expected but %s token received\n", token.lineNumber, token.instance);
                printf("\nPROGRAM EXIT FAILURE\n");
                exit(EXIT_FAILURE);
        }
    } else if (token.type == TK_IDENTIFIER) {

        // store identifier token in R node
        addNodeToken(p, token.instance);

        token = scanner();
        return p;
    } else if (token.type == TK_NUMBER) {

        // store number token i n R node
        addNodeToken(p, token.instance);

        token = scanner();

        return p;
    } else {
            fprintf(stderr, "ERROR: (line %d) invalid start of R: %s\n", token.lineNumber, token.instance);
            printf("\nPROGRAM EXIT FAILURE\n");
            exit(EXIT_FAILURE);
    }
}
