typedef unsigned char u8;
extern const u8 c_70B19;
extern u8 v_400F7, v_400F6, v_40C64;
extern bit b_FD78_7, b_FD9C_3, b_FD26_0;
extern bit b_FD1A_5, b_FD1A_6, b_FD1A_7, b_FD1A_8, b_FD1A_9, b_FD1A_10, b_FD1A_11;
extern void ee_load_cat_variant(void); /* 430069: 0x1D968 */
#define c_conf_cat c_70B19
#define variant v_400F7
#define submode v_400F6
#define bank_count v_40C64
#define configured b_FD9C_3

/* Automatic variants restore the learned value. Forced variants set
 * the bank count directly. An unrecognised selector follows mode 3. */
void select_lambda_variant(void) /* 430069: 0x16D8A */
{
    u8 mode = c_conf_cat;
    if (!mode) goto auto_single;
    if (mode == 1) goto auto_dual;
    if (mode == 2) goto single;
    if (mode == 4) goto auto_precat;
    if (mode == 5) goto single_precat;
    if (mode == 6) goto dual_precat;
    goto dual;
auto_single:
    if (!b_FD78_7) {
        variant = 0;
        submode = 0;
        b_FD1A_5 = 1;
        b_FD1A_7 = 1;
        b_FD26_0 = 1;
    }
    ee_load_cat_variant();
    goto done;
auto_dual:
    if (!b_FD78_7) {
        variant = 0;
        submode = 0;
        b_FD1A_8 = 1;
        b_FD1A_10 = 1;
        b_FD26_0 = 1;
    }
    ee_load_cat_variant();
    goto done;
single:
    variant = 3;
    submode = 3;
    bank_count = 1;
    configured = 1;
    b_FD1A_6 = 1;
    goto done;
auto_precat:
    if (!b_FD78_7) {
        variant = 0;
        submode = 0;
        b_FD1A_9 = 1;
        b_FD1A_11 = 1;
        b_FD26_0 = 1;
    }
    ee_load_cat_variant();
    goto done;
single_precat:
    variant = 2;
    submode = 2;
    bank_count = 1;
    configured = 1;
    b_FD1A_5 = 1;
    goto done;
dual_precat:
    variant = 4;
    submode = 4;
    bank_count = 2;
    configured = 1;
    b_FD1A_8 = 1;
    goto done;
dual:
    variant = 5;
    submode = 5;
    bank_count = 2;
    configured = 1;
    b_FD1A_9 = 1;
done:
    return;
}
