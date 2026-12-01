class Solution {
public:
    void solve(int room, vector<bool> &vis, vector<vector<int>> &rooms){
        vis[room] = true;
        vector<int> key = rooms[room];

        for (int i = 0; i < key.size(); i++){
            if (vis[key[i]] == false){
                solve(key[i] , vis, rooms);
            }
        }
    }
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int size = rooms.size();
        vector<bool> vis(size, false);
        solve(0, vis, rooms);
        for (int i = 0; i < vis.size(); i++){
            if (vis[i] == false){
                return false;
            }
        }
        return true;
    }
};