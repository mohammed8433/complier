#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void keyword(char str[10], FILE *f_keyword, FILE *f_identifier)
{
    if (strcmp("for", str) == 0    || strcmp("while", str) == 0  || strcmp("do", str) == 0      ||
        strcmp("float", str) == 0  || strcmp("char", str) == 0   || strcmp("double", str) == 0  ||
        strcmp("static", str) == 0 || strcmp("switch", str) == 0 || strcmp("case", str) == 0    ||
        strcmp("void" , str) == 0  || strcmp("main" , str ) == 0 || strcmp("return" , str) == 0 ||
        strcmp("int", str) == 0||strcmp("printf", str) == 0)
    {
        printf("\n%s is a keyword", str);
        fprintf(f_keyword, "%s\n", str);
    }
    else
    {
        printf("\n%s is an identifier", str);
        fprintf(f_identifier, "%s ", str);
    }
}

int main()
{
    FILE *f_input, *f_identifier, *f_specialchar, *f_keyword;
    char c, str[10];
    int num[100], lineno = 0, tokenvalue = 0, i = 0, j = 0, k = 0;
    printf("\nEnter the C program: ");
    f_input = fopen("input", "w");
    while ((c = getchar()) != EOF)
        putc(c, f_input);
    fclose(f_input);

    f_input = fopen("input", "r");
    f_identifier = fopen("identifier", "w");
    f_specialchar = fopen("specialchar", "w");
    f_keyword = fopen("keyword", "w");

    while ((c = getc(f_input)) != EOF)
    {
        if (isdigit(c))
        {
            tokenvalue = c - '\0';
            c = getc(f_input);
            while (isdigit(c))
            {
                tokenvalue *= 10 + c - '\0';
                c = getc(f_input);
            }
            num[i++] = tokenvalue;
            ungetc(c, f_input);
        }
        else if (isalpha(c))
        {

            k = 0;
            while (isalpha(c) || c == '_' || c == '$')
            {
                str[k++] = c;
                c = getc(f_input);
            }
            str[k] = '\0';
            keyword(str, f_keyword, f_identifier);
            ungetc(c, f_input);
        }
        else if (c == ' ' || c == '\t')
        {
            printf(" ");
        }
        else if (c == '\n')
        {
            lineno++;
        }
        else
        {
            putc(c, f_specialchar);
        }
    }
    fclose(f_identifier);
    fclose(f_specialchar);
    fclose(f_input);
    fclose(f_keyword);

        printf("\n");

    f_specialchar = fopen("specialchar", "r");
    printf("\nSpecial characters are: ");
    while ((c = getc(f_specialchar)) != EOF)
        printf("%c", c);
    printf("\n");

    fclose(f_specialchar);
    printf("Total number of lines: %d", lineno);

    return 0;
}
