#include "osteoalert.h"
#include "sensor_acquisition.h"
#include "dashboard_server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
static oa_app_state_t g; static volatile sig_atomic_t stop_flag=0;
static void stop_handler(int s){(void)s;stop_flag=1;}
oa_app_state_t *oa_get_state(void){return &g;}
int main(int argc,char **argv){
 int port=OA_HTTP_DEFAULT_PORT; bool mock=true;
 for(int i=1;i<argc;i++){if(!strcmp(argv[i],"--hardware"))mock=false;else if(!strcmp(argv[i],"--mock"))mock=true;else if(!strcmp(argv[i],"--port")&&i+1<argc)port=atoi(argv[++i]);}
 memset(&g,0,sizeof(g)); if(pthread_mutex_init(&g.mutex,NULL)!=0)return 1;
 g.running=true;g.mock_mode=mock;signal(SIGINT,stop_handler);signal(SIGTERM,stop_handler);
 pthread_t sensor,dash;
 if(pthread_create(&sensor,NULL,oa_sensor_thread,&g)!=0){perror("pthread_create sensor");return 1;}
 if(pthread_create(&dash,NULL,oa_dashboard_thread,(void *)(intptr_t)port)!=0){perror("pthread_create dashboard");g.running=false;pthread_join(sensor,NULL);return 1;}
 oa_log("INFO","OsteoAlert %s mode; API port %d",mock?"MOCK":"HARDWARE",port);
 while(!stop_flag)sleep(1);
 pthread_mutex_lock(&g.mutex);g.running=false;pthread_mutex_unlock(&g.mutex);
 pthread_join(sensor,NULL);pthread_cancel(dash);pthread_join(dash,NULL);pthread_mutex_destroy(&g.mutex);return 0;
}
