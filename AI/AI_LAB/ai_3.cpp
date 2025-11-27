#include <bits/stdc++.h>
using namespace std;

int nodes = 0;

vector<int> randomCandidate(int m, int n)
{
    vector<int> node(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        node[i] = rand() % 2;
    }
    return node;
}

vector<vector<int>> generateksat(int k, int m, int n)
{
    vector<vector<int>> k_sat;
    for (int i = 0; i < m; i++)
    {
        vector<int> clause;
        unordered_set<int> s;
        for (int j = 0; j < k; j++)
        {
            int var = rand() % n + 1;
            if (rand() % 2)
            {
                var = -var;
            }
            while (s.find(var) != s.end() || s.find(-var) != s.end())
            {
                var = rand() % n + 1;
                if (rand() % 2)
                {
                    var = -var;
                }
            }
            s.insert(var);
            clause.push_back(var);
        }
        k_sat.push_back(clause);
    }
    return k_sat;
}

void print(const vector<vector<int>> &k_sat)
{
    for (int i = 0; i < k_sat.size(); i++)
    {
        cout << "(";
        for (int j = 0; j < k_sat[i].size(); j++)
        {
            if (k_sat[i][j] < 0)
            {
                cout << "~" << "x" << -k_sat[i][j];
            }
            else
            {
                cout << "x" << k_sat[i][j];
            }
            if (j != k_sat[i].size() - 1)
            {
                cout << " v ";
            }
        }
        cout << ")";
        if (i != k_sat.size() - 1)
        {
            cout << " ^ ";
        }
    }
    cout << endl;
}

int evaluate(const vector<vector<int>> &k_sat, const vector<int> &assignment)
{
    int count = 0;
    for (int i = 0; i < k_sat.size(); i++)
    {
        bool clause = false;
        for (int j = 0; j < k_sat[i].size(); j++)
        {
            if (k_sat[i][j] < 0)
            {
                if (assignment[-k_sat[i][j]] == 0)
                {
                    clause = true;
                    break;
                }
            }
            else
            {
                if (assignment[k_sat[i][j]] == 1)
                {
                    clause = true;
                    break;
                }
            }
        }
        if (clause)
        {
            count++;
        }
    }
    return count;
}

void printsolution(const vector<vector<int>> &k_sat, const vector<int> &assignment, int n)
{
    cout << "Assignment: ";
    for (int i = 1; i <= n; i++)
    {
        cout << assignment[i] << " ";
    }
    cout << endl;
    cout << "Score: " << evaluate(k_sat, assignment) << endl;
}

vector<pair<int, vector<int>>> moveGen(const vector<vector<int>> &k_sat, const vector<int> &node, int n, int bits = 1)
{
    vector<pair<int, vector<int>>> newnodes;
    if (bits == 1)
    {
        for (int i = 1; i <= n; i++)
        {
            vector<int> temp = node;
            temp[i] = 1 - temp[i];
            newnodes.push_back(make_pair(evaluate(k_sat, temp), temp));
        }
    }
    if (bits == 2)
    {
        for (int i = 1; i <= n; i++)
        {
            for (int j = i + 1; j <= n; j++)
            {
                vector<int> temp = node;
                temp[i] = 1 - temp[i];
                temp[j] = 1 - temp[j];
                newnodes.push_back(make_pair(evaluate(k_sat, temp), temp));
            }
        }
    }
    if (bits == 3)
    {
        for (int i = 1; i <= n; i++)
        {
            for (int j = i + 1; j <= n; j++)
            {
                for (int k = j + 1; k <= n; k++)
                {
                    vector<int> temp = node;
                    temp[i] = 1 - temp[i];
                    temp[j] = 1 - temp[j];
                    temp[k] = 1 - temp[k];
                    newnodes.push_back(make_pair(evaluate(k_sat, temp), temp));
                }
            }
        }
    }
    return newnodes;
}

pair<int, vector<int>> hillClimbing(const vector<vector<int>> &k_sat, int n, int m)
{
    vector<int> node = randomCandidate(m, n);
    int depth = 0;
    vector<pair<int, vector<int>>> newnodes = moveGen(k_sat, node, n);
    sort(newnodes.begin(), newnodes.end());
    vector<int> newnode = newnodes[newnodes.size() - 1].second;

    while (evaluate(k_sat, newnode) > evaluate(k_sat, node))
    {
        node = newnode;
        newnodes = moveGen(k_sat, node, n);
        sort(newnodes.begin(), newnodes.end());
        newnode = newnodes[newnodes.size() - 1].second;
        depth++;
        nodes++;
    }

    return make_pair(depth, newnode);
}

pair<int, vector<int>> iterativeHill(const vector<vector<int>> &k_sat, int n, int m, int iterations = 100)
{
    vector<int> bestNode = randomCandidate(m, n);
    int totalDepth = 0;
    for (int i = 1; i <= iterations; i++)
    {
        pair<int, vector<int>> node = hillClimbing(k_sat, n, m);
        totalDepth += node.first;
        if (evaluate(k_sat, node.second) > evaluate(k_sat, bestNode))
        {
            bestNode = node.second;
        }
    }

    return {totalDepth / 100, bestNode};
}

pair<pair<int, int>, vector<int>> variableNeighbourhoodDescent(const vector<vector<int>> &k_sat, int n, int m)
{
    vector<int> node = randomCandidate(m, n);
    vector<int> bestNode = node;
    int totalNodesVisited = 0;
    int totalDepth = 0;

    for (int i = 1; i <= 3; i++)
    {
        vector<pair<int, vector<int>>> newnodes = moveGen(k_sat, node, n, i);
        totalNodesVisited += newnodes.size();
        sort(newnodes.begin(), newnodes.end());
        vector<int> newnode = newnodes[newnodes.size() - 1].second;

        while (evaluate(k_sat, newnode) > evaluate(k_sat, node))
        {
            nodes++;
            node = newnode;
            newnodes = moveGen(k_sat, node, n, i);
            totalNodesVisited += newnodes.size();
            sort(newnodes.begin(), newnodes.end());
            newnode = newnodes[newnodes.size() - 1].second;
            totalDepth++;
        }
        if (evaluate(k_sat, node) > evaluate(k_sat, bestNode))
        {
            bestNode = node;
        }
    }

    return {{totalNodesVisited, totalDepth}, bestNode};
}

int main()
{
    int k, m, n;

    cout << "Enter the number of literals per clause: ";
    cin >> k;
    cout << "Enter the number of clauses: ";
    cin >> m;
    cout << "Enter the number of variables: ";
    cin >> n;

    srand(time(0));

    ofstream outputFile("results.txt");
    int iterations = 40;
    for (int i = 1; i <= iterations; i++)
    {
        m = i;
        vector<vector<int>> k_sat = generateksat(k, m, n);

        nodes = 0;
        pair<int, vector<int>> result = hillClimbing(k_sat, n, m);
        outputFile << result.first << "," << (nodes) << "\n";

        nodes = 0;
        pair<int, vector<int>> result1 = iterativeHill(k_sat, n, m);
        outputFile << result1.first << "," << (nodes) << "\n";

        nodes = 0;
        auto result2 = variableNeighbourhoodDescent(k_sat, n, m);
        outputFile << result2.first.second << "," << result2.first.first << "\n";
    }

    outputFile.close();

    return 0;
}