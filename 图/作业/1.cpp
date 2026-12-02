#include<iostream>
#include<cstring>
#include<queue>
#define KeyMaxVertex 10
using namespace std;

//顶点值的类型、边的权值类型
typedef char VerTexType;
typedef int ArcType;

//构建边结构体
typedef struct ArcNode{
    int adjvex;
    ArcType w;
    struct ArcNode* nextnode;
}ArcNode;
//构建顶点结构体
typedef struct VNode
{
    VerTexType data;
    ArcNode* firstnode;
}VNode;

//构建表结构体
typedef struct 
{
    int arcnum,vexnum;
    VNode vexs[KeyMaxVertex];
}ALGragph;

//先连边(头插法双连)
void CreateArc(ALGragph &G,int i,int j,int w){
    ArcNode* p1=new ArcNode;
    p1->adjvex=j;
    p1->nextnode=G.vexs[i].firstnode;
    G.vexs[i].firstnode=p1;
    p1->w=w;

    ArcNode* p2=new ArcNode;
    p2->adjvex=i;
    p2->nextnode=G.vexs[j].firstnode;
    G.vexs[j].firstnode=p2;
    p2->w=w;
}
//建立邻接表
void CreateGraph(ALGragph &G){
    cin>>G.vexnum>>G.arcnum;
    for(int i=0;i<G.vexnum;i++){
        cin>>G.vexs[i].data;
        G.vexs[i].firstnode=NULL;
    }

    for(int i=0;i<G.arcnum;i++){
        int m,n,w;
        cin>>m>>n>>w;
        CreateArc(G,m,n,w);
    }
}

//BFS
void BFS(const ALGragph& G,int v,bool visited[]){
    queue<int> q;
    q.push(v);
    cout<<G.vexs[v].data;
    visited[v]=true;
    while(!q.empty()){
        int cur=q.front();
        q.pop();
        ArcNode* p=G.vexs[cur].firstnode;
        while(p!=NULL){
            if(visited[p->adjvex]==false){
            q.push(p->adjvex);
            cout<<G.vexs[p->adjvex].data;
            visited[p->adjvex]=true;
            }
            p=p->nextnode;
        }
    }
}
//BFSG
void BFSG(const ALGragph &G){
    bool visited[KeyMaxVertex];
    memset(visited,false,sizeof(visited));
    bool firstComp = true;
    for(int i=0;i<G.vexnum;i++){
        if(visited[i]==false){
            if (!firstComp) {
                cout << '\n';
            }
            BFS(G, i, visited);
            firstComp = false;
        }
    }
}
int main(){
    ALGragph G;
    int KMaxVertex;
    cin>>KMaxVertex;
    CreateGraph(G);
    BFSG(G);
    return 0;
}