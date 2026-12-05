#include <iostream>
using namespace std;

int graph[10][10];
int visited[10];
int n;

void DFS(int v)
{
    visited[v] = 1;
    cout << v << " ";

    for(int i = 0; i < n; i++)
    {
        if(graph[v][i] != 0 && visited[i] == 0)
            DFS(i);
    }
}

void BFS(int start)
{
    int q[10], front = 0, rear = 0;

    for(int i = 0; i < n; i++)
        visited[i] = 0;

    q[rear++] = start;
    visited[start] = 1;

    while(front < rear)
    {
        int v = q[front++];
        cout << v << " ";

        for(int i = 0; i < n; i++)
        {
            if(graph[v][i] != 0 && visited[i] == 0)
            {
                q[rear++] = i;
                visited[i] = 1;
            }
        }
    }
}

void Dijkstra(int start)
{
    int dist[10], visited[10];

    for(int i = 0; i < n; i++)
    {
        dist[i] = 9999;
        visited[i] = 0;
    }

    dist[start] = 0;

    for(int i = 0; i < n; i++)
    {
        int min = 9999, u = -1;

        for(int j = 0; j < n; j++)
        {
            if(!visited[j] && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(int v = 0; v < n; v++)
        {
            if(graph[u][v] != 0 && !visited[v])
            {
                if(dist[u] + graph[u][v] < dist[v])
                    dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nShortest distances:\n";

    for(int i = 0; i < n; i++)
        cout << start << " to " << i << " = " << dist[i] << endl;
}

void Prim()
{
    int key[10], parent[10], mst[10];
    int cost = 0;

    for(int i = 0; i < n; i++)
    {
        key[i] = 9999;
        mst[i] = 0;
    }

    key[0] = 0;
    parent[0] = -1;

    for(int count = 0; count < n; count++)
    {
        int min = 9999, u = -1;

        for(int i = 0; i < n; i++)
        {
            if(!mst[i] && key[i] < min)
            {
                min = key[i];
                u = i;
            }
        }

        if(u == -1)
        {
            cout << "Graph is not connected.";
            return;
        }

        mst[u] = 1;

        for(int v = 0; v < n; v++)
        {
            if(graph[u][v] != 0 && !mst[v] &&
               graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nMinimum Cost Road Network:\n";

    for(int i = 1; i < n; i++)
    {
        cout << parent[i] << " - " << i << endl;
        cost += graph[i][parent[i]];
    }

    cout << "Total Cost = " << cost;
}

int main()
{
    int choice, start;

    try
    {
        cout << "Enter number of locations: ";
        cin >> n;

        if(n <= 0 || n > 10)
            throw n;

        cout << "Enter adjacency matrix:\n";

        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < n; j++)
                cin >> graph[i][j];
        }

        do
        {
            cout << "\n\n1. DFS";
            cout << "\n2. BFS";
            cout << "\n3. Dijkstra";
            cout << "\n4. Prim";
            cout << "\n5. Exit";

            cout << "\nEnter choice: ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                    for(int i = 0; i < n; i++)
                        visited[i] = 0;

                    cout << "Enter starting location: ";
                    cin >> start;

                    if(start < 0 || start >= n)
                        throw start;

                    DFS(start);
                    break;

                case 2:
                    cout << "Enter starting location: ";
                    cin >> start;

                    if(start < 0 || start >= n)
                        throw start;

                    BFS(start);
                    break;

                case 3:
                    cout << "Enter starting location: ";
                    cin >> start;

                    if(start < 0 || start >= n)
                        throw start;

                    Dijkstra(start);
                    break;

                case 4:
                    Prim();
                    break;

                case 5:
                    cout << "Exiting...";
                    break;

                default:
                    cout << "Invalid choice.";
            }

        }while(choice != 5);
    }
    catch(int x)
    {
        cout << "Invalid input.";
    }

    return 0;
}