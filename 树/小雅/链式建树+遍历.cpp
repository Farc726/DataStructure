//任务拆分为
//1.根据先序序列字符串进行建树   什么存储方式 -- 链式存储
//2.根据建好的树进行中序遍历+层次遍历

#include<iostream>
#include<queue>
using namespace std;
typedef struct TreeNode{
    char data;
    struct TreeNode* lchild;
    struct TreeNode* rchild;
}TreeNode;

//建树函数
//1.明确 返回值为树中节点指针  参数为先序序列字符串并通过下标遍历 又因为要进行递归调用 所以下标要引用传入
//2.明确 核心逻辑 如果为# 那就返回NULL i++ 不为# 就新建树节点 更新i后 建立其左子树和右子树 都建立完之后再返回根节点
TreeNode* CreateTree(char s[],int &i){
    char ch=s[i];
    if(ch=='\0') return NULL;
    i++;
    if(ch=='#') return NULL;
    TreeNode* node=new TreeNode;
    node->data=ch;
    node->lchild=CreateTree(s,i);
    node->rchild=CreateTree(s,i);
    return node;
}

//中序遍历函数
void MidGo(TreeNode* T){
    if(T==NULL) return ;
    MidGo(T->lchild);
    cout<<T->data;
    MidGo(T->rchild);
}

//层序遍历函数
void LevelGo(TreeNode* T){
    queue<TreeNode*> qu;
    if(T==NULL) return;
    qu.push(T);
    while(!qu.empty()){
        TreeNode* cur=qu.front();
        qu.pop();
        cout<<cur->data;
        if(cur->lchild!=NULL) qu.push(cur->lchild);
        if(cur->rchild!=NULL) qu.push(cur->rchild);
    }

}


int main(){
    char s[1000];
    cin>>s;
    int i=0;
    TreeNode*T=CreateTree(s,i);
    MidGo(T);
    cout<<endl;
    LevelGo(T);
    cout<<endl;
    return 0;
}

