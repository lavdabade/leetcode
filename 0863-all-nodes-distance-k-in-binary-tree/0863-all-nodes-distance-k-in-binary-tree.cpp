/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
private:
    void getParentMap(TreeNode* root, map<TreeNode*, TreeNode*> &mp) {
        if(root->left) {
            mp[root->left] = root;
            getParentMap(root->left, mp);
        }
        if(root->right) {
            mp[root->right] = root;
            getParentMap(root->right, mp);
        }
    }

public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int> ans;
        map<TreeNode*, TreeNode*> mp;
        getParentMap(root, mp);
        set<TreeNode*> visited;
        visited.insert(target);
        queue<TreeNode*> q;
        q.push(target);
        k++;
        while(!q.empty()) {
            int size = q.size();
            k--;
            while(size--) {
                TreeNode* node = q.front();
                q.pop();
                if(k==0) {
                    ans.push_back(node->val);
                    continue;
                }
                if(node->left && visited.find(node->left)==visited.end()) {
                    visited.insert(node->left);
                    q.push(node->left);
                }
                if(node->right && visited.find(node->right)==visited.end()) {
                    visited.insert(node->right);
                    q.push(node->right);
                }
                if(mp.find(node) != mp.end() && visited.find(mp[node])==visited.end()) {
                    visited.insert(mp[node]);
                    q.push(mp[node]);
                }
            }
        }
        return ans;
    }
};