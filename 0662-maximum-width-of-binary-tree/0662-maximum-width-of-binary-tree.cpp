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
    int widthOfBinaryTree(TreeNode* root) {
        int ans = 0;
        queue<pair<TreeNode*, int>> q;
        q.push({root, 0});
        while(!q.empty()) {
            int size = q.size();
            long long mini = q.front().second;
            for(int i=0; i<size; i++) {
                TreeNode* node = q.front().first;
                long long curr = q.front().second - mini;
                if(i==size-1) ans = max(ans, (int) (curr+1));
                q.pop();
                if(node->left) q.push({node->left, 2*curr});
                if(node->right) q.push({node->right, 2*curr + 1});
            }
        }
        return ans;
    }
};