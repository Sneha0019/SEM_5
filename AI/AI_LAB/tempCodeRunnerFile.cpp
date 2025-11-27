#include <iostream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>

using namespace std;

void print(vector<vector<double>>& mat){
    int n = mat.size();
    int m = mat[0].size();
     for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    cout << mat[i][j] << " ";
                }
                cout << endl;
            }
            cout << endl;

}
void cleanDirt(vector<vector<double>>& mat, int row, int col, int n, int m, vector<vector<bool>>& vis, double capacity) {
    queue<pair<double, pair<int, int>>> q;
    q.push({mat[row][col], {row, col}});
    
    while (!q.empty()) {
        auto it = q.front();
        q.pop();



        double currDirt = it.first;
        int currRow = it.second.first;
        int currCol = it.second.second;

        if (vis[currRow][currCol] == false) {
            

            if (currRow + 1 < n && !vis[currRow + 1][currCol] && mat[currRow + 1][currCol] != 2) {
                q.push({mat[currRow + 1][currCol], {currRow + 1, currCol}});
            }

            if (currRow - 1 >= 0 && !vis[currRow - 1][currCol] && mat[currRow - 1][currCol] != 2) {
                q.push({mat[currRow - 1][currCol], {currRow - 1, currCol}});
            }

            if (currCol + 1 < m && !vis[currRow][currCol + 1] && mat[currRow][currCol + 1] != 2) {
                q.push({mat[currCol][currCol + 1], {currRow, currCol + 1}});
            }

            if (currCol - 1 >= 0 && !vis[currRow][currCol - 1] && mat[currRow][currCol - 1] != 2) {
                q.push({mat[currCol][currCol - 1], {currRow, currCol - 1}});
            }

            if (currDirt <= capacity) {
                mat[currRow][currCol] = 0.0;
                vis[currRow][currCol] = true;
            } else if(currDirt > capacity) {
                mat[currRow][currCol] = currDirt - capacity;
            }

            // Display current matrix state
            print(mat);
           
        }
    }
}

int main() {
    cout << "What is the size of your area?" << endl;

    int n, m;
    cin >> n >> m;
    vector<vector<double>> mat(n, vector<double>(m));
    srand(time(0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            double randomDecimal = static_cast<double>(rand()) / RAND_MAX;
            mat[i][j] = randomDecimal;
        }
    }

    // Adding random obstacles
    int numObstacles = 5; 
    for (int i = 0; i < numObstacles; i++) {
        int randRow = rand() % n;
        int randCol = rand() % m;
        
       
        if (randRow == 0 && randCol == 0 || mat[randRow][randCol] == 2) {
            i--; 
        } else {
            mat[randRow][randCol] = 2;
        }
    }

    vector<vector<bool>> vis(n, vector<bool>(m, false));
    
    cout << "Floor without cleaning:" << endl;
    print(mat);
    
    cout << "Enter the capacity:" << endl;
    double capacity;
    cin >> capacity;
    
    cleanDirt(mat, 0, 0, n, m, vis, capacity);

    cout << "After cleaning with vacuum cleaner:" << endl;
   print(mat);

    return 0;
}
