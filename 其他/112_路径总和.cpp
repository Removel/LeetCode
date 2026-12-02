// Definition for a binary tree node.
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
        TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
    };

//暴力解法，遍历然后判断是否有路径和等于目标值
class Solution {
public:
    void dfs(TreeNode* root,int sum,int &target,bool &res){
        if(root==nullptr)return;
        sum += root->val;
        if(sum==target&&root->left==nullptr&&root->right==nullptr){
            res=true;
            return;
        }
        dfs(root->left,sum,target,res);
        dfs(root->right,sum,target,res);
    }

    bool hasPathSum(TreeNode* root, int targetSum) {
        bool res = false;
        int sum = 0;
        dfs(root,sum,targetSum,res);
        return res;
    }
};

//优化剪枝
class Solution {
public:
    //优化剪枝
    void dfs(TreeNode* root,int sum,int &target,bool &res){
        if(root==nullptr||res)return;   //已找到那就不用了
        sum += root->val;
        if(sum==target&&root->left==nullptr&&root->right==nullptr){
            res=true;
            return;
        }
        dfs(root->left,sum,target,res);
        if(res)return; //左边找到了右边就不用找了
        dfs(root->right,sum,target,res);
    }

    bool hasPathSum(TreeNode* root, int targetSum) {
        bool res = false;
        int sum = 0;
        dfs(root,sum,targetSum,res);
        return res;
    }
};