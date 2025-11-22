#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

float calc_level(string text);
void print_level(float level);

int main(void)
{
    string text = get_string("Text: ");
    float level = calc_level(text);
    print_level(level);
}

float calc_level(string text)
{
    // Declare all vars
    int letters = 0;
    int words = 1;
    int sentences = 0;
    int chars = strlen(text);
    for (int i = 0; i < chars; i++)
    {
        // Check if it was alpha bofore because alpha is the most one repeated
        if (isalpha(text[i]) != 0)
        {
            letters++;
        }

        // Then check if it is a space "word" second most one repeated
        else if (text[i] == ' ')
        {
            words++;
        }

        // Lastly the centences least one used
        else if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentences++;
        }
    }

    // Calc the index and return it to main
    float L = (float) letters / (float) words * 100;
    float S = (float) sentences / (float) words * 100;
    float index = 0.0588 * L - 0.296 * S - 15.8;
    return index;
}

void print_level(float level)
{
    // Round the level to the nearest int then print the level
    level = (int) round(level);

    // Check the 16+ and before 1 cases and print the level
    if (level > 15)
    {
        printf("Grade 16+\n");
    }
    else if (level < 1)
    {
        printf("Before Grade 1\n");
    }
    else
    {
        printf("Grade %i\n", (int) level);
    }
}
