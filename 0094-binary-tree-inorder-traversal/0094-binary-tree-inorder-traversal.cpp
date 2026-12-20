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
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> ans;
        stack<TreeNode*> st;
        while(true) {
            if(root) {
                st.push(root);
                root = root->right;
            }
            else {
                if(st.empty()) break;
                root = st.top();
                st.pop();
                ans.push_back(root->val);
                root = root->left;
            }
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};