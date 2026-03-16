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
void print_winner(void);
bool loop_check(int, int);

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
        if (strcmp(name, candidates[i]) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count - 1; i++)
    {
        for (int l = i + 1; l < candidate_count; l++)
        {
            preferences[ranks[i]][ranks[l]] += 1;
        }
    }
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    int z = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        for (int l = i; l < candidate_count; l++)
        {
            if (preferences[i][l] - preferences[l][i] != 0)
            {
                if (preferences[i][l] > preferences[l][i])
                {
                    pairs[z].winner = i;
                    pairs[z].loser = l;
                    z++;
                }
                else
                {
                    pairs[z].winner = l;
                    pairs[z].loser = i;
                    z++;
                }
            }
        }
    }
    pair_count = z;
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{

    for (int i = 0; i < pair_count; i++)
    {
        int tracker = 0;
        int highest = preferences[pairs[0].winner][pairs[0].loser];
        int exception = i;
        for (int l = i + 1; l < pair_count; l++)
        {
            if (highest < preferences[pairs[l].winner][pairs[l].loser])
            {
                highest = preferences[pairs[l].winner][pairs[l].loser];
                tracker = l;
            }
        }
        if (tracker == 0 && exception != 0)
            break;
        pair highest_pair = pairs[tracker];
        pair temporary = pairs[i];
        pairs[i] = highest_pair;
        pairs[tracker] = temporary;
    }
    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        int winner = pairs[i].winner;
        int loser = pairs[i].loser;
        if (loop_check(winner, loser) == false)
        {
            locked[winner][loser] = true;
        }
    }
    return;
}

// Print the winner of the election
void print_winner(void)
{
    int tracker = 0;
    string winner = "";
    for (int i = 0; i < candidate_count; i++)
    {
        tracker = 0;
        for (int l = 0; l < candidate_count; l++)
        {
            if (locked[l][i] == false)
            {
                tracker++;
            }
        }
        if (tracker == candidate_count)
        {
            winner = candidates[i];
        }
    }
    printf("%s\n", winner);

    return;
}

bool loop_check(int winner, int loser)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[loser][i] == true)
        {
            if (i == winner)
            {
                return true;
            }
            else if (loop_check(winner, i) == true)
            {
                return true;
            }
        }
    }
    return false;
}
