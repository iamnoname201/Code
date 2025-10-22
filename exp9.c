#include <stdio.h>
#include <string.h>
int i = -1, j = 0, c = 0;
char a[50], stk[50], act[20];
void check();


int main() {

    printf("GRAMMAR is E->E+E | E->E*E | E->(E) | E->id\n");
    printf("Enter the input string:\n");
    scanf("%s", a);
    c = strlen(a);
    strcpy(act, "SHIFT");

    printf("\nstack \t input \t action");

    while (j < c) {
   
        if (a[j] == 'i' && a[j + 1] == 'd') {
        
            i += 2;
            stk[i - 1] = 'i';
            stk[i] = 'd';
            stk[i + 1] = '\0';

            a[j] = ' ';
            a[j + 1] = ' ';
            printf("\n$%s\t%s$\t%s id", stk, a, act);

            j += 2;
        } else 
        {
         
            i++;
            stk[i] = a[j];
            stk[i + 1] = '\0';

            a[j] = ' ';
            printf("\n$%s\t%s$\t%s symbol", stk, a, act);

            j++;
        }
        check();
    }
    if (strcmp(stk, "E") == 0) {
        printf("\nInput is Accepted\n");
    } else {
        printf("\nSyntax Error\n");
    }

    printf("\n");
    return 0;
}

void check() {
    int flag;

    do {
        flag = 0;

       
        for (int x = 0; x < i; x++) {
            if (stk[x] == 'i' && stk[x + 1] == 'd') {
                stk[x] = 'E';
                for (int y = x + 1; y < i; y++) {
                    stk[y] = stk[y + 1];
                }
                i--;
                stk[i + 1] = '\0';

                printf("\n$%s\t%s$\tREDUCE TO E", stk, a);
                flag = 1;
                break;
            }
        }

        if (flag) continue;

        
        for (int x = 0; x < i - 1; x++) {
            if (stk[x] == 'E' && stk[x + 1] == '+' && stk[x + 2] == 'E') {
                stk[x] = 'E';
            
                for (int y = x + 1; y < i - 1; y++) {
                    stk[y] = stk[y + 2];
                }
                i -= 2;
                stk[i + 1] = '\0';

                printf("\n$%s\t%s$\tREDUCE TO E", stk, a);
                flag = 1;
                break;
            }
        }

        if (flag) continue;


        for (int x = 0; x < i - 1; x++) {
            if (stk[x] == 'E' && stk[x + 1] == '*' && stk[x + 2] == 'E') {
                stk[x] = 'E';

                for (int y = x + 1; y < i - 1; y++) {
                    stk[y] = stk[y + 2];
                }
                i -= 2;
                stk[i + 1] = '\0';

                printf("\n$%s\t%s$\tREDUCE TO E", stk, a);
                flag = 1;
                break;
            }
        }

        if (flag) continue;

       
        for (int x = 0; x < i - 1; x++) {
            if (stk[x] == '(' && stk[x + 1] == 'E' && stk[x + 2] == ')') {
                stk[x] = 'E';

                for (int y = x + 1; y < i - 1; y++) {
                    stk[y] = stk[y + 2];
                }
                i -= 2;
                stk[i + 1] = '\0';

                printf("\n$%s\t%s$\tREDUCE TO E", stk, a);
                flag = 1;
                break;
            }
        }
    } while (flag);
}

