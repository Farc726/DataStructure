#include<iostream>
using namespace std;

typedef int KeyType;

// 顺序表元素类型
typedef struct {
    KeyType key;
} ElemType;

// 顺序表结构定义（有效元素存放在 R[1..length]，R[0] 闲置/留作哨兵）
typedef struct {
    ElemType* R;
    int length;
} SSTable;

//顺序查找（哨兵）
int Search_Seq(SSTable ST,KeyType target){
    ST.R[0].key=target;
    int n=ST.length;
    for(int i=n;i>=0;i--){
        if(ST.R[i].key==target) return i;
    }
}
//二分查找（非递归）
int Search_Bin_1(SSTable ST,KeyType target){
    int low=1;
    int high=ST.length;
    int mid;
    while(low<=high){
        mid=(high+low)/2;
        if(ST.R[mid].key==target)return mid;
        if(target>ST.R[mid].key) low=mid+1;
        else high=mid-1; 
    }
    return 0;
}
//二分查找（递归算法）
int Search_Bin_2(SSTable ST,KeyType target,int low,int high){
    int mid=(high+low)/2;
    if(low<=high){
        if(target>ST.R[mid].key) return Search_Bin_2(ST,target,mid+1,high);
        else if(target<ST.R[mid].key) return Search_Bin_2(ST,target,low,mid-1);
        else return mid;
    }
    return 0;
}

//初始化顺序表
void InitSSTable(SSTable& ST, const KeyType data[], int n) {
    ST.length = n;
    ST.R = new ElemType[ST.length + 1]; // 多开 1 个空间给下标 0
    ST.R[0].key = 0;                     // 下标 0 不作为有效数据使用（在顺序查找的时候存储哨兵）
    for (int i = 1; i <= ST.length; i++) {
        ST.R[i].key = data[i - 1];
    }
}
int main(){
    KeyType sortedData[] = {5, 13, 19, 21, 37, 56, 64, 75, 80, 88, 92};
    int n = sizeof(sortedData) / sizeof(sortedData[0]);

    SSTable ST;
    InitSSTable(ST, sortedData, n);

    KeyType target;
    cout << "请输入要查找的关键字: ";
    cin >> target;

    cout<<Search_Bin_1(ST,target)<<endl;
    cout<<Search_Bin_2(ST,target,1,ST.length)<<endl;
    cout<<Search_Seq(ST,target)<<endl;
    return 0;
}