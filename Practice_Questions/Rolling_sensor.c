#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_N 200000

typedef struct
{
	int *data;
    	int head;
    	int size;
    	int cap;
}Deque;

bool initDeque(Deque *d, int cap)
{
    	d->data = malloc(cap * sizeof(int));
    	if (d->data == NULL)
        	return false;
    	d->head = 0;
    	d->size = 0;
    	d->cap = cap;
    	return true;
}

bool isEmpty(Deque *d)
{
    	return d->size == 0;
}

int frontItem(Deque *d)
{
    	return d->data[d->head];
}

int backItem(Deque *d)
{
    	return d->data[(d->head + d->size - 1) % d->cap];
}

void pushBack(Deque *d, int val)
{
    	d->data[(d->head + d->size) % d->cap] = val;
    	d->size++;
}

void pushFront(Deque *d, int val)
{
    	d->head = (d->head - 1 + d->cap) % d->cap;
    	d->data[d->head] = val;
    	d->size++;
}

void popBack(Deque *d)
{
    	d->size--;
}

void popFront(Deque *d)
{
    	d->head = (d->head + 1) % d->cap;
    	d->size--;
}

int *readInput(int *n, int *k)
{
    	if(scanf("%d %d", n, k) != 2 || *k < 1 || *k > *n || *n > MAX_N)
        	return NULL;
    	int *arr = malloc(*n * sizeof(int));
    	if(arr == NULL)
        	return NULL;
    	for (int i = 0; i < *n; i++)
    	{
        	if(scanf("%d", &arr[i]) != 1)
       	 	{
            		free(arr);
            		return NULL;
        	}
    	}
    	return arr;
}

bool processWindows(int *arr, int n, int k)
{
    	Deque minQ, maxQ;
    	if(!initDeque(&minQ, k))
        	return false;
    	if (!initDeque(&maxQ, k))
    	{
        	free(minQ.data);
        	return false;
    	}

    	for (int i = 0; i < n; i++)
    	{
        	if (!isEmpty(&minQ) && frontItem(&minQ) <= i - k)
            		popFront(&minQ);
        	if (!isEmpty(&maxQ) && frontItem(&maxQ) <= i - k)
            	popFront(&maxQ);

        	while (!isEmpty(&minQ) && arr[backItem(&minQ)] > arr[i])
            		popBack(&minQ);
        	pushBack(&minQ, i);

        	while (!isEmpty(&maxQ) && arr[backItem(&maxQ)] < arr[i])
            		popBack(&maxQ);
        	pushBack(&maxQ, i);

        	if (i >= k - 1)
        	{
            		int minIdx = frontItem(&minQ);
            		int maxIdx = frontItem(&maxQ);
            		long long diff = (long long)arr[maxIdx] - arr[minIdx];
            		printf("%d %d %d %d %lld\n", arr[minIdx], minIdx, arr[maxIdx], maxIdx, diff);
        	}
    	}

    	free(minQ.data);
    	free(maxQ.data);
    	return true;
}

int main(void)
{
    	int n, k;
    	int *arr = readInput(&n, &k);
    	if (arr == NULL || !processWindows(arr, n, k))
        	printf("Error: Invalid input.\n");
    	free(arr);
    	return 0;
}