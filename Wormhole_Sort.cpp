#include <iostream>
#include <vector>
#include <cstdio>

using namespace std;

int N, M;
vector<int> adj[100005];
int color[100005];
vector<int> widths[100005];
int p[100005];

void dfs(int house, int marker, int min_width) {
    color[house] = marker;

    for (int i = 0; i < adj[house].size(); i++) {
        int next_house = adj[house][i];
        int width = widths[house][i];

        if (color[next_house] == 0 && width >= min_width) {
            dfs(next_house, marker, min_width);
        }
    }
}

bool can_sort(int min_width) {
    for (int house = 1; house <= N; house++) {
        color[house] = 0;
    }

    int marker = 0;
    for (int house = 1; house <= N; house++) {
        if (color[house] == 0) {
            marker++;
            dfs(house, marker, min_width);
        }
    }

    for (int cow = 1; cow <= N; cow++) {
        if (color[cow] != color[p[cow]]) {
            return false;
        }
    }

    return true;
}

int main() {
    freopen("wormsort.in", "r", stdin);
    freopen("wormsort.out", "w", stdout);

    cin >> N >> M;

    bool already_sorted = true;
    for (int i = 1; i <= N; i++) {
        cin >> p[i];
        if (p[i] != i) {
            already_sorted = false;
        }
    }

    if (already_sorted) {
        cout << -1 << "\n";
        return 0;
    }

    int max_w = 0;
    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back(v);
        adj[v].push_back(u);

        widths[u].push_back(w);
        widths[v].push_back(w);

        if (w > max_w) {
            max_w = w;
        }
    }

    int low = 1;
    int high = max_w;
    int answer = -1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (can_sort(mid)) {
            answer = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    cout << answer << "\n";
    return 0;
}
