#include <iostream>
#include <string>
using namespace std;

struct Node
{
    Node* children[256];
    int start, end;

    Node(int s, int e)
    {
        start = s;
        end = e;

        for (int i = 0; i < 256; i++)
        {
            children[i] = NULL;
        }
    }
};

string text;

// Insert a suffix into the tree
void insertSuffix(Node* root, int pos)
{
    Node* current = root;

    while (pos < text.length())
    {
        unsigned char ch = text[pos];

        if (current->children[ch] == NULL)
        {
            current->children[ch] =
                new Node(pos, text.length() - 1);
            return;
        }

        Node* child = current->children[ch];

        int k = 0;

        while (child->start + k <= child->end &&
               pos + k < text.length() &&
               text[child->start + k] == text[pos + k])
        {
            k++;
        }

        if (child->start + k > child->end)
        {
            pos += k;
            current = child;
        }
        else
        {
            Node* split = new Node(child->start,
                                   child->start + k - 1);

            current->children[ch] = split;

            child->start += k;

            split->children[(unsigned char)text[child->start]] = child;

            if (pos + k < text.length())
            {
                split->children[(unsigned char)text[pos + k]] =
                    new Node(pos + k, text.length() - 1);
            }

            return;
        }
    }
}

// Display the suffix tree
void display(Node* root)
{
    for (int i = 0; i < 256; i++)
    {
        if (root->children[i] != NULL)
        {
            Node* child = root->children[i];

            cout << text.substr(child->start,
                                child->end - child->start + 1)
                 << endl;

            display(child);
        }
    }
}

// Search a pattern in suffix tree
bool search(Node* root, string pattern)
{
    Node* current = root;
    int i = 0;

    while (i < pattern.length())
    {
        unsigned char ch = pattern[i];

        if (current->children[ch] == NULL)
        {
            return false;
        }

        Node* child = current->children[ch];

        int j = child->start;

        while (j <= child->end && i < pattern.length())
        {
            if (text[j] != pattern[i])
            {
                return false;
            }

            j++;
            i++;
        }

        current = child;
    }

    return true;
}

int main()
{
    Node* root = new Node(-1, -1);

    cout << "Enter the text: ";
    getline(cin, text);

    // Add a unique end character
    text += '$';

    // Insert all suffixes
    for (int i = 0; i < text.length(); i++)
    {
        insertSuffix(root, i);
    }

    cout << "\nSuffix Tree:\n";
    display(root);

    string pattern;

    cout << "\nEnter pattern to search: ";
    cin >> pattern;

    if (search(root, pattern))
    {
        cout << "Pattern found in the text.";
    }
    else
    {
        cout << "Pattern not found in the text.";
    }

    return 0;
}