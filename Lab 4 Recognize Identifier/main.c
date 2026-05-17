#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


bool keyword(char a[20]) {
    if(strcmp("for", a) == 0 || strcmp("while", a) == 0 || strcmp("do", a) == 0 || strcmp("int", a) == 0 ||
       strcmp("float", a) == 0 || strcmp("char", a) == 0 || strcmp("double", a) == 0 ||
       strcmp("static", a) == 0 || strcmp("switch", a) == 0 || strcmp("case", a) == 0)
        return true;
    else
        return false;
}
void main()
{
    char a[20];
    int flag, i=1;
    printf("\n Enter an identifier:");
    gets(a);

    if(keyword(a)) {
        flag = 0;
    }
    else if(isalpha(a[0]) || a[0] =='_' )
        flag=1;
    else
        flag =0;
    while(a[i]!='\0')
    {
        if(! isdigit(a[i]) && ! isalpha(a[i])  && a[i] != '_' )
        {
            flag=0;
            break;
        }
        i++;
    }
    if(flag == 1)      printf("\n Valid identifier");

    if(flag == 0)      printf("\n Not Valid identifier");

    getch();
}
