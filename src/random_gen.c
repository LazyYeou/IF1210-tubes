#include <stdio.h>
#include "../header/set.h"
#include "../header/config.h"

int current_seed = LCG_SEED;

int LCG(){
    current_seed = (int)(((long long)current_seed * LCG_MULTIPLIER + LCG_INCREMENT) % LCG_MODULUS);
    if (current_seed < 0) {
        current_seed += LCG_MODULUS;
    }
    return current_seed;
}

int getLCGRange(int range){
    return (LCG() % range);
}

void webPageLCG(Set *s){
    if(setIsEmpty(s)){
        printf("No web pages registered\n");
        return;
    }

    int set_size = setSize(s);

    if(set_size > 5){
        int chosen[5];
        int count = 0;
        
        while(count < 5){
            int web_page_idx = getLCGRange(set_size);
            
            int duplicate = 0;
            for(int j = 0; j < count; j++){
                if(chosen[j] == web_page_idx){
                    duplicate = 1;
                    break;
                }
            }
            
            if(!duplicate){
                chosen[count] = web_page_idx;
                printf("- %s\n", s->data[web_page_idx].url);
                count++;
            }
        }
    }
    else {
        for(int i = 0; i < set_size; i++){
            printf("- %s\n", s->data[i].url);
        }
    }
}