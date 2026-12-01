#include "msl/math.h"
#include "types.h"

/* dct_ac.c (CRI DCT): the accurate DCT. */

double fn_80087E80(double x);  /* cos */
const char *fn_12_4E14(void);  /* DCT_GetVersion */

double lbl_12_bss_798[8][8];   /* dctac_i_const */
double lbl_12_bss_998[8][8];   /* dctac_f_const */
const char *lbl_12_bss_B98;    /* dctac_version_dummy */

void fn_12_4A38(const double *input, double *output, double transform[8][8]) {
    double temporary[64];
    double sum;
    int row;
    int column;
    int k;

    for (row = 0; row < 8; row++) {
        for (column = 0; column < 8; column++) {
            sum = 0.0;
            for (k = 0; k < 8; k++) {
                sum += transform[k][column] * input[row * 8 + k];
            }
            temporary[row * 8 + column] = sum;
        }
    }
    for (column = 0; column < 8; column++) {
        for (row = 0; row < 8; row++) {
            sum = 0.0;
            for (k = 0; k < 8; k++) {
                sum += transform[k][row] * temporary[k * 8 + column];
            }
            output[row * 8 + column] = sum;
        }
    }
}

static double dctac_Cos(double angle, int column) {
    return fn_80087E80(angle * (0.5 + (double)column));
}

/* DCT_AcIdctDouble */
void fn_12_4CEC(const double *input, double *output) {
    fn_12_4A38(input, output, lbl_12_bss_798);
}

/* Not in the retail code: the order of the .bss objects shows it. */
void DCT_AcFdctDouble(const double *input, double *output) {
    fn_12_4A38(input, output, lbl_12_bss_998);
}

/* DCT_AcInit */
void fn_12_4D14(void) {
    double *inverse_element;
    double *forward_element;
    double *inverse_row;
    double *forward_column;
    int row;
    int column;
    double scale;
    double angle;

    lbl_12_bss_B98 = fn_12_4E14();
    inverse_row = &lbl_12_bss_798[0][0];
    forward_column = &lbl_12_bss_998[0][0];
    for (row = 0; row < 8; row++, inverse_row += 8, forward_column++) {
        if (row == 0) {
            scale = 0.35355339059327379;
        } else {
            scale = 0.5;
        }
        angle = 0.39269908169872414 * row;
        inverse_element = inverse_row;
        forward_element = forward_column;
        for (column = 0; column < 8; column++, inverse_element++, forward_element += 8) {
            double value = scale * dctac_Cos(angle, column);
            *inverse_element = value;
            *forward_element = value;
        }
    }
}
