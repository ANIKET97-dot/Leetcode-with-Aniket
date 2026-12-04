class Solution {
public:

int solve(int src, map<int, vector<pair<int, int>>> &mp, int n){
    vector<int> dis(n + 1, INT_MAX);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dis[src] = 0;
    pq.push({0, src});

    while (!pq.empty()){
        int node = pq.top().second;
        int prev_cost = pq.top().first;
        pq.pop();

        if (dis[node] < prev_cost){
            continue;
        }
        vector<pair<int, int>> child = mp[node];
        for (int i = 0; i < child.size(); i++){
            int ne = child[i].first;
            int cost = child[i].second;
            int total_time = prev_cost + cost;

            if (dis[ne] > total_time){
                dis[ne] = total_time;
                pq.push({total_time, ne});
            }
        }
    }
    int ans = 0;
    for (int i = 1; i < n + 1; i++){
        if (dis[i] == INT_MAX){
            return -1;
        }
        else{
            ans = max(ans, dis[i]);
        }
    }

    return ans;
}
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // map<int, vector<pair<int, int>> mp;
        map<int, vector<pair<int, int>>> mp;
        int s = times.size();
        for (int i = 0; i < s; i++){
            int u = times[i][0];
            int v = times[i][1];
            int c = times[i][2];
            mp[u].push_back({v, c});
        }
        return solve(k, mp, n);
    }
};