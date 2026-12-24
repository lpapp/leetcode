#include <cassert>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
    vector<int> sums;
    int dfs(TreeNode* node) { if (!node) return 0; const int s = node->val + dfs(node->left) + dfs(node->right); sums.push_back(s); return s; }
public:
    int maxProduct(TreeNode* root) {
        const long long total = dfs(root);
        long long res = 0;
        for (const int s : sums) res = max(res, s * (total - s));
        return res % 1000000007;
    }
};

int main()
{
    Solution s;
    TreeNode root13(4);
    TreeNode root14(5);
    TreeNode root11(2, &root13, &root14);
    TreeNode root15(3);
    TreeNode root12(3, &root15, nullptr);
    TreeNode root10(1, &root11, &root12);
    assert(s.maxProduct(&root10) == 1);
    TreeNode root25(5);
    TreeNode root26(6);
    TreeNode root23(3);
    TreeNode root24(4, &root25, &root26);
    TreeNode root22(2, &root23, &root24);
    TreeNode root20(1, nullptr, &root22);
    assert(s.maxProduct(&root20) == 1);
    return 0;
}
