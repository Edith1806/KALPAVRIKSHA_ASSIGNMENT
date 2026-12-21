#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_N 100000
#define MAX_T 10
#define MAX_S 1000

typedef struct
{
    int *data;
    int front;
    int rear;
    int count;
    int capacity;
    int remaining;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
}Buffer;

typedef struct
{
    int *arr;
    int start;
    int end;
}ProducerArg;

typedef struct
{
    int count;
    long long sum;
}ConsumerArg;

Buffer buf;

bool initializeBuffer(int capacity, int total)
{
    buf.data = malloc(capacity * sizeof(int));
    if (buf.data == NULL)
        return false;
    buf.front = 0;
    buf.rear = 0;
    buf.count = 0;
    buf.capacity = capacity;
    buf.remaining = total;
    pthread_mutex_init(&buf.lock, NULL);
    pthread_cond_init(&buf.not_full, NULL);
    pthread_cond_init(&buf.not_empty, NULL);
    return true;
}

void destroyBuffer(void)
{
    pthread_mutex_destroy(&buf.lock);
    pthread_cond_destroy(&buf.not_full);
    pthread_cond_destroy(&buf.not_empty);
    free(buf.data);
}

void insert(int value)
{
    pthread_mutex_lock(&buf.lock);
    while (buf.count == buf.capacity)
        pthread_cond_wait(&buf.not_full, &buf.lock);

    buf.data[buf.rear] = value;
    buf.rear = (buf.rear + 1) % buf.capacity;
    buf.count++;
    pthread_cond_signal(&buf.not_empty);
    pthread_mutex_unlock(&buf.lock);
}

bool removeItem(int *value)
{
    pthread_mutex_lock(&buf.lock);
    while (buf.count == 0 && buf.remaining > 0)
        pthread_cond_wait(&buf.not_empty, &buf.lock);
    if (buf.count == 0)
    {
        pthread_mutex_unlock(&buf.lock);
        return false;
    }
    *value = buf.data[buf.front];
    buf.front = (buf.front + 1) % buf.capacity;
    buf.count--;
    buf.remaining--;
    pthread_cond_signal(&buf.not_full);
    if (buf.remaining == 0)
        pthread_cond_broadcast(&buf.not_empty);
    pthread_mutex_unlock(&buf.lock);
    return true;
}

void *produce(void *arg)
{
    ProducerArg *p = (ProducerArg *)arg;
    for (int i = p->start; i < p->end; i++)
        insert(p->arr[i]);
    return NULL;
}

void *consume(void *arg)
{
    ConsumerArg *c = (ConsumerArg *)arg;
    int value;
    while (removeItem(&value))
    {
        c->count++;
        c->sum += value;
    }
    return NULL;
}

int *readInput(int *n, int *p, int *c, int *s)
{
    if (scanf("%d %d %d %d", n, p, c, s) != 4)
        return NULL;
    if (*n < 1 || *n > MAX_N || *p < 1 || *p > MAX_T || *c < 1 || *c > MAX_T || *s < 1 || *s > MAX_S)
        return NULL;
    int *arr = malloc(*n * sizeof(int));
    if (arr == NULL)
        return NULL;
    for (int i = 0; i < *n; i++)
    {
        if (scanf("%d", &arr[i]) != 1 || arr[i] <= 0)
        {
            free(arr);
            return NULL;
        }
    }
    return arr;
}

bool runThreads(int *arr, int n, int p, int c, int s, int *total, long long *sum)
{
    if (!initializeBuffer(s, n))
        return false;
    pthread_t prod[MAX_T], cons[MAX_T];
    ProducerArg pargs[MAX_T];
    ConsumerArg cargs[MAX_T];
    int base = n / p;
    int extra = n % p;
    int pos = 0;

    for (int i = 0; i < p; i++)
    {
        pargs[i].arr = arr;
        pargs[i].start = pos;
        pos += base + (i < extra ? 1 : 0);
        pargs[i].end = pos;
        if (pthread_create(&prod[i], NULL, produce, &pargs[i]) != 0)
            return false;
    }

    for (int i = 0; i < c; i++)
    {
        cargs[i].count = 0;
        cargs[i].sum = 0;
        if (pthread_create(&cons[i], NULL, consume, &cargs[i]) != 0)
            return false;
    }

    for (int i = 0; i < p; i++)
        pthread_join(prod[i], NULL);
    for (int i = 0; i < c; i++)
        pthread_join(cons[i], NULL);
    *total = 0;
    *sum = 0;
    for (int i = 0; i < c; i++)
    {
        *total += cargs[i].count;
        *sum += cargs[i].sum;
    }

    destroyBuffer();
    return true;
}

int main(void)
{
    int no_elements_process, producer_threads, consumer_threads, shared_buffer_cap;
    int *arr = readInput(&no_elements_process, &producer_threads, &consumer_threads, &shared_buffer_cap);
    if (arr == NULL)
    {
        printf("Error: Invalid input.\n");
        return 0;
    }
    int total;
    long long sum;
    if (runThreads(arr, no_elements_process, producer_threads, consumer_threads, shared_buffer_cap, &total, &sum))
    {
        printf("Total elements consumed: %d\n", total);
        printf("Sum of elements: %lld\n", sum);
    }
    else
        printf("Error: Invalid input.\n");

    free(arr);
    return 0;
}