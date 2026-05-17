#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char input[100];
int i;

bool E();
bool EP();
bool T();
bool TP();
bool F();

int main()
{
    printf("\nRecursive descent parsing for the following grammar\n");
    printf("\nE -> TE'\n E' -> +TE'/@\nT -> FT'\nT' -> *FT'/@\nF -> (E)/ID\n");
    printf("\nEnter the string to be checked:");
    gets(input);
    i = 0; // Initialize i to 0 before parsing
    if (E() && input[i] == '\0')
    {
        printf("\nString is accepted");
    }
    else
    {
        printf("\nString is not accepted");
    }
    return 0;
}

bool E()
{
    if (T())
    {
        if (EP())
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool EP()
{
    if (input[i] == '+')
    {
        i++;
        if (T())
        {
            if (EP())
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return true;
    }
}

bool T()
{
    if (F())
    {
        if (TP())
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool TP()
{
    if (input[i] == '*')
    {
        i++;
        if (F())
        {
            if (TP())
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return true;
    }
}

bool F()
{
    if (input[i] == '(')
    {
        i++;
        if (E())
        {
            if (input[i] == ')')
            {
                i++;
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else if ((input[i] >= 'a' && input[i] <= 'z') || (input[i] >= 'A' && input[i] <= 'Z'))
    {
        i++;
        return true;
    }
    else
    {
        return false;
    }
}
