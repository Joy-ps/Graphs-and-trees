class Solution {
public:
    vector<string> ans;
    void dfs(TreeNode* node, string current_path) {
        if (node == nullptr) return;
        current_path += to_string(node->val);
        if (node->left == nullptr && node->right == nullptr) {
            ans.push_back(current_path);
            return;
        }
        if (node->left != nullptr) {
            dfs(node->left, current_path + "->");
        }
        if (node->right != nullptr) {
            dfs(node->right, current_path + "->");
        }
    }
    vector<string> binaryTreePaths(TreeNode* root) {
        dfs(root, "");
        return ans;
    }
};