#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_N 200000
#define MAX_H 1000000000

typedef struct
{
    int *data;
    int top;
}Stack;

bool initStack(Stack *s, int cap)
{
    s->data = malloc(cap * sizeof(int));
    if (s->data == NULL)
        return false;
    s->top = -1;
    return true;
}

bool isEmpty(Stack *s)
{
    return s->top == -1;
}

void push(Stack *s, int val)
{
    s->data[++s->top] = val;
}

int pop(Stack *s)
{
    return s->data[s->top--];
}

int peek(Stack *s)
{
    return s->data[s->top];
}

int *readInput(int *n)
{
    if (scanf("%d", n) != 1 || *n < 1 || *n > MAX_N)
        return NULL;
    int *arr = malloc(*n * sizeof(int));
    if (arr == NULL)
        return NULL;
    for (int i = 0; i < *n; i++)
    {
        long long val;
        if (scanf("%lld", &val) != 1 || val < 0 || val > MAX_H)
        {
            free(arr);
            return NULL;
        }
        arr[i] = (int)val;
    }
    return arr;
}

bool findPlatform(int *arr, int n)
{
    Stack st;
    if (!initStack(&st, n))
        return false;
    long long bestArea = 0;
    int bestLeft = 0, bestRight = 0, bestHeight = 0;
    for (int i = 0; i <= n; i++)
    {
        int cur = (i == n) ? 0 : arr[i];
        while (!isEmpty(&st) && arr[peek(&st)] > cur)
        {
            int h = arr[pop(&st)];
            int left = isEmpty(&st) ? 0 : peek(&st) + 1;
            int right = i - 1;
            long long area = (long long)h * (right - left + 1);

            if (area > bestArea ||
                (area == bestArea && area > 0 &&
                 (left < bestLeft || (left == bestLeft && right < bestRight))))
            {
                bestArea = area;
                bestLeft = left;
                bestRight = right;
                bestHeight = h;
            }
        }
        if (i < n)
            push(&st, i);
    }
    printf("%lld %d %d %d\n", bestArea, bestLeft, bestRight, bestHeight);
    free(st.data);
    return true;
}

int main(void)
{
    int n;
    int *arr = readInput(&n);
    if (arr == NULL || !findPlatform(arr, n))
        printf("Error: Invalid input.\n");
    free(arr);
    return 0;
}