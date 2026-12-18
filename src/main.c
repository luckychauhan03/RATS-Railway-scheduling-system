#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "scheduler.h"
#include "io.h"
#include "graph.h"
static int eof=0;
static int read_line(const char *prompt,char *s,int size){printf("%s",prompt);if(!fgets(s,size,stdin)){eof=1;return 0;}if(!strchr(s,'\n')&&!feof(stdin)){int c;while((c=getchar())!='\n'&&c!=EOF){}return 0;}s[strcspn(s,"\r\n")]=0;return *s!=0;}
static int number(const char *prompt){char s[64],*end;if(!read_line(prompt,s,sizeof s))return -1;errno=0;long n=strtol(s,&end,10);if(errno||end==s||*end||n<0||n>INT_MAX)return -1;return (int)n;}
static int time_input(const char *prompt){char s[64],extra;int h,m;if(!read_line(prompt,s,sizeof s)||sscanf(s,"%d %d %c",&h,&m,&extra)!=2)return -1;return time_to_minutes(h,m);}
static void demo(TrainList *l){for(int i=0;i<15;i++){char name[40];snprintf(name,sizeof name,"Demo-%02d",i+1);Train *t=train_create(1001+i,name,i%2?"Delhi":"Jaipur",i%3?"Ajmer":"Kota",480+(i>=10?2:0),510+(i>=10?2:0),i==14?4:i==13?3:i%3+1);if(t&&!train_list_add(l,t))free(t);}}
static int station_input(const Graph *g,const char *prompt){char s[128];return read_line(prompt,s,sizeof s)?graph_find(g,s):-1;}
static int route_menu(Graph *g,const TrainList *l){
    int changed=0;
    while(!eof){
        puts("\n=========== ROUTE NETWORK MANAGEMENT ===========\n1 Add station\n2 Add route\n3 Remove route\n4 Display adjacency list\n5 Block route\n6 Unblock route\n7 BFS shortest path\n8 DFS traversal\n9 Import routes from train records\n0 Back to dashboard");
        int c=number("Select: ");if(eof||c==0)return changed;
        if(c==1){char s[128];int ok=read_line("Station name: ",s,sizeof s)&&graph_add_station(g,s);changed|=ok;puts(ok?"Station added.":"Invalid or duplicate station, or capacity reached.");}
        else if(c==4)graph_print(g);
        else if(c==9){graph_import(g,l);changed=1;puts("Train routes imported (existing blocked routes preserved; deleted train routes may be restored).");}
        else if(c>=2&&c<=8){int a=station_input(g,"Source station: ");if(a<0){puts("Unknown or invalid station.");continue;}
            int order[GRAPH_MAX_STATIONS],n=0;
            if(c==8){n=graph_dfs(g,a,order);printf("DFS: ");}
            else {int b=station_input(g,"Destination station: ");if(b<0){puts("Unknown or invalid station.");continue;}
                if(c==2){int ok=graph_add_route(g,a,b);changed|=ok;puts(ok?"Route added.":"Cannot add route (duplicate, self-loop or allocation failure).");continue;}
                if(c==3){int ok=graph_remove_route(g,a,b);changed|=ok;puts(ok?"Route removed.":"Route not found.");continue;}
                if(c==5||c==6){int ok=graph_block_route(g,a,b,c==5);changed|=ok;puts(ok?(c==5?"Route blocked.":"Route unblocked."):"Route not found.");continue;}
                n=graph_bfs(g,a,b,order);if(!n){puts("No open path found.");continue;}printf("BFS shortest path: ");
            }
            for(int i=0;i<n;i++)printf("%s%s",i?" -> ":"",g->names[order[i]]);
            puts("");if(c==7)printf("Route hops: %d\n",n-1);
        }else puts("Invalid selection.");
    }
    return changed;
}
int main(void){TrainList l;PlatformManager p;Graph g;graph_init(&g);train_list_init(&l);platform_manager_init(&p);SchedulingPolicy policy=SCHED_FCFS;Metrics metrics={0};int valid=0;
while(!eof){printf("\n================ RATS | STATION CONTROL ================\nTrains: %d/%d | Platforms: %d | Policy: %s\n",l.count,MAX_TRAINS,MAX_PLATFORMS,policy==SCHED_FCFS?"FCFS":"Priority");puts("1 Add train             2 View trains\n3 Simulate FCFS         4 Simulate Priority\n5 Apply delay & reschedule\n6 Save trains           7 Load trains\n8 Platform bookings     9 Exit\n10 Search train ID      11 Route network management\n12 Compare policies     13 Latest analytics\n14 Add demo trains      15 Remove train");int c=number("Select: ");if(eof||c==9)break;
if(c==1){int id=number("Train ID: ");char name[40],a[32],b[32];if(!read_line("Name: ",name,sizeof name)||!read_line("Origin: ",a,sizeof a)||!read_line("Destination: ",b,sizeof b)){puts("Invalid text.");continue;}int at=time_input("Arrival (HH MM): "),dt=time_input("Departure (HH MM): ");int pr=number("Priority 1=Low 2=Normal 3=High 4=Emergency: ");if(dt>=0&&at>=0&&dt<at)dt+=1440;Train *t=train_create(id,name,a,b,at,dt,pr);if(t&&train_list_add(&l,t)){puts("Added.");valid=0;}else{free(t);puts("Invalid train, duplicate ID or capacity reached.");}}
else if(c==2){if(!valid)puts("Schedule not current; simulate to refresh computed times and assignments.");train_list_print(&l);}
else if(c==3||c==4){policy=c==3?SCHED_FCFS:SCHED_PRIORITY;metrics=schedule_run(&l,&p,policy,1,&g);valid=1;metrics_print(metrics);}
else if(c==5){Train *t=train_list_find(&l,number("Train ID: "));int delay=number("Additional delay (minutes): ");if(apply_train_delay(t,delay)){puts("Replaying timetable with updated delay...");metrics=schedule_run(&l,&p,policy,1,&g);valid=1;metrics_print(metrics);}else puts("Invalid train or delay.");}
else if(c==6)puts(save_trains(&l,"data/trains.txt")?"Saved.":"Save failed (check data directory).");
else if(c==7){int n=load_trains(&l,"data/trains.txt");if(n<0)puts("File not found.");else{printf("Loaded %d new records.\n",n);if(n)valid=0;}}
else if(c==8){if(valid)platform_print(&p);else puts("Run a simulation first (schedule not current).");}
else if(c==10){Train *t=train_list_find(&l,number("Train ID: "));if(t)printf("Found: %d %s | %s -> %s | priority %d | external delay %d min\n",t->id,t->name,t->origin,t->destination,t->priority,t->delay_minutes);else puts("Not found.");}
else if(c==11){if(route_menu(&g,&l)&&valid){puts("Network changed; replaying timetable...");metrics=schedule_run(&l,&p,policy,1,&g);metrics_print(metrics);}}
else if(c==12)compare_policies(&l,&g);
else if(c==13){if(valid)metrics_print(metrics);else puts("Run a simulation first.");}
else if(c==14){demo(&l);valid=0;printf("Database now has %d trains. Import routes via menu 11, then 9, before scheduling.\n",l.count);}
else if(c==15){if(train_list_remove(&l,number("Train ID: "))){valid=0;puts("Removed.");}else puts("Not found.");}
else puts("Invalid selection.");}
graph_free(&g);train_list_free(&l);return 0;}
