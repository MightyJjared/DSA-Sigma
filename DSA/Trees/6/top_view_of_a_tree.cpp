#include <iostream>
#include <queue>
#include <map>
#include <vector>
using namespace std;

    /*
    Question Explanation:

    Given a preorder traversal of a binary tree where -1 represents NULL,
    construct the binary tree and print its top view.

    Input:
    preorder = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1}

    Constructed Binary Tree:
            1
           / \
          2   3
         / \    \
        4   5    6

    Top View (nodes visible from top):
    Output: 4 2 1 3 6
    */

// Top View of Binary Tree using BFS and Ordered Map
// Approach:
// 1. Perform level-order traversal using a queue.
// 2. Maintain the horizontal distance of each node from the root.
// 3. Store the first node encountered at each horizontal distance.
// 4. Use a map to automatically maintain columns in sorted order.
// 5. Print the stored values from leftmost to rightmost column.
//
// Time Complexity: O(N log N)
// BFS visits each node once, and map operations take O(log N).
//
// Space Complexity: O(N)
// Queue and map can store up to O(N) elements.

class node{
    public:
    int data;
    node* left;
    node* right;

    node(int x){
        data = x;
        left = right = NULL;
    }
};

static int idx = -1;
node* binarytree(vector<int> preorder){
    idx++;
    if(preorder[idx] == -1){
        return NULL;
    }
    node* root = new node(preorder[idx]);

    root->left = binarytree(preorder);
    root -> right = binarytree(preorder);
    return root;
}

void topView(node* root){

    queue<pair<node* ,int>> q; // (node, column)

    q.push(make_pair(root,0));

    map<int, int> m; // (column, root -> data)

    while(!q.empty()){ 

        pair<node*, int> p = q.front();

        node*  currentnode = p.first;
        int current_Horizontal_distance = p.second;

        q.pop();

        if(m.count(current_Horizontal_distance) == 0){ // add distance and data in map
            m[current_Horizontal_distance] = currentnode -> data;
        }

        if(currentnode -> left != NULL){
            pair<node*, int> left = make_pair(currentnode->left, current_Horizontal_distance -1);
            q.push(left);
        }
        if(currentnode -> right != NULL){
            pair<node*, int> right = make_pair(currentnode->right, current_Horizontal_distance + 1);
            q.push(right);
        }
    }
    cout << "Top view of a tree = ";
    for(auto itr : m){
        cout << itr.second << " " ;
    }
}

int main(){
    vector<int> preorder = {1,2,4,-1,-1,5,-1,-1,3,-1,6,-1,-1};
    node *  root = binarytree(preorder);

    topView(root);
    cout << endl;
    return 0;
}