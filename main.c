#include <AudioToolbox/AudioToolbox.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static ExtAudioFileRef arq; static volatile int fim;
static void cb(void*u,AudioQueueRef q,AudioQueueBufferRef b){
 UInt32 n=8192; b->mAudioDataByteSize=n*8;
 AudioBufferList l={1,{{2,n*8,b->mAudioData}}};
 if(ExtAudioFileRead(arq,&n,&l)||!n){fim=1;b->mAudioDataByteSize=0;}
 else b->mAudioDataByteSize=n*8;
 AudioQueueEnqueueBuffer(q,b,0,NULL);
}
int main(int argc,char**argv){
 if(argc<2){printf("uso: play arquivo.mp3|m4a\n");return 1;}
 CFURLRef url=CFURLCreateFromFileSystemRepresentation(NULL,(UInt8*)argv[1],strlen(argv[1]),false);
 if(ExtAudioFileOpenURL(url,&arq)){printf("nao abriu %s\n",argv[1]);return 1;}
 AudioStreamBasicDescription f={44100,kAudioFormatLinearPCM,kAudioFormatFlagIsFloat|kAudioFormatFlagIsPacked,8,1,8,2,32,0};
 ExtAudioFileSetProperty(arq,kExtAudioFileProperty_ClientDataFormat,sizeof(f),&f);
 AudioQueueRef q; AudioQueueNewOutput(&f,cb,NULL,NULL,NULL,0,&q);
 for(int i=0;i<3;i++){AudioQueueBufferRef b;AudioQueueAllocateBuffer(q,65536,&b);cb(NULL,q,b);}
 printf("tocando %s  Ctrl+C para\n",argv[1]);
 AudioQueueStart(q,NULL);
 while(!fim)usleep(100000);
 AudioQueueStop(q,true); ExtAudioFileDispose(arq);
 return 0;
}
