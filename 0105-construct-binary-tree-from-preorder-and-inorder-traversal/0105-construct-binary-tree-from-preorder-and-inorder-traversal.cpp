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
private:
    TreeNode* buildTree(vector<int> &preOrder, int preStart, int preEnd, 
                        vector<int> &inOrder, int inStart, int inEnd,
                        map<int, int> &mp) {
        if(preStart > preEnd || inStart > inEnd) return nullptr;
        int leftEle = mp[preOrder[preStart]] - inStart;
        TreeNode* node = new TreeNode(preOrder[preStart]);
        node->left = buildTree(preOrder, preStart+1, preStart+leftEle, inOrder, inStart, inStart+leftEle-1, mp);
        node->right = buildTree(preOrder, preStart+leftEle+1, preEnd, inOrder, inStart+leftEle+1, inEnd, mp);
        return node;
    }

public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        map<int, int> mp;
        int n = inorder.size();
        for(int i=0; i<n; i++) {
            mp[inorder[i]] = i;
        }
        return buildTree(preorder, 0, n-1, inorder, 0, n-1, mp);
    }
};