#include <bits/stdc++.h>
using namespace std;

bool goaltest(vector<vector<int>> &config, vector<vector<int>> &goal) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (config[i][j] != goal[i][j]) {
                return false;
            }
        }
    }
    return true;
}

void print(vector<vector<int>> &config) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << config[i][j] << " ";
        }
        cout << endl;
    }
}

vector<vector<vector<int>>> genmoves(vector<vector<int>> &config) {
    vector<vector<vector<int>>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (config[i][j] == 0) {
                if (i - 1 >= 0) {
                    vector<vector<int>> copy = config;
                    swap(copy[i][j], copy[i - 1][j]);
                    moves.push_back(copy);
                }
                if (i + 1 < 3) {
                    vector<vector<int>> copy = config;
                    swap(copy[i][j], copy[i + 1][j]);
                    moves.push_back(copy);
                }
                if (j - 1 >= 0) {
                    vector<vector<int>> copy = config;
                    swap(copy[i][j], copy[i][j - 1]);
                    moves.push_back(copy);
                }
                if (j + 1 < 3) {
                    vector<vector<int>> copy = config;
                    swap(copy[i][j], copy[i][j + 1]);
                    moves.push_back(copy);
                }
            }
        }
    }
    return moves;
}

int h1(vector<vector<int>> &config, vector<vector<int>> &goal) {
    int h = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (config[i][j] != goal[i][j]) {
                h++;
            }
        }
    }
    return h;
}

int h2(vector<vector<int>> &config, vector<vector<int>> &goal) {
    int ans = 0;
    for (int i = 0; i <= 8; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                if (config[j][k] == i) {
                    for (int l = 0; l < 3; l++) {
                        for (int m = 0; m < 3; m++) {
                            if (goal[l][m] == i) {
                                ans += abs(j - l) + abs(k - m);
                            }
                        }
                    }
                }
            }
        }
    }
    return ans;
}

int countInversions(vector<vector<int>>& config) {
    vector<int> arr;
    for (auto &row : config) {
        for (auto &cell : row) {
            if (cell != 0) {  
                arr.push_back(cell);
            }
        }
    }

    int inversions = 0;
    for (int i = 0; i < arr.size() - 1; i++) {
        for (int j = i + 1; j < arr.size(); j++) {
            if (arr[i] > arr[j]) {
                inversions++;
            }
        }
    }
    return inversions;
}

bool isSolvable(vector<vector<int>>& config) {
    int inversions = countInversions(config);
    return inversions % 2 == 0;
}

pair<int, int> solver1(vector<vector<int>> &start, vector<vector<int>> &goal) {
    priority_queue<pair<int, vector<vector<int>>>, vector<pair<int, vector<vector<int>>>>, greater<pair<int, vector<vector<int>>>>> pq;
    int h = h1(start, goal);
    pq.push({h, start});
    int branchingsum = 0;
    int totalnodes = 0;
    set<vector<vector<int>>> visited;
    while (!pq.empty()) {
        vector<vector<int>> config = pq.top().second;
        visited.insert(config);
        int cost = pq.top().first;
        pq.pop();
        totalnodes++;
        vector<vector<vector<int>>> moves = genmoves(config);
        branchingsum += moves.size();
        for (auto move : moves) {
            if (visited.find(move) != visited.end()) {
                continue;
            }
            int h = h1(move, goal);
            if (goaltest(move, goal)) {
                return {branchingsum, totalnodes};
            }
            pq.push({h, move});
        }
    }
    return {-1, -1};
}

pair<int, int> solver2(vector<vector<int>> &start, vector<vector<int>> &goal) {
    priority_queue<pair<int, vector<vector<int>>>, vector<pair<int, vector<vector<int>>>>, greater<pair<int, vector<vector<int>>>>> pq;
    int h = h2(start, goal);
    pq.push({h, start});
    int branchingsum = 0;
    int totalnodes = 0;
    set<vector<vector<int>>> visited;
    while (!pq.empty()) {
        vector<vector<int>> config = pq.top().second;
        visited.insert(config);
        int cost = pq.top().first;
        pq.pop();
        totalnodes++;
        vector<vector<vector<int>>> moves = genmoves(config);
        branchingsum += moves.size();
        for (auto move : moves) {
            if (visited.find(move) != visited.end()) {
                continue;
            }
            int h = h2(move, goal);
            if (goaltest(move, goal)) {
                return {branchingsum, totalnodes};
            }
            pq.push({h, move});
        }
    }
    return {-1, -1};
}

pair<int, int> bfs(vector<vector<int>> &start, vector<vector<int>> &goal) {
    queue<vector<vector<int>>> pq;
    pq.push(start);
    int branchingsum = 0;
    int totalnodes = 0;
    set<vector<vector<int>>> visited;
    while (!pq.empty()) {
        vector<vector<int>> config = pq.front();
        visited.insert(config);
        pq.pop();
        totalnodes++;
        vector<vector<vector<int>>> moves = genmoves(config);
        branchingsum += moves.size();
        for (auto move : moves) {
            if (visited.find(move) != visited.end()) {
                continue;
            }
            if (goaltest(move, goal)) {
                return {branchingsum, totalnodes};
            }
            pq.push(move);
        }
    }
    return {-1, -1};
}

pair<int, int> dfs(vector<vector<int>> &start, vector<vector<int>> &goal) {
    stack<vector<vector<int>>> st;
    st.push(start);
    int branchingsum = 0;
    int totalnodes = 0;
    set<vector<vector<int>>> visited;

    while (!st.empty()) {
        vector<vector<int>> config = st.top();
        st.pop();
        totalnodes++;
        visited.insert(config);

        if (goaltest(config, goal)) {
            return {branchingsum, totalnodes};
        }

        vector<vector<vector<int>>> moves = genmoves(config);
        branchingsum += moves.size();

        for (auto move : moves) {
            if (visited.find(move) != visited.end()) {
                continue;
            }
            st.push(move);
        }
    }

    return {-1, -1};
}

vector<vector<int>> gen() {
    vector<vector<int>> config(3, vector<int>(3, 0));
    for (int i = 1; i <= 8; i++) {
        int x = rand() % 3;
        int y = rand() % 3;
        while (config[x][y] != 0) {
            x = rand() % 3;
            y = rand() % 3;
        }
        config[x][y] = i;
    }
    return config;
}

int main() {
    srand(time(0));
    vector<vector<int>> goal = {{1, 2, 3}, {8, 0, 4}, {7, 6, 5}};

    int totalNodesCheckedH1 = 0, totalNodesCheckedH2 = 0, totalNodesCheckedBFS = 0, totalNodesCheckedDFS = 0;

    int states = 10;
    int solvableStates = 0;

    while (states--) {
        vector<vector<int>> start = gen();
        if (!isSolvable(start)) {
            continue;
        }
        solvableStates++;

        auto res1 = solver1(start, goal);
        auto res2 = solver2(start, goal);
        auto res3 = bfs(start, goal);
        auto res4 = dfs(start, goal);

        totalNodesCheckedH1 += res1.second;
        totalNodesCheckedH2 += res2.second;
        totalNodesCheckedBFS += res3.second;
        totalNodesCheckedDFS += res4.second;
    }

    cout << "Average nodes checked for H1: " << totalNodesCheckedH1 / solvableStates << endl;
    cout << "Average nodes checked for H2: " << totalNodesCheckedH2 / solvableStates << endl;
    cout << "Average nodes checked for BFS: " << totalNodesCheckedBFS / solvableStates << endl;
    cout << "Average nodes checked for DFS: " << totalNodesCheckedDFS / solvableStates << endl;

    return 0;
}
