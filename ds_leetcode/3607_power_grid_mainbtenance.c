#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
int sort_cmp(const int l,const int r){
    return l >= r;
}

void __Marge(int l, int mid, int r,int * tmp_,int* n){  
    for(int i = l;i < mid;i++)tmp_[i] = n[i]; 
    for(int i  = mid;i < r;i++)tmp_[i] = n[i];
    int lix = l,rix = mid;
    for(int i = l;i<r;i++){
        if(lix >= mid){
            n[i] = tmp_[rix++];
        }else if(rix >= r){
            n[i] = tmp_[lix++];
        }else if(sort_cmp(tmp_[lix],tmp_[rix])){
            n[i] = tmp_[rix++];
        }else{
            n[i] = tmp_[lix++];
        }
    }
}

void __margeSort_ns(int* n,int l , int r,int * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(n,l,mid,tmp);
    __margeSort_ns(n,mid,r,tmp);
    __Marge(l,mid,r,tmp,n);
}
void marge_sort_ns(int* n,size_t size_){
    int * tmp = (int*)malloc(sizeof(int)*size_);
    __margeSort_ns(n,0,size_,tmp);
    free(tmp);
}
typedef struct listnode{
    struct listnode* next;
    int value;
}listnode;   
void listnode_init(listnode* node,int value){
    node->next = NULL;
    node->value = value;
}
typedef struct group_lists{
    int* group_lists;
    int group_ix;
    int* ixs;
    int ix_size;
    int size;
}group_lists;
group_lists* group_lists_build(int size,int ixs){
    group_lists* out = (group_lists*)malloc(sizeof(group_lists));
    out->group_ix = 1;
    out->group_lists = (int*)malloc(sizeof(int)*size);
    out->size = size;
    out->ixs = (int*)malloc(sizeof(int)*(ixs + 1));
    out->ixs[0] = 0;
    return out;
}
void group_lists_destory(group_lists* g){
    free(g->group_lists);
    free(g->ixs);
    free(g);
}
typedef struct mutli_lists{
    int size;
    int poolsize;
    listnode* pool;
    int* avalible_list;
    int avalible_ix;
    listnode** lists_head;
    listnode** lists_tail;
} mutli_lists;
mutli_lists* mutli_lists_build(int nodes,int connections){
    mutli_lists* out = (mutli_lists*)malloc(sizeof(mutli_lists));
    out->pool = (listnode*)malloc(sizeof(listnode)*connections);
    out->avalible_list = (int*)malloc(sizeof(int)*connections);
    for(int i = 0;i < connections;i++){
        out->avalible_list[i] = i;
    }
    out->avalible_ix = connections;
    out->lists_head = (listnode**)malloc(sizeof(listnode*)*nodes);
    out->lists_tail = (listnode**)malloc(sizeof(listnode*)*nodes);
    for(int i = 0;i < nodes;i++){
        out->lists_head[i] = NULL;
        out->lists_tail[i] = NULL;
    }
    out->size = nodes;
    out->poolsize = connections;
    return out;
}
listnode* mutli_lists_put_number(mutli_lists* Mlists ,int dest_ix,int value){
    if(Mlists->avalible_ix == 0){
        perror("no nmore nodes");
        abort();
    }
    Mlists->avalible_ix--;
    listnode* list_n = &(Mlists->pool[Mlists->avalible_list[Mlists->avalible_ix]]);
    listnode* front = Mlists->lists_tail[dest_ix];
    listnode_init(list_n,value);
    if(Mlists->lists_tail[dest_ix] == NULL){
        Mlists->lists_head[dest_ix] = list_n;
        Mlists->lists_tail[dest_ix] = list_n;
    }else{
        Mlists->lists_tail[dest_ix]->next = list_n;
        Mlists->lists_tail[dest_ix] = Mlists->lists_tail[dest_ix]->next;
    }
    return front;
}
//return  new front for back
void mutli_lists_delete_number(mutli_lists* Mlists ,listnode* front,int ix,listnode** fl){
    if(Mlists->lists_head[ix] == NULL){
        perror("no,the sub list is empty");
        abort();
    }
    listnode* n ;
    listnode* nFront_for_back;
    if(front == NULL){
        n = Mlists->lists_head[ix];
    }else{
        n = front->next;
    }
    if((front == NULL)){
        Mlists->lists_head[ix] = n->next;
    }else{
        front->next = n->next;
    }
    if(n->next == NULL){
        Mlists->lists_tail[ix] = front;
    }else{
        fl[n->next->value] = front;
    }
    Mlists->avalible_list[Mlists->avalible_ix++] = (n - Mlists->pool);
}
//n1,n2 starts from 0;
void neiboring_lists_put_sides(mutli_lists* Nlists ,int n1,int n2){
    Nlists->avalible_ix--;
    listnode* list_n = &(Nlists->pool[Nlists->avalible_list[Nlists->avalible_ix]]);
    listnode_init(list_n,n2);
    if(Nlists->lists_tail[n1] == NULL){
        Nlists->lists_head[n1] = list_n;
        Nlists->lists_tail[n1] = list_n;
    }else{
        Nlists->lists_tail[n1]->next = list_n;
        Nlists->lists_tail[n1] = Nlists->lists_tail[n1]->next;
    }
    Nlists->avalible_ix--;
    list_n = &(Nlists->pool[Nlists->avalible_list[Nlists->avalible_ix]]);
    listnode_init(list_n,n1);
    if(Nlists->lists_tail[n2] == NULL){
        Nlists->lists_head[n2] = list_n;
        Nlists->lists_tail[n2] = list_n;
    }else{
        Nlists->lists_tail[n2]->next = list_n;
        Nlists->lists_tail[n2] = Nlists->lists_tail[n2]->next;
    }
    
}
void neiboring_lists_dfs(mutli_lists* Nlists,int start_node,int* visited,group_lists* Glists,int ix){
    listnode* r = Nlists->lists_head[start_node];
    visited[start_node] = 1;
    Glists->group_lists[Glists->ixs[ix]++] = start_node;
    while(r != NULL){
        if(!visited[r->value])neiboring_lists_dfs(Nlists,r->value,visited,Glists,ix);
        r = r->next;
    }
}
void mutli_lists_destory(mutli_lists* Mlists){
    free(Mlists->avalible_list);
    free(Mlists->lists_head);
    free(Mlists->lists_tail);
    free(Mlists->pool);
    free(Mlists);
}


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* processQueries(int c, int** connections, int connectionsSize, int* connectionsColSize, int** queries, int queriesSize, int* queriesColSize, int* returnSize) {
    mutli_lists* g = mutli_lists_build(c,connectionsSize*2);
    for(int i = 0;i < connectionsSize;i++){
        neiboring_lists_put_sides(g,connections[i][0] - 1,connections[i][1] - 1);
    }
    int vis[10] = {0};
    /*
    for(int i = 0;i < g->size;i++){
        listnode* n = g->lists_head[i];
        while (n != NULL){
            printf("%d ",n->value);
            n = n->next;
        }
        printf("\n");
    }
    */
    group_lists* group_temp = group_lists_build(c,c);
    for(int i = 0;i < c;i++){
        if(vis[i] == 0){
            group_temp->ixs[group_temp->group_ix] = group_temp->ixs[group_temp->group_ix - 1];
            neiboring_lists_dfs(g,i,vis,group_temp,group_temp->group_ix);
            group_temp->group_ix++;
        }
    }
    /*
    for(int i = 0;i < c;i++){
        printf("%d ",group_temp->group_lists[i]);
    }
    printf("\n");
    for(int i = 0;i < group_temp->group_ix;i++){
        printf("%d ",group_temp->ixs[i]);
    }
    printf("\n");
    mutli_lists_destory(g);
    */
    for(int i = 1;i < group_temp->group_ix;i++){
        //printf("%d ",i);
        marge_sort_ns(group_temp->group_lists + group_temp->ixs[i - 1] , group_temp->ixs[i] - group_temp->ixs[i - 1]);
    }
    /*
    for(int i = 0;i < c;i++){
        printf("%d ",group_temp->group_lists[i]);
    }
    
    printf("\n");
    */
    mutli_lists* group_lists_interval = mutli_lists_build(c,c);
    listnode** flags = (listnode**)malloc(sizeof(listnode*)*c);
    int* status = (int*)malloc(sizeof(int)*c);
    for(int i = 0;i < c;i++)status[i] = 1;
    int* intervals = (int*)malloc(sizeof(int)*c);
    for(int i = 1;i < group_temp->group_ix;i++){
        for(int j = group_temp->ixs[i - 1];j < group_temp->ixs[i];j++){
            flags[group_temp->group_lists[j]] = mutli_lists_put_number(group_lists_interval,i - 1,group_temp->group_lists[j]);
            intervals[group_temp->group_lists[j]] = i - 1;
        }
    }
    /*
    for(int i = 0;i < group_lists_interval->size;i++){
        listnode* n = group_lists_interval->lists_head[i];
        while (n != NULL){
            printf("%d ",n->value);
            n = n->next;
        }
        printf("\n");
    }
    */
    int* out = (int*)malloc(sizeof(int)*queriesSize);
    int out_ix = 0;
    for(int i = 0;i < queriesSize;i++){
        if(queries[i][0] == 1){
            if(group_lists_interval->lists_head[intervals[queries[i][1] - 1]] == NULL){
                out[out_ix++] = -1;
            }else if(flags[queries[i][1] - 1] == NULL){
                out[out_ix++] = (group_lists_interval->lists_head[intervals[queries[i][1] - 1]])->value + 1;
            }else{
                out[out_ix++] = flags[queries[i][1] - 1]->next->value + 1;
            }
            //printf("%d\n",out[out_ix - 1]);
        }else{
            if(status[queries[i][1] - 1] != 0)mutli_lists_delete_number(group_lists_interval,flags[queries[i][1] - 1],intervals[queries[i][1] - 1],flags);
            flags[queries[i][1] - 1] = NULL;
            status[queries[i][1] - 1] = 0;
            /*
            for(int i = 0;i < group_lists_interval->size;i++){
                listnode* n = group_lists_interval->lists_head[i];
                while (n != NULL){
                    printf("%d ",n->value);
                    n = n->next;
                }
                printf("\n");
            }
            */
        }
    }
    *returnSize = out_ix;
    group_lists_destory(group_temp);
    mutli_lists_destory(group_lists_interval);
    free(intervals);
    free(flags);
    return out;
}

int main(){
    int c = 5;
    int connections[4][2] = {{3,5},{1,2},{4,2},{1,4}};
    int** conn = (int**)malloc(sizeof(int*)*4);
    for(int i = 0;i < 4;i++){
        conn[i] = (int*)malloc(sizeof(int*)*2);
        for(int j = 0;j < 10;j++){
            conn[i][j] = connections[i][j];
        }
    }
    int quries[][2]= {{1,3},{2,3},{1,3},{1,5},{2,5},{1,5},{1,4},{2,4},{1,4},{1,2}};
    int** q = (int**)malloc(sizeof(int*)*10); 
    for(int i = 0;i < 10;i++){
        q[i] = (int*)malloc(sizeof(int)*2);
        for(int j = 0;j < 10;j++){
            q[i][j] = quries[i][j];
        }
    }
    int rs;
    int * out = processQueries(c,conn,0,NULL,q,10,NULL,&rs);
}

