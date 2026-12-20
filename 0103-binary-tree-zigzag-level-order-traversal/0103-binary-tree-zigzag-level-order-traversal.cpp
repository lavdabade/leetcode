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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if(!root) return ans;
        queue<TreeNode*> q;
        bool leftToRight = true;
        q.push(root);
        while(!q.empty()) {
            int size = q.size();
            int vSize = size;
            vector<int> curr(vSize);
            while(size--) {
                TreeNode* node = q.front();
                q.pop();
                curr[leftToRight ? vSize - size - 1 : size] = node->val;
                if(node->left) q.push(node->left);
                if(node->right) q.push(node->right);
            }
            leftToRight = !leftToRight;
            ans.push_back(curr);
        }
        return ans;
    }
};