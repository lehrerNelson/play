#define MINIMP3_IMPLEMENTATION
#include "minimp3_ex.h"
#include <stdio.h>
int main(int argc,char**argv){
 if(argc<2){printf("uso: play arquivo.mp3\n");return 1;}
 mp3dec_ex_t dec;
 if(mp3dec_ex_open(&dec,argv[1],MP3D_SEEK_TO_SAMPLE)){printf("nao abriu %s\n",argv[1]);return 1;}
 printf("%s\ncanais %d  taxa %d Hz  amostras %lld\n",argv[1],dec.info.channels,dec.info.hz,(long long)dec.samples);
 mp3dec_ex_close(&dec);
 return 0;
}
