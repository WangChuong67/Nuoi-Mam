#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <esp_log.h>
#include <time.h>
struct UserConfig {
 char ssid[33]={}, password[64]={}, key[192]={};
 float lat=0,lon=0;
 uint8_t model=0, location=0;
} user;
static bool timeOK(){return time(nullptr)>1735689600;}
static bool readConfig(){
 Preferences p;if(!p.begin("mamnet3",true))return false;
 bool ok=p.getBytesLength("cfg")==sizeof(user)&&p.getBytes("cfg",&user,sizeof(user))==sizeof(user);
 p.end();
 user.ssid[32]=0;user.password[63]=0;user.key[191]=0;
 return ok&&user.ssid[0];
}
#include "vault.h"
static const char form[] PROGMEM=R"html(<!doctype html><html lang="vi"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1"><title>Mầm 3.1 • Thiết lập</title>
<style>
body{font:16px/1.5 system-ui;background:#f8f1dd;color:#233634;margin:0 auto;max-width:440px;padding:18px}
form{padding:22px;border-radius:24px;background:#fffdf8;margin-bottom:16px}
h1{margin:0;color:#164d42}small{display:block;color:#526762}
label{display:block;margin-top:15px;font-weight:600}
input,select,button{display:block;padding:12px;width:100%;box-sizing:border-box;border:1px solid #8fbab0;border-radius:10px;background:white;margin:5px 0;font:inherit;color:inherit}
button{background:#166452;color:white;border:0;font-weight:bold;margin-top:20px}details button{background:#953e2a}
</style><form method="post" action="/save" autocomplete="off"><h1>🌱 Mầm 3.1</h1>
<small>Cài một lần trên mạch. Đồng hồ dùng giờ Việt Nam.</small>
<input type="hidden" name="ticket" value="TOKEN">
<label>Tên Wi-Fi 2,4 GHz<input name="ssid" maxlength="32" autocapitalize="off" spellcheck="false"></label>
<label>Mật khẩu Wi-Fi<input type="password" name="pw" maxlength="63" autocomplete="new-password"></label>
<small>Để trống cả hai để giữ mạng đã lưu. Với mạng mới, nhập đúng tên và mật khẩu.</small>
<label>Gemini API key<input name="key" type="password" maxlength="191" autocomplete="new-password"></label>
<small>Để trống để giữ khóa cũ. Nếu chưa có khóa, vẫn dùng được đồng hồ, thời tiết và trò chơi.</small>
<label>Phiên bản Gemini<select name="model"><option value="">Giữ lựa chọn cũ</option><option value="0">gemini-4-live (như V2.3)</option><option value="1">gemini-live-1</option></select></label>
<label>Thời tiết tại<select name="city"><option value="">Giữ lựa chọn cũ</option>
<option value="10.78,106.70">TP. Hồ Chí Minh</option><option value="21.03,105.85">Hà Nội</option>
<option value="16.06,108.21">Đà Nẵng</option><option value="10.04,105.78">Cần Thơ</option>
<option value="16.46,107.59">Huế</option><option value="20.86,106.68">Hải Phòng</option>
<option value="11.94,108.44">Đà Lạt</option><option value="12.24,109.19">Nha Trang</option>
<option value="10.95,106.82">Biên Hòa</option><option value="10.35,107.08">Vũng Tàu</option>
<option value="10.98,106.65">Thủ Dầu Một</option><option value="custom">Nhập tọa độ bên dưới</option>
<option value="none">Tắt thời tiết</option></select></label>
<input name="coords" placeholder="Vĩ độ,kinh độ  •  10.78,106.70" maxlength="26">
<small>Chọn thành phố hoặc nhập tọa độ gần đúng cho Open-Meteo. Lần đầu để trống sẽ chỉ đổi cảnh theo giờ. Cấu hình được mã hóa bằng PIN trên mạch. Trường để trống giữ nguyên dữ liệu cũ.</small>
<h2>Chủ nhân và tính cách</h2>
<small>Khi mở Live, thông tin đã nhập và những ghi nhớ đã lưu sẽ được gửi tới Gemini. Không nhập mật khẩu hoặc dữ liệu nhạy cảm vào các ô này.</small>
<label>Tên gọi<input name="name" maxlength="32"></label>
<label>Ngày sinh<input type="date" name="birth" min="1900-01-01" max="2100-12-31"></label>
<label>Sở thích<input name="likes" maxlength="110"></label>
<label>Tính cách của Mầm<input name="style" maxlength="200" placeholder="Dịu dàng, vui vẻ, thích kể chuyện…"></label>
<label>Điều quan trọng cần nhớ<input name="note" maxlength="200"></label>
<label>Lưu câu nói có cụm “ghi nhớ”<select name="memo"><option value="">Giữ nguyên (mặc định tắt)</option><option value="yes">Bật, tối đa 4 ghi nhớ</option><option value="no">Tắt lưu mới</option></select></label>
<label><input style="width:auto;display:inline" type="checkbox" name="clearNotes" value="yes"> Xóa ghi nhớ từ cuộc trò chuyện</label>
<label><input style="width:auto;display:inline" type="checkbox" name="clearBio" value="yes"> Xóa hồ sơ và tính cách cũ</label>
<label>Ngắt lời bằng âm thanh lớn khi Live (thử nghiệm)<select name="barge"><option value="">Giữ nguyên (mặc định tắt)</option><option value="yes">Bật</option><option value="no">Tắt</option></select></label><small>Chỉ xử lý mức âm khi loa đang nói. Nếu loa đặt sát mic gây ngắt nhầm, hãy tắt và chạm Ngắt lời.</small>
<h2>Lịch mỗi ngày</h2>
<small>Nhập theo giờ Việt Nam. Muốn tắt một lịch, chọn ô Tắt tương ứng. Giờ dự báo mặc định là 07:00, có thể đổi khi đã chọn địa điểm.</small>
<label>Báo thức<input type="time" name="t0"></label><label><input type="checkbox" style="width:auto;display:inline" name="off0" value="yes"> Tắt báo thức</label><label>Nhắc học<input type="time" name="t1"></label><label><input type="checkbox" style="width:auto;display:inline" name="off1" value="yes"> Tắt nhắc học</label><label>Nhắc làm việc<input type="time" name="t2"></label><label><input type="checkbox" style="width:auto;display:inline" name="off2" value="yes"> Tắt nhắc làm việc</label><label>Dự báo thời tiết<input type="time" name="t3"></label><label><input type="checkbox" style="width:auto;display:inline" name="off3" value="yes"> Tắt dự báo thời tiết</label>
<label>Nhắc uống nước từ 08:00 đến trước 21:00<select name="drink"><option value="">Giữ nguyên</option><option value="0">Tắt</option><option value="30">30 phút</option><option value="60">60 phút</option><option value="90">90 phút</option><option value="120">120 phút</option></select></label>
<button>Lưu và khởi động lại</button></form>
<details><summary>Xóa cấu hình, PIN và trí nhớ</summary><form method="post" action="/forget">
<input type="hidden" name="ticket" value="TOKEN"><label>Nhập XOA để xóa Wi-Fi, PIN, hồ sơ, lịch, vị trí và API key<input name="confirm" required></label><button>Xóa cấu hình</button></form></details>
</html>)html";
static void runPortal(){
 online=false;portalError=false;
 WiFi.disconnect(true,false);delay(130);
 WiFi.mode(WIFI_AP);
 accessPIN=esp_random();
 char pass[16],token[40];snprintf(pass,sizeof(pass),"%010lu",(unsigned long)accessPIN);
 snprintf(token,sizeof(token),"%08x%08x%08x%08x",esp_random(),esp_random(),esp_random(),esp_random());
 if(!WiFi.softAP("Mam-Setup",pass,1,false,1)){
  portalError=true;portalWanted=false;WiFi.mode(WIFI_OFF);return;
 }
 WebServer http(80);
 auto reply=[&](int status,const String &s){
  http.sendHeader("Cache-Control","no-store");
  http.sendHeader("Content-Security-Policy","default-src 'none'; style-src 'unsafe-inline'; form-action 'self'; frame-ancestors 'none'");
  http.send(status,"text/html; charset=utf-8",s);
 };
 auto authorized=[&](){
  if(http.arg("ticket")==token&&portalWanted&&(http.hostHeader()=="192.168.4.1"||http.hostHeader()=="192.168.4.1:80"))return true;
  reply(403,"Hãy mở lại http://192.168.4.1/");return false;
 };
 http.on("/",HTTP_GET,[&](){String body(form);body.replace("TOKEN",token);reply(200,body);});
 auto save=[&](bool erase){
  if(!authorized())return;
  UserConfig next=user;
  if(erase){
   if(http.arg("confirm")!="XOA"){reply(400,"Cần nhập đúng XOA.");return;}
  }else{
   String ss=http.arg("ssid"),pw=http.arg("pw"),key=http.arg("key");
   key.trim();
   if(ss.length()>32||pw.length()>63||(pw.length()&&pw.length()<8)||(!ss.length()&&(!configured||pw.length()))){
    reply(400,"Kiểm tra tên mạng và mật khẩu Wi-Fi (8–63 byte). Quay lại để sửa.");return;
   }
   if(ss.length()){
    memset(next.ssid,0,sizeof next.ssid);memset(next.password,0,sizeof next.password);
    ss.toCharArray(next.ssid,sizeof next.ssid);pw.toCharArray(next.password,sizeof next.password);
   }
   if(key.length()){
    if(key.length()>=sizeof(next.key)||key.length()<10||strspn(key.c_str(),"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-." )!=key.length()){
     reply(400,"Hãy kiểm tra API key. Quay lại để sửa.");return;
    }
    memset(next.key,0,sizeof next.key);key.toCharArray(next.key,sizeof next.key);
   }
   if(http.arg("model").length())next.model=http.arg("model")=="1";
   String city=http.arg("city");
   if(city=="none")next.location=0;
   else if(city.length()){
    if(city=="custom")city=http.arg("coords");
    char rest;
    if(sscanf(city.c_str()," %f , %f %c",&next.lat,&next.lon,&rest)!=2||
       !isfinite(next.lat)||!isfinite(next.lon)||fabs(next.lat)>90||fabs(next.lon)>180){
     reply(400,"Tọa độ chưa đúng. Ví dụ 10.78,106.70");return;
    }
    next.location=1;
   }
  }
  bool ok=false;
  if(erase){Preferences db;ok=db.begin("mamnet3",false)&&db.clear();db.end();}
  else{
   Profile update=profile;
   if(http.arg("clearBio")=="yes"){
    memset(update.name,0,sizeof update.name);memset(update.likes,0,sizeof update.likes);
    memset(update.birthday,0,sizeof update.birthday);memset(update.persona,0,sizeof update.persona);memset(update.important,0,sizeof update.important);
   }
   if(http.arg("clearNotes")=="yes")memset(update.notes,0,sizeof update.notes);
   auto field=[&](const char *id,char* dst,size_t cap){
    String s=http.arg(id);s.trim();if(!s.length())return true;
    if(s.length()>=cap)return false;
    memset(dst,0,cap);s.toCharArray(dst,cap);return true;
   };
   if(!field("name",update.name,sizeof update.name)||!field("likes",update.likes,sizeof update.likes)||
      !field("birth",update.birthday,sizeof update.birthday)||!field("style",update.persona,sizeof update.persona)||
      !field("note",update.important,sizeof update.important)){
    reply(400,"Hãy rút gọn nội dung hồ sơ. Tiếng Việt có dấu dùng nhiều byte hơn.");return;
   }
   if(http.arg("barge").length())update.barge=http.arg("barge")=="yes";
   if(http.arg("memo").length())update.remember=http.arg("memo")=="yes";
   if(http.arg("drink").length()){
    int v=http.arg("drink").toInt();if(v==0||v==30||v==60||v==90||v==120)update.drink=v;
   }
   for(int j=0;j<4;j++){
    String t=http.arg(String("t")+j);
    if(http.arg(String("off")+j)=="yes")update.schedule[j]=-1;
    else if(t.length()){
     int hh,mm;
     if(sscanf(t.c_str(),"%d:%d",&hh,&mm)!=2||hh<0||hh>=24||mm<0||mm>=60){reply(400,"Giờ chưa hợp lệ.");return;}
     update.schedule[j]=hh*60+mm;
    }
   }
   ok=writeVault(next,update);
  }
  if(!ok){reply(500,"Không ghi được cấu hình. Hãy thử lại.");return;}
  reply(200,erase?"Đã xóa cấu hình. Mầm sẽ khởi động lại.":"Đã lưu. Mầm đang khởi động lại. Bạn có thể trở về Wi-Fi thường.");
  saving=true;
 };
 http.on("/save",HTTP_POST,[&](){save(false);});
 http.on("/forget",HTTP_POST,[&](){save(true);});
 http.begin();portalOpen=true;uint32_t start=millis();
 while(portalWanted&&!saving&&millis()-start<300000UL){netPulse=millis();http.handleClient();delay(4);}
 if(saving){delay(1300);ESP.restart();}
 http.stop();WiFi.softAPdisconnect(true);portalOpen=false;accessPIN=0;portalWanted=false;
}
static void connectWifi(){
 if(!configured)return;
 WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);
 WiFi.begin(user.ssid,user.password);
 WiFi.setSleep(false);
}
