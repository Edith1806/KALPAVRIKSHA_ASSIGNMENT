#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 100

typedef struct
{
    char data[MAX_LEN];
    int top;
}Stack;

void initStack(Stack *s)
{
    if(s == NULL) return false;
    s->top = -1;
}

bool isEmpty(Stack *s)
{
    if(s == NULL) return false;
    return s->top == -1;
}

bool isFull(Stack *s)
{
    if(s == NULL) return false;
    return s->top == MAX_LEN - 1;
}

bool push(Stack *s, char c)
{
    if(s == NULL) return false;
    if (isFull(s))
        return false;
    s->data[++s->top] = c;
    return true;
}

bool pop(Stack *s, char *c)
{
    if(s == NULL || c == NULL) return false;
    if (isEmpty(s))
        return false;
    *c = s->data[s->top--];
    return true;
}

bool isBracket(char c)
{
    return c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}';
}

bool isOpening(char c)
{
    return c == '(' || c == '[' || c == '{';
}

bool matches(char open, char close)
{
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}

bool readInput(char *str)
{
    char line[MAX_LEN + 3];
    if (fgets(line, sizeof(line), stdin) == NULL)
        return false;

    int n = (int)strlen(line);
    while (n > 0 && (line[n - 1] == '\n'))
        line[--n] = '\0';

    if (n < 1 || n > MAX_LEN)
        return false;

    for (int i = 0; i < n; i++)
    {
        if (!isBracket(line[i]))
            return false;
    }
    strcpy(str, line);
    return true;
}

bool isBalanced(const char *str)
{
    Stack st;
    initStack(&st);
    for (int i = 0; str[i] != '\0'; i++)
    {
        char c = str[i];

        if (isOpening(c))
        {
            if (!push(&st, c))
                return false;
        }
        else
        {
            char open;
            if (!pop(&st, &open))
                return false;
            if (!matches(open, c))
                return false;
        }
    }
    return isEmpty(&st);
}

int main(void)
{
    char str[MAX_LEN + 1];
    if (!readInput(str))
    {
        printf("Error: Invalid input.\n");
        return 0;
    }

    if (isBalanced(str))
        printf("Balanced\n");
    else
        printf("Not Balanced\n");
    return 0;
}