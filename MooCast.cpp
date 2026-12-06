#include <iostream>
#include <vector>
#include <cstdio>

using namespace std;

int N;
int x[205], y[205], P[205];
vector<int> adj[205];
int color[205];
int cows_reached = 0;

void dfs(int cow, int marker) {
    color[cow] = marker;
    cows_reached++;

    for (int i = 0; i < adj[cow].size(); i++) {
        int next_cow = adj[cow][i];

        if (color[next_cow] == 0) {
            dfs(next_cow, marker);
        }
    }
}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    cin >> N;
    for (int i = 1; i <= N; i++) {
        cin >> x[i] >> y[i] >> P[i];
    }

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];

            if (dx * dx + dy * dy <= 1LL * P[i] * P[i]) {
                adj[i].push_back(j);
            }
        }
    }

    int max_cows = 0;

    for (int start_cow = 1; start_cow <= N; start_cow++) {
        for (int i = 1; i <= N; i++) {
            color[i] = 0;
        }
        cows_reached = 0;

        dfs(start_cow, 1);

        if (cows_reached > max_cows) {
            max_cows = cows_reached;
        }
    }

    cout << max_cows << "\n";
    return 0;
}
