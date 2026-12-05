#include <iostream>
#include <fstream>
using namespace std;

struct Candidate
{
    int id;
    string name;
    int score;
    Candidate *left, *right;
};

Candidate* insert(Candidate *root, int id, string name, int score)
{
    if(root == NULL)
    {
        Candidate *temp = new Candidate;
        temp->id = id;
        temp->name = name;
        temp->score = score;
        temp->left = NULL;
        temp->right = NULL;
        return temp;
    }

    if(id < root->id)
        root->left = insert(root->left, id, name, score);
    else if(id > root->id)
        root->right = insert(root->right, id, name, score);

    return root;
}

void inorder(Candidate *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        cout << root->id << " " << root->name << " " << root->score << endl;
        inorder(root->right);
    }
}

void preorder(Candidate *root)
{
    if(root != NULL)
    {
        cout << root->id << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Candidate *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " ";
    }
}

void levelorder(Candidate *root)
{
    if(root == NULL)
        return;

    Candidate *q[50];
    int front = 0, rear = 0;

    q[rear++] = root;

    while(front < rear)
    {
        Candidate *temp = q[front++];
        cout << temp->id << " ";

        if(temp->left != NULL)
            q[rear++] = temp->left;

        if(temp->right != NULL)
            q[rear++] = temp->right;
    }
}

int heap[50], n = 0;

void insertHeap(int score)
{
    n++;
    int i = n;

    while(i > 1 && score > heap[i/2])
    {
        heap[i] = heap[i/2];
        i = i/2;
    }

    heap[i] = score;
}

void displayHeap()
{
    for(int i = 1; i <= n; i++)
        cout << heap[i] << " ";
}

int main()
{
    Candidate *root = NULL;
    int id, score, choice;
    string name;

    try
    {
        do
        {
            cout << "\n1. Add Candidate";
            cout << "\n2. Display Candidates";
            cout << "\n3. Preorder";
            cout << "\n4. Inorder";
            cout << "\n5. Postorder";
            cout << "\n6. Levelorder";
            cout << "\n7. Rank Candidates";
            cout << "\n8. Exit";
            cout << "\nEnter choice: ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                {
                    cout << "Enter Candidate ID: ";
                    cin >> id;

                    if(id <= 0)
                        throw id;

                    cout << "Enter Name: ";
                    cin >> name;

                    cout << "Enter Skill Score: ";
                    cin >> score;

                    if(score < 0 || score > 100)
                        throw score;

                    root = insert(root, id, name, score);

                    insertHeap(score);

                    ofstream fout("candidate.txt", ios::app);
                    fout << id << " " << name << " " << score << endl;
                    fout.close();

                    cout << "Candidate added successfully.\n";
                    break;
                }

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
                    cout << "Candidate ranking by skill score:\n";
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
        cout << "Invalid ID or score entered.";
    }

    return 0;
}