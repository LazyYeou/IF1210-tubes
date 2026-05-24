#include <stdio.h>
#include "../header/config.h"
#include "../header/set.h"

int current_seed = LCG_SEED;

int LCG(){
    current_seed = (current_seed * LCG_MULTIPLIER + LCG_INCREMENT) % LCG_MODULUS;
    return current_seed;
}

int getLCGRange(int range){
    return (LCG() % range);
}

void webPageLCG(Set *s){
    if(setIsEmpty(s)){
        printf("TIDAK ADA WEB TERDAFTAR");
    }

    int set_size = setSize(s);

    if(set_size > 5){
        for (int i = 0; i < 5; i++){
            int web_page_idx = getLCGRange(set_size);
            printf("- %s", s->data[web_page_idx].url);
        }
    }
    else {
        for(int i = 0; i < set_size; i++){
            printf("- %s", s->data[i].url);
        }
    }
}