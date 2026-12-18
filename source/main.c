/* Akuji The Demon - camada SDL2 (Android/R36S) sobre o motor final do 3DS.
   Video 400x240 escalado, audio sintetizado, teclado/gamepad/touch. */
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define chdir _chdir
#define mkdir(d,m) _mkdir(d)
#else
#include <unistd.h>
#endif
#include "motor.h"
#include "bgm.h"
static SDL_GameController*pad=NULL;
static SDL_Joystick*joy=NULL;
typedef struct{SDL_FingerID id;float x,y;int ativo;}Toque;
static Toque toques[16];
static void abrir_pad(int idx){
 if(pad)return;
 if(SDL_IsGameController(idx)){pad=SDL_GameControllerOpen(idx);return;}
 if(!joy)joy=SDL_JoystickOpen(idx);
}
static void toque_set(SDL_FingerID id,float x,float y,int ativo){
 int livre=-1;
 for(int i=0;i<16;i++){
  if(toques[i].ativo&&toques[i].id==id){toques[i].x=x;toques[i].y=y;toques[i].ativo=ativo;return;}
  if(!toques[i].ativo&&livre<0)livre=i;
 }
 if(ativo&&livre>=0){toques[livre].id=id;toques[livre].x=x;toques[livre].y=y;toques[livre].ativo=1;}
}
static void aplicar_toque(Entrada*e,float nx,float ny){
 float x=nx*FB_W,y=ny*FB_H;
 if(x>=8&&x<=104&&y>=138&&y<=232){
  if(x<44)e->esq=1; if(x>68)e->dir=1;
  if(y<174)e->cima=1; if(y>196)e->baixo=1;
 }
 if(x>=336&&x<=392&&y>=148&&y<=204){e->pulo=1;e->confirma=1;}
 if(x>=288&&x<=336&&y>=174&&y<=222){e->fogo=1;e->cancela=1;}
 if(x>=306&&x<=348&&y>=120&&y<=162)e->especial=1;
 if(x>=180&&x<=220&&y>=4&&y<=28)e->pausa=1;
}
#ifdef AKUJI_TOUCH
static void rect_fb(int x,int y,int w,int h){
 uint32_t*fb=motor_fb();
 for(int j=y;j<y+h&&j<FB_H;j++)for(int i=x;i<x+w&&i<FB_W;i++){
  if(i<0||j<0)continue;
  uint32_t p=fb[j*FB_W+i];
  int r=((p>>24)&255),g=((p>>16)&255),b=((p>>8)&255);
  r=(r+255)/2;g=(g+255)/2;b=(b+255)/2;
  fb[j*FB_W+i]=((uint32_t)r<<24)|((uint32_t)g<<16)|((uint32_t)b<<8)|255;
 }
}
static void overlay(void){
 rect_fb(40,142,32,88);rect_fb(12,170,88,32);
 rect_fb(340,152,48,48);rect_fb(292,178,40,40);
 rect_fb(310,124,34,34);rect_fb(186,8,28,12);
}
#endif
static Entrada ler_entrada(SDL_Window*win){
 Entrada e;memset(&e,0,sizeof(e));
 const Uint8*k=SDL_GetKeyboardState(NULL);
 if(k[SDL_SCANCODE_LEFT]||k[SDL_SCANCODE_A])e.esq=1;
 if(k[SDL_SCANCODE_RIGHT]||k[SDL_SCANCODE_D])e.dir=1;
 if(k[SDL_SCANCODE_UP]||k[SDL_SCANCODE_W])e.cima=1;
 if(k[SDL_SCANCODE_DOWN]||k[SDL_SCANCODE_S])e.baixo=1;
 if(k[SDL_SCANCODE_Z]||k[SDL_SCANCODE_SPACE]){e.pulo=1;e.confirma=1;}
 if(k[SDL_SCANCODE_X]){e.fogo=1;e.cancela=1;}
 if(k[SDL_SCANCODE_C])e.especial=1;
 if(k[SDL_SCANCODE_RETURN]||k[SDL_SCANCODE_P])e.pausa=1;
 if(pad){
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_LEFT))e.esq=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_RIGHT))e.dir=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_UP))e.cima=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_DPAD_DOWN))e.baixo=1;
  Sint16 ax=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX);
  Sint16 ay=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTY);
  if(ax<-12000)e.esq=1; if(ax>12000)e.dir=1;
  if(ay<-12000)e.cima=1; if(ay>12000)e.baixo=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_A)){e.pulo=1;e.confirma=1;}
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_B)){e.fogo=1;e.cancela=1;}
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_X)||SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_Y))e.especial=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_START))e.pausa=1;
  if(SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_BACK))e.cancela=1;
 }else if(joy){
  Uint8 hat=SDL_JoystickGetHat(joy,0);
  if(hat&SDL_HAT_LEFT)e.esq=1; if(hat&SDL_HAT_RIGHT)e.dir=1;
  if(hat&SDL_HAT_UP)e.cima=1; if(hat&SDL_HAT_DOWN)e.baixo=1;
  Sint16 ax=SDL_JoystickGetAxis(joy,0),ay=SDL_JoystickGetAxis(joy,1);
  if(ax<-12000)e.esq=1; if(ax>12000)e.dir=1;
  if(ay<-12000)e.cima=1; if(ay>12000)e.baixo=1;
  if(SDL_JoystickGetButton(joy,1)){e.pulo=1;e.confirma=1;}
  if(SDL_JoystickGetButton(joy,0)){e.fogo=1;e.cancela=1;}
  if(SDL_JoystickGetButton(joy,2)||SDL_JoystickGetButton(joy,3))e.especial=1;
  if(SDL_JoystickGetButton(joy,7)||SDL_JoystickGetButton(joy,6))e.pausa=1;
 }
 (void)win;
 for(int i=0;i<16;i++)if(toques[i].ativo)aplicar_toque(&e,toques[i].x,toques[i].y);
 return e;
}
int main(int argc,char**argv){
 (void)argc;(void)argv;
 SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMECONTROLLER|SDL_INIT_JOYSTICK)!=0)return 1;
 char*pref=SDL_GetPrefPath("DarknessMetal7","AkujiTheDemon");
 const char*dir=".";
 if(pref){if(chdir(pref)==0){dir=pref;mkdir("sdmc:",0777);}}
 Uint32 flags=SDL_WINDOW_RESIZABLE;
 if(!getenv("AKUJI_WINDOWED"))flags|=SDL_WINDOW_FULLSCREEN_DESKTOP;
 SDL_Window*win=SDL_CreateWindow("Akuji The Demon",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,800,480,flags);
 if(!win)return 1;
 SDL_Renderer*ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 if(!ren)ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
 if(!ren)return 1;
 SDL_RenderSetLogicalSize(ren,FB_W,FB_H);
 SDL_Texture*tex=SDL_CreateTexture(ren,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_STREAMING,FB_W,FB_H);
 if(!tex)return 1;
 for(int i=0;i<SDL_NumJoysticks();i++)abrir_pad(i);
 motor_iniciar(dir);
 bgm_init();
 int rodando=1;
 while(rodando){
  Uint32 inicio=SDL_GetTicks();
  SDL_Event ev;
  while(SDL_PollEvent(&ev)){
   if(ev.type==SDL_QUIT)rodando=0;
   else if(ev.type==SDL_KEYDOWN&&ev.key.keysym.sym==SDLK_ESCAPE)rodando=0;
   else if(ev.type==SDL_CONTROLLERDEVICEADDED)abrir_pad(ev.cdevice.which);
   else if(ev.type==SDL_JOYDEVICEADDED)abrir_pad(ev.jdevice.which);
   else if(ev.type==SDL_FINGERDOWN||ev.type==SDL_FINGERMOTION)toque_set(ev.tfinger.fingerId,ev.tfinger.x,ev.tfinger.y,1);
   else if(ev.type==SDL_FINGERUP)toque_set(ev.tfinger.fingerId,ev.tfinger.x,ev.tfinger.y,0);
   else if(ev.type==SDL_MOUSEBUTTONDOWN||ev.type==SDL_MOUSEMOTION){
    int ww=1,wh=1;SDL_GetWindowSize(win,&ww,&wh);
    int down=(ev.type==SDL_MOUSEBUTTONDOWN)||(ev.motion.state&SDL_BUTTON_LMASK);
    if(down)toque_set((SDL_FingerID)-1,(float)ev.button.x/ww,(float)ev.button.y/wh,1);
   }
   else if(ev.type==SDL_MOUSEBUTTONUP)toque_set((SDL_FingerID)-1,0,0,0);
  }
  Entrada e=ler_entrada(win);
  motor_frame(e);
  int mp=motor_musica_pedido(); if(mp>=0)bgm_musica(mp);
  int sp=motor_som_pedido(); if(sp>=0)bgm_som(sp);
#ifdef AKUJI_TOUCH
  overlay();
#endif
  SDL_UpdateTexture(tex,NULL,motor_fb(),FB_W*4);
  SDL_SetRenderDrawColor(ren,0,0,0,255);
  SDL_RenderClear(ren);
  SDL_RenderCopy(ren,tex,NULL,NULL);
  SDL_RenderPresent(ren);
  Uint32 gasto=SDL_GetTicks()-inicio;
  if(gasto<16)SDL_Delay(16-gasto);
 }
 bgm_exit();
 if(pad)SDL_GameControllerClose(pad);
 if(joy)SDL_JoystickClose(joy);
 SDL_DestroyTexture(tex);SDL_DestroyRenderer(ren);SDL_DestroyWindow(win);
 if(pref)SDL_free(pref);
 SDL_Quit();
 return 0;
}
