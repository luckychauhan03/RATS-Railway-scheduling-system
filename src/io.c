#include <stdio.h>
#include <stdlib.h>
#include "io.h"
int save_trains(const TrainList *list,const char *filename){FILE *f=fopen(filename,"w");if(!f)return 0;int ok=1;for(const Train *t=list->head;t;t=t->next)if(fprintf(f,"%d|%s|%s|%s|%d|%d|%d|%d\n",t->id,t->name,t->origin,t->destination,t->scheduled_arrival,t->scheduled_departure,t->priority,t->delay_minutes)<0)ok=0;if(fclose(f))ok=0;return ok;}
int load_trains(TrainList *list,const char *filename){FILE *f=fopen(filename,"r");if(!f)return -1;char line[256],name[40],origin[32],dest[32];int id,a,d,p,delay,n=0;while(fgets(line,sizeof line,f)){delay=0;int fields=sscanf(line,"%d|%39[^|]|%31[^|]|%31[^|]|%d|%d|%d|%d",&id,name,origin,dest,&a,&d,&p,&delay);if(fields<7||delay<0||delay>10080)continue;Train *t=train_create(id,name,origin,dest,a,d,p);if(t){t->delay_minutes=delay;t->actual_arrival+=delay;t->actual_departure+=delay;t->waiting_since=t->actual_arrival;if(train_list_add(list,t))n++;else free(t);}}fclose(f);return n;}
