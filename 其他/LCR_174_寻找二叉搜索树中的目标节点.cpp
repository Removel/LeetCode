#include <vector>
#include <algorithm>
using namespace std;
// Definition for a binary tree node.
    struct TreeNode {
        int val;
    TreeNode *left;
        TreeNode *right;
        TreeNode() : val(0), left(nullptr), right(nullptr) {}
        TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
        TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
    };

//暴力解法：暴力中序遍历，记录数组，（然后排序，）最后取下标
class Solution {
public:
    void dfs(TreeNode* root,vector<int> &nums){
        if(root==nullptr){return;}
        dfs(root->left,nums);
        nums.push_back(root->val);
        dfs(root->right,nums);
    }
    
    int findTargetNode(TreeNode* root, int cnt) {
        vector<int> nums;
        dfs(root,nums);
        sort(nums.begin(),nums.end());  //由于题目说这道题的树一定是二叉搜索树，所以遍历后就是有序的，不需要排序
        return nums[nums.size()-cnt];
    }
};

//剪枝解法：由于二叉搜索树的性质，我们直接使用后序遍历，直接能够取得要求的排布，然后当遍历到要求的节点时，不再向后遍历：
class Solution {
public:
    void dfs(TreeNode* root,vector<int> &nums,int cnt){
        if(root==nullptr||nums.size()>=cnt){return;}
        dfs(root->right,nums,cnt);
        if (nums.size() >= cnt) return;     //这里右子树遍历时可能就已经收集完成了，需要重新判断，如果此时已满则不得加入
        nums.push_back(root->val);
        dfs(root->left,nums,cnt);
    }
    
    int findTargetNode(TreeNode* root, int cnt) {
        vector<int> res;
        dfs(root,res,cnt);
        return res.back();
    }
};

//更进一步的优化：由于我们只需要第k个节点，所以不需要使用数组来存储所有的节点，只需要一个计数器即可：
class Solution {
public:
    void dfs(TreeNode* root,int cnt,int &ans,int &count){
        if(root==nullptr||count>=cnt){
            return;
        }
        dfs(root->right,cnt,ans,count);
        if (count >= cnt) return;   //这里右子树遍历时可能就已经收集完成了，需要重新判断，如果此时已查到则不得增加
        count++;
        if (count == cnt){
            ans = root->val;
            return ;
        }    
        dfs(root->left,cnt,ans,count);
    }
    
    int findTargetNode(TreeNode* root, int cnt) {
        int ans = -1;
        int count = 0;
        dfs(root,cnt,ans,count);
        return ans;
    }
};
