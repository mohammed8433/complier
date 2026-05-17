#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int i = 0, e, top = 0;
char stack[20], ip[20];

void push(char c)
{
    if (top >= 20)
        printf("Stack Overflow");
    else
        stack[top++] = c;
}

void pop(void)
{
    if (top < 0)
        printf("Stack Underflow");
    else
        top--;
}

void error(void)
{
    printf("\n\nSyntax Error! String is invalid\n");
    exit(e);
}

void printStack()
{
    for (int j = top - 1; j >= 0; j--)
    {
        printf("%c", stack[j]);
    }
}

int main()
{
    int n;
    printf("The given grammar is\n\n");
    printf("P -> E\n");
    printf("E -> TE'\n");
    printf("E' -> +TE' | epsilon\n");
    printf("T -> FT'\n");
    printf("T'-> *FT'  | epsilon\n");
    printf("F -> (E)   | i \n\n");
    printf("Enter the string to be parsed:\n");
    scanf("%s", ip);
    n = strlen(ip);
    ip[n] = '$';
    ip[n + 1] = '\0';
    push('$');
    push('P'); // 'P'  starting non-terminal

    printf("\nParsing Steps:\n");
    printf("-------------------------------------------------\n");
    printf("  %-10s   %-9s   %-10s\n", "Stack", "Input", "Action");
    printf("-------------------------------------------------\n");

    while (ip[i] != '\0')
    {
        printf("  ");
        printStack();
        printf("           %-5s   ",ip + i);

        if (ip[i] == '$' && stack[top - 1] == '$')
        {
            printf("   Successful parsing of string\n");
            printf("-------------------------------------------------\n");
            return 1;
        }
        else if (ip[i] == stack[top - 1])
        {
            printf("match of %c\n", ip[i]);
            i++;
            pop();
        }
        else
        {
            if (stack[top - 1] == 'P' && (ip[i] == 'i' || ip[i] == '(' ))
            {
                printf("  P -> E\n");
                pop();
                push('E');
            }
            else if (stack[top - 1] == 'E' && (ip[i] == 'i' || ip[i] == '('))
            {
                printf("  E -> TE'\n");
                pop();
                push('A'); // Replace E' with A because E' is two Char and i need to push one
                push('T');
            }
            else if (stack[top - 1] == 'A' && ip[i] == '+')
            {
                printf("  E' -> +TE'\n");
                pop();
                push('A');
                push('T');
                push('+');
            }
            else if (stack[top - 1] == 'A' && (ip[i] == ')' || ip[i] == '$'))
            {
                printf("  E' -> epsilon\n");
                pop();
            }
            else if (stack[top - 1] == 'T' && (ip[i] == 'i' || ip[i] == '('))
            {
                printf(" T -> FT'\n");
                pop();
                push('B'); // Replace T' with A because E' is two Char and i need to push one
                push('F');
            }
            else if (stack[top - 1] == 'B' && (ip[i] == '+' || ip[i] == ')' || ip[i] == '$'))
            {
                printf(" T' -> epsilon\n");
                pop();
            }
            else if (stack[top - 1] == 'B' && ip[i] == '*')
            {
                printf("  T' -> *FT'\n");
                pop();
                push('B');
                push('F');
                push('*');
            }
            else if (stack[top - 1] == 'F' && ip[i] == 'i')
            {
                printf("F -> i\n");
                pop();
                push('i');
            }
            else if (stack[top - 1] == 'F' && ip[i] == '(')
            {
                printf("  F -> (E)\n");
                pop();
                push(')');
                push('E');
                push('(');
            }
            else
            {
                printf("Syntax Error\n");
                error();
            }
        }
    }

    printf("-------------------------------------------------\n");
    return 0;
}
