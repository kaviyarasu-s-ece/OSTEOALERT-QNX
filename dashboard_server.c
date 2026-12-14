#include "dashboard_server.h"
#include "osteoalert.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
extern oa_app_state_t *oa_get_state(void);
static void send_text(int fd,const char *s){size_t n=strlen(s),o=0;while(o<n){ssize_t w=send(fd,s+o,n-o,0);if(w<=0)break;o+=(size_t)w;}}
void *oa_dashboard_thread(void *arg){int port=(int)(intptr_t)arg;oa_app_state_t *st=oa_get_state();int srv=socket(AF_INET,SOCK_STREAM,0);if(srv<0)return NULL;
 int yes=1;setsockopt(srv,SOL_SOCKET,SO_REUSEADDR,&yes,sizeof(yes));struct sockaddr_in a;memset(&a,0,sizeof(a));a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_ANY);a.sin_port=htons((uint16_t)port);
 if(bind(srv,(struct sockaddr*)&a,sizeof(a))<0||listen(srv,4)<0){oa_log("ERROR","HTTP server: %s",strerror(errno));close(srv);return NULL;}
 oa_log("INFO","Dashboard API listening on %d",port);
 for(;;){int c=accept(srv,NULL,NULL);if(c<0)continue;char req[OA_HTTP_REQUEST_MAX]={0};(void)recv(c,req,sizeof(req)-1,0);
 if(strncmp(req,"GET /api/status ",17)==0){oa_sample_t s;oa_features_t f;pthread_mutex_lock(&st->mutex);s=st->latest;f=st->features;pthread_mutex_unlock(&st->mutex);
 char body[900],head[256];snprintf(body,sizeof(body),"{\"sensor_mode\":\"%s\",\"sample_counter\":%llu,\"valid\":%s,\"thigh_accel_g\":[%.4f,%.4f,%.4f],\"shank_accel_g\":[%.4f,%.4f,%.4f],\"knee_angle_deg\":%.3f,\"rom_deg\":%.3f,\"angular_velocity_dps\":%.3f,\"risk_status\":\"MODEL_NOT_CONFIGURED\"}\n",st->mock_mode?"MOCK":"HARDWARE",(unsigned long long)s.counter,s.valid?"true":"false",s.thigh_ax_g,s.thigh_ay_g,s.thigh_az_g,s.shank_ax_g,s.shank_ay_g,s.shank_az_g,s.knee_angle_deg,f.rom_deg,f.angular_velocity_dps);
 snprintf(head,sizeof(head),"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",strlen(body));send_text(c,head);send_text(c,body);
 }else{const char *b="{\"error\":\"Use GET /api/status\"}\n";char h[200];snprintf(h,sizeof(h),"HTTP/1.1 404 Not Found\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",strlen(b));send_text(c,h);send_text(c,b);}close(c);}return NULL;}
