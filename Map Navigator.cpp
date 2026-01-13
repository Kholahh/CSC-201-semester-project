#include <iostream>
#include <string>
using namespace std;

// LINKLIST FOR HISTORYY

class history
{
public:
    string src;
    string dest;
    int distance;
    history *next;

    history()
    {
        src = dest = distance = 0;
        next = NULL;
    }
};

history *head = NULL;

void addhistory(string s, string d, int dis)
{
    history *t = new history();
    t->src = s;
    t->dest = d;
    t->distance = dis;
    t->next = head;
    head = t;
}

void showhistory()
{
    history *current = head;
    if (current == NULL)
    {
        cout << "\nNo search history found.\n";
        return;
    }

    cout << "\n---Route Search History---\n";
    while (current != NULL)
    {
        cout << "Fromm " << current->src << " to " << current->dest << " | Distance: " << current->distance << " KM\n";
        current = current->next;
    }
}

// MAP GRAPH AND SEARCHING SHORT ROUTE

class map
{
public:
    int graph[10][10];
    int n;
    string city[10];

    map()
    {
        n = 10;

        city[0] = "Islamabad";
        city[1] = "Rawalpindi";
        city[2] = "Lahore";
        city[3] = "Gujranwala";
        city[4] = "Faisalabad";
        city[5] = "Sialkot";
        city[6] = "Jhelum";
        city[7] = "Sargodha";
        city[8] = "Kasur";
        city[9] = "Sheikhupura";

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                graph[i][j] = 0;

        graph[0][1] = graph[1][0] = 15;
        graph[1][2] = graph[2][1] = 280;
        graph[2][3] = graph[3][2] = 75;
        graph[3][4] = graph[4][3] = 70;
        graph[2][8] = graph[8][2] = 55;
        graph[3][5] = graph[5][3] = 45;
        graph[4][7] = graph[7][4] = 60;
        graph[7][6] = graph[6][7] = 110;
        graph[2][9] = graph[9][2] = 40;
    }

    void showcities()
    {
        cout << "\nAvailable Cities:\n";
        for (int i = 0; i < n; i++)
            cout << i << " - " << city[i] << endl;
    }

    void printcity(int i)
    {
        cout << city[i];
    }

    // PATH PRINTING
    void printpath(int parent[], int src, int dest)
    {
        int path[10];
        int count = 0;

        int current = dest;
        while (current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        cout << "\nShortest Route: ";
        for (int i = count - 1; i >= 0; i--)
        {
            printcity(path[i]);
            if (i != 0)
                cout << " -> ";
        }
    }

    void dijkstra(int src, int dest)
    {
        int dist[10], visited[10], parent[10];

        for (int i = 0; i < n; i++)
        {
            dist[i] = 9999;
            visited[i] = 0;
            parent[i] = -1;
        }

        dist[src] = 0;

        for (int count = 0; count < n - 1; count++)
        {
            int min = 9999, u = -1;

            for (int i = 0; i < n; i++)
            {
                if (!visited[i] && dist[i] < min)
                {
                    min = dist[i];
                    u = i;
                }
            }

            if (u == -1)
                break;

            visited[u] = 1;

            for (int v = 0; v < n; v++)
            {
                if (!visited[v] && graph[u][v] != 0 &&
                    dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }

        cout << "\nShortest Distance: " << dist[dest] << " KM";
        printpath(parent, src, dest);
        cout << endl;

        addhistory(city[src], city[dest], dist[dest]);
    }
};

// MAIN

int main()
{
    map m;
    int choice, src, dest;

    while (true)
    {
        cout << "\n\n----SIMPLE MAP NAVIGATOR-----\n";
        cout << "1. search shortest route\n";
        cout << "2.View saerch history\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            m.showcities();
            cout << "Enter source city number: ";
            cin >> src;
            cout << "Enter destination city number: ";
            cin >> dest;

            m.dijkstra(src, dest);
        }
        else if (choice == 2)
        {
            showhistory();
        }
        else if (choice == 3)
        {
            cout << "Exiting program...\n";
            break;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}