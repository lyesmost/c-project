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
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (maze[i][j] != 0)
            {
                return 0;
            }
        }
    }

    maze[row][col] = 2;

}
int main()
{

    return 0;
}