#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_N 200000
#define MAX_K 200000000000000LL
#define MAX_V 1000000000LL

typedef struct
{
    int *data;
    int head;
    int tail;
} Deque;

bool initDeque(Deque *d, int cap)
{
    d->data = malloc(cap * sizeof(int));
    if (d->data == NULL)
        return false;
    d->head = 0;
    d->tail = 0;
    return true;
}

bool isEmpty(Deque *d)
{
    return d->head == d->tail;
}

int frontItem(Deque *d)
{
    return d->data[d->head];
}

int backItem(Deque *d)
{
    return d->data[d->tail - 1];
}

void pushBack(Deque *d, int val)
{
    d->data[d->tail++] = val;
}

void popBack(Deque *d)
{
    d->tail--;
}

void popFront(Deque *d)
{
    d->head++;
}

long long *readInput(int *n, long long *k)
{
    if (scanf("%d %lld", n, k) != 2 || *n < 1 || *n > MAX_N || *k < 1 || *k > MAX_K)
        return NULL;

    long long *prefix = malloc((*n + 1) * sizeof(long long));
    if (prefix == NULL)
        return NULL;
    prefix[0] = 0;
    for (int i = 1; i <= *n; i++)
    {
        long long val;
        if (scanf("%lld", &val) != 1 || val < -MAX_V || val > MAX_V)
        {
            free(prefix);
            return NULL;
        }
        prefix[i] = prefix[i - 1] + val;
    }
    return prefix;
}

bool findInterval(long long *prefix, int n, long long k)
{
    Deque dq;
    if (!initDeque(&dq, n + 1))
        return false;

    int bestLen = n + 1;
    int bestStart = -1;
    long long bestSum = 0;

    for (int j = 0; j <= n; j++)
    {
        while (!isEmpty(&dq) && prefix[j] - prefix[frontItem(&dq)] >= k)
        {
            int i = frontItem(&dq);
            int len = j - i;
            if (len < bestLen)
            {
                bestLen = len;
                bestStart = i;
                bestSum = prefix[j] - prefix[i];
            }
            popFront(&dq);
        }
        while (!isEmpty(&dq) && prefix[backItem(&dq)] >= prefix[j])
            popBack(&dq);
        pushBack(&dq, j);
    }
    if (bestStart == -1)
        printf("NOT FOUND\n");
    else
        printf("%d %d %d %lld\n", bestLen, bestStart, bestStart + bestLen - 1, bestSum);

    free(dq.data);
    return true;
}

int main(void)
{
    int n;
    long long k;
    long long *prefix = readInput(&n, &k);
    if (prefix == NULL || !findInterval(prefix, n, k))
        printf("Error: Invalid input\n");
    free(prefix);
    return 0;
}