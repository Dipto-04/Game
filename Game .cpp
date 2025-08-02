#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <string>

using namespace std;

const int MAX_TRIES = 10;
const int MAX_POINTS = 100;
int letterFill(char, string, string&);

int main()
{
    string name;
    char letter;
    int num_of_wrong_guesses = 0;
    int points = MAX_POINTS;
    string hint;

    string word;
    vector<string> words;

    // Read words from the file
    ifstream file("words.txt");
    if (!file) {
        cerr << "Error opening words file!" << endl;
        return 1;
    }

    string line;
    while (getline(file, line)) {
        words.push_back(line);
    }

    file.close();

    srand(time(NULL));
    int n = rand() % words.size();
    word = words[n];

    switch (n)
    {
    case 0: //  if Mexico is guessing word , show this hint
        hint = "Hint: This country shares a border with the USA";
        break;

    case 1: //france
        hint = "Hint: This country has the Eiffel tower";
        break;

    case 2: //italy
        hint = "Hint: This country has the city called Rome";
        break;

    case 3: //southafrica
        hint = "Hint: The country in which Nelson Mandela was born (Do not enter a space for this one)";
        break;

    case 4: //japan
        hint = "Hint: The country in which anime was created";
        break;

    case 5: //australia
        hint = "Hint: This country has kangaroos";
        break;

    case 6: //egypt
        hint = "Hint: This country has giant pyramids";
        break;

    case 7: //singapore
        hint = "Hint: This country has an amazing airport called Changi Airport";
        break;

    case 8: //china
        hint = "Hint: This country has a place called Beijing.";
        break;

    case 9: //turkey
        hint = "Hint: This country has a place called Istanbul.";
        break;
    }

    string unknown(word.length(), '_'); // display _ for each letter of the word

    // Welcome message
    cout << "\n\nWelcome to the guessing game...Guess a country Name";
    cout << "\n\nEach letter is represented by a star.";
    cout << "\n\nYou have to type only one letter in one try";
    cout << "\n\nYou have " << MAX_TRIES << " tries to try and guess the word.";
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

    while (num_of_wrong_guesses < MAX_TRIES)
    {
        cout << endl << hint << endl;
        cout << "\n\n" << unknown;  // show current state of guessed word

        cout << "\n\nGuess a letter: ";
        cin >> letter;

        if (letterFill(letter, word, unknown) == 0)
        {
            cout << endl << "\n Whoops! That letter isn't in there!" << endl;
            num_of_wrong_guesses++; // increase wrong guesses
            points -= 10; // decrease points
        }
        else
        {
            cout << endl << "\nYou found a letter!" << endl;
        }

        cout << "\nYou have " << MAX_TRIES - num_of_wrong_guesses << " guesses left." << endl;
        cout << "Your current points: " << points << endl;

        // Check if the word has been completely guessed
        if (word == unknown)
        {
            cout << word << endl; // final output
            cout << "\nYeah! You got it!" << endl;
            cout << "Your final points: " << points << endl; // show final points
            break;
        }
    }

    if (num_of_wrong_guesses == MAX_TRIES)
    {
        cout << "\nSorry, you lose." << endl;
        cout << "\nThe word was " << word << endl;
        cout << "Your final points: " << points << endl; // show final points
    }

    return 0;
}

int letterFill(char guess, string secretword, string &guessword)
{
    int i;
    int matches = 0;
    int len = secretword.length();
    for (i = 0; i < len; i++)
    {
        // same letter type again
        if (guess == guessword[i])
            return 0;
        // if guess right letter , then next letter position
        if (guess == secretword[i])
        {
            guessword[i] = guess;
            matches++;
        }
    }

    return matches;
}

