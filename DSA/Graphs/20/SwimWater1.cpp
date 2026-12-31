// leetcode 947
// - Time: (O(N^2 log N))
// - Space: (O(N^2))
class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();

        vector<vector<int>> distance(n, vector<int>(n, 1e8));
        distance[0][0] = grid[0][0];

        int r[] = {-1, 0, 0, 1};
        int c[] = {0, -1, 1, 0};

        priority_queue<
            pair<int, pair<int,int>>,
            vector<pair<int, pair<int,int>>>,
            greater<pair<int, pair<int,int>>>
        > pq;

        pq.push({grid[0][0], {0, 0}});

        while(pq.size() > 0) {
            int d = pq.top().first;
            int row = pq.top().second.first;
            int col = pq.top().second.second;

            pq.pop();

            if(d > distance[row][col]) continue;

            if(row == n-1 && col == n-1) {
                return d;
            }

            for(int i = 0; i < 4; i++) {
                int nextrow = row + r[i];
                int nextcol = col + c[i];

                if(nextrow >= 0 && nextcol >= 0 &&
                   nextrow < n && nextcol < n) {

                    int x = max(d, grid[nextrow][nextcol]);

                    if(distance[nextrow][nextcol] > x) {
                        distance[nextrow][nextcol] = x;
                        pq.push({x, {nextrow, nextcol}});
                    }
                }
            }
        }

        return -1;
    }
};
