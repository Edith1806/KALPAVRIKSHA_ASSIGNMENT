
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>

#define MAX_INPUT_LEN 10000
#define MAX_CHAR_LEN 100000
#define MAX_COUNT 100000
#define MAX_DEPTH 10000

typedef struct Frame
{
    int count;
    char *previous_string;
    int previous_length;
    int previous_capacity;
}Frame;

char *createBuffer(int *length, int *capacity)
{
    *length = 0;
    *capacity = 16;
    char *buffer = malloc(*capacity * sizeof(char));
    if(buffer == NULL)
        return NULL;
    buffer[0] = '\0';
    return buffer;
}

int appendBuffer(char **buffer, int *length, int *capacity, const char *str, int text_length)
{
    if(text_length < 0 || text_length > MAX_CHAR_LEN - *length)
        return -1;

    int required = *length + text_length + 1;
    if(required > *capacity)
    {
        int new_cap = *capacity;
        while(new_cap < required)
            new_cap *= 2;

        char *temp = realloc(*buffer, new_cap * sizeof(char));
        if(temp == NULL)
            return -1;
        *buffer = temp;
        *capacity = new_cap;
    }

    memcpy(*buffer + *length, str, text_length);
    *length += text_length;
    (*buffer)[*length] = '\0';

    return 0;
}

char *repeatBuffer(const char *buffer, int length, int count, int *new_length)
{
    if(count < 1 || count > MAX_COUNT)
        return NULL;
    if(length > MAX_CHAR_LEN / count)
        return NULL;

    int result_length = length * count;
    char *result = malloc((result_length + 1) * sizeof(char));
    if(result == NULL)
        return NULL;
    for(int i = 0; i < count; i++)
        memcpy(result + (size_t)i * length, buffer, length);
    result[result_length] = '\0';
    *new_length = result_length;
    return result;
}

char *decodeInput(char *input, int *output_len)
{
    if(input == NULL || output_len == NULL)
        return NULL;
    *output_len = 0;
    int n = strlen(input);
    int capacity = 16;
    int top = 0;

    Frame *stack = malloc(capacity * sizeof(Frame));
    if(stack == NULL)
        return NULL;
    int len, cap;
    char *curr = createBuffer(&len, &cap);
    if(curr == NULL)
    {
        free(stack);
        return NULL;
    }

    int i = 0;
    while(i < n)
    {
        char c = input[i];

        if(c >= 'a' && c <= 'z')
        {
            if(appendBuffer(&curr, &len, &cap, &c, 1) != 0)
                goto fail;

            i++;
        }
        else if(c >= '0' && c <= '9')
        {
            if(c == '0')
                goto fail;

            long num = 0;

            while(i < n && input[i] >= '0' && input[i] <= '9')
            {
                int digit = input[i] - '0';

                if(num > (MAX_COUNT - digit) / 10)
                    goto fail;

                num = num * 10 + digit;
                i++;
            }

            if(i >= n || input[i] != '[')
                goto fail;

            if(top >= MAX_DEPTH)
                goto fail;

            if(top == capacity)
            {
                int new_capacity = capacity * 2;

                if(new_capacity > MAX_DEPTH)
                    new_capacity = MAX_DEPTH;

                Frame *temp = realloc(stack, new_capacity * sizeof(Frame));

                if(temp == NULL)
                    goto fail;

                stack = temp;
                capacity = new_capacity;
            }

            stack[top].count = num;
            stack[top].previous_string = curr;
            stack[top].previous_length = len;
            stack[top].previous_capacity = cap;
            top++;

            curr = createBuffer(&len, &cap);

            if(curr == NULL)
                goto fail;
            i++;
        }
        else if(c == ']')
        {
            if(top == 0 || len == 0)
                goto fail;

            Frame f = stack[--top];

            int rep_len;
            char *rep = repeatBuffer(curr, len, f.count, &rep_len);

            if(rep == NULL)
            {
                free(f.previous_string);
                goto fail;
            }

            if(appendBuffer(&f.previous_string, &f.previous_length,
                            &f.previous_capacity, rep, rep_len) != 0)
            {
                free(rep);
                free(f.previous_string);
                goto fail;
            }

            free(rep);
            free(curr);

            curr = f.previous_string;
            len = f.previous_length;
            cap = f.previous_capacity;
            i++;
        }
        else
        {
            goto fail;
        }
    }

    if(top != 0 || len == 0)
        goto fail;

    free(stack);
    *output_len = len;
    return curr;

fail:
    free(curr);
    for(int j = 0; j < top; j++)
        free(stack[j].previous_string);
    free(stack);
    return NULL;
}

bool getInput(char input[])
{
    if(fgets(input, MAX_INPUT_LEN + 2, stdin) == NULL)
        return false;
    int len = strlen(input);
    if(len > 0 && input[len - 1] == '\n')
        input[--len] = '\0';
    if(len > 0 && input[len - 1] == '\r')
        input[--len] = '\0';
    if(len == 0 || len > MAX_INPUT_LEN)
        return false;

    return true;
}

int main(void)
{
    char input[MAX_INPUT_LEN + 2];
    int out_len = 0;
    if(!getInput(input))
    {
        printf("Error: Invalid Input.\n");
        return 1;
    }
    char *decoded = decodeInput(input, &out_len);
    if(decoded == NULL)
    {
        printf("Error: Invalid Input.\n");
        return 1;
    }
    printf("%s\n", decoded);
    free(decoded);
    return 0;
}
