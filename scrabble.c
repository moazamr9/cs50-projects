#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

void check_winner(string answer1, string answer2);
int count_score(string word);

int main(void)
{
    string input1 = get_string("Player 1: ");
    string input2 = get_string("Player 2: ");
    check_winner(input1, input2);
}

void check_winner(string answer1, string answer2)
{
    // passing score values
    int score1 = count_score(answer1);
    int score2 = count_score(answer2);

    // comparing scores and knowing the winner
    if (score1 > score2)
    {
        printf("Player 1 wins!");
    }
    else if (score1 < score2)
    {
        printf("Player 2 wins!");
    }
    else
    {
        printf("Tie!");
    }
}

int count_score(string word)
{
    int scores[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    int length = strlen(word);
    int score = 0;

    // All letters to upper to make it easy to know score of each letter and exept other chars
    for (int i = 0; i < length; i++)
    {
        if (isalpha(word[i]) != 0)
        {
            word[i] = toupper(word[i]);
        }
    }
    for (int i = 0; i < length; i++)
    {
        // counting score of each player
        if (isalpha(word[i]) != 0)
        {
            int x = word[i] - 'A';
            score += scores[x];
        }
    }
    return score;
}
