class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        map<long long, vector<pair<long long, long long>>> mp;
        const int mod = 1e9 + 7;

        int n1 = roads.size();
        for (long long i = 0; i < n1; i++){
            long long u = roads[i][0];
            long long v = roads[i][1];
            long long c = roads[i][2];

            mp[u].push_back({v, c});
            mp[v].push_back({u, c});
        }

        vector<long long> ways(n, 0);
        vector<long long> dist(n, LONG_MAX);

        long long src = 0;
        ways[0] = 1;

        dist[0] = 0;

        priority_queue<pair<long long, long long>,vector<pair<long long, long long>>,greater<pair<long long, long long>>> pq;

        pq.push({0, src});

        while (!pq.empty()){
            long long cost = pq.top().first;
            long long node = pq.top().second;
            pq.pop();

            if (cost > dist[node]){
                continue;
            }

            vector<pair<long long, long long>> child = mp[node];

            for (int k = 0; k < child.size(); k++){
                long long ne = child[k].first;
                long long nc = child[k].second;

                long long total_cost = nc + cost;

                if (total_cost < dist[ne]){
                    dist[ne] = total_cost;
                    ways[ne] = ways[node];
                    pq.push({total_cost, ne});
                }

                else if (total_cost == dist[ne]){
                    ways[ne] = (ways[ne] % mod + ways[node] % mod) % mod;
                }
            }
        }
        return ways[n - 1];
    }
};