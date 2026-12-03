#include <stdio.h>
#define MAX 50
int n, m;
int adj[MAX][MAX];
int visited[MAX];
int parent[MAX];

void reset(void)
{
    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }
}

void display_network(void)
{
    printf("\nWater Network (junction -> connected junctions)\n");
    for (int i = 0; i < n; i++) {
        printf("  J%d -> ", i);
        int any = 0;
        for (int j = 0; j < n; j++)
            if (adj[i][j]) {
                printf("J%d ", j);
                any = 1;
            }
        if (!any) printf("(no pipeline)");
        printf("\n");
    }
}

void dfs(int u)
{
    visited[u] = 1;
    printf("J%d ", u);
    for (int v = 0; v < n; v++)
    {
        if (adj[u][v] && !visited[v])
        {
            parent[v] = u;
            dfs(v);
        }
    }
}
void bfs(int src)
{
    int queue[MAX], front = 0, rear = 0;
    visited[src] = 1;
    queue[rear++] = src;
    while (front < rear)
    {
        int u = queue[front++];
        printf("J%d ", u);
        for (int v = 0; v < n; v++)
        {
            if (adj[u][v] && !visited[v])
            {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;
            }
        }
    }
}
void print_result(int src, int dest)
{
    if (visited[dest])
    {
        int path[MAX], len = 0;

        for (int v = dest; v != -1; v = parent[v])
            path[len++] = v;

        printf("\nPath exists: YES\n");
        printf("Path: ");

        for (int i = len - 1; i >= 0; i--)
            printf("J%d ", path[i]);
    }
    else
    {
        printf("\nPath exists: NO");
    }

    printf("\nUnreachable junctions: ");

    int found = 0;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            printf("J%d ", i);
            found = 1;
        }
    }

    if (!found)
        printf("None");

    printf("\n");
}
int main()
{
    int src, dest, u, v;

    printf("Enter number of junctions: ");
    scanf("%d", &n);

    printf("Enter number of pipelines: ");
    scanf("%d", &m);

    printf("Enter pipeline connections:\n");

    for (int i = 0; i < m; i++)
    {
        scanf("%d %d", &u, &v);
        adj[u][v] = adj[v][u] = 1;
    }

    display_network();

    printf("\nEnter reservoir junction: ");
    scanf("%d", &src);

    printf("Enter target junction: ");
    scanf("%d", &dest);

    // DFS
    reset();

    printf("\nDFS visited junctions: ");
    dfs(src);
    print_result(src, dest);

    
    reset();

    printf("\nBFS visited junctions: ");
    bfs(src);
    print_result(src, dest);

    return 0;
}
