#include "frame.h"
#include "ams.h"
#include "autotests.h"


int main() {
    char* frame=(char *) malloc( 40 );
    char* frame2=(char *) malloc( 200);
    struct song test={144,4,"cbez",{{0,{0,45,2,3}},{0,{0,1,2,3}},{0,{0,1,5,3}},{0,{0,1,2,3}},{1,{0,1,2,3}}}};
    createInitFrame(test,frame);
    printf("%s\n",frame);
    createTickFrame(test.tickTab[4],frame2);
    printf("%s\n",frame2);
    createAMS("bohemian_rhapsody.txt","bohemian_rhapsody.ams");
    testCreateAMS();
    char reponse=' ';
    printf("bonjour. ça snape ici ou quoi ? Y/n\n");
    scanf("%c", &reponse);
    if(reponse=='Y'){
        reponse= getc(stdin);
        while (reponse!=127){
            reponse= getc(stdin);
            printf("yolo");
        }
    }
    return 0;
}
