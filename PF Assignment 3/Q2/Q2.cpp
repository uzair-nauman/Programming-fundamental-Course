#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

void fft1D(float *real, float *imag, int N) {
    float *out_r = (float *)malloc(N * sizeof(float));
    float *out_i = (float *)malloc(N * sizeof(float));
    int k, m;

    for (k = 0; k < N; k++) {
        float sum_r = 0.0;
        float sum_i = 0.0;
        for (m = 0; m < N; m++) {
            double theta = -2.0 * PI * k * m / N;
            float cs = cos(theta);
            float sn = sin(theta);
            sum_r += real[m] * cs - imag[m] * sn;
            sum_i += real[m] * sn + imag[m] * cs;
        }
        out_r[k] = sum_r;
        out_i[k] = sum_i;
    }

    for (k = 0; k < N; k++) {
        real[k] = out_r[k];
        imag[k] = out_i[k];
    }

    free(out_r);
    free(out_i);
}

void fft2D(float **real_sheet, float **imag_sheet, int N) {
    int r, c;

    for (r = 0; r < N; r++) {
        fft1D(real_sheet[r], imag_sheet[r], N);
    }

    float *col_r = (float *)malloc(N * sizeof(float));
    float *col_i = (float *)malloc(N * sizeof(float));

    for (c = 0; c < N; c++) {
        for (r = 0; r < N; r++) {
            col_r[r] = real_sheet[r][c];
            col_i[r] = imag_sheet[r][c];
        }

        fft1D(col_r, col_i, N);

        for (r = 0; r < N; r++) {
            real_sheet[r][c] = col_r[r];
            imag_sheet[r][c] = col_i[r];
        }
    }

    free(col_r);
    free(col_i);
}

int main() {
    FILE *fp;
    int N, x, y, z, idx;

    fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("Failed to open grid3d.txt\n");
        return 1;
    }

    fscanf(fp, "%d", &N);
    int total = N * N * N;

    float *buf_r = (float *)malloc(total * sizeof(float));
    float *buf_i = (float *)malloc(total * sizeof(float));

    for (idx = 0; idx < total; idx++) {
        fscanf(fp, "%f", &buf_r[idx]);
        buf_i[idx] = 0.0;
    }
    fclose(fp);

    float ***orig_r = (float ***)malloc(N * sizeof(float **));
    float ***orig_i = (float ***)malloc(N * sizeof(float **));
    for (z = 0; z < N; z++) {
        orig_r[z] = (float **)malloc(N * sizeof(float *));
        orig_i[z] = (float **)malloc(N * sizeof(float *));
        for (y = 0; y < N; y++) {
            orig_r[z][y] = &buf_r[z * N * N + y * N];
            orig_i[z][y] = &buf_i[z * N * N + y * N];
        }
    }

    for (z = 0; z < N; z++) {
        fft2D(orig_r[z], orig_i[z], N);
    }

    float *tbuf_r = (float *)malloc(total * sizeof(float));
    float *tbuf_i = (float *)malloc(total * sizeof(float));

    float ***trans_r = (float ***)malloc(N * sizeof(float **));
    float ***trans_i = (float ***)malloc(N * sizeof(float **));
    for (z = 0; z < N; z++) {
        trans_r[z] = (float **)malloc(N * sizeof(float *));
        trans_i[z] = (float **)malloc(N * sizeof(float *));
        for (y = 0; y < N; y++) {
            trans_r[z][y] = &tbuf_r[z * N * N + y * N];
            trans_i[z][y] = &tbuf_i[z * N * N + y * N];
        }
    }

    for (x = 0; x < N; x++) {
        for (y = 0; y < N; y++) {
            for (z = 0; z < N; z++) {
                trans_r[z][y][x] = orig_r[x][y][z];
                trans_i[z][y][x] = orig_i[x][y][z];
            }
        }
    }

    for (z = 0; z < N; z++) {
        fft2D(trans_r[z], trans_i[z], N);
    }

    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            float re = trans_r[0][y][x];
            float im = trans_i[0][y][x];
            float mag = sqrt(re * re + im * im);
            printf("%.3f ", mag);
        }
        printf("\n");
    }

    for (z = 0; z < N; z++) {
        free(orig_r[z]);
        free(orig_i[z]);
        free(trans_r[z]);
        free(trans_i[z]);
    }
    free(orig_r);
    free(orig_i);
    free(trans_r);
    free(trans_i);

    free(buf_r);
    free(buf_i);
    free(tbuf_r);
    free(tbuf_i);

    return 0;
}
