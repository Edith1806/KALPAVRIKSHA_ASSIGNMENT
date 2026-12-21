#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DIM 10
#define MAX_NAME 15
#define MAX_BOOK 200

typedef struct Node
{
    char name[MAX_NAME + 1];
    int seats;
    struct Node *next;
}Node;

typedef struct
{
    char name[MAX_NAME + 1];
    int row, col, seats;
    bool active;
}Booking;

typedef struct
{
    char map[MAX_DIM][MAX_DIM];
    int rows, cols;
    Booking bookings[MAX_BOOK];
    Node *front, *rear;
}Cinema;

void initCinema(Cinema *c, int rows, int cols)
{
    c->rows = rows;
    c->cols = cols;
    c->front = c->rear = NULL;

    for(int i = 0; i < rows; i++)
        for(int j = 0; j < cols; j++)
            c->map[i][j] = '.';

    for(int i = 0; i < MAX_BOOK; i++)
        c->bookings[i].active = false;
}

bool findSeats(Cinema *c, int n, int *row, int *col)
{
    for(int i = 0; i < c->rows; i++)
    {
        int count = 0;

        for(int j = 0; j < c->cols; j++)
        {
            if(c->map[i][j] == '.')
                count++;
            else
                count = 0;

            if(count == n)
            {
                *row = i;
                *col = j - n + 1;
                return true;
            }
        }
    }
    return false;
}

int findBooking(Cinema *c, char *name)
{
    for(int i = 0; i < MAX_BOOK; i++)
        if(c->bookings[i].active &&
            strcmp(c->bookings[i].name, name) == 0)
            return i;

    return -1;
}

bool isWaiting(Cinema *c, char *name)
{
    for(Node *p = c->front; p != NULL; p = p->next)
        if(strcmp(p->name, name) == 0)
            return true;

    return false;
}

bool assignSeats(Cinema *c, char *name, int n, int row, int col)
{
    int i;

    for(i = 0; i < MAX_BOOK; i++)
        if(!c->bookings[i].active)
            break;

    if(i == MAX_BOOK)
        return false;

    strcpy(c->bookings[i].name, name);
    c->bookings[i].row = row;
    c->bookings[i].col = col;
    c->bookings[i].seats = n;
    c->bookings[i].active = true;

    for(int j = 0; j < n; j++)
        c->map[row][col + j] = '#';

    return true;
}

bool enqueue(Cinema *c, char *name, int n)
{
    Node *newNode = malloc(sizeof(Node));

    if(newNode == NULL)
        return false;

    strcpy(newNode->name, name);
    newNode->seats = n;
    newNode->next = NULL;

    if(c->rear == NULL)
        c->front = c->rear = newNode;
    else
    {
        c->rear->next = newNode;
        c->rear = newNode;
    }

    return true;
}

void dequeue(Cinema *c)
{
    if(c->front == NULL)
        return;

    Node *temp = c->front;
    c->front = temp->next;

    if(c->front == NULL)
        c->rear = NULL;

    free(temp);
}

void printBooking(char *name, int row, int col, int n)
{
    printf("%s %c%d", name, 'A' + row, col + 1);

    if(n > 1)
        printf("-%c%d", 'A' + row, col + n);

    printf("\n");
}

bool processWaitingList(Cinema *c)
{
    while(c->front != NULL)
    {
        int row, col;
        Node *p = c->front;

        if(!findSeats(c, p->seats, &row, &col))
            break;

        if(!assignSeats(c, p->name, p->seats, row, col))
            return false;

        printf("Booked from waitlist: ");
        printBooking(p->name, row, col, p->seats);

        dequeue(c);
    }

    return true;
}

bool bookSeats(Cinema *c, char *name, int n)
{
    if(findBooking(c, name) != -1 || isWaiting(c, name))
    {
        printf("Error: Duplicate booking.\n");
        return true;
    }

    int row, col;

    if(findSeats(c, n, &row, &col))
    {
        if(!assignSeats(c, name, n, row, col))
            return false;

        printf("Booked: ");
        printBooking(name, row, col, n);
    }
    else
    {
        if(!enqueue(c, name, n))
            return false;

        printf("Waitlisted: %s\n", name);
    }

    return true;
}

bool cancelBooking(Cinema *c, char *name)
{
    int idx = findBooking(c, name);

    if(idx != -1)
    {
        Booking *b = &c->bookings[idx];

        for(int j = 0; j < b->seats; j++)
            c->map[b->row][b->col + j] = '.';

        b->active = false;

        printf("Cancelled: %s\n", name);

        return processWaitingList(c);
    }

    Node *prev = NULL;
    Node *cur = c->front;

    while(cur != NULL)
    {
        if(strcmp(cur->name, name) == 0)
        {
            if(prev == NULL)
                c->front = cur->next;
            else
                prev->next = cur->next;

            if(cur == c->rear)
                c->rear = prev;

            free(cur);

            printf("Removed from waitlist: %s\n", name);
            return processWaitingList(c);
        }

        prev = cur;
        cur = cur->next;
    }

    printf("Error: Booking not found.\n");
    return true;
}

void showMap(Cinema *c)
{
    printf("Seat Map:\n");

    for(int i = 0; i < c->rows; i++)
        printf("%c %.*s\n", 'A' + i, c->cols, c->map[i]);
}

void showWaitingList(Cinema *c)
{
    if(c->front == NULL)
    {
        printf("Waitlist: empty\n");
        return;
    }

    printf("Waitlist:");

    for(Node *p = c->front; p != NULL; p = p->next)
        printf(" %s(%d)", p->name, p->seats);

    printf("\n");
}

bool validName(char *s)
{
    int len = strlen(s);

    if(len < 1 || len > MAX_NAME)
        return false;

    for(int i = 0; s[i]; i++)
        if(!((s[i] >= 'A' && s[i] <= 'Z') ||
              (s[i] >= 'a' && s[i] <= 'z')))
            return false;

    return true;
}

int main()
{
    Cinema c;
    int rows, cols;

    if(scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_DIM ||
        cols < 1 || cols > MAX_DIM)
    {
        printf("Error: Invalid input.\n");
        return 0;
    }

    initCinema(&c, rows, cols);

    char command[10], name[MAX_NAME + 1];
    int n;
    while(scanf("%9s", command) == 1)
    {
        if(strcmp(command, "B") == 0)
        {
            if(scanf("%15s %d", name, &n) != 2 ||
                !validName(name) || n < 1 || n > cols)
            {
                printf("Error: Invalid input.\n");
                continue;
            }

            if(!bookSeats(&c, name, n))
                break;
        }
        else if(strcmp(command, "X") == 0)
        {
            if(scanf("%15s", name) != 1 || !validName(name))
            {
                printf("Error: Invalid input.\n");
                continue;
            }

            if(!cancelBooking(&c, name))
                break;
        }
        else if(strcmp(command, "M") == 0)
            showMap(&c);
        else if(strcmp(command, "W") == 0)
            showWaitingList(&c);
        else if(strcmp(command, "E") == 0)
            break;
        else
            printf("Error: Invalid input.\n");
    }
    while(c.front != NULL)
        dequeue(&c);

    return 0;
}