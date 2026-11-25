#include <iostream>
using namespace std;

struct TrieNode
{
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode()
    {
        isEndOfWord = false;

        for (int i = 0; i < 26; i++)
        {
            children[i] = NULL;
        }
    }
};

// Insert a word into Trie
void insert(TrieNode* root, string word)
{
    TrieNode* current = root;

    for (int i = 0; i < word.length(); i++)
    {
        int index = word[i] - 'a';

        if (current->children[index] == NULL)
        {
            current->children[index] = new TrieNode();
        }

        current = current->children[index];
    }

    current->isEndOfWord = true;
}

// Search a word in Trie
bool search(TrieNode* root, string word)
{
    TrieNode* current = root;

    for (int i = 0; i < word.length(); i++)
    {
        int index = word[i] - 'a';

        if (current->children[index] == NULL)
        {
            return false;
        }

        current = current->children[index];
    }

    return current->isEndOfWord;
}

int main()
{
    TrieNode* root = new TrieNode();

    int choice;
    string word;

    do
    {
        cout << "\n--- TRIE DATA STRUCTURE ---\n";
        cout << "1. Insert Word\n";
        cout << "2. Search Word\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter word to insert: ";
                cin >> word;

                insert(root, word);

                cout << "Word inserted successfully!\n";
                break;

            case 2:
                cout << "Enter word to search: ";
                cin >> word;

                if (search(root, word))
                {
                    cout << "Word found in Trie!\n";
                }
                else
                {
                    cout << "Word not found in Trie!\n";
                }
                break;

            case 3:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}