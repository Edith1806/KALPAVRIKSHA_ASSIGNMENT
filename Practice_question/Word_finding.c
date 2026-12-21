#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX 10

bool isLowerWord(const char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] < 'a' || s[i] > 'z')
            return false;
    }
    return true;
}

bool GridInput(char grid[MAX][MAX + 1], int *r, int *c)
{
    if (scanf("%d %d", r, c) != 2)
        return false;
    if (*r < 1 || *r > MAX || *c < 1 || *c > MAX)
        return false;

    char temp[32];
    for (int i = 0; i < *r; i++)
    {
        if (scanf("%31s", temp) != 1)
            return false;
        if ((int)strlen(temp) != *c || !isLowerWord(temp))
            return false;
        strcpy(grid[i], temp);
    }
    return true;
}

bool WordsRead(char words[MAX][MAX + 1], int *k)
{
    if (scanf("%d", k) != 1)
        return false;
    if (*k < 1 || *k > MAX)
        return false;

    char temp[32];
    for (int i = 0; i < *k; i++)
    {
        if (scanf("%31s", temp) != 1)
            return false;
        int len = (int)strlen(temp);
        if (len < 1 || len > MAX || !isLowerWord(temp))
            return false;
        strcpy(words[i], temp);
    }
    return true;
}

bool HorizontalMatch(char grid[MAX][MAX + 1], int r, int c, int cols, const char *word)
{
    int len = (int)strlen(word);
    if (c + len > cols)
        return false;
    for (int i = 0; i < len; i++)
    {
        if (grid[r][c + i] != word[i])
            return false;
    }
    return true;
}

bool VerticalMatch(char grid[MAX][MAX + 1], int r, int c, int rows, const char *word)
{
    int len = (int)strlen(word);
    if (r + len > rows)
        return false;
    for (int i = 0; i < len; i++)
    {
        if (grid[r + i][c] != word[i])
            return false;
    }
    return true;
}

void searchWord(char grid[MAX][MAX + 1], int rows, int cols, const char *word)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (HorizontalMatch(grid, i, j, cols, word))
            {
                printf("%s: Found at (%d,%d) Horizontal\n", word, i + 1, j + 1);
                return;
            }
            if (VerticalMatch(grid, i, j, rows, word))
            {
                printf("%s: Found at (%d,%d) Vertical\n", word, i + 1, j + 1);
                return;
            }
        }
    }
    printf("%s: Not Found\n", word);
}

int main(void)
{
    char grid[MAX][MAX + 1];
    char words[MAX][MAX + 1];
    int rows, cols, k;

    if (!GridInput(grid, &rows, &cols) || !WordsRead(words, &k))
    {
        printf("Error: Invalid input.\n");
        return 0;
    }

    for (int i = 0; i < k; i++)
        searchWord(grid, rows, cols, words[i]);

    return 0;
}