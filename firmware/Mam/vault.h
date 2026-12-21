#pragma once
#include <mbedtls/gcm.h>
#include <mbedtls/md.h>
#include <mbedtls/pkcs5.h>
#include <mbedtls/platform_util.h>
#include <esp_random.h>
struct Plain {UserConfig config; Profile owner;};
struct Record {uint8_t salt[16],iv[12],tag[16],cipher[sizeof(Plain)];};
static uint8_t master[32]={},salt[16]={};
static bool unlocked=false;
static const uint8_t aad[]="Mam 3.1 personal";
static bool derive(const char* pin,const uint8_t* randomSalt){
 mbedtls_md_context_t ctx;mbedtls_md_init(&ctx);
 bool ok=mbedtls_md_setup(&ctx,mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),1)==0&&
  mbedtls_pkcs5_pbkdf2_hmac(&ctx,(const uint8_t*)pin,8,randomSalt,16,40000,32,master)==0;
 mbedtls_md_free(&ctx);return ok;
}
static bool haveVault(){
 Preferences p;if(!p.begin("mamnet3",true))return false;
 bool yes=p.isKey("vault31");p.end();return yes;
}
static bool writeVault(const UserConfig& config,const Profile& owner){
 if(!unlocked)return false;
 Record *r=new(std::nothrow) Record;Plain *data=new(std::nothrow) Plain;
 if(!r||!data){delete r;delete data;return false;}
 data->config=config;data->owner=owner;
 memcpy(r->salt,salt,16);esp_fill_random(r->iv,12);
 mbedtls_gcm_context g;mbedtls_gcm_init(&g);
 bool ok=!mbedtls_gcm_setkey(&g,MBEDTLS_CIPHER_ID_AES,master,256)&&
 !mbedtls_gcm_crypt_and_tag(&g,MBEDTLS_GCM_ENCRYPT,sizeof(Plain),r->iv,12,aad,sizeof aad,(uint8_t*)data,r->cipher,16,r->tag);
 mbedtls_gcm_free(&g);
 mbedtls_platform_zeroize(data,sizeof *data);delete data;
 if(ok){
  Preferences p;ok=p.begin("mamnet3",false)&&p.putBytes("vault31",r,sizeof *r)==sizeof *r;
  if(ok&&p.isKey("cfg"))p.remove("cfg");
  p.end();
 }
 delete r;return ok;
}
static bool openVault(const char* pin,bool create){
 if(create){
  if(haveVault())return false;
  esp_fill_random(salt,16);
  if(!derive(pin,salt))return false;
  readConfig();
  unlocked=true;unlocked=writeVault(user,profile);
 }else{
  Preferences p;Record *r=new(std::nothrow) Record;Plain *data=new(std::nothrow) Plain;
  if(!r||!data){delete r;delete data;return false;}
  bool ok=p.begin("mamnet3",true)&&p.getBytesLength("vault31")==sizeof *r&&p.getBytes("vault31",r,sizeof *r)==sizeof *r;
  p.end();
  if(ok){
   memcpy(salt,r->salt,16);
   mbedtls_gcm_context g;mbedtls_gcm_init(&g);
   ok=derive(pin,salt)&&!mbedtls_gcm_setkey(&g,MBEDTLS_CIPHER_ID_AES,master,256)&&
    !mbedtls_gcm_auth_decrypt(&g,sizeof(Plain),r->iv,12,aad,sizeof aad,r->tag,16,r->cipher,(uint8_t*)data);
   mbedtls_gcm_free(&g);
  }
  if(ok){user=data->config;profile=data->owner;unlocked=true;}
  mbedtls_platform_zeroize(data,sizeof *data);delete data;delete r;
 }
 if(!unlocked)mbedtls_platform_zeroize(master,sizeof master);
 configured=unlocked&&user.ssid[0];
 return unlocked;
}
