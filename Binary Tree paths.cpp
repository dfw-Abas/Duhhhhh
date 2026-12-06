class Solution {
public:
    vector<string> answers;

    void dfs(TreeNode* root, string current_path) {
        if (root == NULL) {
            return;
        }

        current_path += to_string(root->val);

        if (root->right == NULL && root->left == NULL) {
            answers.push_back(current_path);
            return;
        }

        current_path += "->";
        dfs(root->left, current_path);
        dfs(root->right, current_path);
    }

    vector<string> binaryTreePaths(TreeNode* root) {
        dfs(root, "");
        return answers;
    }
};
