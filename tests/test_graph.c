#include <assert.h>
#include <stdio.h>
#include "graph.h"
int main(void){Graph g;graph_init(&g);int p[GRAPH_MAX_STATIONS];
assert(graph_add_station(&g," Jaipur "));assert(!graph_add_station(&g,"JAIPUR"));assert(!graph_add_station(&g,"   "));assert(!graph_add_station(&g,"Bad@Name"));assert(!graph_add_station(&g,"abcdefghijklmnopqrstuvwxyz0123456789"));
assert(graph_add_station(&g,"Delhi"));assert(graph_add_station(&g,"Kota"));assert(graph_add_station(&g,"Ajmer"));assert(graph_find(&g,"jaipur")==0);assert(graph_find(&g,"missing")==-1);
assert(graph_add_route(&g,0,1));assert(graph_add_route(&g,1,2));assert(graph_add_route(&g,0,3));assert(graph_add_route(&g,3,2));assert(!graph_add_route(&g,1,0));assert(!graph_add_route(&g,0,0));assert(!graph_add_route(&g,0,99));
assert(graph_bfs(&g,0,2,p)==3&&p[0]==0&&p[2]==2);assert(graph_bfs(&g,1,0,p)==2);assert(graph_dfs(&g,0,p)==4);
assert(graph_block_route(&g,0,3,1));assert(graph_bfs(&g,0,2,p)==3&&p[1]==1);assert(graph_block_route(&g,1,0,1));assert(!graph_bfs(&g,0,2,p));assert(!graph_bfs(&g,2,0,p));assert(graph_dfs(&g,0,p)==1);assert(graph_bfs(&g,0,0,p)==1);assert(graph_block_route(&g,3,0,0));assert(graph_bfs(&g,2,0,p)==3&&p[1]==3);
assert(graph_remove_route(&g,0,3));assert(!graph_remove_route(&g,3,0));assert(!graph_block_route(&g,0,3,0));assert(!graph_bfs(&g,0,2,p));assert(graph_add_route(&g,3,0));assert(graph_bfs(&g,0,2,p)==3);assert(graph_block_route(&g,0,1,0));assert(graph_bfs(&g,1,0,p)==2);assert(!graph_bfs(&g,-1,0,p));assert(!graph_dfs(&g,99,p));graph_print(&g);graph_free(&g);assert(g.count==0);puts("All route network assertions passed.");return 0;}
