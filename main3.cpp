#include <iostream>
#include <queue>
using namespace std;

const int N = 5, M = 5;

int maze[N][M] = {
    {0,1,0,0,0},
    {0,1,0,1,0},
    {0,0,0,1,0},
    {1,1,0,0,0},
    {0,0,0,1,0}
};

bool inside(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < M;
}

void printMaze(int g[N][M]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) cout << g[i][j] << " ";
        cout << "\n";
    }
}

int bfs(int g[N][M], int sx, int sy, int ex, int ey) {
    if (!inside(sx, sy) || !inside(ex, ey)) return -1;
    if (g[sx][sy] == 1 || g[ex][ey] == 1) return -1;

    int dist[N][M];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            dist[i][j] = -1;

    queue<pair<int,int>> q;
    q.push({sx, sy});
    dist[sx][sy] = 0;

    int dx[4] = {-1,1,0,0};
    int dy[4] = {0,0,-1,1};

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        if (x == ex && y == ey) return dist[x][y];

        for (int k = 0; k < 4; ++k) {
            int nx = x + dx[k], ny = y + dy[k];
            if (inside(nx, ny) && g[nx][ny] == 0 && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return -1;
}

int main() {
    printMaze(maze);
    cout << "path=" << bfs(maze, 0, 0, 4, 4) << "\n";
    return 0;
}