/* Bitmap preload groups, heap slots, 188 BitmapResource entries, and sprite name tables. */
#include "types.h"
#include "version.h"
#include "rel/main_rel/bitmap.h"
#include "rel/main_rel/bitmap_resource.h"
#include "rel/main_rel/load.h"

Obj_1_data_67F0 lbl_1_data_67F0 __attribute__((aligned(8))) = {
    0xFFFFFFFFU,
    0x00000000U,
    {0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xA0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x95U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBBU, 0x00U, 0x00U, 0x00U, 0x01U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x94U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x86U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x87U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBBU, 0x00U, 0x00U, 0x00U, 0x01U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x96U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x92U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x84U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x95U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x94U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xA1U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x94U, 0x00U, 0x00U, 0x00U, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U}
};

Obj_1_data_6CA0 lbl_1_data_6CA0 __attribute__((aligned(8))) = {
    0xFFFFFFFFU,
    0x00000000U,
    0x00000000U,
    {0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x8CU, 0x30U, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x34U, 0x50U}
};

BitmapResource lbl_1_data_FCD4[188] __attribute__((aligned(4))) = {
{
    0x00000000U,
    {"bmp_e/bmp_com.tpl.lz", "bmp_g/bmp_com.tpl.lz", "bmp_f/bmp_com.tpl.lz", "bmp_s/bmp_com.tpl.lz", "bmp_i/bmp_com.tpl.lz", "bmp/bmp_com.tpl.lz", "BMP_COM"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_adv.tpl.lz", "bmp_g/bmp_adv.tpl.lz", "bmp_f/bmp_adv.tpl.lz", "bmp_s/bmp_adv.tpl.lz", "bmp_i/bmp_adv.tpl.lz", "bmp/bmp_adv.tpl.lz", "BMP_ADV"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_advac.tpl.lz", "bmp_g/bmp_advac.tpl.lz", "bmp_f/bmp_advac.tpl.lz", "bmp_s/bmp_advac.tpl.lz", "bmp_i/bmp_advac.tpl.lz", "bmp/bmp_advac.tpl.lz", "BMP_ADVAC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_advgc.tpl.lz", "bmp_g/bmp_advgc.tpl.lz", "bmp_f/bmp_advgc.tpl.lz", "bmp_s/bmp_advgc.tpl.lz", "bmp_i/bmp_advgc.tpl.lz", "bmp/bmp_advgc.tpl.lz", "BMP_ADVGC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_arobin.tpl", "bmp_g/cardt/bmp_cardt_arobin.tpl", "bmp_f/cardt/bmp_cardt_arobin.tpl", "bmp_s/cardt/bmp_cardt_arobin.tpl", "bmp_i/cardt/bmp_cardt_arobin.tpl", "bmp/cardt/bmp_cardt_arobin.tpl", "BMP_CARDT_AROBIN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_bbull.tpl", "bmp_g/cardt/bmp_cardt_bbull.tpl", "bmp_f/cardt/bmp_cardt_bbull.tpl", "bmp_s/cardt/bmp_cardt_bbull.tpl", "bmp_i/cardt/bmp_cardt_bbull.tpl", "bmp/cardt/bmp_cardt_bbull.tpl", "BMP_CARDT_BBULL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_bfalcon.tpl", "bmp_g/cardt/bmp_cardt_bfalcon.tpl", "bmp_f/cardt/bmp_cardt_bfalcon.tpl", "bmp_s/cardt/bmp_cardt_bfalcon.tpl", "bmp_i/cardt/bmp_cardt_bfalcon.tpl", "bmp/cardt/bmp_cardt_bfalcon.tpl", "BMP_CARDT_BFALCON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_bfang.tpl", "bmp_g/cardt/bmp_cardt_bfang.tpl", "bmp_f/cardt/bmp_cardt_bfang.tpl", "bmp_s/cardt/bmp_cardt_bfang.tpl", "bmp_i/cardt/bmp_cardt_bfang.tpl", "bmp/cardt/bmp_cardt_bfang.tpl", "BMP_CARDT_BFANG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_cbear.tpl", "bmp_g/cardt/bmp_cardt_cbear.tpl", "bmp_f/cardt/bmp_cardt_cbear.tpl", "bmp_s/cardt/bmp_cardt_cbear.tpl", "bmp_i/cardt/bmp_cardt_cbear.tpl", "bmp/cardt/bmp_cardt_cbear.tpl", "BMP_CARDT_CBEAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_custom.tpl", "bmp_g/cardt/bmp_cardt_custom.tpl", "bmp_f/cardt/bmp_cardt_custom.tpl", "bmp_s/cardt/bmp_cardt_custom.tpl", "bmp_i/cardt/bmp_cardt_custom.tpl", "bmp/cardt/bmp_cardt_custom.tpl", "BMP_CARDT_CUSTOM"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_danc.tpl", "bmp_g/cardt/bmp_cardt_danc.tpl", "bmp_f/cardt/bmp_cardt_danc.tpl", "bmp_s/cardt/bmp_cardt_danc.tpl", "bmp_i/cardt/bmp_cardt_danc.tpl", "bmp/cardt/bmp_cardt_danc.tpl", "BMP_CARDT_DANC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_darks.tpl", "bmp_g/cardt/bmp_cardt_darks.tpl", "bmp_f/cardt/bmp_cardt_darks.tpl", "bmp_s/cardt/bmp_cardt_darks.tpl", "bmp_i/cardt/bmp_cardt_darks.tpl", "bmp/cardt/bmp_cardt_darks.tpl", "BMP_CARDT_DARKS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_dclaw.tpl", "bmp_g/cardt/bmp_cardt_dclaw.tpl", "bmp_f/cardt/bmp_cardt_dclaw.tpl", "bmp_s/cardt/bmp_cardt_dclaw.tpl", "bmp_i/cardt/bmp_cardt_dclaw.tpl", "bmp/cardt/bmp_cardt_dclaw.tpl", "BMP_CARDT_DCLAW"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_fats.tpl", "bmp_g/cardt/bmp_cardt_fats.tpl", "bmp_f/cardt/bmp_cardt_fats.tpl", "bmp_s/cardt/bmp_cardt_fats.tpl", "bmp_i/cardt/bmp_cardt_fats.tpl", "bmp/cardt/bmp_cardt_fats.tpl", "BMP_CARDT_FATS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_fsting.tpl", "bmp_g/cardt/bmp_cardt_fsting.tpl", "bmp_f/cardt/bmp_cardt_fsting.tpl", "bmp_s/cardt/bmp_cardt_fsting.tpl", "bmp_i/cardt/bmp_cardt_fsting.tpl", "bmp/cardt/bmp_cardt_fsting.tpl", "BMP_CARDT_FSTING"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_gfox.tpl", "bmp_g/cardt/bmp_cardt_gfox.tpl", "bmp_f/cardt/bmp_cardt_gfox.tpl", "bmp_s/cardt/bmp_cardt_gfox.tpl", "bmp_i/cardt/bmp_cardt_gfox.tpl", "bmp/cardt/bmp_cardt_gfox.tpl", "BMP_CARDT_GFOX"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_gpan.tpl", "bmp_g/cardt/bmp_cardt_gpan.tpl", "bmp_f/cardt/bmp_cardt_gpan.tpl", "bmp_s/cardt/bmp_cardt_gpan.tpl", "bmp_i/cardt/bmp_cardt_gpan.tpl", "bmp/cardt/bmp_cardt_gpan.tpl", "BMP_CARDT_GPAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_gstar.tpl", "bmp_g/cardt/bmp_cardt_gstar.tpl", "bmp_f/cardt/bmp_cardt_gstar.tpl", "bmp_s/cardt/bmp_cardt_gstar.tpl", "bmp_i/cardt/bmp_cardt_gstar.tpl", "bmp/cardt/bmp_cardt_gstar.tpl", "BMP_CARDT_GSTAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_gtaxi.tpl", "bmp_g/cardt/bmp_cardt_gtaxi.tpl", "bmp_f/cardt/bmp_cardt_gtaxi.tpl", "bmp_s/cardt/bmp_cardt_gtaxi.tpl", "bmp_i/cardt/bmp_cardt_gtaxi.tpl", "bmp/cardt/bmp_cardt_gtaxi.tpl", "BMP_CARDT_GTAXI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_hhawk.tpl", "bmp_g/cardt/bmp_cardt_hhawk.tpl", "bmp_f/cardt/bmp_cardt_hhawk.tpl", "bmp_s/cardt/bmp_cardt_hhawk.tpl", "bmp_i/cardt/bmp_cardt_hhawk.tpl", "bmp/cardt/bmp_cardt_hhawk.tpl", "BMP_CARDT_HHAWK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_hspeed.tpl", "bmp_g/cardt/bmp_cardt_hspeed.tpl", "bmp_f/cardt/bmp_cardt_hspeed.tpl", "bmp_s/cardt/bmp_cardt_hspeed.tpl", "bmp_i/cardt/bmp_cardt_hspeed.tpl", "bmp/cardt/bmp_cardt_hspeed.tpl", "BMP_CARDT_HSPEED"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_itiger.tpl", "bmp_g/cardt/bmp_cardt_itiger.tpl", "bmp_f/cardt/bmp_cardt_itiger.tpl", "bmp_s/cardt/bmp_cardt_itiger.tpl", "bmp_i/cardt/bmp_cardt_itiger.tpl", "bmp/cardt/bmp_cardt_itiger.tpl", "BMP_CARDT_ITIGER"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_kmete.tpl", "bmp_g/cardt/bmp_cardt_kmete.tpl", "bmp_f/cardt/bmp_cardt_kmete.tpl", "bmp_s/cardt/bmp_cardt_kmete.tpl", "bmp_i/cardt/bmp_cardt_kmete.tpl", "bmp/cardt/bmp_cardt_kmete.tpl", "BMP_CARDT_KMETE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_lwy.tpl", "bmp_g/cardt/bmp_cardt_lwy.tpl", "bmp_f/cardt/bmp_cardt_lwy.tpl", "bmp_s/cardt/bmp_cardt_lwy.tpl", "bmp_i/cardt/bmp_cardt_lwy.tpl", "bmp/cardt/bmp_cardt_lwy.tpl", "BMP_CARDT_LWY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_mgull.tpl", "bmp_g/cardt/bmp_cardt_mgull.tpl", "bmp_f/cardt/bmp_cardt_mgull.tpl", "bmp_s/cardt/bmp_cardt_mgull.tpl", "bmp_i/cardt/bmp_cardt_mgull.tpl", "bmp/cardt/bmp_cardt_mgull.tpl", "BMP_CARDT_MGULL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_mhurr.tpl", "bmp_g/cardt/bmp_cardt_mhurr.tpl", "bmp_f/cardt/bmp_cardt_mhurr.tpl", "bmp_s/cardt/bmp_cardt_mhurr.tpl", "bmp_i/cardt/bmp_cardt_mhurr.tpl", "bmp/cardt/bmp_cardt_mhurr.tpl", "BMP_CARDT_MHURR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_mty.tpl", "bmp_g/cardt/bmp_cardt_mty.tpl", "bmp_f/cardt/bmp_cardt_mty.tpl", "bmp_s/cardt/bmp_cardt_mty.tpl", "bmp_i/cardt/bmp_cardt_mty.tpl", "bmp/cardt/bmp_cardt_mty.tpl", "BMP_CARDT_MTY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_mwolf.tpl", "bmp_g/cardt/bmp_cardt_mwolf.tpl", "bmp_f/cardt/bmp_cardt_mwolf.tpl", "bmp_s/cardt/bmp_cardt_mwolf.tpl", "bmp_i/cardt/bmp_cardt_mwolf.tpl", "bmp/cardt/bmp_cardt_mwolf.tpl", "BMP_CARDT_MWOLF"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_nthun.tpl", "bmp_g/cardt/bmp_cardt_nthun.tpl", "bmp_f/cardt/bmp_cardt_nthun.tpl", "bmp_s/cardt/bmp_cardt_nthun.tpl", "bmp_i/cardt/bmp_cardt_nthun.tpl", "bmp/cardt/bmp_cardt_nthun.tpl", "BMP_CARDT_NTHUN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_pinks.tpl", "bmp_g/cardt/bmp_cardt_pinks.tpl", "bmp_f/cardt/bmp_cardt_pinks.tpl", "bmp_s/cardt/bmp_cardt_pinks.tpl", "bmp_i/cardt/bmp_cardt_pinks.tpl", "bmp/cardt/bmp_cardt_pinks.tpl", "BMP_CARDT_PINKS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_prabbit.tpl", "bmp_g/cardt/bmp_cardt_prabbit.tpl", "bmp_f/cardt/bmp_cardt_prabbit.tpl", "bmp_s/cardt/bmp_cardt_prabbit.tpl", "bmp_i/cardt/bmp_cardt_prabbit.tpl", "bmp/cardt/bmp_cardt_prabbit.tpl", "BMP_CARDT_PRABBIT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_qmete.tpl", "bmp_g/cardt/bmp_cardt_qmete.tpl", "bmp_f/cardt/bmp_cardt_qmete.tpl", "bmp_s/cardt/bmp_cardt_qmete.tpl", "bmp_i/cardt/bmp_cardt_qmete.tpl", "bmp/cardt/bmp_cardt_qmete.tpl", "BMP_CARDT_QMETE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_rainp.tpl", "bmp_g/cardt/bmp_cardt_rainp.tpl", "bmp_f/cardt/bmp_cardt_rainp.tpl", "bmp_s/cardt/bmp_cardt_rainp.tpl", "bmp_i/cardt/bmp_cardt_rainp.tpl", "bmp/cardt/bmp_cardt_rainp.tpl", "BMP_CARDT_RAINP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_rgaze.tpl", "bmp_g/cardt/bmp_cardt_rgaze.tpl", "bmp_f/cardt/bmp_cardt_rgaze.tpl", "bmp_s/cardt/bmp_cardt_rgaze.tpl", "bmp_i/cardt/bmp_cardt_rgaze.tpl", "bmp/cardt/bmp_cardt_rgaze.tpl", "BMP_CARDT_RGAZE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_rrock.tpl", "bmp_g/cardt/bmp_cardt_rrock.tpl", "bmp_f/cardt/bmp_cardt_rrock.tpl", "bmp_s/cardt/bmp_cardt_rrock.tpl", "bmp_i/cardt/bmp_cardt_rrock.tpl", "bmp/cardt/bmp_cardt_rrock.tpl", "BMP_CARDT_RROCK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_sang.tpl", "bmp_g/cardt/bmp_cardt_sang.tpl", "bmp_f/cardt/bmp_cardt_sang.tpl", "bmp_s/cardt/bmp_cardt_sang.tpl", "bmp_i/cardt/bmp_cardt_sang.tpl", "bmp/cardt/bmp_cardt_sang.tpl", "BMP_CARDT_SANG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_scarp.tpl", "bmp_g/cardt/bmp_cardt_scarp.tpl", "bmp_f/cardt/bmp_cardt_scarp.tpl", "bmp_s/cardt/bmp_cardt_scarp.tpl", "bmp_i/cardt/bmp_cardt_scarp.tpl", "bmp/cardt/bmp_cardt_scarp.tpl", "BMP_CARDT_SCARP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_smoon.tpl", "bmp_g/cardt/bmp_cardt_smoon.tpl", "bmp_f/cardt/bmp_cardt_smoon.tpl", "bmp_s/cardt/bmp_cardt_smoon.tpl", "bmp_i/cardt/bmp_cardt_smoon.tpl", "bmp/cardt/bmp_cardt_smoon.tpl", "BMP_CARDT_SMOON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_sphan.tpl", "bmp_g/cardt/bmp_cardt_sphan.tpl", "bmp_f/cardt/bmp_cardt_sphan.tpl", "bmp_s/cardt/bmp_cardt_sphan.tpl", "bmp_i/cardt/bmp_cardt_sphan.tpl", "bmp/cardt/bmp_cardt_sphan.tpl", "BMP_CARDT_SPHAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_spira.tpl", "bmp_g/cardt/bmp_cardt_spira.tpl", "bmp_f/cardt/bmp_cardt_spira.tpl", "bmp_s/cardt/bmp_cardt_spira.tpl", "bmp_i/cardt/bmp_cardt_spira.tpl", "bmp/cardt/bmp_cardt_spira.tpl", "BMP_CARDT_SPIRA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_srat.tpl", "bmp_g/cardt/bmp_cardt_srat.tpl", "bmp_f/cardt/bmp_cardt_srat.tpl", "bmp_s/cardt/bmp_cardt_srat.tpl", "bmp_i/cardt/bmp_cardt_srat.tpl", "bmp/cardt/bmp_cardt_srat.tpl", "BMP_CARDT_SRAT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_tnori.tpl", "bmp_g/cardt/bmp_cardt_tnori.tpl", "bmp_f/cardt/bmp_cardt_tnori.tpl", "bmp_s/cardt/bmp_cardt_tnori.tpl", "bmp_i/cardt/bmp_cardt_tnori.tpl", "bmp/cardt/bmp_cardt_tnori.tpl", "BMP_CARDT_TNORI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_wboar.tpl", "bmp_g/cardt/bmp_cardt_wboar.tpl", "bmp_f/cardt/bmp_cardt_wboar.tpl", "bmp_s/cardt/bmp_cardt_wboar.tpl", "bmp_i/cardt/bmp_cardt_wboar.tpl", "bmp/cardt/bmp_cardt_wboar.tpl", "BMP_CARDT_WBOAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_wcat.tpl", "bmp_g/cardt/bmp_cardt_wcat.tpl", "bmp_f/cardt/bmp_cardt_wcat.tpl", "bmp_s/cardt/bmp_cardt_wcat.tpl", "bmp_i/cardt/bmp_cardt_wcat.tpl", "bmp/cardt/bmp_cardt_wcat.tpl", "BMP_CARDT_WCAT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_wgoose.tpl", "bmp_g/cardt/bmp_cardt_wgoose.tpl", "bmp_f/cardt/bmp_cardt_wgoose.tpl", "bmp_s/cardt/bmp_cardt_wgoose.tpl", "bmp_i/cardt/bmp_cardt_wgoose.tpl", "bmp/cardt/bmp_cardt_wgoose.tpl", "BMP_CARDT_WGOOSE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/cardt/bmp_cardt_wwasp.tpl", "bmp_g/cardt/bmp_cardt_wwasp.tpl", "bmp_f/cardt/bmp_cardt_wwasp.tpl", "bmp_s/cardt/bmp_cardt_wwasp.tpl", "bmp_i/cardt/bmp_cardt_wwasp.tpl", "bmp/cardt/bmp_cardt_wwasp.tpl", "BMP_CARDT_WWASP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_arobin.tpl", "bmp_g/carname/bmp_carname_arobin.tpl", "bmp_f/carname/bmp_carname_arobin.tpl", "bmp_s/carname/bmp_carname_arobin.tpl", "bmp_i/carname/bmp_carname_arobin.tpl", "bmp/carname/bmp_carname_arobin.tpl", "BMP_CARNAME_AROBIN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_bbull.tpl", "bmp_g/carname/bmp_carname_bbull.tpl", "bmp_f/carname/bmp_carname_bbull.tpl", "bmp_s/carname/bmp_carname_bbull.tpl", "bmp_i/carname/bmp_carname_bbull.tpl", "bmp/carname/bmp_carname_bbull.tpl", "BMP_CARNAME_BBULL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_bfalcon.tpl", "bmp_g/carname/bmp_carname_bfalcon.tpl", "bmp_f/carname/bmp_carname_bfalcon.tpl", "bmp_s/carname/bmp_carname_bfalcon.tpl", "bmp_i/carname/bmp_carname_bfalcon.tpl", "bmp/carname/bmp_carname_bfalcon.tpl", "BMP_CARNAME_BFALCON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_bfang.tpl", "bmp_g/carname/bmp_carname_bfang.tpl", "bmp_f/carname/bmp_carname_bfang.tpl", "bmp_s/carname/bmp_carname_bfang.tpl", "bmp_i/carname/bmp_carname_bfang.tpl", "bmp/carname/bmp_carname_bfang.tpl", "BMP_CARNAME_BFANG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_cbear.tpl", "bmp_g/carname/bmp_carname_cbear.tpl", "bmp_f/carname/bmp_carname_cbear.tpl", "bmp_s/carname/bmp_carname_cbear.tpl", "bmp_i/carname/bmp_carname_cbear.tpl", "bmp/carname/bmp_carname_cbear.tpl", "BMP_CARNAME_CBEAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_danc.tpl", "bmp_g/carname/bmp_carname_danc.tpl", "bmp_f/carname/bmp_carname_danc.tpl", "bmp_s/carname/bmp_carname_danc.tpl", "bmp_i/carname/bmp_carname_danc.tpl", "bmp/carname/bmp_carname_danc.tpl", "BMP_CARNAME_DANC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_darks.tpl", "bmp_g/carname/bmp_carname_darks.tpl", "bmp_f/carname/bmp_carname_darks.tpl", "bmp_s/carname/bmp_carname_darks.tpl", "bmp_i/carname/bmp_carname_darks.tpl", "bmp/carname/bmp_carname_darks.tpl", "BMP_CARNAME_DARKS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_dclaw.tpl", "bmp_g/carname/bmp_carname_dclaw.tpl", "bmp_f/carname/bmp_carname_dclaw.tpl", "bmp_s/carname/bmp_carname_dclaw.tpl", "bmp_i/carname/bmp_carname_dclaw.tpl", "bmp/carname/bmp_carname_dclaw.tpl", "BMP_CARNAME_DCLAW"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_fats.tpl", "bmp_g/carname/bmp_carname_fats.tpl", "bmp_f/carname/bmp_carname_fats.tpl", "bmp_s/carname/bmp_carname_fats.tpl", "bmp_i/carname/bmp_carname_fats.tpl", "bmp/carname/bmp_carname_fats.tpl", "BMP_CARNAME_FATS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_fsting.tpl", "bmp_g/carname/bmp_carname_fsting.tpl", "bmp_f/carname/bmp_carname_fsting.tpl", "bmp_s/carname/bmp_carname_fsting.tpl", "bmp_i/carname/bmp_carname_fsting.tpl", "bmp/carname/bmp_carname_fsting.tpl", "BMP_CARNAME_FSTING"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_gfox.tpl", "bmp_g/carname/bmp_carname_gfox.tpl", "bmp_f/carname/bmp_carname_gfox.tpl", "bmp_s/carname/bmp_carname_gfox.tpl", "bmp_i/carname/bmp_carname_gfox.tpl", "bmp/carname/bmp_carname_gfox.tpl", "BMP_CARNAME_GFOX"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_gpan.tpl", "bmp_g/carname/bmp_carname_gpan.tpl", "bmp_f/carname/bmp_carname_gpan.tpl", "bmp_s/carname/bmp_carname_gpan.tpl", "bmp_i/carname/bmp_carname_gpan.tpl", "bmp/carname/bmp_carname_gpan.tpl", "BMP_CARNAME_GPAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_gstar.tpl", "bmp_g/carname/bmp_carname_gstar.tpl", "bmp_f/carname/bmp_carname_gstar.tpl", "bmp_s/carname/bmp_carname_gstar.tpl", "bmp_i/carname/bmp_carname_gstar.tpl", "bmp/carname/bmp_carname_gstar.tpl", "BMP_CARNAME_GSTAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_gtaxi.tpl", "bmp_g/carname/bmp_carname_gtaxi.tpl", "bmp_f/carname/bmp_carname_gtaxi.tpl", "bmp_s/carname/bmp_carname_gtaxi.tpl", "bmp_i/carname/bmp_carname_gtaxi.tpl", "bmp/carname/bmp_carname_gtaxi.tpl", "BMP_CARNAME_GTAXI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_hhawk.tpl", "bmp_g/carname/bmp_carname_hhawk.tpl", "bmp_f/carname/bmp_carname_hhawk.tpl", "bmp_s/carname/bmp_carname_hhawk.tpl", "bmp_i/carname/bmp_carname_hhawk.tpl", "bmp/carname/bmp_carname_hhawk.tpl", "BMP_CARNAME_HHAWK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_hspeed.tpl", "bmp_g/carname/bmp_carname_hspeed.tpl", "bmp_f/carname/bmp_carname_hspeed.tpl", "bmp_s/carname/bmp_carname_hspeed.tpl", "bmp_i/carname/bmp_carname_hspeed.tpl", "bmp/carname/bmp_carname_hspeed.tpl", "BMP_CARNAME_HSPEED"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_itiger.tpl", "bmp_g/carname/bmp_carname_itiger.tpl", "bmp_f/carname/bmp_carname_itiger.tpl", "bmp_s/carname/bmp_carname_itiger.tpl", "bmp_i/carname/bmp_carname_itiger.tpl", "bmp/carname/bmp_carname_itiger.tpl", "BMP_CARNAME_ITIGER"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_kmete.tpl", "bmp_g/carname/bmp_carname_kmete.tpl", "bmp_f/carname/bmp_carname_kmete.tpl", "bmp_s/carname/bmp_carname_kmete.tpl", "bmp_i/carname/bmp_carname_kmete.tpl", "bmp/carname/bmp_carname_kmete.tpl", "BMP_CARNAME_KMETE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_lwy.tpl", "bmp_g/carname/bmp_carname_lwy.tpl", "bmp_f/carname/bmp_carname_lwy.tpl", "bmp_s/carname/bmp_carname_lwy.tpl", "bmp_i/carname/bmp_carname_lwy.tpl", "bmp/carname/bmp_carname_lwy.tpl", "BMP_CARNAME_LWY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_mgull.tpl", "bmp_g/carname/bmp_carname_mgull.tpl", "bmp_f/carname/bmp_carname_mgull.tpl", "bmp_s/carname/bmp_carname_mgull.tpl", "bmp_i/carname/bmp_carname_mgull.tpl", "bmp/carname/bmp_carname_mgull.tpl", "BMP_CARNAME_MGULL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_mhurr.tpl", "bmp_g/carname/bmp_carname_mhurr.tpl", "bmp_f/carname/bmp_carname_mhurr.tpl", "bmp_s/carname/bmp_carname_mhurr.tpl", "bmp_i/carname/bmp_carname_mhurr.tpl", "bmp/carname/bmp_carname_mhurr.tpl", "BMP_CARNAME_MHURR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_mty.tpl", "bmp_g/carname/bmp_carname_mty.tpl", "bmp_f/carname/bmp_carname_mty.tpl", "bmp_s/carname/bmp_carname_mty.tpl", "bmp_i/carname/bmp_carname_mty.tpl", "bmp/carname/bmp_carname_mty.tpl", "BMP_CARNAME_MTY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_mwolf.tpl", "bmp_g/carname/bmp_carname_mwolf.tpl", "bmp_f/carname/bmp_carname_mwolf.tpl", "bmp_s/carname/bmp_carname_mwolf.tpl", "bmp_i/carname/bmp_carname_mwolf.tpl", "bmp/carname/bmp_carname_mwolf.tpl", "BMP_CARNAME_MWOLF"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_nthun.tpl", "bmp_g/carname/bmp_carname_nthun.tpl", "bmp_f/carname/bmp_carname_nthun.tpl", "bmp_s/carname/bmp_carname_nthun.tpl", "bmp_i/carname/bmp_carname_nthun.tpl", "bmp/carname/bmp_carname_nthun.tpl", "BMP_CARNAME_NTHUN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_pinks.tpl", "bmp_g/carname/bmp_carname_pinks.tpl", "bmp_f/carname/bmp_carname_pinks.tpl", "bmp_s/carname/bmp_carname_pinks.tpl", "bmp_i/carname/bmp_carname_pinks.tpl", "bmp/carname/bmp_carname_pinks.tpl", "BMP_CARNAME_PINKS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_prabbit.tpl", "bmp_g/carname/bmp_carname_prabbit.tpl", "bmp_f/carname/bmp_carname_prabbit.tpl", "bmp_s/carname/bmp_carname_prabbit.tpl", "bmp_i/carname/bmp_carname_prabbit.tpl", "bmp/carname/bmp_carname_prabbit.tpl", "BMP_CARNAME_PRABBIT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_qmete.tpl", "bmp_g/carname/bmp_carname_qmete.tpl", "bmp_f/carname/bmp_carname_qmete.tpl", "bmp_s/carname/bmp_carname_qmete.tpl", "bmp_i/carname/bmp_carname_qmete.tpl", "bmp/carname/bmp_carname_qmete.tpl", "BMP_CARNAME_QMETE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_rainp.tpl", "bmp_g/carname/bmp_carname_rainp.tpl", "bmp_f/carname/bmp_carname_rainp.tpl", "bmp_s/carname/bmp_carname_rainp.tpl", "bmp_i/carname/bmp_carname_rainp.tpl", "bmp/carname/bmp_carname_rainp.tpl", "BMP_CARNAME_RAINP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_rgaze.tpl", "bmp_g/carname/bmp_carname_rgaze.tpl", "bmp_f/carname/bmp_carname_rgaze.tpl", "bmp_s/carname/bmp_carname_rgaze.tpl", "bmp_i/carname/bmp_carname_rgaze.tpl", "bmp/carname/bmp_carname_rgaze.tpl", "BMP_CARNAME_RGAZE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_rrock.tpl", "bmp_g/carname/bmp_carname_rrock.tpl", "bmp_f/carname/bmp_carname_rrock.tpl", "bmp_s/carname/bmp_carname_rrock.tpl", "bmp_i/carname/bmp_carname_rrock.tpl", "bmp/carname/bmp_carname_rrock.tpl", "BMP_CARNAME_RROCK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_sang.tpl", "bmp_g/carname/bmp_carname_sang.tpl", "bmp_f/carname/bmp_carname_sang.tpl", "bmp_s/carname/bmp_carname_sang.tpl", "bmp_i/carname/bmp_carname_sang.tpl", "bmp/carname/bmp_carname_sang.tpl", "BMP_CARNAME_SANG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_scarp.tpl", "bmp_g/carname/bmp_carname_scarp.tpl", "bmp_f/carname/bmp_carname_scarp.tpl", "bmp_s/carname/bmp_carname_scarp.tpl", "bmp_i/carname/bmp_carname_scarp.tpl", "bmp/carname/bmp_carname_scarp.tpl", "BMP_CARNAME_SCARP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_smoon.tpl", "bmp_g/carname/bmp_carname_smoon.tpl", "bmp_f/carname/bmp_carname_smoon.tpl", "bmp_s/carname/bmp_carname_smoon.tpl", "bmp_i/carname/bmp_carname_smoon.tpl", "bmp/carname/bmp_carname_smoon.tpl", "BMP_CARNAME_SMOON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_sphan.tpl", "bmp_g/carname/bmp_carname_sphan.tpl", "bmp_f/carname/bmp_carname_sphan.tpl", "bmp_s/carname/bmp_carname_sphan.tpl", "bmp_i/carname/bmp_carname_sphan.tpl", "bmp/carname/bmp_carname_sphan.tpl", "BMP_CARNAME_SPHAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_spira.tpl", "bmp_g/carname/bmp_carname_spira.tpl", "bmp_f/carname/bmp_carname_spira.tpl", "bmp_s/carname/bmp_carname_spira.tpl", "bmp_i/carname/bmp_carname_spira.tpl", "bmp/carname/bmp_carname_spira.tpl", "BMP_CARNAME_SPIRA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_srat.tpl", "bmp_g/carname/bmp_carname_srat.tpl", "bmp_f/carname/bmp_carname_srat.tpl", "bmp_s/carname/bmp_carname_srat.tpl", "bmp_i/carname/bmp_carname_srat.tpl", "bmp/carname/bmp_carname_srat.tpl", "BMP_CARNAME_SRAT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_tnori.tpl", "bmp_g/carname/bmp_carname_tnori.tpl", "bmp_f/carname/bmp_carname_tnori.tpl", "bmp_s/carname/bmp_carname_tnori.tpl", "bmp_i/carname/bmp_carname_tnori.tpl", "bmp/carname/bmp_carname_tnori.tpl", "BMP_CARNAME_TNORI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_wboar.tpl", "bmp_g/carname/bmp_carname_wboar.tpl", "bmp_f/carname/bmp_carname_wboar.tpl", "bmp_s/carname/bmp_carname_wboar.tpl", "bmp_i/carname/bmp_carname_wboar.tpl", "bmp/carname/bmp_carname_wboar.tpl", "BMP_CARNAME_WBOAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_wcat.tpl", "bmp_g/carname/bmp_carname_wcat.tpl", "bmp_f/carname/bmp_carname_wcat.tpl", "bmp_s/carname/bmp_carname_wcat.tpl", "bmp_i/carname/bmp_carname_wcat.tpl", "bmp/carname/bmp_carname_wcat.tpl", "BMP_CARNAME_WCAT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_wgoose.tpl", "bmp_g/carname/bmp_carname_wgoose.tpl", "bmp_f/carname/bmp_carname_wgoose.tpl", "bmp_s/carname/bmp_carname_wgoose.tpl", "bmp_i/carname/bmp_carname_wgoose.tpl", "bmp/carname/bmp_carname_wgoose.tpl", "BMP_CARNAME_WGOOSE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/carname/bmp_carname_wwasp.tpl", "bmp_g/carname/bmp_carname_wwasp.tpl", "bmp_f/carname/bmp_carname_wwasp.tpl", "bmp_s/carname/bmp_carname_wwasp.tpl", "bmp_i/carname/bmp_carname_wwasp.tpl", "bmp/carname/bmp_carname_wwasp.tpl", "BMP_CARNAME_WWASP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_arrow.tpl.lz", "bmp_g/bmp_cha_arrow.tpl.lz", "bmp_f/bmp_cha_arrow.tpl.lz", "bmp_s/bmp_cha_arrow.tpl.lz", "bmp_i/bmp_cha_arrow.tpl.lz", "bmp/bmp_cha_arrow.tpl.lz", "BMP_CHA_ARROW"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_baba.tpl.lz", "bmp_g/bmp_cha_baba.tpl.lz", "bmp_f/bmp_cha_baba.tpl.lz", "bmp_s/bmp_cha_baba.tpl.lz", "bmp_i/bmp_cha_baba.tpl.lz", "bmp/bmp_cha_baba.tpl.lz", "BMP_CHA_BABA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_beastman.tpl.lz", "bmp_g/bmp_cha_beastman.tpl.lz", "bmp_f/bmp_cha_beastman.tpl.lz", "bmp_s/bmp_cha_beastman.tpl.lz", "bmp_i/bmp_cha_beastman.tpl.lz", "bmp/bmp_cha_beastman.tpl.lz", "BMP_CHA_BEASTMAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_billy.tpl.lz", "bmp_g/bmp_cha_billy.tpl.lz", "bmp_f/bmp_cha_billy.tpl.lz", "bmp_s/bmp_cha_billy.tpl.lz", "bmp_i/bmp_cha_billy.tpl.lz", "bmp/bmp_cha_billy.tpl.lz", "BMP_CHA_BILLY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_blood.tpl.lz", "bmp_g/bmp_cha_blood.tpl.lz", "bmp_f/bmp_cha_blood.tpl.lz", "bmp_s/bmp_cha_blood.tpl.lz", "bmp_i/bmp_cha_blood.tpl.lz", "bmp/bmp_cha_blood.tpl.lz", "BMP_CHA_BLOOD"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_boss.tpl.lz", "bmp_g/bmp_cha_boss.tpl.lz", "bmp_f/bmp_cha_boss.tpl.lz", "bmp_s/bmp_cha_boss.tpl.lz", "bmp_i/bmp_cha_boss.tpl.lz", "bmp/bmp_cha_boss.tpl.lz", "BMP_CHA_BOSS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_clash.tpl.lz", "bmp_g/bmp_cha_clash.tpl.lz", "bmp_f/bmp_cha_clash.tpl.lz", "bmp_s/bmp_cha_clash.tpl.lz", "bmp_i/bmp_cha_clash.tpl.lz", "bmp/bmp_cha_clash.tpl.lz", "BMP_CHA_CLASH"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_dai.tpl.lz", "bmp_g/bmp_cha_dai.tpl.lz", "bmp_f/bmp_cha_dai.tpl.lz", "bmp_s/bmp_cha_dai.tpl.lz", "bmp_i/bmp_cha_dai.tpl.lz", "bmp/bmp_cha_dai.tpl.lz", "BMP_CHA_DAI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_daigoroh.tpl.lz", "bmp_g/bmp_cha_daigoroh.tpl.lz", "bmp_f/bmp_cha_daigoroh.tpl.lz", "bmp_s/bmp_cha_daigoroh.tpl.lz", "bmp_i/bmp_cha_daigoroh.tpl.lz", "bmp/bmp_cha_daigoroh.tpl.lz", "BMP_CHA_DAIGOROH"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_digiboy.tpl.lz", "bmp_g/bmp_cha_digiboy.tpl.lz", "bmp_f/bmp_cha_digiboy.tpl.lz", "bmp_s/bmp_cha_digiboy.tpl.lz", "bmp_i/bmp_cha_digiboy.tpl.lz", "bmp/bmp_cha_digiboy.tpl.lz", "BMP_CHA_DIGIBOY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_don.tpl.lz", "bmp_g/bmp_cha_don.tpl.lz", "bmp_f/bmp_cha_don.tpl.lz", "bmp_s/bmp_cha_don.tpl.lz", "bmp_i/bmp_cha_don.tpl.lz", "bmp/bmp_cha_don.tpl.lz", "BMP_CHA_DON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_draq.tpl.lz", "bmp_g/bmp_cha_draq.tpl.lz", "bmp_f/bmp_cha_draq.tpl.lz", "bmp_s/bmp_cha_draq.tpl.lz", "bmp_i/bmp_cha_draq.tpl.lz", "bmp/bmp_cha_draq.tpl.lz", "BMP_CHA_DRAQ"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_ead.tpl.lz", "bmp_g/bmp_cha_ead.tpl.lz", "bmp_f/bmp_cha_ead.tpl.lz", "bmp_s/bmp_cha_ead.tpl.lz", "bmp_i/bmp_cha_ead.tpl.lz", "bmp/bmp_cha_ead.tpl.lz", "BMP_CHA_EAD"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_falcon.tpl.lz", "bmp_g/bmp_cha_falcon.tpl.lz", "bmp_f/bmp_cha_falcon.tpl.lz", "bmp_s/bmp_cha_falcon.tpl.lz", "bmp_i/bmp_cha_falcon.tpl.lz", "bmp/bmp_cha_falcon.tpl.lz", "BMP_CHA_FALCON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_gazelle.tpl.lz", "bmp_g/bmp_cha_gazelle.tpl.lz", "bmp_f/bmp_cha_gazelle.tpl.lz", "bmp_s/bmp_cha_gazelle.tpl.lz", "bmp_i/bmp_cha_gazelle.tpl.lz", "bmp/bmp_cha_gazelle.tpl.lz", "BMP_CHA_GAZELLE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_gen.tpl.lz", "bmp_g/bmp_cha_gen.tpl.lz", "bmp_f/bmp_cha_gen.tpl.lz", "bmp_s/bmp_cha_gen.tpl.lz", "bmp_i/bmp_cha_gen.tpl.lz", "bmp/bmp_cha_gen.tpl.lz", "BMP_CHA_GEN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_goma.tpl.lz", "bmp_g/bmp_cha_goma.tpl.lz", "bmp_f/bmp_cha_goma.tpl.lz", "bmp_s/bmp_cha_goma.tpl.lz", "bmp_i/bmp_cha_goma.tpl.lz", "bmp/bmp_cha_goma.tpl.lz", "BMP_CHA_GOMA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_gordon.tpl.lz", "bmp_g/bmp_cha_gordon.tpl.lz", "bmp_f/bmp_cha_gordon.tpl.lz", "bmp_s/bmp_cha_gordon.tpl.lz", "bmp_i/bmp_cha_gordon.tpl.lz", "bmp/bmp_cha_gordon.tpl.lz", "BMP_CHA_GORDON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_goroh.tpl.lz", "bmp_g/bmp_cha_goroh.tpl.lz", "bmp_f/bmp_cha_goroh.tpl.lz", "bmp_s/bmp_cha_goroh.tpl.lz", "bmp_i/bmp_cha_goroh.tpl.lz", "bmp/bmp_cha_goroh.tpl.lz", "BMP_CHA_GOROH"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_guster.tpl.lz", "bmp_g/bmp_cha_guster.tpl.lz", "bmp_f/bmp_cha_guster.tpl.lz", "bmp_s/bmp_cha_guster.tpl.lz", "bmp_i/bmp_cha_guster.tpl.lz", "bmp/bmp_cha_guster.tpl.lz", "BMP_CHA_GUSTER"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_jack.tpl.lz", "bmp_g/bmp_cha_jack.tpl.lz", "bmp_f/bmp_cha_jack.tpl.lz", "bmp_s/bmp_cha_jack.tpl.lz", "bmp_i/bmp_cha_jack.tpl.lz", "bmp/bmp_cha_jack.tpl.lz", "BMP_CHA_JACK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_james.tpl.lz", "bmp_g/bmp_cha_james.tpl.lz", "bmp_f/bmp_cha_james.tpl.lz", "bmp_s/bmp_cha_james.tpl.lz", "bmp_i/bmp_cha_james.tpl.lz", "bmp/bmp_cha_james.tpl.lz", "BMP_CHA_JAMES"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_jody.tpl.lz", "bmp_g/bmp_cha_jody.tpl.lz", "bmp_f/bmp_cha_jody.tpl.lz", "bmp_s/bmp_cha_jody.tpl.lz", "bmp_i/bmp_cha_jody.tpl.lz", "bmp/bmp_cha_jody.tpl.lz", "BMP_CHA_JODY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_kate.tpl.lz", "bmp_g/bmp_cha_kate.tpl.lz", "bmp_f/bmp_cha_kate.tpl.lz", "bmp_s/bmp_cha_kate.tpl.lz", "bmp_i/bmp_cha_kate.tpl.lz", "bmp/bmp_cha_kate.tpl.lz", "BMP_CHA_KATE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_leon.tpl.lz", "bmp_g/bmp_cha_leon.tpl.lz", "bmp_f/bmp_cha_leon.tpl.lz", "bmp_s/bmp_cha_leon.tpl.lz", "bmp_i/bmp_cha_leon.tpl.lz", "bmp/bmp_cha_leon.tpl.lz", "BMP_CHA_LEON"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_lily.tpl.lz", "bmp_g/bmp_cha_lily.tpl.lz", "bmp_f/bmp_cha_lily.tpl.lz", "bmp_s/bmp_cha_lily.tpl.lz", "bmp_i/bmp_cha_lily.tpl.lz", "bmp/bmp_cha_lily.tpl.lz", "BMP_CHA_LILY"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_michael.tpl.lz", "bmp_g/bmp_cha_michael.tpl.lz", "bmp_f/bmp_cha_michael.tpl.lz", "bmp_s/bmp_cha_michael.tpl.lz", "bmp_i/bmp_cha_michael.tpl.lz", "bmp/bmp_cha_michael.tpl.lz", "BMP_CHA_MICHAEL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_mrs.tpl.lz", "bmp_g/bmp_cha_mrs.tpl.lz", "bmp_f/bmp_cha_mrs.tpl.lz", "bmp_s/bmp_cha_mrs.tpl.lz", "bmp_i/bmp_cha_mrs.tpl.lz", "bmp/bmp_cha_mrs.tpl.lz", "BMP_CHA_MRS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_neelsen.tpl.lz", "bmp_g/bmp_cha_neelsen.tpl.lz", "bmp_f/bmp_cha_neelsen.tpl.lz", "bmp_s/bmp_cha_neelsen.tpl.lz", "bmp_i/bmp_cha_neelsen.tpl.lz", "bmp/bmp_cha_neelsen.tpl.lz", "BMP_CHA_NEELSEN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_octman.tpl.lz", "bmp_g/bmp_cha_octman.tpl.lz", "bmp_f/bmp_cha_octman.tpl.lz", "bmp_s/bmp_cha_octman.tpl.lz", "bmp_i/bmp_cha_octman.tpl.lz", "bmp/bmp_cha_octman.tpl.lz", "BMP_CHA_OCTMAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_pico.tpl.lz", "bmp_g/bmp_cha_pico.tpl.lz", "bmp_f/bmp_cha_pico.tpl.lz", "bmp_s/bmp_cha_pico.tpl.lz", "bmp_i/bmp_cha_pico.tpl.lz", "bmp/bmp_cha_pico.tpl.lz", "BMP_CHA_PICO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_pj.tpl.lz", "bmp_g/bmp_cha_pj.tpl.lz", "bmp_f/bmp_cha_pj.tpl.lz", "bmp_s/bmp_cha_pj.tpl.lz", "bmp_i/bmp_cha_pj.tpl.lz", "bmp/bmp_cha_pj.tpl.lz", "BMP_CHA_PJ"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_prisia.tpl.lz", "bmp_g/bmp_cha_prisia.tpl.lz", "bmp_f/bmp_cha_prisia.tpl.lz", "bmp_s/bmp_cha_prisia.tpl.lz", "bmp_i/bmp_cha_prisia.tpl.lz", "bmp/bmp_cha_prisia.tpl.lz", "BMP_CHA_PRISIA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_qqq.tpl.lz", "bmp_g/bmp_cha_qqq.tpl.lz", "bmp_f/bmp_cha_qqq.tpl.lz", "bmp_s/bmp_cha_qqq.tpl.lz", "bmp_i/bmp_cha_qqq.tpl.lz", "bmp/bmp_cha_qqq.tpl.lz", "BMP_CHA_QQQ"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_rex.tpl.lz", "bmp_g/bmp_cha_rex.tpl.lz", "bmp_f/bmp_cha_rex.tpl.lz", "bmp_s/bmp_cha_rex.tpl.lz", "bmp_i/bmp_cha_rex.tpl.lz", "bmp/bmp_cha_rex.tpl.lz", "BMP_CHA_REX"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_roger.tpl.lz", "bmp_g/bmp_cha_roger.tpl.lz", "bmp_f/bmp_cha_roger.tpl.lz", "bmp_s/bmp_cha_roger.tpl.lz", "bmp_i/bmp_cha_roger.tpl.lz", "bmp/bmp_cha_roger.tpl.lz", "BMP_CHA_ROGER"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_san.tpl.lz", "bmp_g/bmp_cha_san.tpl.lz", "bmp_f/bmp_cha_san.tpl.lz", "bmp_s/bmp_cha_san.tpl.lz", "bmp_i/bmp_cha_san.tpl.lz", "bmp/bmp_cha_san.tpl.lz", "BMP_CHA_SAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_shadow.tpl.lz", "bmp_g/bmp_cha_shadow.tpl.lz", "bmp_f/bmp_cha_shadow.tpl.lz", "bmp_s/bmp_cha_shadow.tpl.lz", "bmp_i/bmp_cha_shadow.tpl.lz", "bmp/bmp_cha_shadow.tpl.lz", "BMP_CHA_SHADOW"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_sherlock.tpl.lz", "bmp_g/bmp_cha_sherlock.tpl.lz", "bmp_f/bmp_cha_sherlock.tpl.lz", "bmp_s/bmp_cha_sherlock.tpl.lz", "bmp_i/bmp_cha_sherlock.tpl.lz", "bmp/bmp_cha_sherlock.tpl.lz", "BMP_CHA_SHERLOCK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_shio.tpl.lz", "bmp_g/bmp_cha_shio.tpl.lz", "bmp_f/bmp_cha_shio.tpl.lz", "bmp_s/bmp_cha_shio.tpl.lz", "bmp_i/bmp_cha_shio.tpl.lz", "bmp/bmp_cha_shio.tpl.lz", "BMP_CHA_SHIO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_spade.tpl.lz", "bmp_g/bmp_cha_spade.tpl.lz", "bmp_f/bmp_cha_spade.tpl.lz", "bmp_s/bmp_cha_spade.tpl.lz", "bmp_i/bmp_cha_spade.tpl.lz", "bmp/bmp_cha_spade.tpl.lz", "BMP_CHA_SPADE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_stewart.tpl.lz", "bmp_g/bmp_cha_stewart.tpl.lz", "bmp_f/bmp_cha_stewart.tpl.lz", "bmp_s/bmp_cha_stewart.tpl.lz", "bmp_i/bmp_cha_stewart.tpl.lz", "bmp/bmp_cha_stewart.tpl.lz", "BMP_CHA_STEWART"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_tanaka.tpl.lz", "bmp_g/bmp_cha_tanaka.tpl.lz", "bmp_f/bmp_cha_tanaka.tpl.lz", "bmp_s/bmp_cha_tanaka.tpl.lz", "bmp_i/bmp_cha_tanaka.tpl.lz", "bmp/bmp_cha_tanaka.tpl.lz", "BMP_CHA_TANAKA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cha_zoda.tpl.lz", "bmp_g/bmp_cha_zoda.tpl.lz", "bmp_f/bmp_cha_zoda.tpl.lz", "bmp_s/bmp_cha_zoda.tpl.lz", "bmp_i/bmp_cha_zoda.tpl.lz", "bmp/bmp_cha_zoda.tpl.lz", "BMP_CHA_ZODA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_compo.tpl.lz", "bmp_g/bmp_compo.tpl.lz", "bmp_f/bmp_compo.tpl.lz", "bmp_s/bmp_compo.tpl.lz", "bmp_i/bmp_compo.tpl.lz", "bmp/bmp_compo.tpl.lz", "BMP_COMPO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_conf.tpl.lz", "bmp_g/bmp_conf.tpl.lz", "bmp_f/bmp_conf.tpl.lz", "bmp_s/bmp_conf.tpl.lz", "bmp_i/bmp_conf.tpl.lz", "bmp/bmp_conf.tpl.lz", "BMP_CONF"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_cus.tpl.lz", "bmp_g/bmp_cus.tpl.lz", "bmp_f/bmp_cus.tpl.lz", "bmp_s/bmp_cus.tpl.lz", "bmp_i/bmp_cus.tpl.lz", "bmp/bmp_cus.tpl.lz", "BMP_CUS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_emb.tpl.lz", "bmp_g/bmp_emb.tpl.lz", "bmp_f/bmp_emb.tpl.lz", "bmp_s/bmp_emb.tpl.lz", "bmp_i/bmp_emb.tpl.lz", "bmp/bmp_emb.tpl.lz", "BMP_EMB"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_end.tpl.lz", "bmp_g/bmp_end.tpl.lz", "bmp_f/bmp_end.tpl.lz", "bmp_s/bmp_end.tpl.lz", "bmp_i/bmp_end.tpl.lz", "bmp/bmp_end.tpl.lz", "BMP_END"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_face.tpl.lz", "bmp_g/bmp_face.tpl.lz", "bmp_f/bmp_face.tpl.lz", "bmp_s/bmp_face.tpl.lz", "bmp_i/bmp_face.tpl.lz", "bmp/bmp_face.tpl.lz", "BMP_FACE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_gar.tpl.lz", "bmp_g/bmp_gar.tpl.lz", "bmp_f/bmp_gar.tpl.lz", "bmp_s/bmp_gar.tpl.lz", "bmp_i/bmp_gar.tpl.lz", "bmp/bmp_gar.tpl.lz", "BMP_GAR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_gov.tpl.lz", "bmp_g/bmp_gov.tpl.lz", "bmp_f/bmp_gov.tpl.lz", "bmp_s/bmp_gov.tpl.lz", "bmp_i/bmp_gov.tpl.lz", "bmp/bmp_gov.tpl.lz", "BMP_GOV"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_gra.tpl.lz", "bmp_g/bmp_gra.tpl.lz", "bmp_f/bmp_gra.tpl.lz", "bmp_s/bmp_gra.tpl.lz", "bmp_i/bmp_gra.tpl.lz", "bmp/bmp_gra.tpl.lz", "BMP_GRA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_int.tpl.lz", "bmp_g/bmp_int.tpl.lz", "bmp_f/bmp_int.tpl.lz", "bmp_s/bmp_int.tpl.lz", "bmp_i/bmp_int.tpl.lz", "bmp/bmp_int.tpl.lz", "BMP_INT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_item.tpl.lz", "bmp_g/bmp_item.tpl.lz", "bmp_f/bmp_item.tpl.lz", "bmp_s/bmp_item.tpl.lz", "bmp_i/bmp_item.tpl.lz", "bmp/bmp_item.tpl.lz", "BMP_ITEM"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_logo.tpl.lz", "bmp_g/bmp_logo.tpl.lz", "bmp_f/bmp_logo.tpl.lz", "bmp_s/bmp_logo.tpl.lz", "bmp_i/bmp_logo.tpl.lz", "bmp/bmp_logo.tpl.lz", "BMP_LOGO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_name.tpl.lz", "bmp_g/bmp_name.tpl.lz", "bmp_f/bmp_name.tpl.lz", "bmp_s/bmp_name.tpl.lz", "bmp_i/bmp_name.tpl.lz", "bmp/bmp_name.tpl.lz", "BMP_NAME"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_opt.tpl.lz", "bmp_g/bmp_opt.tpl.lz", "bmp_f/bmp_opt.tpl.lz", "bmp_s/bmp_opt.tpl.lz", "bmp_i/bmp_opt.tpl.lz", "bmp/bmp_opt.tpl.lz", "BMP_OPT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_pas.tpl.lz", "bmp_g/bmp_pas.tpl.lz", "bmp_f/bmp_pas.tpl.lz", "bmp_s/bmp_pas.tpl.lz", "bmp_i/bmp_pas.tpl.lz", "bmp/bmp_pas.tpl.lz", "BMP_PAS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_pil.tpl.lz", "bmp_g/bmp_pil.tpl.lz", "bmp_f/bmp_pil.tpl.lz", "bmp_s/bmp_pil.tpl.lz", "bmp_i/bmp_pil.tpl.lz", "bmp/bmp_pil.tpl.lz", "BMP_PIL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_pro.tpl.lz", "bmp_g/bmp_pro.tpl.lz", "bmp_f/bmp_pro.tpl.lz", "bmp_s/bmp_pro.tpl.lz", "bmp_i/bmp_pro.tpl.lz", "bmp/bmp_pro.tpl.lz", "BMP_PRO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_rac.tpl.lz", "bmp_g/bmp_rac.tpl.lz", "bmp_f/bmp_rac.tpl.lz", "bmp_s/bmp_rac.tpl.lz", "bmp_i/bmp_rac.tpl.lz", "bmp/bmp_rac.tpl.lz", "BMP_RAC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_rank.tpl.lz", "bmp_g/bmp_rank.tpl.lz", "bmp_f/bmp_rank.tpl.lz", "bmp_s/bmp_rank.tpl.lz", "bmp_i/bmp_rank.tpl.lz", "bmp/bmp_rank.tpl.lz", "BMP_RANK"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_rep.tpl.lz", "bmp_g/bmp_rep.tpl.lz", "bmp_f/bmp_rep.tpl.lz", "bmp_s/bmp_rep.tpl.lz", "bmp_i/bmp_rep.tpl.lz", "bmp/bmp_rep.tpl.lz", "BMP_REP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_res.tpl.lz", "bmp_g/bmp_res.tpl.lz", "bmp_f/bmp_res.tpl.lz", "bmp_s/bmp_res.tpl.lz", "bmp_i/bmp_res.tpl.lz", "bmp/bmp_res.tpl.lz", "BMP_RES"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_resac.tpl.lz", "bmp_g/bmp_resac.tpl.lz", "bmp_f/bmp_resac.tpl.lz", "bmp_s/bmp_resac.tpl.lz", "bmp_i/bmp_resac.tpl.lz", "bmp/bmp_resac.tpl.lz", "BMP_RESAC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_resgc.tpl.lz", "bmp_g/bmp_resgc.tpl.lz", "bmp_f/bmp_resgc.tpl.lz", "bmp_s/bmp_resgc.tpl.lz", "bmp_i/bmp_resgc.tpl.lz", "bmp/bmp_resgc.tpl.lz", "BMP_RESGC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_sel.tpl.lz", "bmp_g/bmp_sel.tpl.lz", "bmp_f/bmp_sel.tpl.lz", "bmp_s/bmp_sel.tpl.lz", "bmp_i/bmp_sel.tpl.lz", "bmp/bmp_sel.tpl.lz", "BMP_SEL"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_sel1p.tpl.lz", "bmp_g/bmp_sel1p.tpl.lz", "bmp_f/bmp_sel1p.tpl.lz", "bmp_s/bmp_sel1p.tpl.lz", "bmp_i/bmp_sel1p.tpl.lz", "bmp/bmp_sel1p.tpl.lz", "BMP_SEL1P"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_sel1w.tpl.lz", "bmp_g/bmp_sel1w.tpl.lz", "bmp_f/bmp_sel1w.tpl.lz", "bmp_s/bmp_sel1w.tpl.lz", "bmp_i/bmp_sel1w.tpl.lz", "bmp/bmp_sel1w.tpl.lz", "BMP_SEL1W"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_sel4p.tpl.lz", "bmp_g/bmp_sel4p.tpl.lz", "bmp_f/bmp_sel4p.tpl.lz", "bmp_s/bmp_sel4p.tpl.lz", "bmp_i/bmp_sel4p.tpl.lz", "bmp/bmp_sel4p.tpl.lz", "BMP_SEL4P"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_selac.tpl.lz", "bmp_g/bmp_selac.tpl.lz", "bmp_f/bmp_selac.tpl.lz", "bmp_s/bmp_selac.tpl.lz", "bmp_i/bmp_selac.tpl.lz", "bmp/bmp_selac.tpl.lz", "BMP_SELAC"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_selaf.tpl.lz", "bmp_g/bmp_selaf.tpl.lz", "bmp_f/bmp_selaf.tpl.lz", "bmp_s/bmp_selaf.tpl.lz", "bmp_i/bmp_selaf.tpl.lz", "bmp/bmp_selaf.tpl.lz", "BMP_SELAF"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_selfa.tpl.lz", "bmp_g/bmp_selfa.tpl.lz", "bmp_f/bmp_selfa.tpl.lz", "bmp_s/bmp_selfa.tpl.lz", "bmp_i/bmp_selfa.tpl.lz", "bmp/bmp_selfa.tpl.lz", "BMP_SELFA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_selgf.tpl.lz", "bmp_g/bmp_selgf.tpl.lz", "bmp_f/bmp_selgf.tpl.lz", "bmp_s/bmp_selgf.tpl.lz", "bmp_i/bmp_selgf.tpl.lz", "bmp/bmp_selgf.tpl.lz", "BMP_SELGF"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_selta.tpl.lz", "bmp_g/bmp_selta.tpl.lz", "bmp_f/bmp_selta.tpl.lz", "bmp_s/bmp_selta.tpl.lz", "bmp_i/bmp_selta.tpl.lz", "bmp/bmp_selta.tpl.lz", "BMP_SELTA"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_shop.tpl.lz", "bmp_g/bmp_shop.tpl.lz", "bmp_f/bmp_shop.tpl.lz", "bmp_s/bmp_shop.tpl.lz", "bmp_i/bmp_shop.tpl.lz", "bmp/bmp_shop.tpl.lz", "BMP_SHOP"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto01.tpl", "bmp_g/sstg/bmp_sstg_sto01.tpl", "bmp_f/sstg/bmp_sstg_sto01.tpl", "bmp_s/sstg/bmp_sstg_sto01.tpl", "bmp_i/sstg/bmp_sstg_sto01.tpl", "bmp/sstg/bmp_sstg_sto01.tpl", "BMP_SSTG_STO01"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto02.tpl", "bmp_g/sstg/bmp_sstg_sto02.tpl", "bmp_f/sstg/bmp_sstg_sto02.tpl", "bmp_s/sstg/bmp_sstg_sto02.tpl", "bmp_i/sstg/bmp_sstg_sto02.tpl", "bmp/sstg/bmp_sstg_sto02.tpl", "BMP_SSTG_STO02"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto03.tpl", "bmp_g/sstg/bmp_sstg_sto03.tpl", "bmp_f/sstg/bmp_sstg_sto03.tpl", "bmp_s/sstg/bmp_sstg_sto03.tpl", "bmp_i/sstg/bmp_sstg_sto03.tpl", "bmp/sstg/bmp_sstg_sto03.tpl", "BMP_SSTG_STO03"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto04.tpl", "bmp_g/sstg/bmp_sstg_sto04.tpl", "bmp_f/sstg/bmp_sstg_sto04.tpl", "bmp_s/sstg/bmp_sstg_sto04.tpl", "bmp_i/sstg/bmp_sstg_sto04.tpl", "bmp/sstg/bmp_sstg_sto04.tpl", "BMP_SSTG_STO04"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto05.tpl", "bmp_g/sstg/bmp_sstg_sto05.tpl", "bmp_f/sstg/bmp_sstg_sto05.tpl", "bmp_s/sstg/bmp_sstg_sto05.tpl", "bmp_i/sstg/bmp_sstg_sto05.tpl", "bmp/sstg/bmp_sstg_sto05.tpl", "BMP_SSTG_STO05"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto06.tpl", "bmp_g/sstg/bmp_sstg_sto06.tpl", "bmp_f/sstg/bmp_sstg_sto06.tpl", "bmp_s/sstg/bmp_sstg_sto06.tpl", "bmp_i/sstg/bmp_sstg_sto06.tpl", "bmp/sstg/bmp_sstg_sto06.tpl", "BMP_SSTG_STO06"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto07.tpl", "bmp_g/sstg/bmp_sstg_sto07.tpl", "bmp_f/sstg/bmp_sstg_sto07.tpl", "bmp_s/sstg/bmp_sstg_sto07.tpl", "bmp_i/sstg/bmp_sstg_sto07.tpl", "bmp/sstg/bmp_sstg_sto07.tpl", "BMP_SSTG_STO07"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto08.tpl", "bmp_g/sstg/bmp_sstg_sto08.tpl", "bmp_f/sstg/bmp_sstg_sto08.tpl", "bmp_s/sstg/bmp_sstg_sto08.tpl", "bmp_i/sstg/bmp_sstg_sto08.tpl", "bmp/sstg/bmp_sstg_sto08.tpl", "BMP_SSTG_STO08"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/sstg/bmp_sstg_sto09.tpl", "bmp_g/sstg/bmp_sstg_sto09.tpl", "bmp_f/sstg/bmp_sstg_sto09.tpl", "bmp_s/sstg/bmp_sstg_sto09.tpl", "bmp_i/sstg/bmp_sstg_sto09.tpl", "bmp/sstg/bmp_sstg_sto09.tpl", "BMP_SSTG_STO09"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_big.tpl", "bmp_g/stg/bmp_stg_big.tpl", "bmp_f/stg/bmp_stg_big.tpl", "bmp_s/stg/bmp_stg_big.tpl", "bmp_i/stg/bmp_stg_big.tpl", "bmp/stg/bmp_stg_big.tpl", "BMP_STG_BIG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_cas.tpl", "bmp_g/stg/bmp_stg_cas.tpl", "bmp_f/stg/bmp_stg_cas.tpl", "bmp_s/stg/bmp_stg_cas.tpl", "bmp_i/stg/bmp_stg_cas.tpl", "bmp/stg/bmp_stg_cas.tpl", "BMP_STG_CAS"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_com.tpl", "bmp_g/stg/bmp_stg_com.tpl", "bmp_f/stg/bmp_stg_com.tpl", "bmp_s/stg/bmp_stg_com.tpl", "bmp_i/stg/bmp_stg_com.tpl", "bmp/stg/bmp_stg_com.tpl", "BMP_STG_COM"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_ele.tpl", "bmp_g/stg/bmp_stg_ele.tpl", "bmp_f/stg/bmp_stg_ele.tpl", "bmp_s/stg/bmp_stg_ele.tpl", "bmp_i/stg/bmp_stg_ele.tpl", "bmp/stg/bmp_stg_ele.tpl", "BMP_STG_ELE"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_fir.tpl", "bmp_g/stg/bmp_stg_fir.tpl", "bmp_f/stg/bmp_stg_fir.tpl", "bmp_s/stg/bmp_stg_fir.tpl", "bmp_i/stg/bmp_stg_fir.tpl", "bmp/stg/bmp_stg_fir.tpl", "BMP_STG_FIR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_for.tpl", "bmp_g/stg/bmp_stg_for.tpl", "bmp_f/stg/bmp_stg_for.tpl", "bmp_s/stg/bmp_stg_for.tpl", "bmp_i/stg/bmp_stg_for.tpl", "bmp/stg/bmp_stg_for.tpl", "BMP_STG_FOR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_lig.tpl", "bmp_g/stg/bmp_stg_lig.tpl", "bmp_f/stg/bmp_stg_lig.tpl", "bmp_s/stg/bmp_stg_lig.tpl", "bmp_i/stg/bmp_stg_lig.tpl", "bmp/stg/bmp_stg_lig.tpl", "BMP_STG_LIG"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_met.tpl", "bmp_g/stg/bmp_stg_met.tpl", "bmp_f/stg/bmp_stg_met.tpl", "bmp_s/stg/bmp_stg_met.tpl", "bmp_i/stg/bmp_stg_met.tpl", "bmp/stg/bmp_stg_met.tpl", "BMP_STG_MET"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_mut.tpl", "bmp_g/stg/bmp_stg_mut.tpl", "bmp_f/stg/bmp_stg_mut.tpl", "bmp_s/stg/bmp_stg_mut.tpl", "bmp_i/stg/bmp_stg_mut.tpl", "bmp/stg/bmp_stg_mut.tpl", "BMP_STG_MUT"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_por.tpl", "bmp_g/stg/bmp_stg_por.tpl", "bmp_f/stg/bmp_stg_por.tpl", "bmp_s/stg/bmp_stg_por.tpl", "bmp_i/stg/bmp_stg_por.tpl", "bmp/stg/bmp_stg_por.tpl", "BMP_STG_POR"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_rai.tpl", "bmp_g/stg/bmp_stg_rai.tpl", "bmp_f/stg/bmp_stg_rai.tpl", "bmp_s/stg/bmp_stg_rai.tpl", "bmp_i/stg/bmp_stg_rai.tpl", "bmp/stg/bmp_stg_rai.tpl", "BMP_STG_RAI"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_san.tpl", "bmp_g/stg/bmp_stg_san.tpl", "bmp_f/stg/bmp_stg_san.tpl", "bmp_s/stg/bmp_stg_san.tpl", "bmp_i/stg/bmp_stg_san.tpl", "bmp/stg/bmp_stg_san.tpl", "BMP_STG_SAN"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/stg/bmp_stg_tow.tpl", "bmp_g/stg/bmp_stg_tow.tpl", "bmp_f/stg/bmp_stg_tow.tpl", "bmp_s/stg/bmp_stg_tow.tpl", "bmp_i/stg/bmp_stg_tow.tpl", "bmp/stg/bmp_stg_tow.tpl", "BMP_STG_TOW"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_sto.tpl.lz", "bmp_g/bmp_sto.tpl.lz", "bmp_f/bmp_sto.tpl.lz", "bmp_s/bmp_sto.tpl.lz", "bmp_i/bmp_sto.tpl.lz", "bmp/bmp_sto.tpl.lz", "BMP_STO"},
    0,
    0x00U
},
{
    0x00000000U,
    {"bmp_e/bmp_view.tpl.lz", "bmp_g/bmp_view.tpl.lz", "bmp_f/bmp_view.tpl.lz", "bmp_s/bmp_view.tpl.lz", "bmp_i/bmp_view.tpl.lz", "bmp/bmp_view.tpl.lz", "BMP_VIEW"},
    0,
    0x00U
}
};

const char *lbl_1_data_11BA8[] __attribute__((aligned(8))) = {
    "bmp_com_cursor",
    "bmp_com_icon_memca",
    "bmp_com_window",
    "bmp_asc_sel12x16",
    "bmp_asc_sel24x24",
    "bmp_com_gradation_chip",
    "bmp_com_mask",
    "bmp_asc_14x16",
    "bmp_asc_18x18",
    "bmp_com_icon_memca_arrow",
    "bmp_com_icon_memca_arrow2",
    "bmp_com_read_waku",
    "bmp_com_waku",
    "bmp_sprtest_arrow",
    "bmp_asc12x12",
    "bmp_asc_ball8x16_02",
    "bmp_com_read_bar",
    "bmp_com_read_car",
    "bmp_white_mask8x8"
};

const char *lbl_1_data_11C3C[] __attribute__((aligned(4))) = {
    "bmp_adv_chosaku",
    "bmp_adv_logo_gc_s",
    "bmp_adv_start",
    "bmp_adv_logo_gc_w_s"
};

const char *lbl_1_data_11DA8[] __attribute__((aligned(8))) = {
    "bmp_advac_credit",
    "bmp_advac_credit_num",
    "bmp_advac_logo_ac",
    "bmp_advac_logo_ac_s",
    "bmp_advac_start",
    "bmp_advac_start_num",
    "bmp_advac_taisen",
    "bmp_advac_taisen_num2",
    "bmp_advac_taisen_num2_w",
    "bmp_advac_taisen_num3",
    "bmp_advac_taisen_num3_w",
    "bmp_advac_taisen_num4",
    "bmp_advac_taisen_num4_w",
    "bmp_advac_taisen_w",
    "bmp_advac_logo_ac_w",
    "bmp_advac_logo_ac_w_s"
};

const char *lbl_1_data_11E24[] __attribute__((aligned(4))) = {
    "bmp_advgc_logo_gc",
    "bmp_advgc_hardware",
    "bmp_advgc_logo_gc_w"
};

const char *lbl_1_data_11E44[] __attribute__((aligned(4))) = {
    "bmp_cardt_arobin"
};

const char *lbl_1_data_11E58[] __attribute__((aligned(8))) = {
    "bmp_cardt_bbull"
};

const char *lbl_1_data_11E70[] __attribute__((aligned(8))) = {
    "bmp_cardt_bfalcon"
};

const char *lbl_1_data_11E84[] __attribute__((aligned(4))) = {
    "bmp_cardt_bfang"
};

const char *lbl_1_data_11E98[] __attribute__((aligned(8))) = {
    "bmp_cardt_cbear"
};

const char *lbl_1_data_11EB0[] __attribute__((aligned(8))) = {
    "bmp_cardt_custom"
};

const char *lbl_1_data_11EC4[] __attribute__((aligned(4))) = {
    "bmp_cardt_danc"
};

const char *lbl_1_data_11ED8[] __attribute__((aligned(8))) = {
    "bmp_cardt_darks"
};

const char *lbl_1_data_11EEC[] __attribute__((aligned(4))) = {
    "bmp_cardt_dclaw"
};

const char *lbl_1_data_11F00[] __attribute__((aligned(8))) = {
    "bmp_cardt_fats"
};

const char *lbl_1_data_11F18[] __attribute__((aligned(8))) = {
    "bmp_cardt_fsting"
};

const char *lbl_1_data_11F2C[] __attribute__((aligned(4))) = {
    "bmp_cardt_gfox"
};

const char *lbl_1_data_11F40[] __attribute__((aligned(8))) = {
    "bmp_cardt_gpan"
};

const char *lbl_1_data_11F54[] __attribute__((aligned(4))) = {
    "bmp_cardt_gstar"
};

const char *lbl_1_data_11F68[] __attribute__((aligned(8))) = {
    "bmp_cardt_gtaxi"
};

const char *lbl_1_data_11F7C[] __attribute__((aligned(4))) = {
    "bmp_cardt_hhawk"
};

const char *lbl_1_data_11F94[] __attribute__((aligned(4))) = {
    "bmp_cardt_hspeed"
};

const char *lbl_1_data_11FAC[] __attribute__((aligned(4))) = {
    "bmp_cardt_itiger"
};

const char *lbl_1_data_11FC0[] __attribute__((aligned(8))) = {
    "bmp_cardt_kmete"
};

const char *lbl_1_data_11FD4[] __attribute__((aligned(4))) = {
    "bmp_cardt_lwy"
};

const char *lbl_1_data_11FE8[] __attribute__((aligned(8))) = {
    "bmp_cardt_mgull"
};

const char *lbl_1_data_11FFC[] __attribute__((aligned(4))) = {
    "bmp_cardt_mhurr"
};

const char *lbl_1_data_12010[] __attribute__((aligned(8))) = {
    "bmp_cardt_mty"
};

const char *lbl_1_data_12024[] __attribute__((aligned(4))) = {
    "bmp_cardt_mwolf"
};

const char *lbl_1_data_12038[] __attribute__((aligned(8))) = {
    "bmp_cardt_nthun"
};

const char *lbl_1_data_1204C[] __attribute__((aligned(4))) = {
    "bmp_cardt_pinks"
};

const char *lbl_1_data_12064[] __attribute__((aligned(4))) = {
    "bmp_cardt_prabbit"
};

const char *lbl_1_data_12078[] __attribute__((aligned(8))) = {
    "bmp_cardt_qmete"
};

const char *lbl_1_data_1208C[] __attribute__((aligned(4))) = {
    "bmp_cardt_rainp"
};

const char *lbl_1_data_120A0[] __attribute__((aligned(8))) = {
    "bmp_cardt_rgaze"
};

const char *lbl_1_data_120B4[] __attribute__((aligned(4))) = {
    "bmp_cardt_rrock"
};

const char *lbl_1_data_120C8[] __attribute__((aligned(8))) = {
    "bmp_cardt_sang"
};

const char *lbl_1_data_120DC[] __attribute__((aligned(4))) = {
    "bmp_cardt_scarp"
};

const char *lbl_1_data_120F0[] __attribute__((aligned(8))) = {
    "bmp_cardt_smoon"
};

const char *lbl_1_data_12104[] __attribute__((aligned(4))) = {
    "bmp_cardt_sphan"
};

const char *lbl_1_data_12118[] __attribute__((aligned(8))) = {
    "bmp_cardt_spira"
};

const char *lbl_1_data_1212C[] __attribute__((aligned(4))) = {
    "bmp_cardt_srat"
};

const char *lbl_1_data_12140[] __attribute__((aligned(8))) = {
    "bmp_cardt_tnori"
};

const char *lbl_1_data_12154[] __attribute__((aligned(4))) = {
    "bmp_cardt_wboar"
};

const char *lbl_1_data_12168[] __attribute__((aligned(8))) = {
    "bmp_cardt_wcat"
};

const char *lbl_1_data_12180[] __attribute__((aligned(8))) = {
    "bmp_cardt_wgoose"
};

const char *lbl_1_data_12194[] __attribute__((aligned(4))) = {
    "bmp_cardt_wwasp"
};

const char *lbl_1_data_121B0[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_arobin"
};

const char *lbl_1_data_121CC[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_bbull"
};

const char *lbl_1_data_121E8[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_bfalcon"
};

const char *lbl_1_data_12204[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_bfang"
};

const char *lbl_1_data_12220[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_cbear"
};

const char *lbl_1_data_1223C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_danc"
};

const char *lbl_1_data_12258[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_darks"
};

const char *lbl_1_data_12274[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_dclaw"
};

const char *lbl_1_data_12290[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_fats"
};

const char *lbl_1_data_122AC[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_fsting"
};

const char *lbl_1_data_122C8[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_gfox"
};

const char *lbl_1_data_122E4[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_gpan"
};

const char *lbl_1_data_12300[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_gstar"
};

const char *lbl_1_data_1231C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_gtaxi"
};

const char *lbl_1_data_12338[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_hhawk"
};

const char *lbl_1_data_12354[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_hspeed"
};

const char *lbl_1_data_12370[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_itiger"
};

const char *lbl_1_data_1238C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_kmete"
};

const char *lbl_1_data_123A4[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_lwy"
};

const char *lbl_1_data_123C0[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_mgull"
};

const char *lbl_1_data_123DC[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_mhurr"
};

const char *lbl_1_data_123F4[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_mty"
};

const char *lbl_1_data_12410[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_mwolf"
};

const char *lbl_1_data_1242C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_nthun"
};

const char *lbl_1_data_12448[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_pinks"
};

const char *lbl_1_data_12464[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_prabbit"
};

const char *lbl_1_data_12480[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_qmete"
};

const char *lbl_1_data_1249C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_rainp"
};

const char *lbl_1_data_124B8[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_rgaze"
};

const char *lbl_1_data_124D4[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_rrock"
};

const char *lbl_1_data_124F0[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_sang"
};

const char *lbl_1_data_1250C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_scarp"
};

const char *lbl_1_data_12528[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_smoon"
};

const char *lbl_1_data_12544[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_sphan"
};

const char *lbl_1_data_12560[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_spira"
};

const char *lbl_1_data_1257C[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_srat"
};

const char *lbl_1_data_12598[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_tnori"
};

const char *lbl_1_data_125B4[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_wboar"
};

const char *lbl_1_data_125D0[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_wcat"
};

const char *lbl_1_data_125EC[] __attribute__((aligned(4))) = {
    "bmp_sel_carname_wgoose"
};

const char *lbl_1_data_12608[] __attribute__((aligned(8))) = {
    "bmp_sel_carname_wwasp"
};

const char *lbl_1_data_1265C[] __attribute__((aligned(4))) = {
    "bmp_chara_arrow0",
    "bmp_chara_arrow1",
    "bmp_chara_arrow2",
    "bmp_chara_arrow3"
};

const char *lbl_1_data_126AC[] __attribute__((aligned(4))) = {
    "bmp_chara_baba0",
    "bmp_chara_baba1",
    "bmp_chara_baba2",
    "bmp_chara_baba3"
};

const char *lbl_1_data_1270C[] __attribute__((aligned(4))) = {
    "bmp_chara_beastman0",
    "bmp_chara_beastman1",
    "bmp_chara_beastman2",
    "bmp_chara_beastman3"
};

const char *lbl_1_data_1276C[] __attribute__((aligned(4))) = {
    "bmp_chara_billy0",
    "bmp_chara_billy1",
    "bmp_chara_billy2",
    "bmp_chara_billy3"
};

const char *lbl_1_data_127CC[] __attribute__((aligned(4))) = {
    "bmp_chara_blood0",
    "bmp_chara_blood1",
    "bmp_chara_blood2",
    "bmp_chara_blood3"
};

const char *lbl_1_data_1281C[] __attribute__((aligned(4))) = {
    "bmp_chara_boss0",
    "bmp_chara_boss1",
    "bmp_chara_boss2",
    "bmp_chara_boss3"
};

const char *lbl_1_data_1287C[] __attribute__((aligned(4))) = {
    "bmp_chara_clash0",
    "bmp_chara_clash1",
    "bmp_chara_clash2",
    "bmp_chara_clash3"
};

const char *lbl_1_data_128CC[] __attribute__((aligned(4))) = {
    "bmp_chara_dai0",
    "bmp_chara_dai1",
    "bmp_chara_dai2",
    "bmp_chara_dai3"
};

const char *lbl_1_data_1292C[] __attribute__((aligned(4))) = {
    "bmp_chara_daigoroh0",
    "bmp_chara_daigoroh1",
    "bmp_chara_daigoroh2",
    "bmp_chara_daigoroh3"
};

const char *lbl_1_data_1298C[] __attribute__((aligned(4))) = {
    "bmp_chara_digiboy0",
    "bmp_chara_digiboy1",
    "bmp_chara_digiboy2",
    "bmp_chara_digiboy3"
};

const char *lbl_1_data_129DC[] __attribute__((aligned(4))) = {
    "bmp_chara_don0",
    "bmp_chara_don1",
    "bmp_chara_don2",
    "bmp_chara_don3"
};

const char *lbl_1_data_12A2C[] __attribute__((aligned(4))) = {
    "bmp_chara_draq0",
    "bmp_chara_draq1",
    "bmp_chara_draq2",
    "bmp_chara_draq3"
};

const char *lbl_1_data_12A7C[] __attribute__((aligned(4))) = {
    "bmp_chara_ead0",
    "bmp_chara_ead1",
    "bmp_chara_ead2",
    "bmp_chara_ead3"
};

const char *lbl_1_data_12ADC[] __attribute__((aligned(4))) = {
    "bmp_chara_falcon0",
    "bmp_chara_falcon1",
    "bmp_chara_falcon2",
    "bmp_chara_falcon3"
};

const char *lbl_1_data_12B3C[] __attribute__((aligned(4))) = {
    "bmp_chara_gazelle0",
    "bmp_chara_gazelle1",
    "bmp_chara_gazelle2",
    "bmp_chara_gazelle3"
};

const char *lbl_1_data_12B8C[] __attribute__((aligned(4))) = {
    "bmp_chara_gen0",
    "bmp_chara_gen1",
    "bmp_chara_gen2",
    "bmp_chara_gen3"
};

const char *lbl_1_data_12BDC[] __attribute__((aligned(4))) = {
    "bmp_chara_goma0",
    "bmp_chara_goma1",
    "bmp_chara_goma2",
    "bmp_chara_goma3"
};

const char *lbl_1_data_12C3C[] __attribute__((aligned(4))) = {
    "bmp_chara_gordon0",
    "bmp_chara_gordon1",
    "bmp_chara_gordon2",
    "bmp_chara_gordon3"
};

const char *lbl_1_data_12C9C[] __attribute__((aligned(4))) = {
    "bmp_chara_goroh0",
    "bmp_chara_goroh1",
    "bmp_chara_goroh2",
    "bmp_chara_goroh3"
};

const char *lbl_1_data_12CFC[] __attribute__((aligned(4))) = {
    "bmp_chara_guster0",
    "bmp_chara_guster1",
    "bmp_chara_guster2",
    "bmp_chara_guster3"
};

const char *lbl_1_data_12D4C[] __attribute__((aligned(4))) = {
    "bmp_chara_jack0",
    "bmp_chara_jack1",
    "bmp_chara_jack2",
    "bmp_chara_jack3"
};

const char *lbl_1_data_12DAC[] __attribute__((aligned(4))) = {
    "bmp_chara_james0",
    "bmp_chara_james1",
    "bmp_chara_james2",
    "bmp_chara_james3"
};

const char *lbl_1_data_12DFC[] __attribute__((aligned(4))) = {
    "bmp_chara_jody0",
    "bmp_chara_jody1",
    "bmp_chara_jody2",
    "bmp_chara_jody3"
};

const char *lbl_1_data_12E4C[] __attribute__((aligned(4))) = {
    "bmp_chara_kate0",
    "bmp_chara_kate1",
    "bmp_chara_kate2",
    "bmp_chara_kate3"
};

const char *lbl_1_data_12E9C[] __attribute__((aligned(4))) = {
    "bmp_chara_leon0",
    "bmp_chara_leon1",
    "bmp_chara_leon2",
    "bmp_chara_leon3"
};

const char *lbl_1_data_12EEC[] __attribute__((aligned(4))) = {
    "bmp_chara_lily0",
    "bmp_chara_lily1",
    "bmp_chara_lily2",
    "bmp_chara_lily3"
};

const char *lbl_1_data_12F4C[] __attribute__((aligned(4))) = {
    "bmp_chara_michael0",
    "bmp_chara_michael1",
    "bmp_chara_michael2",
    "bmp_chara_michael3"
};

const char *lbl_1_data_12F9C[] __attribute__((aligned(4))) = {
    "bmp_chara_mrs0",
    "bmp_chara_mrs1",
    "bmp_chara_mrs2",
    "bmp_chara_mrs3"
};

const char *lbl_1_data_12FFC[] __attribute__((aligned(4))) = {
    "bmp_chara_neelsen0",
    "bmp_chara_neelsen1",
    "bmp_chara_neelsen2",
    "bmp_chara_neelsen3"
};

const char *lbl_1_data_1305C[] __attribute__((aligned(4))) = {
    "bmp_chara_octman0",
    "bmp_chara_octman1",
    "bmp_chara_octman2",
    "bmp_chara_octman3"
};

const char *lbl_1_data_130AC[] __attribute__((aligned(4))) = {
    "bmp_chara_pico0",
    "bmp_chara_pico1",
    "bmp_chara_pico2",
    "bmp_chara_pico3"
};

const char *lbl_1_data_130FC[] __attribute__((aligned(4))) = {
    "bmp_chara_pj0",
    "bmp_chara_pj1",
    "bmp_chara_pj2",
    "bmp_chara_pj3"
};

const char *lbl_1_data_1315C[] __attribute__((aligned(4))) = {
    "bmp_chara_prisia0",
    "bmp_chara_prisia1",
    "bmp_chara_prisia2",
    "bmp_chara_prisia3"
};

const char *lbl_1_data_131AC[] __attribute__((aligned(4))) = {
    "bmp_chara_qqq0",
    "bmp_chara_qqq1",
    "bmp_chara_qqq2",
    "bmp_chara_qqq3"
};

const char *lbl_1_data_131FC[] __attribute__((aligned(4))) = {
    "bmp_chara_rex0",
    "bmp_chara_rex1",
    "bmp_chara_rex2",
    "bmp_chara_rex3"
};

const char *lbl_1_data_1325C[] __attribute__((aligned(4))) = {
    "bmp_chara_roger0",
    "bmp_chara_roger1",
    "bmp_chara_roger2",
    "bmp_chara_roger3"
};

const char *lbl_1_data_132AC[] __attribute__((aligned(4))) = {
    "bmp_chara_san0",
    "bmp_chara_san1",
    "bmp_chara_san2",
    "bmp_chara_san3"
};

const char *lbl_1_data_1330C[] __attribute__((aligned(4))) = {
    "bmp_chara_shadow0",
    "bmp_chara_shadow1",
    "bmp_chara_shadow2",
    "bmp_chara_shadow3"
};

const char *lbl_1_data_1336C[] __attribute__((aligned(4))) = {
    "bmp_chara_sherlock0",
    "bmp_chara_sherlock1",
    "bmp_chara_sherlock2",
    "bmp_chara_sherlock3"
};

const char *lbl_1_data_133BC[] __attribute__((aligned(4))) = {
    "bmp_chara_shio0",
    "bmp_chara_shio1",
    "bmp_chara_shio2",
    "bmp_chara_shio3"
};

const char *lbl_1_data_1341C[] __attribute__((aligned(4))) = {
    "bmp_chara_spade0",
    "bmp_chara_spade1",
    "bmp_chara_spade2",
    "bmp_chara_spade3"
};

const char *lbl_1_data_1347C[] __attribute__((aligned(4))) = {
    "bmp_chara_stewart0",
    "bmp_chara_stewart1",
    "bmp_chara_stewart2",
    "bmp_chara_stewart3"
};

const char *lbl_1_data_134DC[] __attribute__((aligned(4))) = {
    "bmp_chara_tanaka0",
    "bmp_chara_tanaka1",
    "bmp_chara_tanaka2",
    "bmp_chara_tanaka3"
};

const char *lbl_1_data_1352C[] __attribute__((aligned(4))) = {
    "bmp_chara_zoda0",
    "bmp_chara_zoda1",
    "bmp_chara_zoda2",
    "bmp_chara_zoda3"
};

const char *lbl_1_data_1425C[] __attribute__((aligned(4))) = {
    "bmp_go_00000",
    "bmp_go_00001",
    "bmp_go_00002",
    "bmp_go_00003",
    "bmp_go_00004",
    "bmp_go_00005",
    "bmp_go_00006",
    "bmp_go_00007",
    "bmp_go_00008",
    "bmp_go_00009",
    "bmp_go_00010",
    "bmp_go_00011",
    "bmp_go_00012",
    "bmp_go_00013",
    "bmp_go_00014",
    "bmp_go_00015",
    "bmp_go_00016",
    "bmp_go_00017",
    "bmp_go_00018",
    "bmp_go_00019",
    "bmp_go_00020",
    "bmp_go_00021",
    "bmp_go_00022",
    "bmp_go_00023",
    "bmp_go_00024",
    "bmp_go_00025",
    "bmp_go_00026",
    "bmp_go_00027",
    "bmp_go_00028",
    "bmp_go_00029",
    "bmp_go_00030",
    "bmp_go_00031",
    "bmp_go_00032",
    "bmp_go_00033",
    "bmp_go_00034",
    "bmp_go_00035",
    "bmp_go_00036",
    "bmp_go_00037",
    "bmp_go_00038",
    "bmp_go_00039",
    "bmp_go_00040",
    "bmp_go_00041",
    "bmp_go_00042",
    "bmp_go_00043",
    "bmp_go_00044",
    "bmp_go_00045",
    "bmp_go_00046",
    "bmp_go_00047",
    "bmp_go_00048",
    "bmp_go_00049",
    "bmp_go_00050",
    "bmp_go_00051",
    "bmp_go_00052",
    "bmp_go_00053",
    "bmp_go_00054",
    "bmp_go_00055",
    "bmp_go_00056",
    "bmp_go_00057",
    "bmp_go_00058",
    "bmp_go_00059",
    "bmp_go_00060",
    "bmp_go_00061",
    "bmp_go_00062",
    "bmp_go_00063",
    "bmp_go_00064",
    "bmp_go_00065",
    "bmp_go_00066",
    "bmp_go_00067",
    "bmp_go_00068",
    "bmp_go_00069",
    "bmp_go_00070",
    "bmp_go_00071",
    "bmp_go_00072",
    "bmp_go_00073",
    "bmp_go_00074",
    "bmp_go_00075",
    "bmp_go_00076",
    "bmp_go_00077",
    "bmp_go_00078",
    "bmp_go_00079",
    "bmp_go_00080",
    "bmp_go_00081",
    "bmp_go_00082",
    "bmp_go_00083",
    "bmp_go_00084",
    "bmp_go_00085",
    "bmp_go_00086",
    "bmp_go_00087",
    "bmp_go_00088",
    "bmp_go_00089",
    "bmp_go_00090",
    "bmp_go_00091",
    "bmp_go_00092",
    "bmp_go_00093",
    "bmp_go_00094",
    "bmp_go_00095",
    "bmp_go_00096",
    "bmp_go_00097",
    "bmp_go_00098",
    "bmp_go_00099",
    "bmp_go_00100",
    "bmp_go_00101",
    "bmp_go_00102",
    "bmp_go_00103",
    "bmp_go_00104",
    "bmp_go_00105",
    "bmp_go_00106",
    "bmp_go_00107",
    "bmp_go_00108",
    "bmp_go_00109",
    "bmp_go_00110",
    "bmp_go_00111",
    "bmp_go_00112",
    "bmp_go_00113",
    "bmp_go_00114",
    "bmp_go_00115",
    "bmp_go_00116",
    "bmp_go_00117",
    "bmp_go_00118",
    "bmp_go_00119",
    "bmp_go_00120",
    "bmp_go_00121",
    "bmp_go_00122",
    "bmp_go_00123",
    "bmp_go_00124",
    "bmp_go_00125",
    "bmp_go_00126",
    "bmp_go_00127",
    "bmp_go_00128",
    "bmp_go_00129",
    "bmp_go_00130",
    "bmp_go_00131",
    "bmp_go_00132",
    "bmp_go_00133",
    "bmp_go_00134",
    "bmp_go_00135",
    "bmp_go_00136",
    "bmp_go_00137",
    "bmp_go_00138",
    "bmp_go_00139",
    "bmp_go_00140",
    "bmp_go_00141",
    "bmp_go_00142",
    "bmp_go_00143",
    "bmp_go_00144",
    "bmp_go_00145",
    "bmp_go_00146",
    "bmp_go_00147",
    "bmp_go_00148",
    "bmp_go_00149",
    "bmp_go_00150",
    "bmp_go_00151",
    "bmp_go_00152",
    "bmp_go_00153",
    "bmp_go_00154",
    "bmp_go_00155",
    "bmp_go_00156",
    "bmp_go_00157",
    "bmp_go_00158",
    "bmp_go_00159",
    "bmp_go_00160",
    "bmp_go_00161",
    "bmp_go_00162",
    "bmp_go_00163",
    "bmp_go_00164",
    "bmp_go_00165",
    "bmp_go_00166",
    "bmp_go_00167",
    "bmp_go_00168",
    "bmp_go_00169",
    "bmp_go_00170",
    "bmp_go_00171",
    "bmp_go_00172",
    "bmp_go_00173",
    "bmp_go_00174",
    "bmp_go_00175",
    "bmp_go_00176",
    "bmp_go_00177",
    "bmp_go_00178",
    "bmp_go_00179",
    "bmp_go_00180",
    "bmp_go_00181",
    "bmp_go_00182",
    "bmp_go_00183",
    "bmp_go_00184",
    "bmp_go_00185",
    "bmp_go_00186",
    "bmp_go_00187",
    "bmp_go_00188",
    "bmp_go_00189",
    "bmp_go_00190",
    "bmp_go_00191",
    "bmp_go_00192",
    "bmp_go_00193",
    "bmp_go_00194",
    "bmp_go_00195",
    "bmp_go_00196",
    "bmp_go_00197",
    "bmp_go_00198",
    "bmp_go_00199",
    "bmp_go_00200",
    "bmp_go_00201",
    "bmp_go_00202",
    "bmp_go_00203",
    "bmp_go_00204",
    "bmp_go_00205",
    "bmp_go_00206",
    "bmp_go_00207",
    "bmp_go_00208",
    "bmp_go_00209"
};

const char *lbl_1_data_14648[] __attribute__((aligned(8))) = {
    "bmp_conf_waku_graph",
    "bmp_conf_graph",
    "bmp_conf_selector",
    "bmp_conf_selector_w",
    "bmp_conf_w",
    "bmp_conf_waku_data",
    "bmp_conf_waku_parts",
    "bmp_conf_waku_point",
    "bmp_conf_face"
};

const char *lbl_1_data_14740[] __attribute__((aligned(8))) = {
    "bmp_cus_icon_emblem",
    "bmp_cus_icon_garage",
    "bmp_cus_icon_shop",
    "bmp_cus_top_customize",
    "bmp_cus_asc_emblem",
    "bmp_cus_asc_emblem_s",
    "bmp_cus_asc_garage",
    "bmp_cus_asc_garage_s",
    "bmp_cus_asc_shop",
    "bmp_cus_asc_shop_s"
};

const char *lbl_1_data_14C78[] __attribute__((aligned(8))) = {
    "bmp_emb_arrow",
    "bmp_emb_c",
#if VERSION != VERSION_JPN
    "bmp_emb_cont",
#endif
    "bmp_emb_cursor",
    "bmp_emb_selector",
    "bmp_emb_selector_l",
    "bmp_emb_top",
    "bmp_emb_waku04",
    "bmp_emb_waku_02",
    "bmp_emb_waku_05",
    "bmp_emb_color_16",
    "bmp_emb_color_custom",
    "bmp_emb_command",
    "bmp_emb_custom_color",
    "bmp_emb_icon_b_circle",
    "bmp_emb_icon_b_circle_f",
    "bmp_emb_icon_b_clear",
    "bmp_emb_icon_b_end",
    "bmp_emb_icon_b_eraser",
    "bmp_emb_icon_b_line",
    "bmp_emb_icon_b_load",
    "bmp_emb_icon_b_loupe",
    "bmp_emb_icon_b_paint",
    "bmp_emb_icon_b_pen",
    "bmp_emb_icon_b_redo",
    "bmp_emb_icon_b_reflect",
    "bmp_emb_icon_b_round",
    "bmp_emb_icon_b_sample",
    "bmp_emb_icon_b_save",
    "bmp_emb_icon_b_square",
    "bmp_emb_icon_b_square_f",
    "bmp_emb_icon_b_undo",
    "bmp_emb_icon_circle",
    "bmp_emb_icon_circle_f",
    "bmp_emb_icon_clear",
    "bmp_emb_icon_end",
    "bmp_emb_icon_eraser",
    "bmp_emb_icon_line",
    "bmp_emb_icon_load",
    "bmp_emb_icon_loupe",
    "bmp_emb_icon_paint",
    "bmp_emb_icon_pen",
    "bmp_emb_icon_pensize",
    "bmp_emb_icon_preview",
    "bmp_emb_icon_redo",
    "bmp_emb_icon_reflect",
    "bmp_emb_icon_round",
    "bmp_emb_icon_sample",
    "bmp_emb_icon_save",
    "bmp_emb_icon_square",
    "bmp_emb_icon_square_f",
    "bmp_emb_icon_undo",
    "bmp_emb_main_color",
    "bmp_emb_selector_16",
    "bmp_emb_selector_c",
    "bmp_emb_selwaku",
    "bmp_emb_selwaku_1",
    "bmp_emb_selwaku_2",
    "bmp_emb_w",
    "bmp_emb_waku_line_01",
    "bmp_emb_selwaku_col",
    "bmp_emb_selwaku_icon",
    "bmp_emb_waku_01",
    "bmp_emb_waku_03",
#if VERSION == VERSION_JPN
    "bmp_emb_cont"
#endif
};

const char *lbl_1_data_1501C[] __attribute__((aligned(4))) = {
    "bmp_end_hardware",
    "bmp_end_mv_00",
    "bmp_end_mv_01",
    "bmp_end_mv_02",
    "bmp_end_mv_03",
    "bmp_end_mv_04",
    "bmp_end_mv_05",
    "bmp_end_mv_06",
    "bmp_end_mv_07",
    "bmp_end_mv_08",
    "bmp_end_mv_09",
    "bmp_end_mv_10",
    "bmp_end_mv_11",
    "bmp_end_mv_12",
    "bmp_end_mv_13",
    "bmp_end_mv_14",
    "bmp_end_mv_15",
    "bmp_end_mv_16",
    "bmp_end_mv_17",
    "bmp_end_mv_18",
    "bmp_end_mv_19",
    "bmp_end_mv_20",
    "bmp_end_mv_21",
    "bmp_end_mv_22",
    "bmp_end_mv_23",
    "bmp_end_mv_24",
    "bmp_end_mv_25",
    "bmp_end_mv_26",
    "bmp_end_mv_27",
    "bmp_end_mv_28",
    "bmp_end_mv_29",
    "bmp_end_mv_30",
    "bmp_end_mv_31",
    "bmp_end_mv_32",
    "bmp_end_mv_33",
    "bmp_end_mv_34",
    "bmp_end_mv_35",
    "bmp_end_mv_36",
    "bmp_end_mv_37",
    "bmp_end_mv_38",
    "bmp_end_mv_39",
    "bmp_end_mv_40"
};

const char *lbl_1_data_151B4[] __attribute__((aligned(4))) = {
    "bmp_falcon_cv0_0",
    "bmp_falcon_cv0_1",
    "bmp_falcon_cv0_2",
    "bmp_falcon_cv1_0",
    "bmp_falcon_cv1_1",
    "bmp_falcon_cv1_2",
    "bmp_falcon_cv2_0",
    "bmp_falcon_cv2_1",
    "bmp_falcon_cv2_2",
    "bmp_falcon_cv3_0",
    "bmp_falcon_cv3_1",
    "bmp_falcon_cv3_2"
};

const char *lbl_1_data_1550C[] __attribute__((aligned(4))) = {
    "bmp_gar_arrow",
    "bmp_gar_arrow_b",
    "bmp_gar_cursor",
    "bmp_gar_data",
    "bmp_gar_data_waku_4",
    "bmp_gar_data_waku_b",
    "bmp_gar_graph",
    "bmp_gar_new",
    "bmp_gar_new_light",
    "bmp_gar_next",
    "bmp_gar_no_data",
    "bmp_gar_selector",
    "bmp_gar_top",
    "bmp_gar_arrow_grow",
    "bmp_gar_asc_8x10",
    "bmp_gar_circle",
    "bmp_gar_colorchange",
    "bmp_gar_cursor_2",
    "bmp_gar_data_waku_3",
    "bmp_gar_data_waku_light",
    "bmp_gar_emb_data",
    "bmp_gar_emb_select",
    "bmp_gar_new_data",
    "bmp_gar_no_data_2",
    "bmp_gar_parts_select",
    "bmp_gar_pilot_base",
    "bmp_gar_pilot_num",
    "bmp_gar_sample",
    "bmp_gar_slot_a",
    "bmp_gar_slot_b",
    "bmp_gar_w",
    "bmp_gar_data_2",
    "bmp_gar_data_waku",
    "bmp_gar_data_waku_2",
    "bmp_gar_data_waku_a",
    "bmp_gar_data_waku_c",
    "bmp_gar_data_waku_e",
    "bmp_gar_data_waku_e_2",
    "bmp_gar_data_waku_e_3",
    "bmp_gar_data_waku_e_4",
    "bmp_gar_machine_stand",
    "bmp_gar_window",
    "bmp_gar_question"
};

const char *lbl_1_data_155DC[] __attribute__((aligned(4))) = {
    "bmp_gov_gameover",
    "bmp_gov_light_2"
};

const char *lbl_1_data_15600[] __attribute__((aligned(8))) = {
    "bmp_gra_dummy",
    "bmp_gra_bg"
};

const char *lbl_1_data_156AC[] __attribute__((aligned(4))) = {
    "bmp_int_adress",
    "bmp_int_asc_live",
    "bmp_int_live",
    "bmp_int_next_time",
    "bmp_int_thanks",
    "bmp_int_bar",
    "bmp_int_light",
    "bmp_int_live_alpha",
    "bmp_int_window",
    "bmp_int_w"
};

const char *lbl_1_data_15874[] __attribute__((aligned(4))) = {
    "bmp_item_course00",
    "bmp_item_course01",
    "bmp_item_course02",
    "bmp_item_course03",
    "bmp_item_course04",
    "bmp_item_course05",
    "bmp_item_machine00",
    "bmp_item_machine01",
    "bmp_item_machine02",
    "bmp_item_machine03",
    "bmp_item_machine04",
    "bmp_item_machine05",
    "bmp_item_machine06",
    "bmp_item_machine07",
    "bmp_item_machine08",
    "bmp_item_machine09",
    "bmp_item_music",
    "bmp_item_part00",
    "bmp_item_part01",
    "bmp_item_part02",
    "bmp_item_shine",
    "bmp_item_ticket"
};

const char *lbl_1_data_1591C[] __attribute__((aligned(4))) = {
    "bmp_logo_nintendo",
    "bmp_logo_sega",
    "bmp_logo_adx_b",
    "bmp_logo_av",
    "bmp_logo_rating"
};

const char *lbl_1_data_15A44[] __attribute__((aligned(4))) = {
    "bmp_name_cursor_top",
    "bmp_name_cursor_under",
    "bmp_name_down",
    "bmp_name_guide",
    "bmp_name_lr",
    "bmp_name_monitor",
    "bmp_name_monitor_metal",
    "bmp_name_monitor_moyo",
    "bmp_name_moyo",
    "bmp_name_point",
    "bmp_name_shadow",
    "bmp_name_square",
    "bmp_name_top_nameentry",
    "bmp_name_up",
    "bmp_name_end_light"
};

const char *lbl_1_data_15BDC[] __attribute__((aligned(4))) = {
    "bmp_opt_cont",
    "bmp_opt_cursor",
    "bmp_opt_handle",
    "bmp_opt_pedal",
    "bmp_opt_top_option",
    "bmp_opt_cont_a",
    "bmp_opt_cont_juji",
    "bmp_opt_cont_lr",
    "bmp_opt_cont_x",
    "bmp_opt_cont_y",
    "bmp_opt_cont_z",
    "bmp_opt_handle_a",
    "bmp_opt_handle_handle",
    "bmp_opt_handle_juji",
    "bmp_opt_handle_lr",
    "bmp_opt_handle_x",
    "bmp_opt_pedal_a",
    "bmp_opt_pedal_b",
    "bmp_opt_monitor_vehicle_cv0"
};

const char *lbl_1_data_15C9C[] __attribute__((aligned(4))) = {
    "bmp_pas_area",
    "bmp_pas_course",
    "bmp_pas_graph",
    "bmp_pas_graph_arrow",
    "bmp_pas_w",
    "bmp_pas_waku",
    "bmp_pas_vehicle_cv0"
};

const char *lbl_1_data_15D64[] __attribute__((aligned(4))) = {
    "bmp_pil_cong",
    "bmp_pil_gameover",
    "bmp_pil_great",
    "bmp_pil_top_config",
    "bmp_pil_top_password",
    "bmp_pil_top_points",
    "bmp_pil_wonder",
    "bmp_pil_gate_bottom",
    "bmp_pil_gate_top"
};

const char *lbl_1_data_15E04[] __attribute__((aligned(4))) = {
#if VERSION != VERSION_JPN
    "bmp_pro_next",
#endif
    "bmp_pro_top_profiles",
    "bmp_pro_scroll_bar",
    "bmp_pro_scroll_waku",
    "bmp_pro_dummy",
    "bmp_pro_top",
    "bmp_pro_waku",
#if VERSION == VERSION_JPN
    "bmp_pro_next"
#endif
};

const char *lbl_1_data_16538[] __attribute__((aligned(8))) = {
    "bmp_rac_asc_energy",
    "bmp_rac_asc_kmh",
    "bmp_rac_asc_lap",
    "bmp_rac_asc_name",
    "bmp_rac_asc_nd",
    "bmp_rac_asc_pos",
    "bmp_rac_asc_rd",
    "bmp_rac_asc_rival",
    "bmp_rac_asc_st",
    "bmp_rac_asc_th",
    "bmp_rac_asc_time",
    "bmp_rac_boost",
    "bmp_rac_courseout",
    "bmp_rac_enemy_icon",
    "bmp_rac_enemy_icon_s",
    "bmp_rac_energy_light0",
    "bmp_rac_energy_light1",
    "bmp_rac_energy_light2",
    "bmp_rac_energy_light3",
    "bmp_rac_energy_light4",
    "bmp_rac_energy_light5",
    "bmp_rac_energy_light6",
    "bmp_rac_energy_pow",
    "bmp_rac_energy_waku",
    "bmp_rac_face_waku",
    "bmp_rac_fall",
    "bmp_rac_finallap",
    "bmp_rac_finish",
    "bmp_rac_icon_live",
    "bmp_rac_impressive",
    "bmp_rac_lap_slash",
#if VERSION != VERSION_JPN
    "bmp_rac_logo_gc_s",
#endif
    "bmp_rac_loser",
    "bmp_rac_player",
    "bmp_rac_player_circle",
    "bmp_rac_player_you",
    "bmp_rac_pos_123_th",
    "bmp_rac_pos_4p",
    "bmp_rac_pos_iron_th",
    "bmp_rac_rank_num",
    "bmp_rac_rank_num_s",
    "bmp_rac_rank_num_slash",
    "bmp_rac_replay",
    "bmp_rac_retire",
    "bmp_rac_speed_num",
    "bmp_rac_stock_icon",
    "bmp_rac_time_ac",
    "bmp_rac_time_chon_base",
    "bmp_rac_time_num_base",
    "bmp_rac_timeextension",
    "bmp_rac_timeup",
    "bmp_rac_vs_rank_num",
    "bmp_rac_winner",
    "bmp_reverse",
    "bmp_rac_energy_w",
    "bmp_rac_face_w",
    "bmp_rac_mark_player",
    "bmp_rac_mark_player_w",
    "bmp_rac_player_s",
    "bmp_rac_player_you_s",
    "bmp_rac_pos",
    "bmp_rac_time_ac_s",
    "bmp_rac_time_chon",
    "bmp_rac_time_chon2",
    "bmp_rac_time_num0",
    "bmp_rac_time_num1",
    "bmp_rac_time_num2",
    "bmp_rac_time_num3",
    "bmp_rac_time_num4",
    "bmp_rac_time_num5",
    "bmp_rac_time_num6",
    "bmp_rac_time_num7",
    "bmp_rac_time_num8",
    "bmp_rac_time_num9",
    "bmp_rac_time_num_minus",
    "bmp_rac_time_num_plus",
    "bmp_rac_face_mark",
    "bmp_rac_light",
    "bmp_rac_asc_time_num",
    "bmp_rac_check",
    "bmp_rac_energy_shine",
    "bmp_rac_energy_waku_shine",
    "bmp_rac_face_num",
    "bmp_rac_face_shine",
    "bmp_rac_face_waku_bg",
    "bmp_rac_icon_memca_arrow",
    "bmp_rac_icon_memca_arrow2",
    "bmp_rac_partition",
    "bmp_rac_4p_mask",
    "bmp_rac_pos_123",
    "bmp_rac_pos_iron",
#if VERSION == VERSION_JPN
    "bmp_rac_logo_gc_s"
#endif
};

const char *lbl_1_data_166B4[] __attribute__((aligned(4))) = {
    "bmp_rank_icon"
};

const char *lbl_1_data_16748[] __attribute__((aligned(8))) = {
    "bmp_rep_arrow",
#if VERSION != VERSION_JPN
    "bmp_rep_asc_kmh",
#endif
    "bmp_rep_logo_gc_s",
#if VERSION != VERSION_JPN
    "bmp_rep_speed_num",
#endif
    "bmp_rep_top_replay",
    "bmp_rep_brackets",
    "bmp_rep_waku",
    "bmp_rep_window",
#if VERSION == VERSION_JPN
    "bmp_rep_asc_kmh",
    "bmp_rep_speed_num"
#endif
};

const char *lbl_1_data_16C64[] __attribute__((aligned(4))) = {
    "bmp_res_arrow",
    "bmp_res_arrow_down",
    "bmp_res_arrow_up",
    "bmp_res_asc",
    "bmp_res_asc_kmh",
    "bmp_res_asc_th",
    "bmp_res_asc_top",
    "bmp_res_asc_vs",
    "bmp_res_bar",
    "bmp_res_center",
    "bmp_res_center_mizo",
#if VERSION != VERSION_JPN
    "bmp_res_data_arrow",
#endif
    "bmp_res_data_waku",
    "bmp_res_data_waku_bg",
    "bmp_res_data_waku_c",
    "bmp_res_data_waku_deco",
    "bmp_res_data_waku_l",
    "bmp_res_data_waku_mizo",
    "bmp_res_enemy_icon",
    "bmp_res_enemy_icon_s",
    "bmp_res_face_waku",
    "bmp_res_memori",
    "bmp_res_memori_arrow",
    "bmp_res_monitor",
    "bmp_res_monitor_l",
    "bmp_res_monitor_screen",
    "bmp_res_name_asc",
    "bmp_res_name_asc_s",
    "bmp_res_next",
    "bmp_res_para",
    "bmp_res_player",
    "bmp_res_player_cpu",
    "bmp_res_player_you",
    "bmp_res_pts",
    "bmp_res_replay",
    "bmp_res_side",
    "bmp_res_slide",
    "bmp_res_vs_rank_num",
    "bmp_res_window",
    "bmp_res_window_center",
    "bmp_res_face_w",
    "bmp_res_mark_player",
    "bmp_res_mark_player_w",
    "bmp_res_player_s",
    "bmp_res_player_you_s",
    "bmp_res_time_num",
    "bmp_res_time_num_s",
    "bmp_res_face_mark",
    "bmp_res_asc_rank",
    "bmp_res_asc_time_num",
    "bmp_res_check",
    "bmp_res_face_num",
    "bmp_res_face_waku_bg",
    "bmp_res_face_cover",
    "bmp_res_monitor_face_cv0",
    "bmp_res_monitor_face_cv1",
    "bmp_res_monitor_face_cv2",
    "bmp_res_monitor_face_cv3",
    "bmp_res_monitor_vehicle_cv0",
    "bmp_res_monitor_vehicle_cv1",
    "bmp_res_monitor_vehicle_cv2",
    "bmp_res_monitor_vehicle_cv3",
    "bmp_res_rank_asc",
#if VERSION == VERSION_JPN
    "bmp_res_data_arrow"
#endif
};

const char *lbl_1_data_16ED0[] __attribute__((aligned(8))) = {
    "bmp_resac_area",
    "bmp_resac_asc_cup_ac",
    "bmp_resac_asc_this",
    "bmp_resac_asc_time",
    "bmp_resac_asc_total",
    "bmp_resac_cleared",
    "bmp_resac_course",
    "bmp_resac_icon_best",
    "bmp_resac_icon_lose",
    "bmp_resac_icon_record",
    "bmp_resac_icon_win",
    "bmp_resac_plate_2",
    "bmp_resac_retired",
    "bmp_resac_asc_data",
    "bmp_resac_asc_data_s",
    "bmp_resac_asc_record",
    "bmp_resac_data_waku",
    "bmp_resac_num"
};

const char *lbl_1_data_17024[] __attribute__((aligned(4))) = {
    "bmp_res_asc_time_best",
    "bmp_resgc_asc_cup",
    "bmp_resgc_asc_ss",
    "bmp_resgc_asc_time",
    "bmp_resgc_asc_time_unit",
    "bmp_resgc_asc_y",
#if VERSION != VERSION_JPN
    "bmp_resgc_custom_font",
#endif
    "bmp_resgc_loop",
    "bmp_resgc_medal",
    "bmp_resgc_plate",
    "bmp_resgc_plate_asc",
    "bmp_resgc_plate_asc_s",
    "bmp_resgc_v",
    "bmp_resgc_v_asc",
#if VERSION == VERSION_JPN
    "bmp_resgc_custom_font"
#endif
};

const char *lbl_1_data_17374[] __attribute__((aligned(4))) = {
    "bmp_sel_arrow",
    "bmp_sel_bg_bottom",
    "bmp_sel_bg_bottom_mode",
    "bmp_sel_bg_bottom_wide",
    "bmp_sel_bg_top",
    "bmp_sel_bg_top2",
    "bmp_sel_bg_top_wide",
    "bmp_sel_custom_font",
    "bmp_sel_machine_stand_slot",
    "bmp_sel_selector",
    "bmp_sel_selector2",
    "bmp_sel_setting_arrow",
    "bmp_sel_setting_arrow_b",
    "bmp_sel_setting_arrow_bar",
    "bmp_sel_slot_asc",
    "bmp_sel_slot_waku",
    "bmp_sel_tomegane",
    "bmp_sel_top_course",
    "bmp_sel_top_course2",
    "bmp_sel_top_cup",
    "bmp_sel_top_machine",
    "bmp_sel_top_mode",
    "bmp_sel_top_sel",
    "bmp_sel_top_versus",
    "bmp_sel_wave",
    "bmp_sel_wide_rail",
    "bmp_sel_bg_wide_w",
    "bmp_sel_deco",
    "bmp_sel_moyo_top",
    "bmp_sel_moyo_under",
    "bmp_sel_name_asc",
    "bmp_sel_w",
    "bmp_sel_machine_spec",
    "bmp_sel_machine_spec_rank",
    "bmp_sel_machine_stand",
    "bmp_sel_setting_moji",
    "bmp_sel_weight",
    "bmp_sel_weight_kg",
    "bmp_sel_weight_num"
};

const char *lbl_1_data_17474[] __attribute__((aligned(4))) = {
    "bmp_sel1p_bottom_frame",
    "bmp_sel1p_bottom_frame_wide",
    "bmp_sel1p_deco_side_wide",
    "bmp_sel1p_setting"
};

const char *lbl_1_data_174FC[] __attribute__((aligned(4))) = {
    "bmp_sel1p_window_cover_l",
    "bmp_sel1p_window_cover_r",
    "bmp_sel1p_window_l",
    "bmp_sel1p_window_r",
    "bmp_sel1p_window_mask"
};

const char *lbl_1_data_176B8[] __attribute__((aligned(8))) = {
    "bmp_sel4P_cross",
    "bmp_sel4p_balance_2p",
    "bmp_sel4p_balance_4p",
    "bmp_sel4p_bar",
    "bmp_sel4p_bottom_circle",
    "bmp_sel4p_bottom_sel",
    "bmp_sel4p_circle_cover_l",
    "bmp_sel4p_circle_cover_r",
    "bmp_sel4p_deco_key",
    "bmp_sel4p_deco_side",
#if VERSION != VERSION_JPN
    "bmp_sel4p_logo_gc",
#endif
    "bmp_sel4p_player",
    "bmp_sel4p_waku_data",
    "bmp_sel4p_window_cover_l",
    "bmp_sel4p_window_cover_r",
    "bmp_sel4p_bottom_circle_s",
    "bmp_sel4p_mask",
    "bmp_sel4p_deco_bottom",
#if VERSION == VERSION_JPN
    "bmp_sel4p_logo_gc",
#endif
    "bmp_sel4p_wide"
};

const char *lbl_1_data_17B18[] __attribute__((aligned(8))) = {
    "bmp_selac_asc_other",
    "bmp_selac_bar",
    "bmp_selac_bg_bottom_mode_ac",
    "bmp_selac_bottom_frame",
    "bmp_selac_data_arrow",
    "bmp_selac_data_balance",
    "bmp_selac_icon_accel",
    "bmp_selac_icon_boostl",
    "bmp_selac_icon_brake",
    "bmp_selac_icon_handle",
    "bmp_selac_icon_jcard",
    "bmp_selac_icon_lr",
    "bmp_selac_icon_mcard",
    "bmp_selac_icon_mem",
    "bmp_selac_icon_ori",
    "bmp_selac_icon_ori_s",
    "bmp_selac_icon_paddle",
    "bmp_selac_icon_pedal",
    "bmp_selac_icon_updown",
    "bmp_selac_machine_icon_ori",
    "bmp_selac_other_num",
    "bmp_selac_other_waku",
    "bmp_selac_player",
    "bmp_selac_player_waku",
    "bmp_selac_time_waku",
    "bmp_selac_waiting",
    "bmp_selac_waiting_j",
    "bmp_selac_bg_deco",
    "bmp_selac_bg_obj",
    "bmp_selac_bg_obj_deco",
    "bmp_selac_bg_obj_deco2",
    "bmp_selac_bg_obj_mask",
    "bmp_selac_graph",
    "bmp_selac_icon_light",
    "bmp_selac_time_num",
    "bmp_selac_bg_wide",
    "bmp_selac_bg_wide2",
    "bmp_selac_course_icon_waku2",
    "bmp_selac_icon_card_s",
    "bmp_selac_time_num_s",
    "bmp_selac_data_asc",
    "bmp_selac_data_num",
    "bmp_selac_data_waku",
    "bmp_selac_data_waku2",
    "bmp_selac_machine_icon_aou",
    "bmp_selac_monitor_vehicle_cv0"
};

const char *lbl_1_data_18168[] __attribute__((aligned(8))) = {
    "bmp_selaf_accelon",
    "bmp_selaf_arrow",
    "bmp_selaf_arrow_b",
    "bmp_selaf_b_play",
    "bmp_selaf_b_play_m_1",
    "bmp_selaf_b_play_m_2",
    "bmp_selaf_banner_arrow",
    "bmp_selaf_batu",
    "bmp_selaf_cardin",
    "bmp_selaf_coin",
    "bmp_selaf_coin_num",
    "bmp_selaf_coins",
    "bmp_selaf_course_race",
    "bmp_selaf_course_time",
    "bmp_selaf_credit_num",
    "bmp_selaf_data_waku_2",
    "bmp_selaf_difficulty_waku",
    "bmp_selaf_entry_num",
    "bmp_selaf_h_sinai",
    "bmp_selaf_h_suru",
    "bmp_selaf_icon",
    "bmp_selaf_icon_arrow",
    "bmp_selaf_icon_cube",
    "bmp_selaf_icon_handle",
    "bmp_selaf_icon_jcard",
    "bmp_selaf_icon_jcard_l",
    "bmp_selaf_icon_mcard",
    "bmp_selaf_licence",
    "bmp_selaf_licence_b",
    "bmp_selaf_maru",
    "bmp_selaf_mode_race",
    "bmp_selaf_mode_time",
    "bmp_selaf_push_button",
    "bmp_selaf_s_sinai",
    "bmp_selaf_s_suru",
    "bmp_selaf_uketuke",
    "bmp_selaf_vs",
    "bmp_selaf_waku",
    "bmp_selaf_waku_2",
    "bmp_selaf_waku_course",
    "bmp_selaf_waku_course_bar",
    "bmp_selaf_waku_ghost",
    "bmp_selaf_window",
    "bmp_selaf_window_deco",
    "bmp_selaf_arrow_handle",
    "bmp_selaf_data_waku",
    "bmp_selaf_data_waku_3",
    "bmp_selaf_difficulty_asc",
    "bmp_selaf_difficulty_w",
    "bmp_selaf_entry",
    "bmp_selaf_line_1",
    "bmp_selaf_line_2",
    "bmp_selaf_machine",
    "bmp_selaf_machine_sensor",
    "bmp_selaf_selector",
    "bmp_selaf_selector_w",
    "bmp_selaf_window_shine",
    "bmp_selaf_banner",
    "bmp_selaf_bg",
    "bmp_selaf_course_icon",
    "bmp_selaf_data_waku2",
    "bmp_selaf_data_waku_4",
    "bmp_selaf_data_waku_5",
    "bmp_selaf_ghost_asc",
    "bmp_selaf_ghost_asc_staff",
    "bmp_selaf_sensor",
    "bmp_selaf_w"
};

const char *lbl_1_data_18284[] __attribute__((aligned(4))) = {
    "bmp_selfa_face"
};

const char *lbl_1_data_1872C[] __attribute__((aligned(4))) = {
    "bmp_selgf_course_icon",
    "bmp_selgf_course_icon_e3",
    "bmp_selgf_cup_icon_a",
    "bmp_selgf_cup_icon_b",
    "bmp_selgf_cup_icon_c",
    "bmp_selgf_cup_icon_d",
    "bmp_selgf_cup_icon_e",
    "bmp_selgf_level",
    "bmp_selgf_mode_bg_asc",
    "bmp_selgf_mode_waku",
    "bmp_selgf_mode_waku_bar",
    "bmp_selgf_music",
    "bmp_selgf_next",
    "bmp_selgf_next_waku",
    "bmp_selgf_window",
    "bmp_selgf_window_deco",
    "bmp_selgf_course_icon_waku",
#if VERSION != VERSION_JPN
    "bmp_selgf_cup_bg",
#endif
    "bmp_selgf_cup_w",
    "bmp_selgf_difficulty",
    "bmp_selgf_difficulty_s",
    "bmp_selgf_mode_asc_custom",
    "bmp_selgf_mode_asc_custom_s",
    "bmp_selgf_mode_asc_gp",
    "bmp_selgf_mode_asc_gp_s",
    "bmp_selgf_mode_asc_option",
    "bmp_selgf_mode_asc_option_s",
    "bmp_selgf_mode_asc_practice",
    "bmp_selgf_mode_asc_practice_s",
    "bmp_selgf_mode_asc_profile",
    "bmp_selgf_mode_asc_profile_s",
    "bmp_selgf_mode_asc_replay",
    "bmp_selgf_mode_asc_replay_s",
    "bmp_selgf_mode_asc_story",
    "bmp_selgf_mode_asc_story_s",
    "bmp_selgf_mode_asc_time",
    "bmp_selgf_mode_asc_time_s",
    "bmp_selgf_mode_asc_vs",
    "bmp_selgf_mode_asc_vs_s",
    "bmp_selgf_mode_select",
    "bmp_selgf_music_light",
    "bmp_selgf_player_asc",
    "bmp_selgf_player_asc_s",
    "bmp_selgf_selector",
    "bmp_selgf_selector_w",
    "bmp_selgf_time_asc",
    "bmp_selgf_time_asc_s",
    "bmp_selgf_window_shine",
    "bmp_selgf_course_icon_q",
#if VERSION == VERSION_JPN
    "bmp_selgf_cup_bg"
#endif
};

const char *lbl_1_data_18840[] __attribute__((aligned(8))) = {
    "bmp_selta_arrow",
    "bmp_selta_graph",
    "bmp_selta_num",
    "bmp_selta_asc",
    "bmp_selta_waku"
};

const char *lbl_1_data_18B14[] __attribute__((aligned(4))) = {
    "bmp_shop_asc",
    "bmp_shop_asc_waku",
    "bmp_shop_card",
    "bmp_shop_cursor",
    "bmp_shop_data_waku_3",
    "bmp_shop_data_waku_b",
    "bmp_shop_data_waku_b_2",
    "bmp_shop_icon_custom",
    "bmp_shop_icon_item",
    "bmp_shop_icon_machine",
    "bmp_shop_mode_waku",
    "bmp_shop_new",
    "bmp_shop_new_light",
    "bmp_shop_next",
    "bmp_shop_selector",
    "bmp_shop_soldout",
    "bmp_shop_top",
    "bmp_shop_top_waku",
    "bmp_shop_waku_b",
    "bmp_shop_waku_g",
    "bmp_shop_waku_m",
    "bmp_shop_waku_r",
    "bmp_shop_waku_y",
    "bmp_shop_arrow_grow",
    "bmp_shop_custom",
    "bmp_shop_custom_b",
    "bmp_shop_item",
    "bmp_shop_item_b",
    "bmp_shop_machine",
    "bmp_shop_machine_b",
    "bmp_shop_w",
    "bmp_shop_asc_s",
    "bmp_shop_data_waku",
    "bmp_shop_data_waku_2",
    "bmp_shop_data_waku_a",
    "bmp_shop_data_waku_c",
    "bmp_shop_question"
};

const char *lbl_1_data_18BB8[] __attribute__((aligned(8))) = {
    "bmp_sstg_sto01"
};

const char *lbl_1_data_18BCC[] __attribute__((aligned(4))) = {
    "bmp_sstg_sto02"
};

const char *lbl_1_data_18BE0[] __attribute__((aligned(8))) = {
    "bmp_sstg_sto03"
};

const char *lbl_1_data_18BF4[] __attribute__((aligned(4))) = {
    "bmp_sstg_sto04"
};

const char *lbl_1_data_18C08[] __attribute__((aligned(8))) = {
    "bmp_sstg_sto05"
};

const char *lbl_1_data_18C1C[] __attribute__((aligned(4))) = {
    "bmp_sstg_sto06"
};

const char *lbl_1_data_18C30[] __attribute__((aligned(8))) = {
    "bmp_sstg_sto07"
};

const char *lbl_1_data_18C44[] __attribute__((aligned(4))) = {
    "bmp_sstg_sto08"
};

const char *lbl_1_data_18C58[] __attribute__((aligned(8))) = {
    "bmp_sstg_sto09"
};

const char *lbl_1_data_18C6C[] __attribute__((aligned(4))) = {
    "bmp_stg_big_bg"
};

const char *lbl_1_data_18C80[] __attribute__((aligned(8))) = {
    "bmp_stg_cas_bg"
};

const char *lbl_1_data_18C94[] __attribute__((aligned(4))) = {
    "bmp_stg_com_bg"
};

const char *lbl_1_data_18CA8[] __attribute__((aligned(8))) = {
    "bmp_stg_ele_bg"
};

const char *lbl_1_data_18CBC[] __attribute__((aligned(4))) = {
    "bmp_stg_fir_bg"
};

const char *lbl_1_data_18CD0[] __attribute__((aligned(8))) = {
    "bmp_stg_for_bg"
};

const char *lbl_1_data_18CE4[] __attribute__((aligned(4))) = {
    "bmp_stg_lig_bg"
};

const char *lbl_1_data_18CF8[] __attribute__((aligned(8))) = {
    "bmp_stg_met_bg"
};

const char *lbl_1_data_18D0C[] __attribute__((aligned(4))) = {
    "bmp_stg_mut_bg"
};

const char *lbl_1_data_18D20[] __attribute__((aligned(8))) = {
    "bmp_stg_por_bg"
};

const char *lbl_1_data_18D34[] __attribute__((aligned(4))) = {
    "bmp_stg_rai_bg"
};

const char *lbl_1_data_18D48[] __attribute__((aligned(8))) = {
    "bmp_stg_san_bg"
};

const char *lbl_1_data_18D5C[] __attribute__((aligned(4))) = {
    "bmp_stg_tow_bg"
};

const char *lbl_1_data_18FA0[] __attribute__((aligned(8))) = {
    "bmp_sto_900",
    "bmp_sto_accelon",
    "bmp_sto_arrow",
    "bmp_sto_arrow_02",
    "bmp_sto_asc",
    "bmp_sto_asc_02",
    "bmp_sto_asc_km",
    "bmp_sto_asc_kmh",
    "bmp_sto_asc_m",
    "bmp_sto_clear",
    "bmp_sto_count",
    "bmp_sto_danger",
    "bmp_sto_failed",
    "bmp_sto_flag",
    "bmp_sto_get",
    "bmp_sto_meter",
    "bmp_sto_meter_waku",
    "bmp_sto_mission",
    "bmp_sto_num",
    "bmp_sto_rest",
    "bmp_sto_skeleton",
    "bmp_sto_timeup",
    "bmp_sto_top",
    "bmp_sto_waku_b",
    "bmp_sto_waku_g",
    "bmp_sto_waku_r",
    "bmp_sto_waku_r_l",
    "bmp_sto_meter_line",
    "bmp_sto_waku_light",
    "bmp_sto_asc_2",
    "bmp_sto_asc_slash",
    "bmp_sto_data_waku",
    "bmp_sto_meter_shine",
    "bmp_sto_waku_01",
    "bmp_sto_window"
};

const char *lbl_1_data_19084[] __attribute__((aligned(4))) = {
    "bmp_view_area",
    "bmp_view_lap",
    "bmp_view_lap_num",
    "bmp_view_asc_record",
    "bmp_view_num"
};

const char **lbl_1_data_19098[188] __attribute__((aligned(8))) = {
    lbl_1_data_11BA8, lbl_1_data_11C3C, lbl_1_data_11DA8, lbl_1_data_11E24,
    lbl_1_data_11E44, lbl_1_data_11E58, lbl_1_data_11E70, lbl_1_data_11E84,
    lbl_1_data_11E98, lbl_1_data_11EB0, lbl_1_data_11EC4, lbl_1_data_11ED8,
    lbl_1_data_11EEC, lbl_1_data_11F00, lbl_1_data_11F18, lbl_1_data_11F2C,
    lbl_1_data_11F40, lbl_1_data_11F54, lbl_1_data_11F68, lbl_1_data_11F7C,
    lbl_1_data_11F94, lbl_1_data_11FAC, lbl_1_data_11FC0, lbl_1_data_11FD4,
    lbl_1_data_11FE8, lbl_1_data_11FFC, lbl_1_data_12010, lbl_1_data_12024,
    lbl_1_data_12038, lbl_1_data_1204C, lbl_1_data_12064, lbl_1_data_12078,
    lbl_1_data_1208C, lbl_1_data_120A0, lbl_1_data_120B4, lbl_1_data_120C8,
    lbl_1_data_120DC, lbl_1_data_120F0, lbl_1_data_12104, lbl_1_data_12118,
    lbl_1_data_1212C, lbl_1_data_12140, lbl_1_data_12154, lbl_1_data_12168,
    lbl_1_data_12180, lbl_1_data_12194, lbl_1_data_121B0, lbl_1_data_121CC,
    lbl_1_data_121E8, lbl_1_data_12204, lbl_1_data_12220, lbl_1_data_1223C,
    lbl_1_data_12258, lbl_1_data_12274, lbl_1_data_12290, lbl_1_data_122AC,
    lbl_1_data_122C8, lbl_1_data_122E4, lbl_1_data_12300, lbl_1_data_1231C,
    lbl_1_data_12338, lbl_1_data_12354, lbl_1_data_12370, lbl_1_data_1238C,
    lbl_1_data_123A4, lbl_1_data_123C0, lbl_1_data_123DC, lbl_1_data_123F4,
    lbl_1_data_12410, lbl_1_data_1242C, lbl_1_data_12448, lbl_1_data_12464,
    lbl_1_data_12480, lbl_1_data_1249C, lbl_1_data_124B8, lbl_1_data_124D4,
    lbl_1_data_124F0, lbl_1_data_1250C, lbl_1_data_12528, lbl_1_data_12544,
    lbl_1_data_12560, lbl_1_data_1257C, lbl_1_data_12598, lbl_1_data_125B4,
    lbl_1_data_125D0, lbl_1_data_125EC, lbl_1_data_12608, lbl_1_data_1265C,
    lbl_1_data_126AC, lbl_1_data_1270C, lbl_1_data_1276C, lbl_1_data_127CC,
    lbl_1_data_1281C, lbl_1_data_1287C, lbl_1_data_128CC, lbl_1_data_1292C,
    lbl_1_data_1298C, lbl_1_data_129DC, lbl_1_data_12A2C, lbl_1_data_12A7C,
    lbl_1_data_12ADC, lbl_1_data_12B3C, lbl_1_data_12B8C, lbl_1_data_12BDC,
    lbl_1_data_12C3C, lbl_1_data_12C9C, lbl_1_data_12CFC, lbl_1_data_12D4C,
    lbl_1_data_12DAC, lbl_1_data_12DFC, lbl_1_data_12E4C, lbl_1_data_12E9C,
    lbl_1_data_12EEC, lbl_1_data_12F4C, lbl_1_data_12F9C, lbl_1_data_12FFC,
    lbl_1_data_1305C, lbl_1_data_130AC, lbl_1_data_130FC, lbl_1_data_1315C,
    lbl_1_data_131AC, lbl_1_data_131FC, lbl_1_data_1325C, lbl_1_data_132AC,
    lbl_1_data_1330C, lbl_1_data_1336C, lbl_1_data_133BC, lbl_1_data_1341C,
    lbl_1_data_1347C, lbl_1_data_134DC, lbl_1_data_1352C, lbl_1_data_1425C,
    lbl_1_data_14648, lbl_1_data_14740, lbl_1_data_14C78, lbl_1_data_1501C,
    lbl_1_data_151B4, lbl_1_data_1550C, lbl_1_data_155DC, lbl_1_data_15600,
    lbl_1_data_156AC, lbl_1_data_15874, lbl_1_data_1591C, lbl_1_data_15A44,
    lbl_1_data_15BDC, lbl_1_data_15C9C, lbl_1_data_15D64, lbl_1_data_15E04,
    lbl_1_data_16538, lbl_1_data_166B4, lbl_1_data_16748, lbl_1_data_16C64,
    lbl_1_data_16ED0, lbl_1_data_17024, lbl_1_data_17374, lbl_1_data_17474,
    lbl_1_data_174FC, lbl_1_data_176B8, lbl_1_data_17B18, lbl_1_data_18168,
    lbl_1_data_18284, lbl_1_data_1872C, lbl_1_data_18840, lbl_1_data_18B14,
    lbl_1_data_18BB8, lbl_1_data_18BCC, lbl_1_data_18BE0, lbl_1_data_18BF4,
    lbl_1_data_18C08, lbl_1_data_18C1C, lbl_1_data_18C30, lbl_1_data_18C44,
    lbl_1_data_18C58, lbl_1_data_18C6C, lbl_1_data_18C80, lbl_1_data_18C94,
    lbl_1_data_18CA8, lbl_1_data_18CBC, lbl_1_data_18CD0, lbl_1_data_18CE4,
    lbl_1_data_18CF8, lbl_1_data_18D0C, lbl_1_data_18D20, lbl_1_data_18D34,
    lbl_1_data_18D48, lbl_1_data_18D5C, lbl_1_data_18FA0, lbl_1_data_19084,
};
