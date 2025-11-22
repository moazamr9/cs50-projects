#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
bool check_cycle(int winner, int loser);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        // Check if it found.
        if (strcmp(name, candidates[i]) == 0)
        {
            // Save the rank of the candidate.
            ranks[rank] = i;

            // Exiting the function.
            return true;
        }
    }

    // If the name is wrong.
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    // Looping through the voter preferences.
    for (int i = 0; i < candidate_count; i++)
    {
        // Looping through all conditions of each preference.
        for (int j = i + 1; j < candidate_count; j++)
        {
            // Adding one to the preferences.
            preferences[ranks[i]][ranks[j]]++;
        }
    }

    // Exiting the function.
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    // Looping over all preferences.
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            // Checking how is the winner and loser.
            if (preferences[i][j] > preferences[j][i])
            {
                // Making a pair for the winner and loser first condition.
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
            else if (preferences[i][j] < preferences[j][i])
            {
                // Making a pair for the winner and loser second condition.
                pairs[pair_count].winner = j;
                pairs[pair_count].loser = i;
                pair_count++;
            }

            // If tie do nothing.
        }
    }
    // Exit function.
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    // Make a variable to be able to know is there any swaps made or the list already sorted.
    int swaps = 0;

    // Loop over all pairs
    for (int i = 0; i < pair_count - 1; i++)
    {
        // Record the stringth of the winning.
        int win_stringth1 = preferences[pairs[i].winner][pairs[i].loser] -
                            preferences[pairs[i].loser][pairs[i].winner];
        int win_stringth2 = preferences[pairs[i + 1].winner][pairs[i + 1].loser] -
                            preferences[pairs[i + 1].loser][pairs[i + 1].winner];

        // Compair the pairs
        if (win_stringth1 < win_stringth2)
        {
            // Save the two variables in different variables to be able to swap them.
            pair pair1 = pairs[i];
            pair pair2 = pairs[i + 1];

            // Swapping the two pairs.
            pairs[i] = pair2;
            pairs[i + 1] = pair1;

            // increasing swaps variable.
            swaps++;
        }
    }

    // Exiting function and recursion.
    if (swaps == 0)
    {
        return;
    }

    // Making a recursive function.
    else
    {
        sort_pairs();
    }
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    // Loop over all pairs.
    for (int i = 0; i < pair_count; i++)
    {
        // check for the adding won't create a cycle.
        if (!check_cycle(pairs[i].winner, pairs[i].loser))
        {
            // Lock the pair.
            locked[pairs[i].winner][pairs[i].loser] = true;
        }
        // If it will make cycle don't do anything.
    }
    // Exit function.
    return;
}

// Check if there is a cyrcle or no for the locking pair.
bool check_cycle(int winner, int loser)
{
    // Base case
    if (winner == loser)
    {
        // Cycle, exit.
        return true;
    }

    for (int i = 0; i < candidate_count; i++)
    {
        // Check all edges from loser.
        if (locked[loser][i] == true)
        {
            // Recursive case
            if (check_cycle(winner, i) == true)
            {
                // There is a cycle.
                return true;
            }
        }
    }

    // No cycle and exit.
    return false;
}

// Print the winner of the election
void print_winner(void)
{
    // TODO
    // Loop over all condidates.
    for (int i = 0; i < candidate_count; i++)
    {
        // Make a variable to know that if there is an arrow pointing at the candidate.
        int x = 0;

        // Loop over all condition for the condidate.
        for (int j = 0; j < candidate_count; j++)
        {
            // Check if the condidate has an arrow pointing at him.
            if (locked[j][i] == true)
            {
                // This is not the winner.
                // Adding one to the x to know that there is an edge pointing to him.
                x++;
            }
        }

        // print the winner
        if (x == 0)
        {
            printf("%s\n", candidates[i]);
        }
    }
    return;
}
