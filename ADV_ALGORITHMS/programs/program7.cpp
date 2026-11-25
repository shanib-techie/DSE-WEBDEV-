#include <iostream>
#include <string>
using namespace std;

// Function to create LPS array
void computeLPS(string pattern, int lps[])
{
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < pattern.length())
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
            {
                len = lps[len - 1];
            }
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// KMP pattern searching function
void KMPsearch(string text, string pattern)
{
    int n = text.length();
    int m = pattern.length();

    int lps[m];

    computeLPS(pattern, lps);

    int i = 0;
    int j = 0;
    bool found = false;

    while (i < n)
    {
        if (text[i] == pattern[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            cout << "Pattern found at index "
                 << i - j << endl;

            found = true;
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j])
        {
            if (j != 0)
            {
                j = lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }

    if (!found)
    {
        cout << "Pattern not found in the text.";
    }
}

int main()
{
    string text, pattern;

    cout << "Enter the text: ";
    getline(cin, text);

    cout << "Enter the pattern to search: ";
    getline(cin, pattern);

    KMPsearch(text, pattern);

    return 0;
}