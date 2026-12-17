#include "sofdec/mwply.h"

/* mwsfdrna.c (CRI MWPLY): output volume and pan. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

extern int SFD_GetOutVol(SfdHandle *sfd);                        /* SFD_GetOutVol */
extern void SFD_SetOutVol(SfdHandle *sfd, int volume);           /* SFD_SetOutVol */
extern int SFD_GetOutPan(SfdHandle *sfd, int channel);           /* SFD_GetOutPan */
extern void SFD_SetOutPan(SfdHandle *sfd, int channel, int pan); /* SFD_SetOutPan */

void MWSFRNA_SetOutVol(MwsPlayer *player, int volume) {
    SFD_SetOutVol(player->sfd, volume);
}

int MWSFRNA_GetOutVol(MwsPlayer *player) {
    return SFD_GetOutVol(player->sfd);
}

void MWSFRNA_SetOutPan(MwsPlayer *player, int channel, int pan) {
    SFD_SetOutPan(player->sfd, channel, pan);
}

int MWSFRNA_GetOutPan(MwsPlayer *player, int channel) {
    return SFD_GetOutPan(player->sfd, channel);
}
