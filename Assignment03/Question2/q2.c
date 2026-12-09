//author: Bazil asif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

//each volume has one continuous data block and mapped sheet/row pointers
float ***make_volume(int n) {
    size_t s = (size_t)n;
    if (s > SIZE_MAX/s || s*s > SIZE_MAX/s || s*s*s > SIZE_MAX/sizeof(float)) return NULL;
    float ***v = malloc(s * sizeof *v);
    float **rows = malloc(s*s * sizeof *rows);
    float *data = calloc(s*s*s, sizeof *data);
    if (!v || !rows || !data) { free(v); free(rows); free(data); return NULL; }
    for (int i = 0; i < n; i++) {
        v[i] = rows + (size_t)i*n;
        for (int j = 0; j < n; j++) v[i][j] = data + ((size_t)i*n+j)*n;
    }
    return v;
}

void free_volume(float ***v) {
    if (v) { free(v[0][0]); free(v[0]); free(v); }
}

//radix-2 fft; use direct dft if the size is odd
void fft1d(float *real, float *imag, int n) {
    if (n <= 1) return;
    float *r = malloc((size_t)n * sizeof *r);
    float *im = malloc((size_t)n * sizeof *im);
    if (!r || !im) { free(r); free(im); fprintf(stderr,"allocation failed\n"); exit(1); }
    double pi = acos(-1.0);
    if (n % 2) {
        for (int k = 0; k < n; k++) {
            double a = 0, b = 0;
            for (int j = 0; j < n; j++) {
                double angle = -2*pi*k*j/n;
                a += real[j]*cos(angle)-imag[j]*sin(angle);
                b += real[j]*sin(angle)+imag[j]*cos(angle);
            }
            r[k] = a; im[k] = b;
        }
        for (int i = 0; i < n; i++) { real[i] = r[i]; imag[i] = im[i]; }
    } else {
        int half = n/2;
        for (int i = 0; i < half; i++) {
            r[i] = real[2*i]; im[i] = imag[2*i];
            r[i+half] = real[2*i+1]; im[i+half] = imag[2*i+1];
        }
        fft1d(r, im, half);
        fft1d(r+half, im+half, half);
        for (int i = 0; i < half; i++) {
            double angle = -2*pi*i/n;
            float a = r[i+half]*cos(angle)-im[i+half]*sin(angle);
            float b = r[i+half]*sin(angle)+im[i+half]*cos(angle);
            real[i] = r[i]+a; imag[i] = im[i]+b;
            real[i+half] = r[i]-a; imag[i+half] = im[i]-b;
        }
    }
    free(r); free(im);
}

void fft2d(float **real, float **imag, int n) {
    float *r = malloc((size_t)n * sizeof *r);
    float *im = malloc((size_t)n * sizeof *im);
    
    if (!r || !im)
	{ free(r); free(im); fprintf(stderr,"allocation failed\n"); exit(1); }
    for (int i = 0; i < n; i++) fft1d(real[i], imag[i], n);
    // copy columns into temporary continuous arrays
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) { r[i] = real[i][j]; im[i] = imag[i][j]; }
        fft1d(r, im, n);
        for (int i = 0; i < n; i++) { real[i][j] = r[i]; imag[i][j] = im[i]; }
    }
    free(r); free(im);
}

int main(void) {
    FILE *file = fopen("grid3d.txt", "r");
    if (!file) { printf("cannot open grid3d.txt\n"); return 1; }
    int n;
    if (fscanf(file,"%d",&n) != 1 || n < 1) { fclose(file); return 1; }
    float ***real = make_volume(n), ***imag = make_volume(n);
    float ***tr = make_volume(n), ***ti = make_volume(n);
    int status = 1;
    if (!real || !imag || !tr || !ti) goto cleanup;
    // input order is z, y, x: each sheet is an xy plane
    for (int z = 0; z < n; z++)
        for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++)
                if (fscanf(file,"%f",&real[z][y][x]) != 1) goto cleanup;
    for (int z = 0; z < n; z++) fft2d(real[z], imag[z], n);
    // transpose so the remaining z axis becomes contiguous in each row
    for (int z = 0; z < n; z++)
        for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++) {
                tr[x][y][z] = real[z][y][x];
                ti[x][y][z] = imag[z][y][x];
            }
    // only the remaining axis needs a transform, not the y axis again
    for (int x = 0; x < n; x++)
        for (int y = 0; y < n; y++) fft1d(tr[x][y], ti[x][y], n);
        
    printf("frequency magnitude at z = 0:\n");
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) printf("%8.3f ", hypotf(tr[x][y][0], ti[x][y][0]));
        printf("\n");
    }
    status = 0;
cleanup:
    fclose(file);
    free_volume(real); free_volume(imag); free_volume(tr); free_volume(ti);
    if (status) printf("invalid input or allocation failed\n");
    return status;
}//end main
