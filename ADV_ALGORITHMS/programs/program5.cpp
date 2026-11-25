#include <iostream>
using namespace std;

// B-Tree Node
class BTreeNode
{
public:
    int *keys;              
    int t;                  
    BTreeNode **child;      
    int n;                 
    bool leaf;              

    BTreeNode(int _t, bool _leaf)
    {
        t = _t;
        leaf = _leaf;

        
        keys = new int[2 * t - 1];

        
        child = new BTreeNode *[2 * t];

        n = 0;
    }

    // Display the B-Tree
    void display()
    {
        int i;

        for (i = 0; i < n; i++)
        {
            if (!leaf)
                child[i]->display();

            cout << keys[i] << " ";
        }

        if (!leaf)
            child[i]->display();
    }

    // Search a key
    BTreeNode* search(int k)
    {
        int i = 0;

        while (i < n && k > keys[i])
            i++;

        if (i < n && keys[i] == k)
            return this;

        if (leaf)
            return NULL;

        return child[i]->search(k);
    }

    // Split a full child
    void splitChild(int i, BTreeNode *y)
    {
        BTreeNode *z = new BTreeNode(y->t, y->leaf);

        z->n = t - 1;

        // Copy last t-1 keys of y into z
        for (int j = 0; j < t - 1; j++)
            z->keys[j] = y->keys[j + t];

        // Copy children if y is not leaf
        if (!y->leaf)
        {
            for (int j = 0; j < t; j++)
                z->child[j] = y->child[j + t];
        }

        y->n = t - 1;

        // Move children one position to the right
        for (int j = n; j >= i + 1; j--)
            child[j + 1] = child[j];

        child[i + 1] = z;

        // Move keys one position to the right
        for (int j = n - 1; j >= i; j--)
            keys[j + 1] = keys[j];

        // Middle key moves to parent
        keys[i] = y->keys[t - 1];

        n++;
    }

    // Insert into a non-full node
    void insertNonFull(int k)
    {
        int i = n - 1;

        if (leaf)
        {
            // Shift keys to make space
            while (i >= 0 && keys[i] > k)
            {
                keys[i + 1] = keys[i];
                i--;
            }

            keys[i + 1] = k;
            n++;
        }
        else
        {
            // Find child where key should be inserted
            while (i >= 0 && keys[i] > k)
                i--;

            i++;

            // If child is full, split it
            if (child[i]->n == 2 * t - 1)
            {
                splitChild(i, child[i]);

                if (keys[i] < k)
                    i++;
            }

            child[i]->insertNonFull(k);
        }
    }
};

// B-Tree class
class BTree
{
public:
    BTreeNode *root;
    int t;

    BTree(int _t)
    {
        root = NULL;
        t = _t;
    }

    // Insert a key
    void insert(int k)
    {
        // If tree is empty
        if (root == NULL)
        {
            root = new BTreeNode(t, true);
            root->keys[0] = k;
            root->n = 1;
            return;
        }

        // If root is full
        if (root->n == 2 * t - 1)
        {
            BTreeNode *newRoot = new BTreeNode(t, false);

            newRoot->child[0] = root;

            // Split old root
            newRoot->splitChild(0, root);

            int i = 0;

            if (newRoot->keys[0] < k)
                i++;

            newRoot->child[i]->insertNonFull(k);

            root = newRoot;
        }
        else
        {
            root->insertNonFull(k);
        }
    }

    // Display the tree
    void display()
    {
        if (root != NULL)
            root->display();

        cout << endl;
    }

    // Search for an element
    void search(int k)
    {
        if (root == NULL)
        {
            cout << "Tree is empty." << endl;
            return;
        }

        if (root->search(k) != NULL)
            cout << k << " is found in the B-Tree." << endl;
        else
            cout << k << " is not found in the B-Tree." << endl;
    }
};

int main()
{
    cout << "Name    : Shanib" << endl;
    cout << "Roll No.: CSC/2/42" << endl;
    cout << "Program : 5 - Implementation of B-Tree" << endl;

    // Minimum degree of B-Tree
    BTree tree(3);

    // Insert elements
    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    tree.insert(6);
    tree.insert(12);
    tree.insert(30);
    tree.insert(7);
    tree.insert(17);

    cout << "\nB-Tree elements are: ";
    tree.display();

    // Searching
    cout << "\nSearching elements:" << endl;

    tree.search(12);
    tree.search(25);

    return 0;
}