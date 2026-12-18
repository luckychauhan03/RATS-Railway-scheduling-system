#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "graph.h"

/* Normalize names; allow letters, digits, spaces, hyphens, apostrophes and dots. */
static int normalize(const char *s,char out[ROUTE_LEN]) {
    if(!s)return 0;
    int n=0, pending=0, alnum=0;
    for(;*s;s++) {
        unsigned char c=(unsigned char)*s;
        if(c==' '||c=='\t'){if(n)pending=1;continue;}
        if(!isalnum(c)&&c!='-'&&c!='\''&&c!='.')return 0;
        if(n+pending>=ROUTE_LEN-1)return 0;
        if(pending)out[n++]=' ';
        pending=0;out[n++]=(char)c;if(isalnum(c))alnum=1;
    }
    out[n]=0;return alnum;
}
static int equal(const char *a,const char *b){while(*a&&*b){if(tolower((unsigned char)*a++)!=tolower((unsigned char)*b++))return 0;}return *a==*b;}
void graph_init(Graph *g){memset(g,0,sizeof *g);}
void graph_free(Graph *g){for(int i=0;i<g->count;i++){Edge *e=g->adj[i];while(e){Edge *next=e->next;free(e);e=next;}}graph_init(g);}
int graph_find(const Graph *g,const char *name){char s[ROUTE_LEN];if(!normalize(name,s))return -1;for(int i=0;i<g->count;i++)if(equal(g->names[i],s))return i;return -1;}
int graph_add_station(Graph *g,const char *name){char s[ROUTE_LEN];if(g->count>=GRAPH_MAX_STATIONS||!normalize(name,s)||graph_find(g,s)>=0)return 0;strcpy(g->names[g->count++],s);return 1;}
static int valid(const Graph *g,int a){return a>=0&&a<g->count;}
static Edge *edge(const Graph *g,int a,int b){for(Edge *e=g->adj[a];e;e=e->next)if(e->to==b)return e;return NULL;}
RouteAvailability graph_route_status(const Graph *g,const char *origin,const char *destination){
    if(!g || !origin || !destination)return ROUTE_MISSING;
    int a=graph_find(g,origin), b=graph_find(g,destination);
    if(!valid(g,a)||!valid(g,b)||a==b)return ROUTE_MISSING;
    const Edge *x=edge(g,a,b), *y=edge(g,b,a);
    if(!x||!y)return ROUTE_MISSING;
    return x->blocked||y->blocked?ROUTE_BLOCKED:ROUTE_OPEN;
}
int graph_add_route(Graph *g,int a,int b){if(!valid(g,a)||!valid(g,b)||a==b||edge(g,a,b)||edge(g,b,a))return 0;Edge *x=malloc(sizeof *x),*y=malloc(sizeof *y);if(!x||!y){free(x);free(y);return 0;}*x=(Edge){b,0,g->adj[a]};*y=(Edge){a,0,g->adj[b]};g->adj[a]=x;g->adj[b]=y;return 1;}
static void remove_edge(Graph *g,int a,int b){Edge **p=&g->adj[a];while(*p&&(*p)->to!=b)p=&(*p)->next;if(*p){Edge *old=*p;*p=old->next;free(old);}}
int graph_remove_route(Graph *g,int a,int b){if(!valid(g,a)||!valid(g,b)||!edge(g,a,b)||!edge(g,b,a))return 0;remove_edge(g,a,b);remove_edge(g,b,a);return 1;}
int graph_block_route(Graph *g,int a,int b,int blocked){if(!valid(g,a)||!valid(g,b))return 0;Edge *x=edge(g,a,b),*y=edge(g,b,a);if(!x||!y)return 0;x->blocked=y->blocked=!!blocked;return 1;}
int graph_bfs(const Graph *g,int a,int b,int path[]){if(!valid(g,a)||!valid(g,b))return 0;int parent[GRAPH_MAX_STATIONS],q[GRAPH_MAX_STATIONS],h=0,t=0;for(int i=0;i<g->count;i++)parent[i]=-1;parent[a]=a;q[t++]=a;while(h<t){int u=q[h++];if(u==b)break;for(Edge *e=g->adj[u];e;e=e->next)if(!e->blocked&&parent[e->to]<0){parent[e->to]=u;q[t++]=e->to;}}if(parent[b]<0)return 0;int n=0;for(int u=b;;u=parent[u]){path[n++]=u;if(u==a)break;}for(int i=0;i<n/2;i++){int tmp=path[i];path[i]=path[n-1-i];path[n-1-i]=tmp;}return n;}
static void visit(const Graph *g,int a,int seen[],int order[],int *n){seen[a]=1;order[(*n)++]=a;for(Edge *e=g->adj[a];e;e=e->next)if(!e->blocked&&!seen[e->to])visit(g,e->to,seen,order,n);}
int graph_dfs(const Graph *g,int a,int order[]){if(!valid(g,a))return 0;int seen[GRAPH_MAX_STATIONS]={0},n=0;visit(g,a,seen,order,&n);return n;}
void graph_print(const Graph *g){printf("Route network: %d stations\n",g->count);for(int i=0;i<g->count;i++){printf("%s:",g->names[i]);if(!g->adj[i])printf(" (no routes)");for(Edge *e=g->adj[i];e;e=e->next)printf(" -> %s [%s]",g->names[e->to],e->blocked?"BLOCKED":"OPEN");puts("");}}
void graph_import(Graph *g,const TrainList *list){for(const Train *t=list->head;t;t=t->next){graph_add_station(g,t->origin);graph_add_station(g,t->destination);graph_add_route(g,graph_find(g,t->origin),graph_find(g,t->destination));}}
