#include<iostream>
#define MAXNUM 1000
using namespace std;
//创建顺序表
void Create(int tree[],int num){
    for(int i=1;i<=num;i++){
            cin>>tree[i];
    }
}

//查找两个节点的最近公共祖先 核心功能函数
void nearestA(int i,int j,int tree[]){
    int ances_i_j;
    if(tree[i]==0||tree[j]==0){
        if(tree[i]==0){
            cout<<"ERROR: T["<<i<<"] is NULL"<<endl;
        }else if(tree[j]==0){
            cout<<"ERROR: T["<<j<<"] is NULL"<<endl;
        }
    }else{
        int ances_i=i/2;
        int ances_j=j/2;
        while(ances_i!=ances_j){
            if(ances_i>ances_j){
                ances_i/=2;
            }else{
                ances_j/=2;
            }
        }
        ances_i_j=ances_i;
        cout<<ances_i_j<<" "<<tree[ances_i_j]<<endl;
}
        
    }
    
int main(){
    int n;
    cin>>n;
    int tree[MAXNUM];
    Create(tree,n);
    int i,j;
    cin>>i>>j;
    nearestA(i,j,tree);
    return 0;
}