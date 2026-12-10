class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>> dist(n + 1, vector<int>(n, INT_MAX));

        int sz = edges.size();

        for (int i = 0; i < n; i++){
            dist[i][i] = 0;
        }

        for (int i = 0; i < sz; i++){
            int u = edges[i][0], v = edges[i][1], wt = edges[i][2];
            dist[u][v] = wt;
            dist[v][u] = wt;
        }

        for (int k = 0; k < n; k++){
            for (int i = 0; i < n; i++){
                for (int j = 0; j < n; j++){
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX){
                        dist[i][j] = min(dist[i][j],  dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        int ansCity = -1;
        int minCities = INT_MAX;

        for (int i = 0; i < n; i++){
            int cnt = 0;
            for (int j = 0; j < n; j++){
                if (i != j && dist[i][j] <= distanceThreshold){
                    cnt++;
                }
            }
            if (cnt <= minCities){
                ansCity = i;
                minCities = cnt;
            }
        }
        return ansCity;
    }
};