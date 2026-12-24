#include "sofdec/sfd_lib.h"
#include "sofdec/mwply.h"

/* mwsfdrna.c (CRI MWPLY): output volume and pan. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */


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
