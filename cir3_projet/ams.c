
#include "define.h"
#include "ams.h"


s_song readAMS(char* fileName){
	
	s_song mySong;

	return mySong;


}


void createAMS(char* txtFileName, char* amsFileName){
    FILE* txt= fopen(txtFileName, "r");
    FILE* ams= fopen(amsFileName, "w+");
    if(ams !=NULL && txt !=NULL) {
        char *chaine = malloc(sizeof(char) * MAX_SIZE_TITLE);

        //pour le titre
        fgets(chaine, MAX_SIZE_TITLE, txt);
        fprintf(ams,"%s", chaine);

        //pour le tempo
        fgets(chaine,4,txt);
        fprintf(ams,"%s\n\n", chaine);


        //pour le cadriage du haut
        fprintf(ams,"    ");
        for(int i=0;i<60;i++){
            fprintf(ams,"%02d ", i+1);
        }
        fprintf(ams,"\n");

        //permet de garder la position
        long debut_txt=ftell(txt);
        long debut_ams=ftell(ams);

        //pour avoir le nombre de trame
        int nb_ligne=0;
        char tampon[189];
        while(fgets(tampon,189,txt) != NULL){
            nb_ligne++;
        }
        nb_ligne--;
        free(chaine);

        //creer le graillage du fichier
        fseek(txt, debut_txt,0);
        for(int j=0;j<nb_ligne;j++){
            fprintf(ams,"%03d", j+1);
            fprintf(ams,"|");
            for (int i=0;i<60;i++){
                fprintf(ams,"  |");
            }
            fprintf(ams,"\n");
        }
        fseek(ams, debut_ams,0);

        //remplis le ams et lis les infos du txt
        long position= ftell(ams);

        //lecture
        for(int j=0;j<nb_ligne;j++) {
            char tab_note[][4] = {"", "", "", ""};
            char tab_rythme[][4] = {"", "", "", ""};
            fscanf(txt, "%s %c", tab_note[0], tab_rythme[0]);

            int k=1;
            while(k<4 && strcmp(tab_note[k],"\n")!=0 ) {
                fscanf(txt, ",%s %c", tab_note[k], tab_rythme[k]);
                if(strlen(tab_note[k])<2)
                    k=4;
                k++;
            }
            printf( "%s %s, %s %s, %s %s, %s %s\n", tab_note[0],tab_rythme[0], tab_note[1],tab_rythme[1], tab_note[2],tab_rythme[2], tab_note[3],tab_rythme[3]);

            //écriture
            fseek(ams, position,0);
            for (int i = 0; i < 4; i++) {
                if (strcmp(tab_rythme[i],"") != 0) {

                    int position_car = convertisseur(tab_note[i]);
                    fseek(ams,4+3*(position_car-1),SEEK_CUR);//184 est le nombre de caractères dans une ligne

                    fputc('^',ams);

                    if(strcmp(tab_rythme[i],"R")==0){
                        for(int l=1;l<8;l++){
                            fseek(ams,184,SEEK_CUR);//184 est le nombre de caractères dans une ligne
                            fputc('x',ams);
                        }
                        fseek(ams,position,0);
                    }
                    if(strcmp(tab_rythme[i],"B")==0){
                        for(int l=1;l<4;l++){
                            fseek(ams,184,SEEK_CUR);//184 est le nombre de caractères dans une ligne
                            fputc('x',ams);
                        }
                        fseek(ams,position,0);
                    }
                    if(strcmp(tab_rythme[i],"N")==0){
                        fseek(ams,184,SEEK_CUR);//184 est le nombre de caractères dans une ligne
                        fputc('x',ams);
                        fseek(ams,position,0);
                    }
                    if(strcmp(tab_rythme[i],"C")==0 || strcmp(tab_rythme[i],"D")==0){
                        fseek(ams,position,0);
                    }
                }
            }
            position+=185;
        }
    }
        fclose(txt);
        fclose(ams);

}

int convertisseur(char* international){

    if(strcmp(international,"C1")==0)
        return 1;
    if(strcmp(international,"C1#")==0)
        return 2;
    if(strcmp(international,"D1")==0)
        return 3;
    if(strcmp(international,"D1#")==0)
        return 4;
    if(strcmp(international,"E1")==0)
        return 5;
    if(strcmp(international,"F1")==0)
        return 6;
    if(strcmp(international,"F1#")==0)
        return 7;
    if(strcmp(international,"G1")==0)
        return 8;
    if(strcmp(international,"G1#")==0)
        return 9;
    if(strcmp(international,"A1")==0)
        return 10;
    if(strcmp(international,"A1#")==0)
        return 11;
    if(strcmp(international,"B1")==0)
        return 12;
    if(strcmp(international,"C2")==0)
        return 13;
    if(strcmp(international,"C2#")==0)
        return 14;
    if(strcmp(international,"D2")==0)
        return 15;
    if(strcmp(international,"D2#")==0)
        return 16;
    if(strcmp(international,"E2")==0)
        return 17;
    if(strcmp(international,"F2")==0)
        return 18;
    if(strcmp(international,"F2#")==0)
        return 19;
    if(strcmp(international,"G2")==0)
        return 20;
    if(strcmp(international,"G2#")==0)
        return 21;
    if(strcmp(international,"A2")==0)
        return 22;
    if(strcmp(international,"A2#")==0)
        return 23;
    if(strcmp(international,"B2")==0)
        return 24;
    if(strcmp(international,"C3")==0)
        return 25;
    if(strcmp(international,"C3#")==0)
        return 26;
    if(strcmp(international,"D3")==0)
        return 27;
    if(strcmp(international,"D3#")==0)
        return 28;
    if(strcmp(international,"E3")==0)
        return 29;
    if(strcmp(international,"F3")==0)
        return 30;
    if(strcmp(international,"F3#")==0)
        return 31;
    if(strcmp(international,"G3")==0)
        return 32;
    if(strcmp(international,"G3#")==0)
        return 33;
    if(strcmp(international,"A3")==0)
        return 34;
    if(strcmp(international,"A3#")==0)
        return 35;
    if(strcmp(international,"B3")==0)
        return 36;
    if(strcmp(international,"C4")==0)
        return 37;
    if(strcmp(international,"C4#")==0)
        return 38;
    if(strcmp(international,"D4")==0)
        return 39;
    if(strcmp(international,"D4#")==0)
        return 40;
    if(strcmp(international,"E4")==0)
        return 41;
    if(strcmp(international,"F4")==0)
        return 42;
    if(strcmp(international,"F4#")==0)
        return 43;
    if(strcmp(international,"G4")==0)
        return 44;
    if(strcmp(international,"G4#")==0)
        return 45;
    if(strcmp(international,"A4")==0)
        return 46;
    if(strcmp(international,"A4#")==0)
        return 47;
    if(strcmp(international,"B4")==0)
        return 48;
    if(strcmp(international,"C5")==0)
        return 49;
    if(strcmp(international,"C5#")==0)
        return 50;
    if(strcmp(international,"D5")==0)
        return 51;
    if(strcmp(international,"D5#")==0)
        return 52;
    if(strcmp(international,"E5")==0)
        return 53;
    if(strcmp(international,"F5")==0)
        return 54;
    if(strcmp(international,"F5#")==0)
        return 55;
    if(strcmp(international,"G5")==0)
        return 56;
    if(strcmp(international,"G5#")==0)
        return 57;
    if(strcmp(international,"A5")==0)
        return 58;
    if(strcmp(international,"A5#")==0)
        return 59;
    if(strcmp(international,"B5")==0)
        return 60;
}