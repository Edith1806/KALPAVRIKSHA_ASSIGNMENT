#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 100

typedef struct
{
    char data[MAX_LEN];
    int top;
} Stack;

void initStack(Stack *s)
{
    s->top = -1;
}

bool isEmpty(Stack *s)
{
    return s->top == -1;
}

bool isFull(Stack *s)
{
    return s->top == MAX_LEN - 1;
}

bool push(Stack *s, char c)
{
    if (isFull(s))
        return false;
    s->data[++s->top] = c;
    return true;
}

bool pop(Stack *s, char *c)
{
    if (isEmpty(s))
        return false;
    *c = s->data[s->top--];
    return true;
}

char peek(Stack *s)
{
    return s->data[s->top];
}

bool isOperand(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

bool isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char c)
{
    if (c == '^')
        return 3;
    if (c == '*' || c == '/')
        return 2;
    if (c == '+' || c == '-')
        return 1;
    return 0;
}

bool isRightAssoc(char c)
{
    return c == '^';
}

bool isValid(const char *expr)
{
    int n = (int)strlen(expr);
    if (n < 1 || n > MAX_LEN)
        return false;

    int depth = 0;
    bool expectOperand = true;

    for (int i = 0; i < n; i++)
    {
        char c = expr[i];

        if (expectOperand)
        {
            if (isOperand(c))
                expectOperand = false;
            else if (c == '(')
                depth++;
            else
                return false;
        }
        else
        {
            if (isOperator(c))
                expectOperand = true;
            else if (c == ')')
            {
                if (depth == 0)
                    return false;
                depth--;
            }
            else
                return false;
        }
    }

    return !expectOperand && depth == 0;
}

bool readInput(char *expr)
{
    char line[MAX_LEN + 3];

    if (fgets(line, sizeof(line), stdin) == NULL)
        return false;

    int n = (int)strlen(line);
    while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r'))
        line[--n] = '\0';

    if (!isValid(line))
        return false;

    strcpy(expr, line);
    return true;
}

bool toPostfix(const char *expr, char *out)
{
    Stack st;
    initStack(&st);
    int k = 0;

    for (int i = 0; expr[i] != '\0'; i++)
    {
        char c = expr[i];

        if (isOperand(c))
        {
            out[k++] = c;
        }
        else if (c == '(')
        {
            if (!push(&st, c))
                return false;
        }
        else if (c == ')')
        {
            while (!isEmpty(&st) && peek(&st) != '(')
            {
                char t;
                pop(&st, &t);
                out[k++] = t;
            }
            char t;
            pop(&st, &t);
        }
        else
        {
            while (!isEmpty(&st) && peek(&st) != '(' &&
                   (precedence(peek(&st)) > precedence(c) ||
                    (precedence(peek(&st)) == precedence(c) && !isRightAssoc(c))))
            {
                char t;
                pop(&st, &t);
                out[k++] = t;
            }
            if (!push(&st, c))
                return false;
        }
    }

    while (!isEmpty(&st))
    {
        char t;
        pop(&st, &t);
        out[k++] = t;
    }

    out[k] = '\0';
    return true;
}

int main(void)
{
    char expr[MAX_LEN + 1];
    char out[MAX_LEN + 1];

    if (!readInput(expr) || !toPostfix(expr, out))
    {
        printf("Error: Invalid input.\n");
        return 0;
    }

    printf("%s\n", out);
    return 0;
}