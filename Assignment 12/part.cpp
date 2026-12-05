#include <iostream>
#include <fstream>
using namespace std;

struct Product
{
    int id;
    string name;
    int quantity;
    Product *left, *right;
};

Product* insert(Product *root, int id, string name, int quantity)
{
    if(root == NULL)
    {
        Product *temp = new Product;
        temp->id = id;
        temp->name = name;
        temp->quantity = quantity;
        temp->left = NULL;
        temp->right = NULL;
        return temp;
    }

    if(id < root->id)
        root->left = insert(root->left, id, name, quantity);
    else if(id > root->id)
        root->right = insert(root->right, id, name, quantity);

    return root;
}

void inorder(Product *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        cout << root->id << " " << root->name << " "
             << root->quantity << endl;
        inorder(root->right);
    }
}

void preorder(Product *root)
{
    if(root != NULL)
    {
        cout << root->id << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Product *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " ";
    }
}

void levelorder(Product *root)
{
    if(root == NULL)
        return;

    Product *q[50];
    int front = 0, rear = 0;

    q[rear++] = root;

    while(front < rear)
    {
        Product *temp = q[front++];

        cout << temp->id << " ";

        if(temp->left != NULL)
            q[rear++] = temp->left;

        if(temp->right != NULL)
            q[rear++] = temp->right;
    }
}

int heap[50], n = 0;

void insertHeap(int quantity)
{
    n++;
    int i = n;

    while(i > 1 && quantity < heap[i/2])
    {
        heap[i] = heap[i/2];
        i = i/2;
    }

    heap[i] = quantity;
}

void displayHeap()
{
    cout << "Urgent restocking quantities: ";

    for(int i = 1; i <= n; i++)
        cout << heap[i] << " ";
}

int main()
{
    Product *root = NULL;

    int choice, id, quantity;
    string name;

    try
    {
        do
        {
            cout << "\n1. Add Product";
            cout << "\n2. Display Products";
            cout << "\n3. Preorder";
            cout << "\n4. Inorder";
            cout << "\n5. Postorder";
            cout << "\n6. Levelorder";
            cout << "\n7. Restocking Priority";
            cout << "\n8. Exit";

            cout << "\nEnter choice: ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                    cout << "Enter Product ID: ";
                    cin >> id;

                    cout << "Enter Product Name: ";
                    cin >> name;

                    cout << "Enter Quantity: ";
                    cin >> quantity;

                    if(id <= 0 || quantity < 0)
                        throw quantity;

                    root = insert(root, id, name, quantity);

                    insertHeap(quantity);

                    {
                        ofstream fout("inventory.txt", ios::app);
                        fout << id << " " << name << " "
                             << quantity << endl;
                        fout.close();
                    }

                    cout << "Product added successfully.";
                    break;

                case 2:
                    inorder(root);
                    break;

                case 3:
                    preorder(root);
                    break;

                case 4:
                    inorder(root);
                    break;

                case 5:
                    postorder(root);
                    break;

                case 6:
                    levelorder(root);
                    break;

                case 7:
                    displayHeap();
                    break;

                case 8:
                    cout << "Exiting...";
                    break;

                default:
                    cout << "Invalid choice.";
            }

        }while(choice != 8);
    }
    catch(int x)
    {
        cout << "Invalid product details.";
    }

    return 0;
}