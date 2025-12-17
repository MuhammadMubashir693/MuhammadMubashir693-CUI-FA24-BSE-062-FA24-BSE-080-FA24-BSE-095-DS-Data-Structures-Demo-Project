#include <algorithm>
#include <iostream>
using namespace std;

struct AVL
{
    int key, height;
    AVL *left;
    AVL *right;
};

AVL *root = nullptr;

int height(AVL *n) { return n ? n->height : 0; }
int getBalance(AVL *n) { return n ? height(n->left) - height(n->right) : 0; }

AVL *rotateRight(AVL *y)
{
    AVL *x = y->left;
    AVL *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVL *rotateLeft(AVL *x)
{
    AVL *y = x->right;
    AVL *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

AVL *insertAVL(AVL *node, int key)
{
    if (!node)
        return new AVL{key, 1, nullptr, nullptr};

    if (key < node->key)
        node->left = insertAVL(node->left, key);
    else if (key > node->key)
        node->right = insertAVL(node->right, key);
    else if (key == node->key)
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key)
        return rotateRight(node);
    if (balance < -1 && key > node->right->key)
        return rotateLeft(node);
    if (balance > 1 && key > node->left->key)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && key < node->right->key)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

void inorder(AVL *r)
{
    if (r)
    {
        inorder(r->left);
        cout << r->key << " ";
        inorder(r->right);
    }
}

void preorder(AVL *r)
{
    if (r)
    {
        cout << r->key << " ";
        preorder(r->left);
        preorder(r->right);
    }
}

void postorder(AVL *r)
{
    if (r)
    {
        postorder(r->left);
        postorder(r->right);
        cout << r->key << " ";
    }
}

AVL *deletekey(AVL *node, int key)
{
    if (!node)
        return node;

    if (key < node->key)
        node->left = deletekey(node->left, key);
    else if (key > node->key)
        node->right = deletekey(node->right, key);
    else
    {
        if (!node->left || !node->right)
        {
            AVL *temp = node->left ? node->left : node->right;
            if (!temp)
            {
                temp = node;
                node = nullptr;
            }
            else
            {
                *node = *temp;
            }
            delete temp;
        }
        else
        {
            AVL *temp = node->right;
            while (temp->left != nullptr)
                temp = temp->left;

            node->key = temp->key;
            node->right = deletekey(node->right, temp->key);
        }
    }

    if (!node)
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    if (balance > 1 && getBalance(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void minval(AVL *node)
{
    if (!node)
    {
        return;
    }
    
    AVL *r = node;
    while (r && r->left)
    {
        r = r->left;
    }

    cout << "Minimum value: " << r->key << "\n";
}

void maxval(AVL *node)
{
    if (!node)
    {
        return;
    }

    AVL *r = node;
    while (r && r->right)
    {
        r = r->right;
    }

    cout << "Maximum value: " << r->key << "\n";
}

bool searchkey(AVL *node, int key)
{
    if (!node)
    {
        return false;
    }

    else if (node->key == key)
    {
        return true;
    }

    else if (node->key < key)
    {
        return searchkey(node->right, key);
    }

    else if (node->key > key)
    {
        return searchkey(node->left, key);
    }

    return false;
}

void avlMenu()
{
    int choice, key;
    bool found;
    
    while (true)
    {
        cout << "\n--- AVL TREE MENU ---";
        cout << "\n1. Insert";
        cout << "\n2. Inorder Traversal";
        cout << "\n3. Preorder Traversal";
        cout << "\n4. Postorder Traversal";
        cout << "\n5. Minimum Value";
        cout << "\n6. Maximum Value";
        cout << "\n7. Delete";
        cout << "\n8. Search";
        cout << "\n0. Back";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter key: ";
            cin >> key;
            root = insertAVL(root, key);
            break;
        case 2:
            inorder(root);
            cout << "\n";
            break;
        case 3:
            preorder(root);
            cout << "\n";
            break;
        case 4:
            postorder(root);
            cout << "\n";
            break;
        case 5:
            minval(root);
            break;
        case 6:
            maxval(root);
            break;
        case 7:
            cout << "Enter key: ";
            cin >> key;
            root = deletekey(root, key);
            break;
        case 8:
            cout << "Enter key: ";
            cin >> key;
            found = searchkey(root, key);
            if (found)
                cout << "Key " << key << " found\n";
            else
                cout << "Key " << key << " not found\n";
            break;
        case 0:
            return;
        default:
            cout << "Invalid choice\n";
        }
    }
}