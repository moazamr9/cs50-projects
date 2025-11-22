#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

string encryption(char key_upper[], char key_lower[], string input);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        // Check if the key is available or not
        printf("./substitution key\n");
        return 1;
    }
    else if (strlen(argv[1]) != 26)
    {
        // Check if the key is 26 chars
        printf("Key must contain 26 characters\n");
        return 1;
    }
    for (int i = 0; i < 26; i++)
    {
        if (isalpha(argv[1][i]) == 0)
        {
            // Check if the key all chars
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
    }
    // Make a one upper and one lower from the key
    char key_upper[26];
    char key_lower[26];
    for (int i = 0; i < 26; i++)
    {
        key_upper[i] = toupper(argv[1][i]);
        key_lower[i] = tolower(argv[1][i]);
    }
    for (int i = 0; i < 26; i++)
    {
        // Check if there is repeated chars
        char x = key_upper[i];
        for (int j = 0, y = 0; j < 26; j++)
        {
            if (x == key_upper[j])
            {
                y++;
            }
            if (y == 2)
            {
                printf("Key must not contain repeated charaters\n");
                return 1;
            }
        }
    }

    // Getting the plaintext
    string input = get_string("plaintext:  ");

    // Printing output
    string output = encryption(key_upper, key_lower, input);
    printf("ciphertext: %s\n", output);
}

string encryption(char key_upper[], char key_lower[], string input)
{
    // Count the letters of the input
    int count_letters = strlen(input);

    // Check if the letters upper or lower and then encrypt
    for (int i = 0; i < count_letters; i++)
    {
        if (islower(input[i]) != 0)
        {
            input[i] = key_lower[input[i] - 'a'];
        }
        else if (isupper(input[i]) != 0)
        {
            input[i] = key_upper[input[i] - 'A'];
        }
    }
    return input;
}
