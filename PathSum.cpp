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
    bool dfs(TreeNode* root, int current_sum, int targetSum) {
        if (root == NULL) {
            return false;
        }

        current_sum += root->val;

        if (root->left == NULL && root->right == NULL) {
            if (current_sum == targetSum) {
                return true;
            } else {
                return false;
            }
        }

        bool found_left = dfs(root->left, current_sum, targetSum);
        bool found_right = dfs(root->right, current_sum, targetSum);

        return found_left || found_right;
    }
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        return dfs(root, 0, targetSum);
    }
};
