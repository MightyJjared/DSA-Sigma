class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();

        queue<int> q;

        vector<int> reverseGraph[n]; // building revrse graph ie with all edges reversed
        for(int i =0; i < n; i++){
            for(auto itr : graph[i]){
                reverseGraph[itr].push_back(i);
            }
        }

        vector<int> indegree(n,0);
        for(int i =0; i< n; i++){// calculating indegree of each node
            for(auto itr : reverseGraph[i]){
                indegree[itr]++;
            }
        }
        for(int i =0; i < n; i++){ // applying toposort
            if(indegree[i] == 0){
                q.push(i);
            }
        }

        vector<int> ans;
        while(q.size() > 0){
            int node = q.front();
            ans.push_back(node);
            q.pop();

            for(auto itr : reverseGraph[node]){
                indegree[itr]--;
                if(indegree[itr] == 0){
                    q.push(itr);
                }
            }
        }

        sort(ans.begin(), ans.end());
        return ans;

        
    }
};