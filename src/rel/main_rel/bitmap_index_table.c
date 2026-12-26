/* Bitmap index lists, lookup table, bank IDs, and ".lz" suffix used by bitmap.c and game.c. */
#include "types.h"

u16 bitmap_com_image_ids[20] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0xFFFFU
};
u16 bitmap_adv_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_advac_image_ids[18] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0xFFFFU, 0x0000U
};
u16 bitmap_advgc_image_ids[4] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0xFFFFU};
u16 bitmap_cardt_arobin_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_bbull_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_bfalcon_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_bfang_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_cbear_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_custom_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_danc_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_darks_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_dclaw_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_fats_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_fsting_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_gfox_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_gpan_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_gstar_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_gtaxi_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_hhawk_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_hspeed_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_itiger_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_kmete_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_lwy_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_mgull_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_mhurr_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_mty_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_mwolf_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_nthun_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_pinks_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_prabbit_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_qmete_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_rainp_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_rgaze_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_rrock_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_sang_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_scarp_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_smoon_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_sphan_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_spira_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_srat_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_tnori_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_wboar_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_wcat_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_wgoose_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cardt_wwasp_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_arobin_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_bbull_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_bfalcon_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_bfang_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_cbear_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_danc_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_darks_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_dclaw_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_fats_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_fsting_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_gfox_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_gpan_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_gstar_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_gtaxi_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_hhawk_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_hspeed_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_itiger_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_kmete_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_lwy_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_mgull_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_mhurr_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_mty_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_mwolf_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_nthun_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_pinks_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_prabbit_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_qmete_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_rainp_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_rgaze_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_rrock_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_sang_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_scarp_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_smoon_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_sphan_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_spira_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_srat_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_tnori_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_wboar_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_wcat_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_wgoose_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_carname_wwasp_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_cha_arrow_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_baba_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_beastman_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_billy_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_blood_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_boss_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_clash_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_dai_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_daigoroh_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_digiboy_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_don_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_draq_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_ead_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_falcon_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_gazelle_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_gen_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_goma_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_gordon_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_goroh_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_guster_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_jack_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_james_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_jody_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_kate_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_leon_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_lily_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_michael_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_mrs_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_neelsen_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_octman_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_pico_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_pj_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_prisia_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_qqq_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_rex_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_roger_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_san_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_shadow_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_sherlock_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_shio_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_spade_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_stewart_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_tanaka_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_cha_zoda_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_compo_image_ids[212] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0x0031U, 0x0032U, 0x0033U,
    0x0034U, 0x0035U, 0x0036U, 0x0037U, 0x0038U, 0x0039U, 0x003AU, 0x003BU, 0x003CU, 0x003DU, 0x003EU, 0x003FU, 0x0040U,
    0x0041U, 0x0042U, 0x0043U, 0x0044U, 0x0045U, 0x0046U, 0x0047U, 0x0048U, 0x0049U, 0x004AU, 0x004BU, 0x004CU, 0x004DU,
    0x004EU, 0x004FU, 0x0050U, 0x0051U, 0x0052U, 0x0053U, 0x0054U, 0x0055U, 0x0056U, 0x0057U, 0x0058U, 0x0059U, 0x005AU,
    0x005BU, 0x005CU, 0x005DU, 0x005EU, 0x005FU, 0x0060U, 0x0061U, 0x0062U, 0x0063U, 0x0064U, 0x0065U, 0x0066U, 0x0067U,
    0x0068U, 0x0069U, 0x006AU, 0x006BU, 0x006CU, 0x006DU, 0x006EU, 0x006FU, 0x0070U, 0x0071U, 0x0072U, 0x0073U, 0x0074U,
    0x0075U, 0x0076U, 0x0077U, 0x0078U, 0x0079U, 0x007AU, 0x007BU, 0x007CU, 0x007DU, 0x007EU, 0x007FU, 0x0080U, 0x0081U,
    0x0082U, 0x0083U, 0x0084U, 0x0085U, 0x0086U, 0x0087U, 0x0088U, 0x0089U, 0x008AU, 0x008BU, 0x008CU, 0x008DU, 0x008EU,
    0x008FU, 0x0090U, 0x0091U, 0x0092U, 0x0093U, 0x0094U, 0x0095U, 0x0096U, 0x0097U, 0x0098U, 0x0099U, 0x009AU, 0x009BU,
    0x009CU, 0x009DU, 0x009EU, 0x009FU, 0x00A0U, 0x00A1U, 0x00A2U, 0x00A3U, 0x00A4U, 0x00A5U, 0x00A6U, 0x00A7U, 0x00A8U,
    0x00A9U, 0x00AAU, 0x00ABU, 0x00ACU, 0x00ADU, 0x00AEU, 0x00AFU, 0x00B0U, 0x00B1U, 0x00B2U, 0x00B3U, 0x00B4U, 0x00B5U,
    0x00B6U, 0x00B7U, 0x00B8U, 0x00B9U, 0x00BAU, 0x00BBU, 0x00BCU, 0x00BDU, 0x00BEU, 0x00BFU, 0x00C0U, 0x00C1U, 0x00C2U,
    0x00C3U, 0x00C4U, 0x00C5U, 0x00C6U, 0x00C7U, 0x00C8U, 0x00C9U, 0x00CAU, 0x00CBU, 0x00CCU, 0x00CDU, 0x00CEU, 0x00CFU,
    0x00D0U, 0x00D1U, 0xFFFFU, 0x0000U
};
u16 bitmap_conf_image_ids[10] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0xFFFFU
};
u16 bitmap_cus_image_ids[12] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0xFFFFU, 0x0000U
};
u16 bitmap_emb_image_ids[66] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0x0031U, 0x0032U, 0x0033U,
    0x0034U, 0x0035U, 0x0036U, 0x0037U, 0x0038U, 0x0039U, 0x003AU, 0x003BU, 0x003CU, 0x003DU, 0x003EU, 0x003FU, 0xFFFFU, 0x0000U
};
u16 bitmap_end_image_ids[44] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0xFFFFU, 0x0000U
};
u16 bitmap_face_image_ids[14] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0xFFFFU, 0x0000U
};
u16 bitmap_gar_image_ids[44] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0xFFFFU
};
u16 bitmap_gov_image_ids[4] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0xFFFFU, 0x0000U};
u16 bitmap_gra_image_ids[4] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0xFFFFU, 0x0000U};
u16 bitmap_int_image_ids[12] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0xFFFFU, 0x0000U
};
u16 bitmap_item_image_ids[24] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0xFFFFU, 0x0000U
};
u16 bitmap_logo_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0xFFFFU};
u16 bitmap_name_image_ids[16] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0xFFFFU
};
u16 bitmap_opt_image_ids[20] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0xFFFFU
};
u16 bitmap_pas_image_ids[8] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0xFFFFU};
u16 bitmap_pil_image_ids[10] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0xFFFFU
};
u16 bitmap_pro_image_ids[8] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0xFFFFU};
u16 bitmap_rac_image_ids[92] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0x0031U, 0x0032U, 0x0033U,
    0x0034U, 0x0035U, 0x0036U, 0x0037U, 0x0038U, 0x0039U, 0x003AU, 0x003BU, 0x003CU, 0x003DU, 0x003EU, 0x003FU, 0x0040U,
    0x0041U, 0x0042U, 0x0043U, 0x0044U, 0x0045U, 0x0046U, 0x0047U, 0x0048U, 0x0049U, 0x004AU, 0x004BU, 0x004CU, 0x004DU,
    0x004EU, 0x004FU, 0x0050U, 0x0051U, 0x0052U, 0x0053U, 0x0054U, 0x0055U, 0x0056U, 0x0057U, 0x0058U, 0x0059U, 0x005AU, 0xFFFFU
};
u16 bitmap_rank_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_rep_image_ids[10] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0xFFFFU, 0x0000U
};
u16 bitmap_res_image_ids[64] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0x0031U, 0x0032U, 0x0033U,
    0x0034U, 0x0035U, 0x0036U, 0x0037U, 0x0038U, 0x0039U, 0x003AU, 0x003BU, 0x003CU, 0x003DU, 0x003EU, 0xFFFFU
};
u16 bitmap_resac_image_ids[20] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0xFFFFU, 0x0000U
};
u16 bitmap_resgc_image_ids[16] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0xFFFFU, 0x0000U
};
u16 bitmap_sel_image_ids[40] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U, 0xFFFFU
};
u16 bitmap_sel1p_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0xFFFFU, 0x0000U};
u16 bitmap_sel1w_image_ids[6] __attribute__((aligned(4))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0xFFFFU};
u16 bitmap_sel4p_image_ids[20] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0xFFFFU
};
u16 bitmap_selac_image_ids[48] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0xFFFFU, 0x0000U
};
u16 bitmap_selaf_image_ids[68] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0x0031U, 0x0032U, 0x0033U,
    0x0034U, 0x0035U, 0x0036U, 0x0037U, 0x0038U, 0x0039U, 0x003AU, 0x003BU, 0x003CU, 0x003DU, 0x003EU, 0x003FU, 0x0040U,
    0x0041U, 0x0042U, 0xFFFFU
};
u16 bitmap_selfa_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_selgf_image_ids[50] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0x0025U, 0x0026U,
    0x0027U, 0x0028U, 0x0029U, 0x002AU, 0x002BU, 0x002CU, 0x002DU, 0x002EU, 0x002FU, 0x0030U, 0xFFFFU
};
u16 bitmap_selta_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0xFFFFU};
u16 bitmap_shop_image_ids[38] __attribute__((aligned(4))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0x0023U, 0x0024U, 0xFFFFU
};
u16 bitmap_sstg_sto01_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto02_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto03_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto04_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto05_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto06_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto07_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto08_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_sstg_sto09_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_big_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_cas_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_com_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_ele_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_fir_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_for_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_lig_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_met_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_mut_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_por_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_rai_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_san_image_ids[2] __attribute__((aligned(8))) = {0x0000U, 0xFFFFU};
u16 bitmap_stg_tow_image_ids[2] __attribute__((aligned(4))) = {0x0000U, 0xFFFFU};
u16 bitmap_sto_image_ids[36] __attribute__((aligned(8))) = {
    0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0x0005U, 0x0006U, 0x0007U, 0x0008U, 0x0009U, 0x000AU, 0x000BU, 0x000CU,
    0x000DU, 0x000EU, 0x000FU, 0x0010U, 0x0011U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0016U, 0x0017U, 0x0018U, 0x0019U,
    0x001AU, 0x001BU, 0x001CU, 0x001DU, 0x001EU, 0x001FU, 0x0020U, 0x0021U, 0x0022U, 0xFFFFU
};
u16 bitmap_view_image_ids[6] __attribute__((aligned(8))) = {0x0000U, 0x0001U, 0x0002U, 0x0003U, 0x0004U, 0xFFFFU};

u16 *bitmap_image_ids[188] __attribute__((aligned(4))) = {
    bitmap_com_image_ids, bitmap_adv_image_ids, bitmap_advac_image_ids, bitmap_advgc_image_ids,
    bitmap_cardt_arobin_image_ids, bitmap_cardt_bbull_image_ids, bitmap_cardt_bfalcon_image_ids, bitmap_cardt_bfang_image_ids,
    bitmap_cardt_cbear_image_ids, bitmap_cardt_custom_image_ids, bitmap_cardt_danc_image_ids, bitmap_cardt_darks_image_ids,
    bitmap_cardt_dclaw_image_ids, bitmap_cardt_fats_image_ids, bitmap_cardt_fsting_image_ids, bitmap_cardt_gfox_image_ids,
    bitmap_cardt_gpan_image_ids, bitmap_cardt_gstar_image_ids, bitmap_cardt_gtaxi_image_ids, bitmap_cardt_hhawk_image_ids,
    bitmap_cardt_hspeed_image_ids, bitmap_cardt_itiger_image_ids, bitmap_cardt_kmete_image_ids, bitmap_cardt_lwy_image_ids,
    bitmap_cardt_mgull_image_ids, bitmap_cardt_mhurr_image_ids, bitmap_cardt_mty_image_ids, bitmap_cardt_mwolf_image_ids,
    bitmap_cardt_nthun_image_ids, bitmap_cardt_pinks_image_ids, bitmap_cardt_prabbit_image_ids, bitmap_cardt_qmete_image_ids,
    bitmap_cardt_rainp_image_ids, bitmap_cardt_rgaze_image_ids, bitmap_cardt_rrock_image_ids, bitmap_cardt_sang_image_ids,
    bitmap_cardt_scarp_image_ids, bitmap_cardt_smoon_image_ids, bitmap_cardt_sphan_image_ids, bitmap_cardt_spira_image_ids,
    bitmap_cardt_srat_image_ids, bitmap_cardt_tnori_image_ids, bitmap_cardt_wboar_image_ids, bitmap_cardt_wcat_image_ids,
    bitmap_cardt_wgoose_image_ids, bitmap_cardt_wwasp_image_ids, bitmap_carname_arobin_image_ids, bitmap_carname_bbull_image_ids,
    bitmap_carname_bfalcon_image_ids, bitmap_carname_bfang_image_ids, bitmap_carname_cbear_image_ids, bitmap_carname_danc_image_ids,
    bitmap_carname_darks_image_ids, bitmap_carname_dclaw_image_ids, bitmap_carname_fats_image_ids, bitmap_carname_fsting_image_ids,
    bitmap_carname_gfox_image_ids, bitmap_carname_gpan_image_ids, bitmap_carname_gstar_image_ids, bitmap_carname_gtaxi_image_ids,
    bitmap_carname_hhawk_image_ids, bitmap_carname_hspeed_image_ids, bitmap_carname_itiger_image_ids, bitmap_carname_kmete_image_ids,
    bitmap_carname_lwy_image_ids, bitmap_carname_mgull_image_ids, bitmap_carname_mhurr_image_ids, bitmap_carname_mty_image_ids,
    bitmap_carname_mwolf_image_ids, bitmap_carname_nthun_image_ids, bitmap_carname_pinks_image_ids, bitmap_carname_prabbit_image_ids,
    bitmap_carname_qmete_image_ids, bitmap_carname_rainp_image_ids, bitmap_carname_rgaze_image_ids, bitmap_carname_rrock_image_ids,
    bitmap_carname_sang_image_ids, bitmap_carname_scarp_image_ids, bitmap_carname_smoon_image_ids, bitmap_carname_sphan_image_ids,
    bitmap_carname_spira_image_ids, bitmap_carname_srat_image_ids, bitmap_carname_tnori_image_ids, bitmap_carname_wboar_image_ids,
    bitmap_carname_wcat_image_ids, bitmap_carname_wgoose_image_ids, bitmap_carname_wwasp_image_ids, bitmap_cha_arrow_image_ids,
    bitmap_cha_baba_image_ids, bitmap_cha_beastman_image_ids, bitmap_cha_billy_image_ids, bitmap_cha_blood_image_ids,
    bitmap_cha_boss_image_ids, bitmap_cha_clash_image_ids, bitmap_cha_dai_image_ids, bitmap_cha_daigoroh_image_ids,
    bitmap_cha_digiboy_image_ids, bitmap_cha_don_image_ids, bitmap_cha_draq_image_ids, bitmap_cha_ead_image_ids,
    bitmap_cha_falcon_image_ids, bitmap_cha_gazelle_image_ids, bitmap_cha_gen_image_ids, bitmap_cha_goma_image_ids,
    bitmap_cha_gordon_image_ids, bitmap_cha_goroh_image_ids, bitmap_cha_guster_image_ids, bitmap_cha_jack_image_ids,
    bitmap_cha_james_image_ids, bitmap_cha_jody_image_ids, bitmap_cha_kate_image_ids, bitmap_cha_leon_image_ids,
    bitmap_cha_lily_image_ids, bitmap_cha_michael_image_ids, bitmap_cha_mrs_image_ids, bitmap_cha_neelsen_image_ids,
    bitmap_cha_octman_image_ids, bitmap_cha_pico_image_ids, bitmap_cha_pj_image_ids, bitmap_cha_prisia_image_ids,
    bitmap_cha_qqq_image_ids, bitmap_cha_rex_image_ids, bitmap_cha_roger_image_ids, bitmap_cha_san_image_ids,
    bitmap_cha_shadow_image_ids, bitmap_cha_sherlock_image_ids, bitmap_cha_shio_image_ids, bitmap_cha_spade_image_ids,
    bitmap_cha_stewart_image_ids, bitmap_cha_tanaka_image_ids, bitmap_cha_zoda_image_ids, bitmap_compo_image_ids,
    bitmap_conf_image_ids, bitmap_cus_image_ids, bitmap_emb_image_ids, bitmap_end_image_ids,
    bitmap_face_image_ids, bitmap_gar_image_ids, bitmap_gov_image_ids, bitmap_gra_image_ids,
    bitmap_int_image_ids, bitmap_item_image_ids, bitmap_logo_image_ids, bitmap_name_image_ids,
    bitmap_opt_image_ids, bitmap_pas_image_ids, bitmap_pil_image_ids, bitmap_pro_image_ids,
    bitmap_rac_image_ids, bitmap_rank_image_ids, bitmap_rep_image_ids, bitmap_res_image_ids,
    bitmap_resac_image_ids, bitmap_resgc_image_ids, bitmap_sel_image_ids, bitmap_sel1p_image_ids,
    bitmap_sel1w_image_ids, bitmap_sel4p_image_ids, bitmap_selac_image_ids, bitmap_selaf_image_ids,
    bitmap_selfa_image_ids, bitmap_selgf_image_ids, bitmap_selta_image_ids, bitmap_shop_image_ids,
    bitmap_sstg_sto01_image_ids, bitmap_sstg_sto02_image_ids, bitmap_sstg_sto03_image_ids, bitmap_sstg_sto04_image_ids,
    bitmap_sstg_sto05_image_ids, bitmap_sstg_sto06_image_ids, bitmap_sstg_sto07_image_ids, bitmap_sstg_sto08_image_ids,
    bitmap_sstg_sto09_image_ids, bitmap_stg_big_image_ids, bitmap_stg_cas_image_ids, bitmap_stg_com_image_ids,
    bitmap_stg_ele_image_ids, bitmap_stg_fir_image_ids, bitmap_stg_for_image_ids, bitmap_stg_lig_image_ids,
    bitmap_stg_met_image_ids, bitmap_stg_mut_image_ids, bitmap_stg_por_image_ids, bitmap_stg_rai_image_ids,
    bitmap_stg_san_image_ids, bitmap_stg_tow_image_ids, bitmap_sto_image_ids, bitmap_view_image_ids,
};

u32 bitmap_chara_by_chara_id[44] __attribute__((aligned(4))) = {
    0x65U, 0x6DU, 0x80U, 0x58U, 0x69U, 0x75U, 0x64U, 0x74U,
    0x63U, 0x6CU, 0x5AU, 0x6EU, 0x82U, 0x6BU, 0x79U, 0x68U,
    0x6AU, 0x59U, 0x6FU, 0x57U, 0x72U, 0x7EU, 0x73U, 0x71U,
    0x5BU, 0x81U, 0x62U, 0x7AU, 0x5DU, 0x7CU, 0x5CU, 0x61U,
    0x60U, 0x5EU, 0x7FU, 0x5FU, 0x77U, 0x70U, 0x76U, 0x78U,
    0x7DU, 0x67U, 0x7BU, 0x66U,
};

char bitmap_str_lz[4] __attribute__((aligned(4))) = ".lz";
