#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/input_validation.h"
#include "../header/config.h"

int isAlphanumeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

int isAlphabet(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// E01 - Format URL
int isValidUrl(const char *url) {
    int len = strlen(url);
    if (len == 0) return FAILURE;

    int firstDotIdx = -1;
    for (int i = 0; i < len; i++) {
        if (url[i] == '.') {
            firstDotIdx = i;
            break;
        }
    }

    // mengecek url, kalo tidak ada titik, berarti ga valid
    if (firstDotIdx == -1) return FAILURE;

    // pengecekan domain url
    if (firstDotIdx < 1 || firstDotIdx > 63) return FAILURE;
    if (url[0] == '-' || url[firstDotIdx - 1] == '-') return FAILURE;
    for (int i = 0; i < firstDotIdx; i++) {
        if (!isAlphanumeric(url[i]) && url[i] != '-') return FAILURE;
    }

    // pengecekan extension dari url
    int extLetterCount = 0; // minimal length extension untuk url adalah 2 abjad
    int inExtension = 0;  // ngecek lagi dalam extension atau diluar
    for (int i = firstDotIdx; i < len; i++) {
        if (url[i] == '.') {
            if (inExtension && extLetterCount < 2) return FAILURE;
            inExtension = 1;     
            extLetterCount = 0;  
        } else {
            if (!isAlphabet(url[i])) return FAILURE; 
            extLetterCount++;
        }
    }

    // kalo extension nya dibawah 2, maka invalid
    if (extLetterCount < 2) return FAILURE;

    return SUCCESS;
}

// E02 - Numerik
int isValidNumber(const char *numberString) {
    int len = strlen(numberString);

    // maksimal 6 digit panjang numberString
    if (len == 0 || len > 6) return FAILURE;

    // cek apakah numberString sudah valid per digitnya
    for (int i = 0; i < len; i++) {
        if (numberString[i] < '0' || numberString[i] > '9') {
            return FAILURE;
        }
    }

    // pengecekan agar bilangan bulat positif aja
    int val = atoi(numberString);
    if (val <= 0) return FAILURE;

    return SUCCESS;
}