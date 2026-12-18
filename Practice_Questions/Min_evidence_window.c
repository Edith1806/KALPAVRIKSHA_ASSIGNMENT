#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LEN 200000

bool isValid(const char *s, int len)
{
    if (len < 1 || len > MAX_LEN)
        return false;
   for (int i = 0; i < len; i++)
    {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
            return false;
   }
    return true;
}

bool findWindow(const char *s, int s_len, const char *t, int t_len,
                int *start, int *end)
{
     if (s_len < t_len)
        return false;

      int freq[256] = {0};
     for (int i = 0; i < t_len; i++)
        freq[t[i]]++;
    int missing = t_len;
    int l = 0;
    int best_len = s_len + 1;
    int best_start = -1;

    for (int r = 0; r < s_len; r++)
     {
        char rc = s[r];
        if (freq[rc] > 0)
            missing--;
        freq[rc]--;
        while (missing == 0)
        {
            int len = r - l + 1;
            if (len < best_len)
            {
                best_len = len;
                best_start = l;
            }
            char lc = s[l];
            freq[lc]++;
            if (freq[lc] > 0)
                missing++;
            l++;
        }
    }
    if (best_start == -1)
        return false;
    *start = best_start;
    *end = best_start + best_len - 1;
    return true;
}

int readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return -1;
    int n = (int)strlen(buf);
    while (n > 0 && buf[n - 1] == '\n')
        buf[--n] = '\0';
    return n;
}

int main(void)
{
    int size = MAX_LEN + 3;
    char *s = malloc(size);
    char *t = malloc(size);
    if (s == NULL || t == NULL)
    {
        free(s);
        free(t);
        printf("Error: Invalid input.\n");
        return 0;
    }
    int s_len = readLine(s, size);
    int t_len = readLine(t, size);
    if (s_len < 0 || t_len < 0 || !isValid(s, s_len) || !isValid(t, t_len))
    {
        printf("Error: Invalid input.\n");
        free(s);
        free(t);
        return 0;
    }

    int start, end;
    if (findWindow(s, s_len, t, t_len, &start, &end))
    {
        printf("%d %d\n", start, end);
        fwrite(s + start, 1, end - start + 1, stdout);
        printf("\n");
    }
    else
    {
        printf("NOT FOUND\n");
    }
    free(s);
    free(t);
    return 0;
}