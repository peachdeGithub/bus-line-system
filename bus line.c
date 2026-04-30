#include <stdio.h>
 #include <stdlib.h>
 #define MAX_VERTEX_NUM 30   // 图的最大顶点数
 // 全局访问标记数组
 int visited[MAX_VERTEX_NUM];
 typedef char VertexType;     // 顶点数据类型
 // 边表结点结构
 typedef struct ArcNode
 {
     int adjvex;              // 邻接点索引
     struct ArcNode *nextarc; // 指向下一个边结点
     int info;                // 课本定义的info域（本题未用）
 } ArcNode;
 // 顶点表结点结构
 typedef struct VNode
 {
     VertexType data;         // 顶点数据
     ArcNode *firstarc;       // 指向第一个边结点
 } VNode;
 // 邻接表表示的图结构
 typedef struct
 {
     VNode adjlist[MAX_VERTEX_NUM]; // 顶点数组
     int vexnum, arcnum;            // 顶点数、边数
 } ALGraph;
 //-----------------------------------
 // 1. 查找顶点在图中的索引
 //-----------------------------------
 int LocateVex(ALGraph G, VertexType v)
 {
     int i;
     for (i = 0; i < G.vexnum; ++i)
     {
         if (G.adjlist[i].data == v)
             return i;
     }
     return -1;
 }
 //-----------------------------------
 // 2. 创建无向图（邻接表）
 //-----------------------------------
 void CreateALGraph(ALGraph *G)
 {
     int i, k;
     VertexType v1, v2;
     ArcNode *p1, *p2;
     printf("请输入总顶点数, 总边数, 以空格隔开:\n");
     scanf("%d %d", &G->vexnum, &G->arcnum);
     printf("\n输入每个顶点的数据, 如 A\n");
     for (i = 0; i < G->vexnum; ++i)
     {
         // 优化1：安全清空输入缓冲区，避免上次输入残留
         while (getchar() != '\n');
         printf("请输入第%d个顶点的数据:", i + 1);
         scanf("%c", &G->adjlist[i].data);
         G->adjlist[i].firstarc = NULL;
     }
     printf("\n输入边依附的顶点, 如 A,B\n");
     for (k = 0; k < G->arcnum; ++k)
     {
         // 优化1：安全清空输入缓冲区
         while (getchar() != '\n');
         printf("请输入第%d条边依附的顶点:", k + 1);
         scanf("%c,%c", &v1, &v2);
         int i = LocateVex(*G, v1);
         int j = LocateVex(*G, v2);
         if (i == -1 || j == -1)
         {
             printf("输入的顶点不存在，跳过该边\n");
             continue;
         }
         // 构建v1 -> v2的边结点
         p1 = (ArcNode*)malloc(sizeof(ArcNode));
         p1->adjvex = j;
         p1->nextarc = G->adjlist[i].firstarc;
         G->adjlist[i].firstarc = p1;
         // 构建v2 -> v1的边结点（无向图双向）
         p2 = (ArcNode*)malloc(sizeof(ArcNode));
         p2->adjvex = i;
         p2->nextarc = G->adjlist[j].firstarc;
         G->adjlist[j].firstarc = p2;
     }
 }
 //-----------------------------------
 // 3. 输出路径
 //-----------------------------------
 void PrintPath(ALGraph G, int *path, int pathLen)
 {
     for (int i = 0; i < pathLen; ++i)
     {
         printf("%c ", G.adjlist[path[i]].data);
     }
     printf("\n");
 }
 //-----------------------------------
 // 4. 深度优先 + 回溯 搜索所有路径
 //-----------------------------------
 void FindPaths(ALGraph G, int start, int end, int *path, int pathLen)
 {
     path[pathLen] = start;
     pathLen++;
     if (start == end)
     {
         PrintPath(G, path, pathLen);
     }
     else
     {
         visited[start] = 1;
         ArcNode *p = G.adjlist[start].firstarc;
         while (p != NULL)
         {
             if (visited[p->adjvex] == 0)
             {
                 FindPaths(G, p->adjvex, end, path, pathLen);
                 // 优化2：递归返回时立刻回溯标记，防止死循环
                 visited[p->adjvex] = 0;
             }
             p = p->nextarc;
         }
     }
     // 回溯：从路径中移除当前顶点
     pathLen--;
 }
 //-----------------------------------
 // 主函数
 //-----------------------------------
 int main()
 {
     ALGraph G;
     VertexType v1, v2;
     int i, j, v;
     int path[MAX_VERTEX_NUM];
     CreateALGraph(&G);
     // 优化1：安全清空输入缓冲区
     while (getchar() != '\n');
     printf("请输入要搜索的公交线路的两个顶点:");
     scanf("%c,%c", &v1, &v2);
     i = LocateVex(G, v1);
     j = LocateVex(G, v2);
     if (i == -1 || j == -1)
     {
         printf("输入的顶点不存在！\n");
         return 1;
     }
     // 初始化访问标记数组
     for (v = 0; v < G.vexnum; ++v)
         visited[v] = 0;
     printf("\n从 %c 到 %c 的所有路径：\n", v1, v2);
     FindPaths(G, i, j, path, 0);
     return 0;
 }