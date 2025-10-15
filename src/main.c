#include <stdio.h>
#include <stdlib.h>

#include "argparser.h"
#include "convolution.h"
#include "derivation.h"
#include "gaussian_kernel.h"
#include "image.h"

int main(int const argc, char **const argv) {
    
    parse_arguments(argc, argv);
    printf("Computing edges for image file %s with threshold %i\n",
           image_file_name, threshold);

    
    int w; 
    int h;
    float *myimg = read_image_from_file(image_file_name, &w, &h);
    if (myimg==NULL) {
    return 1;
    }
   
    float *blurred_image = malloc(w * h * sizeof(float));
    if (blurred_image == NULL) {
        free(myimg);
        return 1;
    }
    convolve(blurred_image, myimg, w, h, gaussian_k, gaussian_w, gaussian_h);
    write_image_to_file(blurred_image,w,h,"out_blur.pgm");
    
    float *dx = malloc(w * h * sizeof(float));
    float *dy = malloc(w * h * sizeof(float));
    if (dx == NULL || dy == NULL) {
        free(myimg);
        free(blurred_image);
        return 1;
    }
    derivation_x_direction( dx,blurred_image, w, h);
    derivation_y_direction( dy,blurred_image, w, h);

    float *dxs = malloc(w * h * sizeof(float));
    float *dys = malloc(w * h * sizeof(float));
    if (dxs == NULL || dys == NULL) {
        free(myimg);
        free(blurred_image);
        free(dx);
        free(dy);
        return 1;
    }
    scale_image(dxs, dx, w, h);
    scale_image(dys, dy, w, h);
    write_image_to_file(dxs, w, h,"out_d_x.pgm");
    write_image_to_file( dys, w, h,"out_d_y.pgm");

    float *g_image = malloc(w * h * sizeof(float));
    if (g_image == NULL) {
        free(myimg);
        free(blurred_image);
        free(dx);
        free(dy);
        free(dys);
        free(dxs);
        return 1;
    }
    gradient_magnitude(g_image, dx, dy, w, h);

    float *gs_image = malloc(w * h * sizeof(float));
    if (gs_image == NULL) {
        free(myimg);
        free(blurred_image);
        free(dx);
        free(dy);
        free(dys);
        free(dxs);
        free(g_image);
        return 1;
    }
    scale_image(gs_image,g_image, w, h);
    write_image_to_file(gs_image, w, h, "out_gm.pgm");
    
    apply_threshold(g_image, w, h, threshold);
    write_image_to_file(g_image, w, h, "out_edges.pgm");
    
}
