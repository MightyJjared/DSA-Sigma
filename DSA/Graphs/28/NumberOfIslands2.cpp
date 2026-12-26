
/*
Problem: Number of Islands After K Operations

Approach:
- Disjoint Set Union (DSU)
- Union by Size + Path Compression
- Initially, all cells are water.
- Whenever a new land cell is added, increment the island count.
- Check its 4 neighbouring cells (up, down, left, right).
- If a neighbouring cell is land and belongs to a different
  component, merge both components and decrement the count.
- Use a 2D visited array to identify land cells.
- Convert 2D coordinates into a 1D DSU index:
      index = row * m + col

Time Complexity:
O(n * m + k * α(n * m))

Space Complexity:
O(n * m)

Where:
n = Number of rows
m = Number of columns
k = Number of operations
α = Inverse Ackermann function (practically constant)

*/

class DisjointSet{
    public:
    int n;
    vector<int> size;
    vector<int> parent;
    DisjointSet(int n){

        this -> n = n;

        parent.resize(n);
        size.resize(n);

        for(int i =0; i < n; i++){
            parent[i] = i;
            size[i] = 1;
        }
    }

    int findParent(int u){
        if(parent[u] == u){
            return u;
        }
        return parent[u] = findParent(parent[u]);
    }

    void unionbySize(int u, int v){
        int ParU = findParent(u);
        int ParV = findParent(v);

        if(ParU == ParV){
            return;
        }
        if(size[ParU] >= size[ParV]){
            parent[ParV] = ParU;
            size[ParU] += size[ParV];
        }
        else if(size[ParU] < size[ParV]){
            parent[ParU] = ParV;
            size[ParV] += size[ParU];
        }
    }
};
class Solution {
  public:
    vector<int> numOfIslands(int n, int m, vector<vector<int>> &operators) {
        // code here
        vector<vector<bool>> visited(n, vector<bool> (m, false));
               vector<int> result;

               DisjointSet ds(n*m);

               int count = 0;
               int row[] = {-1, 0, 0, 1};
               int col[] = {0, -1, 1, 0};

               for(auto itr: operators){
                   int u = itr[0];
                   int v = itr[1];

                   if(visited[u][v] == false){
                       visited[u][v] = true;
                       count += 1;

                       for(int i =0; i < 4; i++){
                           int newRow = row[i] + u;
                           int newCol = col[i] + v;

                           if(newRow >= 0 && newRow < n && newCol < m && newCol >= 0){
                               if(visited[newRow][newCol] == true){
                                   int neighbour = (m * newRow) + newCol;
                                   int current = (m * u) + v;

                                   if(ds.findParent(current) != ds.findParent(neighbour)){
                                       count -= 1;
                                       ds.unionbySize(neighbour, current);
                                   }
                               }
                           }
                       }
                   }
                   result.push_back(count);
               }
               return result;
    }
};