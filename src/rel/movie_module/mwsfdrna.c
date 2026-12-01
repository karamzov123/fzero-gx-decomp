#include "sofdec/mwply.h"

/* mwsfdrna.c (CRI MWPLY): output volume and pan. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

extern int fn_12_219E8(SfdHandle *sfd);                        /* SFD_GetOutVol */
extern void fn_12_21A64(SfdHandle *sfd, int volume);           /* SFD_SetOutVol */
extern int fn_12_21AE4(SfdHandle *sfd, int channel);           /* SFD_GetOutPan */
extern void fn_12_21B70(SfdHandle *sfd, int channel, int pan); /* SFD_SetOutPan */

/* MWSFRNA_SetOutVol */
void fn_12_34198(MwsPlayer *player, int volume) {
    fn_12_21A64(player->sfd, volume);
}

/* MWSFRNA_GetOutVol */
int fn_12_34174(MwsPlayer *player) {
    return fn_12_219E8(player->sfd);
}

/* MWSFRNA_SetOutPan */
void fn_12_34150(MwsPlayer *player, int channel, int pan) {
    fn_12_21B70(player->sfd, channel, pan);
}

/* MWSFRNA_GetOutPan */
int fn_12_3412C(MwsPlayer *player, int channel) {
    return fn_12_21AE4(player->sfd, channel);
}
