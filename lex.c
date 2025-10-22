#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[32][10] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};

// Function to check if a string is a keyword
int isKeyword(char str[]) {
    for(int i = 0; i < 32; i++) {
        if(strcmp(keywords[i], str) == 0)
            return 1;
    }
    return 0;
}

int main() {
    char ch, buffer[20];
    FILE *fp;
    int i, j = 0;

    // Open a sample input file (you can change this to your file)
    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error while opening the file\n");
        return 0;
    }

    while((ch = fgetc(fp)) != EOF) {
        // Check for identifiers and keywords
        if (isalpha(ch) || ch == '_') {
            buffer[j++] = ch;
            while (isalnum(ch = fgetc(fp)) || ch == '_')
                buffer[j++] = ch;
            buffer[j] = '\0';
            j = 0;
            fseek(fp, -1, SEEK_CUR);

            if (isKeyword(buffer))
                printf("%s : Keyword\n", buffer);
            else
                printf("%s : Identifier\n", buffer);
        }
        // Check for numbers
        else if (isdigit(ch)) {
            buffer[j++] = ch;
            while (isdigit(ch = fgetc(fp)))
                buffer[j++] = ch;
            buffer[j] = '\0';
            j = 0;
            fseek(fp, -1, SEEK_CUR);
            printf("%s : Number\n", buffer);
        }
        // Check for operators
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                 ch == '=' || ch == '<' || ch == '>' || ch == '!' ||
                 ch == '&' || ch == '|') {
            char next = fgetc(fp);
            if ((ch == '+' && next == '+') || 
                (ch == '-' && next == '-') ||
                (ch == '=' && next == '=') ||
                (ch == '&' && next == '&') ||
                (ch == '|' && next == '|') ||
                (ch == '!' && next == '=')) {
                printf("%c%c : Operator\n", ch, next);
            }
            else {
                printf("%c : Operator\n", ch);
                fseek(fp, -1, SEEK_CUR);
            }
        }
        // Check for separators
        else if (ch == ' ' || ch == '\n' || ch == '\t') {
            // Skip whitespace
            continue;
        }
        else {
            printf("%c : Special symbol\n", ch);
        }
    }

    fclose(fp);	
    return 0;
}


//input.txt
int main() {
    int a = 10;
    float b = 20.5;
    a = a + b;
    if (a > b) {
        a++;
    }
}


//output
int : Keyword
main : Identifier
( : Special symbol
) : Special symbol
{ : Special symbol
int : Keyword
a : Identifier
= : Operator
10 : Number
; : Special symbol
float : Keyword
b : Identifier
= : Operator
20 : Number
. : Special symbol
5 : Number
; : Special symbol
a : Identifier
= : Operator
a : Identifier
+ : Operator
b : Identifier
; : Special symbol
if : Keyword
( : Special symbol
a : Identifier
> : Operator
b : Identifier
) : Special symbol
{ : Special symbol
a : Identifier
++ : Operator
; : Special symbol
} : Special symbol
} : Special symbol





