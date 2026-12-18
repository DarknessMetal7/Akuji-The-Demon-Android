/* Akuji The Demon - audio SDL2 sintetizado (musica + efeitos). */
#include <SDL.h>
#include <math.h>
#include <string.h>
#include "bgm.h"
#define TAXA 22050
#define PASSO (TAXA/4)
static SDL_AudioDeviceID dev=0;
static volatile int tema=-1;
static double fase=0,fase_baixo=0,fase_som=0;
static long amostra=0,som_restante=0,som_total=1;
static int som_tipo=0;
static const double BASE[4]={110.0,98.0,130.81,87.31};
static const int NOTAS[4][16]={
 {0,3,7,12,10,7,3,7,0,3,7,12,15,12,10,7},
 {0,0,3,5,7,5,3,2,0,0,3,5,10,7,5,3},
 {12,10,7,10,12,15,12,10,7,10,12,10,7,5,3,2},
 {0,7,12,7,3,10,15,10,0,7,12,7,5,12,17,12}};
static void callback(void*ud,Uint8*stream,int len){
 (void)ud; Sint16*out=(Sint16*)stream; int frames=len/4;
 for(int i=0;i<frames;i++){
  double v=0;
  if(tema>=0){
   int t=tema&3; int passo=(int)((amostra/PASSO)%16);
   int pos=(int)(amostra%PASSO);
   double env=1.0-(double)pos/PASSO; env=0.25+0.75*env;
   double f=BASE[t]*pow(2.0,NOTAS[t][passo]/12.0);
   fase+=f/TAXA; if(fase>=1.0)fase-=1.0;
   v+=(fase<0.5?1.0:-1.0)*1500.0*env;
   double fb=BASE[t]/2.0;
   fase_baixo+=fb/TAXA; if(fase_baixo>=1.0)fase_baixo-=1.0;
   v+=sin(fase_baixo*6.283185307)*1100.0;
  }
  if(som_restante>0){
   double prog=1.0-(double)som_restante/som_total;
   double f=320.0+(som_tipo%8)*90.0;
   f*=(som_tipo%2)?(1.0+prog):(1.5-prog);
   fase_som+=f/TAXA; if(fase_som>=1.0)fase_som-=1.0;
   v+=(fase_som<0.5?1.0:-1.0)*2200.0*(1.0-prog);
   som_restante--;
  }
  if(v>9000)v=9000; if(v<-9000)v=-9000;
  out[i*2]=(Sint16)v; out[i*2+1]=(Sint16)v;
  amostra++;
 }
}
void bgm_init(void){
 if(dev)return;
 if(SDL_InitSubSystem(SDL_INIT_AUDIO)!=0)return;
 SDL_AudioSpec quer,obtido; SDL_zero(quer);
 quer.freq=TAXA; quer.format=AUDIO_S16SYS; quer.channels=2;
 quer.samples=1024; quer.callback=callback;
 dev=SDL_OpenAudioDevice(NULL,0,&quer,&obtido,0);
 if(dev)SDL_PauseAudioDevice(dev,0);
}
void bgm_exit(void){ if(dev){SDL_CloseAudioDevice(dev);dev=0;} }
void bgm_musica(int t){ if(t>=0)tema=t; }
void bgm_som(int tipo){ som_tipo=tipo; som_total=som_restante=TAXA/6; }
