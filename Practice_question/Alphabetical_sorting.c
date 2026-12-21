#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<ctype.h>

#define MAX_NAMES 10
#define MAX_LEN 21

int readToken(char token[],int size)
{
    int ch;
    int len=0;
    bool overflow=false;
    do
    {
        ch=getchar();
    }while(ch!=EOF && isspace(ch));

    if(ch==EOF)
        return 0;

    while(ch!=EOF && !isspace(ch))
    {
        if(len<size-1)
            token[len++] = ch;
        else
            overflow = true;

        ch = getchar();
    }

    token[len] = '\0';

    if(overflow)
        return -1;
    return 1;
}

bool readInput(int *n, char names[MAX_NAMES][MAX_LEN])
{
    char input[32];

    if(readToken(input,sizeof(input)) != 1)
        return false;
    *n=0;
    for(int i=0; input[i]!='\0'; i++)
    {
        if(input[i]<'0' || input[i]>'9')
            return false;
        *n= *n * 10 + (input[i]-'0');

        if(*n > 10)
            return false;
    }

    if(*n<1 || *n>10)
        return false;

    for(int i=0; i<*n; i++)
    {
        if(readToken(names[i], MAX_LEN) != 1)
            return false;

        int len = strlen(names[i]);

        if(len<1 || len>20)
            return false;

        for(int j=0; j<len; j++)
        {
            if(names[i][j]<'a' || names[i][j]>'z')
                return false;
        }
    }

    return true;
}

void sortNames(int n, char names[MAX_NAMES][MAX_LEN])
{
    char temp[MAX_LEN];

    for(int i=0; i<n-1; i++)
    {
        for(int j=0; j<n-i-1; j++)
        {
            if(strcmp(names[j], names[j+1])>0)
            {
                strcpy(temp,names[j]);
                strcpy(names[j],names[j+1]);
                strcpy(names[j+1],temp);
            }
        }
    }
}

int main()
{
    int n;
    char names[MAX_NAMES][MAX_LEN];

    if(!readInput(&n,names))
    {
        printf("Error: Invalid input.");
        return 0;
    }

    sortNames(n,names);
    for(int i=0;i<n;i++)
    {
        printf("%s\n",names[i]);
    }

    return 0;
}