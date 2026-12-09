#include <stdio.h>
#include <string.h>

#define MAX 20

char departments[MAX][50];
int departmentCount = 0;
int graph[MAX][MAX] = {0};

void addDepartment() {

    if (departmentCount >= MAX) {
        printf("Maximum departments reached!\n");
        return;
    }

    printf("Enter department name: ");
    scanf(" %49[^\n]", departments[departmentCount]);

    departmentCount++;

    printf("Department added successfully!\n");
}

void displayDepartments() {

    int i;

    if (departmentCount == 0) {
        printf("\nNo departments available!\n");
        return;
    }

    printf("\nRegistered Departments:\n");

    for (i = 0; i < departmentCount; i++) {
        printf("%d. %s\n", i + 1, departments[i]);
    }
}

void addConnection() {

    int first, second;

    if (departmentCount < 2) {
        printf("Add at least two departments first!\n");
        return;
    }

    displayDepartments();

    printf("\nEnter first department number: ");
    scanf("%d", &first);

    printf("Enter second department number: ");
    scanf("%d", &second);

    if (first < 1 || first > departmentCount ||
        second < 1 || second > departmentCount) {

        printf("Invalid department number!\n");
        return;
    }

    if (first == second) {
        printf("A department cannot connect to itself!\n");
        return;
    }

    graph[first - 1][second - 1] = 1;
    graph[second - 1][first - 1] = 1;

    printf("Connection added successfully!\n");
}

void displayGraph() {

    int i, j;

    printf("\nAdjacency Matrix:\n\n");

    printf("     ");

    for (i = 0; i < departmentCount; i++) {
        printf("%-5d", i + 1);
    }

    printf("\n");

    for (i = 0; i < departmentCount; i++) {

        printf("%-5d", i + 1);

        for (j = 0; j < departmentCount; j++) {
            printf("%-5d", graph[i][j]);
        }

        printf("\n");
    }
}

void BFS(int start) {

    int visited[MAX] = {0};
    int queue[MAX];

    int front = 0, rear = 0;
    int current, i;

    visited[start] = 1;
    queue[rear++] = start;

    printf("\nBFS Traversal: ");

    while (front < rear) {

        current = queue[front++];

        printf("%s -> ", departments[current]);

        for (i = 0; i < departmentCount; i++) {

            if (graph[current][i] == 1 && visited[i] == 0) {

                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    printf("END\n");
}

void DFS(int vertex, int visited[]) {

    int i;

    visited[vertex] = 1;

    printf("%s -> ", departments[vertex]);

    for (i = 0; i < departmentCount; i++) {

        if (graph[vertex][i] == 1 && visited[i] == 0) {

            DFS(i, visited);

        }
    }
}

int main() {

    int choice;

    do {

        printf("\n====================================\n");
        printf(" UNIVERSITY DEPARTMENT CONNECTION SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Department\n");
        printf("2. Display Departments\n");
        printf("3. Add Connection\n");
        printf("4. Display Adjacency Matrix\n");
        printf("5. BFS Traversal\n");
        printf("6. DFS Traversal\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addDepartment();
                break;

            case 2:
                displayDepartments();
                break;

            case 3:
                addConnection();
                break;

            case 4:
                displayGraph();
                break;

            case 5: {
                int start;

                displayDepartments();

                printf("Enter starting department number: ");
                scanf("%d", &start);

                if (start < 1 || start > departmentCount) {
                   printf("Invalid department number!\n");
                } else {
                  BFS(start - 1);
                }

                break;
            }
            
            case 6: {
                int start;
                int visited[MAX] = {0};

                displayDepartments();

                printf("Enter starting department number: ");
                scanf("%d", &start);

                if (start < 1 || start > departmentCount) {

                  printf("Invalid department number!\n");

                } else {

                  printf("\nDFS Traversal: ");

                  DFS(start - 1, visited);

                  printf("END\n");
                }

                break;
            }
            case 7:
                printf("Exiting program...\n");
                 break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
} 