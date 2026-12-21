#include <stdio.h>
#define N 4

int maze[N][N] = {
    {0, 0, 1, 0},
    {1, 0, 1, 0},
    {0, 0, 0, 0},
    {1, 1, 1, 0}};

int solve(int row, int col)
{
    if (row < 0 || row >= N || col < 0 || col >= N)
    {
        return 0;
    }
    if (maze[row][col] != 0)
    {
        return 0;
    }
    maze[row][col] = 2;
    if (row == N - 1 && col == N - 1)
        return 1;

    if (solve(row - 1, col))
        return 1;
    if (solve(row + 1, col))
        return 1;
    if (solve(row, col - 1))
        return 1;
    if (solve(row, col + 1))
        return 1;
    maze[row][col] = 0;
    return 0;
}

void displayMaze()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (maze[i][j] == 1)
            {
                printf("# ");
            }
            else if (maze[i][j] == 2)
            {
                printf("* ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }

    int main()
    {
        if (solve(0, 0))
        {
            printf("path found!\n");
        }
        else
        {
            printf("No path!\n");
        }

        return 0;
    }