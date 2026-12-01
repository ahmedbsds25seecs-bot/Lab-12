#include <iostream>
#include <vector>

using namespace std;
class Node
{
public:

    int data;
    int height;
    Node *left;
    Node *right;
    Node(int value)
    {
        data = value;
        height = 1;
        left = NULL;
        right = NULL;
    }
};
class AVLTree
{

private:

    Node *root;

    int getHeight(Node *node)
    {
        if(node == NULL)
            return 0;

        return node->height;
    }
    int maxValue(int a, int b)
    {
        if(a > b)
            return a;

        return b;
    }
    int getBalance(Node *node)
    {
        if(node == NULL)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }
    //Right rotation
    Node* rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = maxValue(getHeight(y->left),
                             getHeight(y->right)) + 1;

        x->height = maxValue(getHeight(x->left),
                             getHeight(x->right)) + 1;

        return x;
    }
    //Left rotation
    Node* leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *temp = y->left;

        y->left = x;
        x->right = temp;
        x->height = maxValue(getHeight(x->left),
                             getHeight(x->right)) + 1;

        y->height = maxValue(getHeight(y->left),
                             getHeight(y->right)) + 1;
        return y;
    }
    Node* insert(Node *node, int value)
    {
        if(node == NULL)
            return new Node(value);

        if(value < node->data)
            node->left = insert(node->left,value);

        else if(value > node->data)
            node->right = insert(node->right,value);

        else
            return node;

        node->height = maxValue(getHeight(node->left),
                                getHeight(node->right)) + 1;

        int balance = getBalance(node);

        //left Left
        if(balance > 1 && value < node->left->data)
            return rightRotate(node);

        //Right Right
        if(balance < -1 && value > node->right->data)
            return leftRotate(node);

        //Left Right
        if(balance > 1 && value > node->left->data)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        //Right Left
        if(balance < -1 && value < node->right->data)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    Node* smallestNode(Node *node)
    {
        Node *current = node;

        while(current->left != NULL)
            current = current->left;
        return current;
    }
    Node* remove(Node *node,int value)
    {
        if(node == NULL)
            return node;

        if(value < node->data)
            node->left = remove(node->left,value);

        else if(value > node->data)
            node->right = remove(node->right,value);

        else
        {
            if(node->left == NULL || node->right == NULL)
            {
                Node *temp;
                if(node->left != NULL)
                    temp = node->left;

                else
                    temp = node->right;

                if(temp == NULL)
                {
                    temp = node;
                    node = NULL;
                }
                else
                {
                    *node = *temp;
                }
                delete temp;

            }
            else
            {
                Node *temp = smallestNode(node->right);
                node->data = temp->data;
                node->right = remove(node->right,temp->data);
            }
        }
        if(node == NULL)
            return node;

        node->height = maxValue(getHeight(node->left),
                                getHeight(node->right))+1;
        int balance = getBalance(node);

        //Left Left
        if(balance > 1 && getBalance(node->left)>=0)
            return rightRotate(node);

        //Left Right
        if(balance > 1 && getBalance(node->left)<0)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        //Right Right
        if(balance < -1 && getBalance(node->right)<=0)
            return leftRotate(node);

        //Right Left
        if(balance < -1 && getBalance(node->right)>0)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
        //Reverse inorder gives largest values first
    void getMaximum(Node *node, vector<int> &list)
    {
        if(node == NULL)
            return;

        getMaximum(node->right,list);
        list.push_back(node->data);
        getMaximum(node->left,list);
    }
    // Inorder gives smallest values first
    void getMinimum(Node *node, vector<int> &list)
    {
        if(node == NULL)
            return;

        getMinimum(node->left,list);
        list.push_back(node->data);
        getMinimum(node->right,list);
    }
    void printTree(Node *node,int space)
    {
        if(node == NULL)
            return;

        space += 5;

        //Print right side first
        printTree(node->right,space);
        cout << endl;

        for(int i=5;i<space;i++)
            cout << " ";
        cout << node->data;

        //Print left side
        printTree(node->left,space);
    }
public:
    AVLTree()
    {
        root = NULL;
    }
    void insertValue(int value)
    {
        root = insert(root,value);

        cout << "\nTree after insertion:\n";
        printTree(root,0);
        cout << endl;
    }
    void deleteValue(int value)
    {
        root = remove(root,value);
        cout << "\nTree after deletion:\n";

        printTree(root,0);
        cout << endl;
    }
    vector<int> queryMaximum(int k)
    {
        vector<int> result;
        getMaximum(root,result);
        if(result.size()>k)
            result.resize(k);
        return result;
    }
    vector<int> queryMinimum(int k)
    {
        vector<int> result;
        getMinimum(root,result);

        if(result.size()>k)
            result.resize(k);
        return result;

    }
    int querySum(int k)
    {
        vector<int> result;
        getMaximum(root,result);
        int sum = 0;

        if(result.size()>k)
            result.resize(k);
        for(int i=0;i<result.size();i++)
        {
            sum += result[i];
        }
        return sum;
    }
    void print()
    {
        cout << "\nCurrent AVL Tree:\n";
        if(root == NULL)
            cout << "Tree is empty\n";
        else
            printTree(root,0);

        cout << endl;

    }
};
int main()
{
    AVLTree tree;
    int choice;
    while(true)
    {
        cout << "\n\t-------AVL TREE MENU-------\n";
        cout << "1. Insert element\n";
        cout << "2. Delete element\n";
        cout << "3. Print tree\n";
        cout << "4. Query\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        if(choice == 1)
        {
            int value;
            cout << "Enter value: ";
            cin >> value;

            tree.insertValue(value);
        }
        else if(choice == 2)
        {
            int value;
            cout << "Enter value to delete: ";
            cin >> value;
            tree.deleteValue(value);
        }
        else if(choice == 3)
        {
            tree.print();
        }
        else if(choice == 4)
        {
            int queryChoice;
            cout << "\n\t------ QUERY MENU ------\n";
            cout << "1. Top k maximum elements\n";
            cout << "2. Top k minimum elements\n";
            cout << "3. Sum of top k maximum elements\n";
            cout << "4. Back\n";

            cout << "Enter choice: ";
            cin >> queryChoice;
            if(queryChoice == 1)
            {
                int k;
                cout << "Enter k: ";
                cin >> k;
                vector<int> answer = tree.queryMaximum(k);
                cout << "Top " << k << " maximum elements:\n";

                for(int i=0;i<answer.size();i++)
                    cout << answer[i] << " ";
                cout << endl;
            }
            else if(queryChoice == 2)
            {
                int k;
                cout << "Enter k: ";
                cin >> k;

                vector<int> answer = tree.queryMinimum(k);
                cout << "Top " << k << " minimum elements:\n";
                for(int i=0;i<answer.size();i++)
                    cout << answer[i] << " ";
                cout << endl;
            }
            else if(queryChoice == 3)
            {
                int k;
                cout << "Enter k: ";
                cin >> k;
                int answer = tree.querySum(k);
                cout << "Sum of top " << k << " maximum elements = ";
                cout << answer << endl;
            }
        }
        else if(choice == 5)
        {
            cout << "Program ended\n";
            break;
        }
        else
            cout << "Invalid choice\n";
        
    }
    return 0;
}