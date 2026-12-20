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
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        if(!root) return ans;
        while(root) {
            TreeNode* right = root->right;
            if(right) {
                while(right->left && right->left!=root) {
                    right = right->left;
                }
                if(right->left) {
                    right->left = nullptr;
                    root = root->left;
                }
                else {
                    ans.push_back(root->val);
                    right->left = root;
                    root = root->right;
                }
            }
            else {
                ans.push_back(root->val);
                root = root->left;
            }
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};