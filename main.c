#include <AudioToolbox/AudioToolbox.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
static int largura(void){struct winsize w;ioctl(1,TIOCGWINSZ,&w);return w.ws_col?w.ws_col:100;}
static char *lista[4096];static char nome[64];static int total,atual=-1,tocando,fim,pasta=-1,vis[4096],nvis;
static ExtAudioFileRef arq;static AudioQueueRef fila;
static void cb(void*u,AudioQueueRef q,AudioQueueBufferRef b){UInt32 n=8192;AudioBufferList l={1,{{2,n*8,b->mAudioData}}};if(!arq||ExtAudioFileRead(arq,&n,&l)||!n){fim=1;b->mAudioDataByteSize=0;}else b->mAudioDataByteSize=n*8;AudioQueueEnqueueBuffer(q,b,0,NULL);}
static void desenha(void){nvis=0;for(int i=0;i<total;i++){int p=strstr(lista[i],"Fornalha")?1:0;if(pasta<0||pasta==p)vis[nvis++]=i;}printf("\033[H\033[2J\033[36m╔══════════════════════════════════════╗\n║ \033[1;32m𝓟𝓁𝒶𝓎\033[0;36m\033[36m %-32s║\n╚══════════════════════════════════════╝\033[0m\n[ ▶/⏸ ] [ ⏮ ] [ ⏭ ] [ ⏹ ] [ q ]",atual>=0?(snprintf(nome,sizeof nome,"%.27s%s",strrchr(lista[atual],47)+1,strlen(strrchr(lista[atual],47)+1)>27?"...":""),nome):"-");printf("\033[3;%dH",largura()/2);printf("[ ← ] [ → ] [ ↑ ] Todas > musicas > Fornalha");for(int i=0;i<nvis&&i<30;i++)printf("\033[%d;42H%s %s",i+5,vis[i]==atual?">":" ",strrchr(lista[vis[i]],47)+1);printf("\033[6;1Htotal %d\nclique a direita\n",nvis);fflush(stdout);}
static void toca(int i){if(i<0||i>=total)return;atual=i;fim=0;if(fila){AudioQueueStop(fila,true);AudioQueueDispose(fila,true);}if(arq)ExtAudioFileDispose(arq);CFURLRef u=CFURLCreateFromFileSystemRepresentation(NULL,(UInt8*)lista[i],strlen(lista[i]),false);if(ExtAudioFileOpenURL(u,&arq))return;AudioStreamBasicDescription f={44100,kAudioFormatLinearPCM,kAudioFormatFlagIsFloat|kAudioFormatFlagIsPacked,8,1,8,2,32,0};ExtAudioFileSetProperty(arq,kExtAudioFileProperty_ClientDataFormat,sizeof(f),&f);AudioQueueNewOutput(&f,cb,NULL,NULL,NULL,0,&fila);for(int j=0;j<3;j++){AudioQueueBufferRef b;AudioQueueAllocateBuffer(fila,65536,&b);cb(NULL,fila,b);}AudioQueueStart(fila,NULL);tocando=1;desenha();}
int main(void){FILE*f=fopen("/Users/junior/.play-lista","r");char linha[4096];if(f){while(fgets(linha,sizeof linha,f)&&total<4096){linha[strcspn(linha,"\n")]=0;if(linha[0])lista[total++]=strdup(linha);}fclose(f);}
struct termios t,old;tcgetattr(0,&old);t=old;t.c_lflag&=~(ICANON|ECHO);t.c_cc[VMIN]=1;t.c_cc[VTIME]=0;tcsetattr(0,TCSANOW,&t);printf("\033[?1000h\033[?1006h");desenha();
int c;while((c=getchar())!=EOF){if(c=='q')break;if(c==' '){if(tocando)AudioQueuePause(fila);else if(atual<0)toca(0);else AudioQueueStart(fila,NULL);tocando=!tocando;desenha();}
if(c==27){char s[32];int n=0;while(n<31&&(c=getchar())!=EOF){s[n++]=c;if(c=='M'||c=='m')break;}s[n]=0;int b,x,y;if(s[n-1]=='M'&&sscanf(s,"[<%d;%d;%d",&b,&x,&y)==3&&b==0){if(y==3&&x>=42){pasta=x<52?-1:(x<64?0:1);desenha();}else if(x>=42&&y>=5)toca(vis[y-5]);else if(y==4){if(x<10){if(tocando)AudioQueuePause(fila);else AudioQueueStart(fila,NULL);tocando=!tocando;}else if(x<16)toca(atual-1);else if(x<23)toca(atual+1);else if(x<29){if(fila){AudioQueuePause(fila);AudioQueueStop(fila,true);}tocando=0;atual=-1;fim=0;}else if(x<34)break;desenha();}}}
if(fim&&tocando&&atual>=0&&atual+1<total)toca(atual+1);}
printf("\033[?1000l\033[?1006l\033[2J\033[H");tcsetattr(0,TCSANOW,&old);return 0;}
