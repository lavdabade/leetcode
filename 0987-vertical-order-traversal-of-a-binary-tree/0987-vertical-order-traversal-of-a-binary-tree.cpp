/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        vector<vector<int>> ans;
        map<int, map<int, vector<int>>> mp;
        queue<pair<TreeNode*, pair<int, int>>> q;
        q.push({root, {0, 0}}); 
        while(!q.empty()) {
            TreeNode* node = q.front().first;
            int vertical = q.front().second.first;
            int horizontal = q.front().second.second;
            q.pop();
            mp[vertical][horizontal].push_back(node->val);
            if(node->left) q.push({node->left, {vertical-1, horizontal+1}});
            if(node->right) q.push({node->right, {vertical+1, horizontal+1}});
        }
        for(auto it: mp) {
            vector<int> curr;
            for(auto itt: it.second) {
                sort(itt.second.begin(), itt.second.end());
                curr.insert(curr.end(), itt.second.begin(), itt.second.end());
            }
            ans.push_back(curr);
        }
        return ans;
    }
};