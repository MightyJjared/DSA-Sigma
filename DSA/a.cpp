#include <iostream>
#include <vector>
using namespace std;

class Graph{
    int v;
    vector<pair<int,int>> *l;

    public:
    Graph(int v){
        this -> v = v;
        l = new vector<pair<int, int>> [v];
    }

    void addedge(int u, int v, int w){
        l[u].push_back({v, w});
        l[v].push_back({u, w});
    }
};

int main(){
    Graph graph(5);

    graph.addedge(0,1,2);
    graph.addedge(1,2,3);
    graph.addedge(0,2,1);
    graph.addedge(1,3,4);
    graph.addedge(0,4,2);
    printf("Hello World");
    return 0;
}
