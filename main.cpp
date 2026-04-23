#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
private:
    int count;
    int result;
    
    void reverseInorder(TreeNode* node, int k) {
        if (node == nullptr || count >= k) return;
        
        reverseInorder(node->right, k);
        
        count++;
        if (count == k) {
            result = node->val;
            return;
        }
        
        reverseInorder(node->left, k);
    }
    
public:
    int kthLargest(TreeNode* root, int k) {
        count = 0;
        result = -1;
        reverseInorder(root, k);
        return result;
    }
};

TreeNode* buildTree(vector<string>& nodes) {
    if (nodes.empty() || nodes[0] == "null") return nullptr;
    
    TreeNode* root = new TreeNode(stoi(nodes[0]));
    vector<TreeNode*> queue;
    queue.push_back(root);
    
    int i = 1;
    while (i < nodes.size()) {
        vector<TreeNode*> nextLevel;
        for (TreeNode* node : queue) {
            if (node == nullptr) continue;
            
            if (i < nodes.size() && nodes[i] != "null") {
                node->left = new TreeNode(stoi(nodes[i]));
                nextLevel.push_back(node->left);
            } else {
                nextLevel.push_back(nullptr);
            }
            i++;
            
            if (i < nodes.size() && nodes[i] != "null") {
                node->right = new TreeNode(stoi(nodes[i]));
                nextLevel.push_back(node->right);
            } else {
                nextLevel.push_back(nullptr);
            }
            i++;
        }
        queue = nextLevel;
    }
    
    return root;
}

void deleteTree(TreeNode* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    string line;
    getline(cin, line);
    
    size_t rootPos = line.find("root = [");
    size_t cntPos = line.find("cnt = ");
    
    if (rootPos == string::npos || cntPos == string::npos) {
        cerr << "Invalid input format" << endl;
        return 1;
    }
    
    size_t start = rootPos + 8;
    size_t end = line.find(']', start);
    string rootStr = line.substr(start, end - start);
    
    start = cntPos + 6;
    string cntStr = line.substr(start);
    int cnt = stoi(cntStr);
    
    vector<string> nodes;
    stringstream ss(rootStr);
    string token;
    while (getline(ss, token, ',')) {
        size_t first = token.find_first_not_of(" \t");
        size_t last = token.find_last_not_of(" \t");
        if (first != string::npos) {
            token = token.substr(first, last - first + 1);
        }
        nodes.push_back(token);
    }
    
    TreeNode* root = buildTree(nodes);
    Solution sol;
    int result = sol.kthLargest(root, cnt);
    cout << result << endl;
    
    deleteTree(root);
    
    return 0;
}
