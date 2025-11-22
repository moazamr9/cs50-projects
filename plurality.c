#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Define the max number of candidates.
#define MAX 9

// Define the candidate variable.
typedef struct
{
    string name;
    int votes;
} candidate;

// Array of candidate variable.
candidate candidates[MAX];

// Number of candidates.
int candidate_count;

bool vote(string name);
void print_winner(void);

int main(int argc, string argv[])
{
    // Make sure that candidates are found and up to 9.
    if (argc < 2)
    {
        printf("Usage: plurality [candidate ...]\n");
        return 1;
    }

    // Store candidates number in the variable.
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }

    // Store condidates names in candidates list.
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    // Getting the number of the voters.
    int voter_count = get_int("Number of voters: ");

    // Making the vote.
    for (int i = 0; i < voter_count; i++)
    {
        // Getting the vote name from the user.
        string name = get_string("Vote: ");

        // Processing the vote.
        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    // Final step printing winner.
    print_winner();
}

bool vote(string name)
{
    // Chick if the name is found in the list.
    for (int i = 0; i < candidate_count; i++)
    {
        // Compair name with each element of the list.
        if (strcmp(name, candidates[i].name) == 0)
        {
            // Adding one the the score of the candidate.
            candidates[i].votes++;

            // Exit.
            return true;
        }
    }

    // Didn't find the name Exit.
    return false;
}

void print_winner(void)
{
    // Saving the biggest value of votes.
    int max = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes > max)
        {
            max = candidates[i].votes;
        }
    }

    // Printing the owner or owners of the highest votes.
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == max)
        {
            printf("%s\n", candidates[i].name);
        }
    }
    return;
}
