#include <string>
#include <vector>
#include <algorithm>

class Solution {
private:
    
    int getHeight(TreeNode* node) {
        if (node == nullptr) {
            return -1;
        }
        return 1 + std::max(getHeight(node->left), getHeight(node->right));
    }

    void fill(TreeNode* node, int row, int col, int height,
              std::vector<std::vector<std::string>>& res) {
        if (node == nullptr) {
            return;
        }

        res[row][col] = std::to_string(node->val);

        if (row < height) {
            int offset = 1 << (height - row - 1);
            fill(node->left, row + 1, col - offset, height, res);
            fill(node->right, row + 1, col + offset, height, res);
        }
    }

public:
    std::vector<std::vector<std::string>> printTree(TreeNode* root) {
        int height = getHeight(root);
        int rows = height + 1;
        int cols = (1 << (height + 1)) - 1;

        std::vector<std::vector<std::string>> res(
            rows, std::vector<std::string>(cols, "")
        );

        fill(root, 0, (cols - 1) / 2, height, res);
        return res;
    }
};