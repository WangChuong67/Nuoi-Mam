#pragma once
#include "config_page.h"
#include "roots.h"
#include "esp_websocket_client.h"
#include "esp_http_client.h"
#include "mbedtls/base64.h"
#include "protocol.h"

static bool fetchSky(){
 char url[340];
 snprintf(url,sizeof url,"https://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f&current=weather_code,is_day,temperature_2m&daily=weather_code,temperature_2m_min,temperature_2m_max&timezone=Asia%%2FHo_Chi_Minh&forecast_days=1",user.lat,user.lon);
 esp_http_client_config_t cfg={};cfg.url=url;cfg.timeout_ms=4700;cfg.cert_pem=roots;
 cfg.disable_auto_redirect=true;cfg.user_agent="MamESP/3.0";
 auto client=esp_http_client_init(&cfg);
 if(!client)return false;
 bool ok=false;
 if(esp_http_client_open(client,0)==ESP_OK){
  esp_http_client_fetch_headers(client);
  if(esp_http_client_get_status_code(client)==200){
   char *json=(char*)ps_malloc(6144);
   if(json){
    int n=esp_http_client_read_response(client,json,6143);
    if(n>0){json[n]=0;ok=weatherJSON(json,millis());}
    free(json);
   }
  }
  esp_http_client_close(client);
 }
 esp_http_client_cleanup(client);return ok;
}
static volatile uint32_t requestID=0;
static volatile bool wssOpen=false,setupAck=false;
static uint32_t currentSocket=0;
static volatile int resultCode=0;
static constexpr size_t MAXMSG=384*1024;
static char *messageBuf=nullptr;
static int16_t *rawPCM=nullptr;
static size_t partial=0;
static bool ignoreTurn=false;
static Downsample filter;
static char inWords[720]={},outWords[720]={};
struct Memo{char text[172];};
static QueueHandle_t memoQueue;

static void flushNotes(){
 Memo m;
 if(memoQueue&&xQueueReceive(memoQueue,&m,0)==pdTRUE){
  Profile updated=profile;
  memmove(updated.notes[1],updated.notes[0],3*sizeof(updated.notes[0]));
  memcpy(updated.notes[0],m.text,sizeof(m.text));
  if(writeVault(user,updated)){memcpy(profile.notes,updated.notes,sizeof profile.notes);notedAt=millis();}
  else failure=L_KEYFAIL;
 }
}
static void receiveGemini(cJSON *doc){
 if(getItem(doc,"setupComplete"))setupAck=true;
 if(getItem(doc,"goAway"))resultCode=84;
 auto error=getItem(doc,"error");
 if(error){
  auto code=getItem(error,"code");
  resultCode=classifyClose(code?code->valueint:0,strValue(error,"message"));
  return;
 }
 auto r=getItem(doc,"sessionResumptionUpdate");
 if(r){
  const char *id=strValue(r,"newHandle");
  if(cJSON_IsTrue(getItem(r,"resumable"))&&strlen(id)<sizeof(resumeId))strcpy(resumeId,id);
  else resumeId[0]=0;
 }
 auto content=getItem(doc,"serverContent");
 if(!content)return;
 if(profile.remember){
  addTranscript(inWords,sizeof inWords,strValue(getItem(content,"inputTranscription"),"text"));
  if(cJSON_IsTrue(getItem(content,"turnComplete"))){
   Memo m={};
   if(memoQueue&&rememberRequest(inWords,m.text,sizeof m.text))xQueueSend(memoQueue,&m,0);
   inWords[0]=0;
  }
 }
 addTranscript(outWords,sizeof outWords,strValue(getItem(content,"outputTranscription"),"text"));
 int feel=readEmotion(outWords);if(feel!=CALM){aiMood=feel;moodAt=millis();}
 if(cJSON_IsTrue(getItem(content,"turnComplete"))||cJSON_IsTrue(getItem(content,"interrupted"))){outWords[0]=0;inWords[0]=0;}

 if(cJSON_IsTrue(getItem(content,"interrupted"))){
  ignoreTurn=false;receivingTurn=false;clearSpeech();filter=Downsample();thinking=false;
 }
 if(skipVoice){skipVoice=false;ignoreTurn=true;clearSpeech();}
 cJSON *parts=getItem(getItem(content,"modelTurn"),"parts");
 cJSON *part=nullptr;
 cJSON_ArrayForEach(part,parts){
  if(ignoreTurn||!live)break;
  auto bin=getItem(part,"inlineData");
  if(!bin)continue;
  receivingTurn=true;
  const char *type=strValue(bin,"mimeType");
  if(strncmp(type,"audio/pcm",9))continue;
  if(strstr(type,"rate=")&&!strstr(type,"rate=24000")){resultCode=44;break;}
  const char *encoded=strValue(bin,"data");size_t used=0;
  if(mbedtls_base64_decode((unsigned char*)rawPCM,MAXMSG,&used,(const unsigned char*)encoded,strlen(encoded))||(used%2)){
   resultCode=44;break;
  }
  size_t count=0;
  for(size_t i=0;i<used/2;i++){
   int16_t sample;
   if(filter.next(rawPCM[i],sample))rawPCM[count++]=sample;
  }
  if(!putSpeech(rawPCM,count)){resultCode=54;break;}
 }
 if(cJSON_IsTrue(getItem(content,"turnComplete"))||cJSON_IsTrue(getItem(content,"generationComplete"))){
  ignoreTurn=false;receivingTurn=false;filter=Downsample();
 }
}
static void socketEvent(void*,esp_event_base_t,int32_t id,void *info){
 auto *e=(esp_websocket_event_data_t*)info;
 if(id==WEBSOCKET_EVENT_CONNECTED){wssOpen=true;return;}
 if(id==WEBSOCKET_EVENT_DISCONNECTED||id==WEBSOCKET_EVENT_CLOSED||id==WEBSOCKET_EVENT_ERROR){
  if(!resultCode)resultCode=(id==WEBSOCKET_EVENT_CLOSED?53:84);return;
 }
 if(id!=WEBSOCKET_EVENT_DATA||!live||currentSocket!=requestID)return;
 int op=e->op_code&15;
 if(op==8){
  if(e->data_len>=2){
   auto *b=(const uint8_t*)e->data_ptr;char why[128]={};
   memcpy(why,b+2,min(127,e->data_len-2));
   resultCode=classifyClose(b[0]*256+b[1],why);
  }else resultCode=44;
  return;
 }
 if(op>2||e->data_len<=0||resultCode)return;
 if(!e->payload_offset&&op!=0)partial=0;
 if(partial+(size_t)e->data_len>MAXMSG){resultCode=54;return;}
 memcpy(messageBuf+partial,e->data_ptr,e->data_len);partial+=e->data_len;
 if(e->payload_offset+e->data_len<e->payload_len)return;
 messageBuf[partial]=0;
 cJSON *doc=cJSON_Parse(messageBuf);
 if(!doc)return; // IDF 4.4 reports opcode 0 on continuation frames.
 partial=0;
 receiveGemini(doc);cJSON_Delete(doc);
}
static bool sendJSON(esp_websocket_client_handle_t ws,const char *text){
 int len=strlen(text);
 return esp_websocket_client_send_text(ws,text,len,pdMS_TO_TICKS(1800))==len;
}
static bool sendMic(esp_websocket_client_handle_t ws,VoiceFrame &frame){
 char encoded[864],json[1000];size_t n;
 if(mbedtls_base64_encode((unsigned char*)encoded,sizeof encoded,&n,(unsigned char*)frame.pcm,sizeof frame.pcm))return false;
 encoded[n]=0;
 snprintf(json,sizeof json,"{\"realtimeInput\":{\"audio\":{\"mimeType\":\"audio/pcm;rate=16000\",\"data\":\"%s\"}}}",encoded);
 return sendJSON(ws,json);
}
static bool running(uint32_t id){return live&&id==requestID;}
static int oneConnection(uint32_t gen,uint32_t start){
 char url[440];
 snprintf(url,sizeof url,"wss://generativelanguage.googleapis.com/ws/google.ai.generativelanguage.v1beta.GenerativeService.BidiGenerateContent?key=%s",user.key);
 esp_websocket_client_config_t cfg={};
 cfg.uri=url;cfg.cert_pem=roots;cfg.buffer_size=8192;cfg.task_stack=11264;
 cfg.task_prio=4;cfg.disable_auto_reconnect=true;cfg.ping_interval_sec=20;
 outWords[0]=inWords[0]=0;currentSocket=gen;receivingTurn=false;resultCode=0;wssOpen=setupAck=false;partial=0;ignoreTurn=false;skipVoice=false;filter=Downsample();
 auto ws=esp_websocket_client_init(&cfg);
 if(!ws)return 54;
 if(esp_websocket_register_events(ws,WEBSOCKET_EVENT_ANY,socketEvent,nullptr)!=ESP_OK||
    esp_websocket_client_start(ws)!=ESP_OK){esp_websocket_client_destroy(ws);return 54;}
 uint32_t begun=millis();bool sent=false,muted=false;
 delay(25);
 while(running(gen)&&!resultCode){
  netPulse=millis();flushNotes();
  if(millis()-start>=600000UL){resultCode=53;break;}
  if(WiFi.status()!=WL_CONNECTED){online=false;resultCode=84;break;}
  if(!setupAck&&millis()-begun>22000UL){resultCode=84;break;}
  if(!sent&&wssOpen){
   time_t t=time(nullptr);struct tm now;localtime_r(&t,&now);char stamp[40];
   strftime(stamp,sizeof stamp,"%H:%M %d/%m/%Y",&now);
   char *setupText=makeSetup(user.model?"models/gemini-live-1":"models/gemini-4-live",stamp);
   if(!setupText){resultCode=54;break;}
   sent=sendJSON(ws,setupText);cJSON_free(setupText);
   if(!sent){if(!resultCode)resultCode=84;break;}
  }
  if(!setupAck||!sent){delay(10);continue;}
  if(!sessionReady){
   xQueueReset(micQ);sessionReady=true;voiceStage=2;beep(ENTER);
  }
  if((micOff||lockedMic)!=muted){
   muted=micOff||lockedMic;xQueueReset(micQ);
   if(muted&&!sendJSON(ws,"{\"realtimeInput\":{\"audioStreamEnd\":true}}")){if(!resultCode)resultCode=84;break;}
  }
  VoiceFrame frame;
  if(xQueueReceive(micQ,&frame,pdMS_TO_TICKS(20))&&running(gen)&&!micOff&&!lockedMic&&!outputBusy&&!alarmActive&&!resultCode){
   if(!sendMic(ws,frame)){if(!resultCode)resultCode=84;break;}
  }
 }
 sessionReady=false;receivingTurn=false;thinking=false;clearSpeech();
 if(esp_websocket_client_is_connected(ws)&&!resultCode)esp_websocket_client_close(ws,pdMS_TO_TICKS(500));
 else esp_websocket_client_stop(ws);
 delay(75);
 esp_websocket_client_destroy(ws);
 clearSpeech();xQueueReset(micQ);return resultCode;
}
static void chat(){
 uint32_t gen=requestID,start=millis();
 resumeId[0]=0;
 int why=84;
 if(!messageBuf)messageBuf=(char*)ps_malloc(MAXMSG+1);
 if(!rawPCM)rawPCM=(int16_t*)ps_malloc(MAXMSG);
 if(!messageBuf||!rawPCM||ESP.getFreeHeap()<90000||ESP.getMaxAllocHeap()<16384)why=54;
 for(int attempt=0;attempt<=3&&running(gen)&&why==84;attempt++){
  voiceStage=attempt?5:1;
  if(attempt){
   uint32_t wait=millis();
   while(running(gen)&&millis()-start<600000UL&&
         (micOff||millis()-wait<(1000U<<(attempt-1))||
          (WiFi.status()!=WL_CONNECTED&&millis()-wait<7000UL))){netPulse=millis();if(WiFi.status()!=WL_CONNECTED&&millis()-wait>3000&&millis()-wait<3050)WiFi.reconnect();delay(40);}
  }
  if(!running(gen))break;
  netPulse=millis();flushNotes();
  if(millis()-start>=600000UL){why=53;break;}
  online=WiFi.status()==WL_CONNECTED;
  if(online)why=oneConnection(gen,start);
 }
 memset(resumeId,0,sizeof resumeId);
 if(running(gen)){
  failure=why?why:53;live=false;beep(BAD);
 }
}
static void netTask(void*){
 memoQueue=xQueueCreate(3,sizeof(Memo));
 WiFi.persistent(false);
 connectWifi();
 uint32_t retry=millis(),weatherDue=0;
 bool clockRunning=false;
 for(;;){
  netPulse=millis();flushNotes();
  if(portalWanted&&!live){
   runPortal();netPulse=millis();connectWifi();retry=millis();clockRunning=false;weatherDue=0;
  }
  online=WiFi.status()==WL_CONNECTED;
  if(online&&!clockRunning){
   configTzTime("ICT-7","time.google.com","pool.ntp.org","time.cloudflare.com");clockRunning=true;
  }
  if(live)chat();
  else if(online&&user.location&&timeOK()&&(!weatherDue||int32_t(millis()-weatherDue)>=0)){
   bool ok=fetchSky();weatherDue=millis()+(ok?900000UL:120000UL);
  }else if(!online&&configured&&millis()-retry>22000UL){
   retry=millis();WiFi.reconnect();
  }
  delay(60);
 }
}
