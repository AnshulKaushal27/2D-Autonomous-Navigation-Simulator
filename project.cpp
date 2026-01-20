#include <iostream>
#include <vector>
#include <random>
using namespace std;

const int x = 10;
const int y = 20;
const int INF = 100000;

struct Node {
    int r, c;
    int g, h;
    Node* parent;
};

int heuristic(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2); // Manhattan distance
}

int findLowestF(Node* open[], int openCount) {
    int bestIndex = 0;
    int bestF = open[0]->g + open[0]->h;
    for (int i = 1; i < openCount; i++) {
        int f = open[i]->g + open[i]->h;
        if (f < bestF) {
            bestF = f;
            bestIndex = i;
        }
    }
    return bestIndex;
}

vector<vector<char>> Creating_Wall() {
    int obstacle_count = 0;
    cout << "Give an Approximate Number of Obstacles (e.g. 40): ";
    cin >> obstacle_count;

    vector<vector<char>> array(x, vector<char>(y, '.'));

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distr(0, x - 1);
    uniform_int_distribution<> distr2(0, y - 1);

    // Add obstacles
    for (int i = 0; i < obstacle_count; ++i) {
        int rx = distr(gen);
        int ry = distr2(gen);
        array[rx][ry] = '#';
    }

    // Place Start 'S'
    int sx = 1, sy = 1;
    array[sx][sy] = 'S';

    // Place Goal 'G'
    int gx = x - 2, gy = y - 2;
    array[gx][gy] = 'G';

    // Print grid
    for (int i = 0; i < x; ++i) {
        for (int j = 0; j < y; ++j)
            cout << array[i][j];
        cout << endl;
    }

    return array;
}

void func1() {
    vector<vector<char>> Grid = Creating_Wall();

    int gCost[x][y];
    bool closed[x][y];

    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            gCost[i][j] = INF;
            closed[i][j] = false;
        }
    }

    Node* nodes[x][y];
    for (int i = 0; i < x; i++)
        for (int j = 0; j < y; j++)
            nodes[i][j] = NULL;

    Node* open[x * y];
    int openCount = 0;

    int sr = 0, sc = 0;
    int gr = 0, gc = 0;

    // Find start and goal
    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            if (Grid[i][j] == 'S') { sr = i; sc = j; }
            if (Grid[i][j] == 'G') { gr = i; gc = j; }
        }
    }

    Node* start = new Node{sr, sc, 0, heuristic(sr, sc, gr, gc), NULL};
    gCost[sr][sc] = 0;
    open[openCount++] = start;
    nodes[sr][sc] = start;

    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

    Node* goalNode = NULL;
    while (openCount > 0) {
        int idx = findLowestF(open, openCount);
        Node* cur = open[idx];

        // remove from open list
        open[idx] = open[--openCount];

        if (closed[cur->r][cur->c]) continue; // already visited
        closed[cur->r][cur->c] = true;

        if (cur->r == gr && cur->c == gc) {
            goalNode = cur;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = cur->r + dirs[i][0];
            int nc = cur->c + dirs[i][1];
            if (nr < 0 || nr >= x || nc < 0 || nc >= y) continue;
            if (Grid[nr][nc] == '#') continue; // skip obstacles

            int newG = cur->g + 1;
            if (newG < gCost[nr][nc]) {
                gCost[nr][nc] = newG;
                Node* neighbor = new Node{nr, nc, newG, heuristic(nr, nc, gr, gc), cur};
                nodes[nr][nc] = neighbor;
                open[openCount++] = neighbor;
            }
        }
    }

    if (goalNode == NULL) {
        cout << "No path found!\n";
    } else {
        Node* cur = goalNode;
        int length = 0;

        while (cur != NULL) {
            if (!(cur->r == sr && cur->c == sc) && !(cur->r == gr && cur->c == gc))
                Grid[cur->r][cur->c] = '*';
            cur = cur->parent;
            length++;
        }
		cout<<endl<<endl<<endl<<endl;
        // Print final grid
        for (int r = 0; r < x; r++) {
            for (int c = 0; c < y; c++) {
                cout << Grid[r][c];
            }
            cout << endl;
        }
        cout << "Path length: " << length << endl;
    }
}

int main() {
    func1();
}
