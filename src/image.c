#include "image.h"

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void apply_threshold(float *img, const int w, int h, int T) {
     for (int i=0; i<w*h; i++) {
        if (img[i]>T) {
            img[i] = 255.0f;
        }
        else {
            img[i]= 0.0f;
        }
     }
}

void scale_image(float *result, const float *img, int w, int h) {
    float min = img[0];
    float max = img[0];
    for (int i=0; i<w*h; i++) {
        if (img[i]>max) {max = img[i];}
        if (img[i]<min) {min = img[i];}
    }
    if (max == min) {
        for (int i=0; i<w*h ; i++) {
        result[i] = 0.0f;}
    }
    else {
        for (int i=0; i<w*h ; i++) {
            result[i] = ((img[i] - min)/(max-min)) * 255.0f;
        }
    }
}

float get_pixel_value(const float *img, int w, int h, int x, int y) {
    if (0<=x && x<w && 0<=y && y<h) {
        float res = img[y*w + x];
        return res; 
    }
    else
    if (x<0) { x = x + ((abs(x)*2)-1);}
    else if (x>=w) { int dis = x-w+1;
         x = x - ((dis * 2)-1); } 
    if (y<0) {y = y + ((abs(y)*2)-1);}     
    else if (y>=h) {int hulu = y-h+1;
                y = y - ((hulu * 2)-1);} 
    

    float res = img[y*w + x];
    return res; 
}

float *array_init(int size) {
    float *arr = (float *)malloc(size * sizeof(float));
    if (arr==NULL) {return NULL;}
    return arr;
}

void array_destroy(float *m) {
    if (m==NULL) {return NULL;}
    free(m);
}

float *read_image_from_file(const char *filename, int *w, int *h) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Problem opening %s\n file", filename);
        // fclose(file);
        return NULL;
    }
    char filetype[3];
    if ( fscanf(file, "%2s", filetype) != 1 ) {
        fclose(file);
        return NULL;}
    if (filetype[0] != 'P' || filetype[1] != '2') {
        fclose(file);
        return NULL;
    }

    if (fscanf(file, "%d", w) != 1) {
        fclose(file);
        return NULL;
    }
    if (fscanf(file, "%d", h) != 1) {
        fclose(file);
        return NULL;
    }
    if (*w<=0 || *h<=0) {
        fclose(file);
        return NULL;
    }
    int maxb;
    if (fscanf(file, "%d", &maxb) != 1) {
        fclose(file);
        return NULL;
    }
    if (maxb != 255){
        fclose(file);
        return NULL;
    }
    int img_size = (*w) * (*h);
    float *parr = array_init(img_size);
    if (parr == NULL) {
        fclose(file);
        return NULL;
    }

    for (int i=0; i<img_size; i++) {
        int temp;
        if (fscanf(file, "%d", &temp) != 1) {
            printf("Error: Problem reading image data\n");
            free(parr);
            fclose(file);
            return NULL;
        }
        if (temp<0 || temp>255){
            free(parr);
            fclose(file);
            return NULL;
        }
        parr[i] = (float)temp;
    }
    int extra_value;
    if (fscanf(file, "%d", &extra_value) == 1) {
        printf("Extra pixels in file\n");
        free(parr);
        fclose(file);
        return NULL;
    }
    fclose(file);
    return parr;
}

void write_image_to_file(const float *img, int w, int h, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Problem opening %s file\n", filename);
        return;
    }
    fprintf (file, "P2\n");
    fprintf (file, "%d ", w);
    fprintf (file, "%d\n", h);
    fprintf (file, "%d\n", 255);
    for (int i=0; i<h; i++) {
        for (int j=0; j<w; j++) {
            fprintf(file, "%d ", (int)img[i*w+j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}
