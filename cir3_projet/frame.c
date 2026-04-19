#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "frame.h"
#include "define.h"



void createInitFrame(s_song mySong, char* frame){
    strcpy(frame, "#");
	strcat(frame,mySong.title);
    strcat(frame,",");
    char* tmp=malloc(sizeof(char)*3);
    sprintf(tmp,"%d",mySong.tpm);
    strcat(frame,tmp);
    free(tmp);
    strcat(frame,",");
    char* nTicks=malloc(sizeof(char)*2);
    sprintf(nTicks,"%d",mySong.nTicks);
    strcat(frame,nTicks);
    free(nTicks);
    strcat(frame,"*");
    u_int8_t i=1;
    u_int16_t checksum=0;
    while (frame[i]!='*'){
        checksum^=frame[i];
        i++;
    }
    char* hexa=malloc(sizeof(char)*2);
    sprintf(hexa,"%02x",checksum);
    strcat(frame,hexa);
    free(hexa);
    strcat(frame,"\r\n");
}

void createTickFrame(s_tick myTick, char* frame){
    strcpy(frame, "#");
    strcat(frame,"0");
    strcat(frame,",");
    char* nombre=malloc(sizeof(char)*2);
    sprintf(nombre,"%1d",myTick.accent);
    strcat(frame,nombre);
    for(int i=0;i<4;i++){
        strcat(frame,",");
        sprintf(nombre,"%02d",myTick.note[i]);
        strcat(frame,nombre);
    }
    strcat(frame,"*");
    u_int8_t i=1;
    u_int32_t checksum=0;
    while (frame[i]!='*'){
        checksum^=frame[i];
        i++;
    }
    sprintf(nombre,"%02x",checksum);
    strcat(frame,nombre);
    strcat(frame,"\r\n");
    free(nombre);
}

