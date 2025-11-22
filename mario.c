#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int num;
    do
    {
        num = get_int("Height: ");
    }
    while (num < 1 || num > 8);
    for (int i = 0; i < num; i++)
    {
        for (int j = 0; j < num - i - 1; j++)
        {
            printf(" ");
        }
        for (int k = num + 1 + i; k > num; k--)
        {
            printf("#");
        }
        printf("  ");
        for (int s = num + 1 + i; s > num; s--)
        {
            printf("#");
        }
        printf("\n");
    }
}
