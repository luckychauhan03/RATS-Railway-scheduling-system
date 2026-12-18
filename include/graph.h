#ifndef GRAPH_H
#define GRAPH_H
#include "train_list.h"
#define GRAPH_MAX_STATIONS 200
typedef struct Edge { int to, blocked; struct Edge *next; } Edge;
typedef struct { char names[GRAPH_MAX_STATIONS][ROUTE_LEN]; Edge *adj[GRAPH_MAX_STATIONS]; int count; } Graph;
typedef enum { ROUTE_MISSING, ROUTE_BLOCKED, ROUTE_OPEN } RouteAvailability;
RouteAvailability graph_route_status(const Graph *g,const char *origin,const char *destination);
void graph_init(Graph *g);
void graph_free(Graph *g);
int graph_find(const Graph *g,const char *name);
int graph_add_station(Graph *g,const char *name);
int graph_add_route(Graph *g,int a,int b);
int graph_remove_route(Graph *g,int a,int b);
int graph_block_route(Graph *g,int a,int b,int blocked);
int graph_bfs(const Graph *g,int a,int b,int path[]);
int graph_dfs(const Graph *g,int a,int order[]);
void graph_print(const Graph *g);
void graph_import(Graph *g,const TrainList *list);
#endif
