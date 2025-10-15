#include "convolution.h"

#include <stdlib.h>

#include "image.h"

void convolve(float *result, const float *img, int w, int h,
              const float *matrix, int w_m, int h_m) {
    int a = (w_m-1)/2;
    int b = (h_m-1)/2;
    for (int i=0; i<h; i++) {
        for (int j=0; j<w; j++) {
            float akku = 0.0;
            for (int m =0; m<h_m ; m++) {
                for (int n =0; n<w_m  ; n++) {
                akku += (matrix[m* w_m + n]) * (get_pixel_value (img, w, h, (j-a+n), (i-b+m)));
                }
            }
            result[w*i+j] = akku;
        }
    }
   
}
