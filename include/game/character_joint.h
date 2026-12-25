#ifndef GAME_CHARACTER_JOINT_H
#define GAME_CHARACTER_JOINT_H

/*
 * Joint numbers of the character skeletons, with the names the retail .skl files give them (motion/<name>.skl and
 * motion/<name>_face.skl). The first 28 body joints are the same for every character; the ones with a tail or extra arms
 * add theirs behind them. The joint lists of rob.c hold the same numbers.
 */
enum {
    BODY_JOINT_C_HARA = 0,     /* belly */
    BODY_JOINT_C_MUNE,         /* chest */
    BODY_JOINT_L_MUNE,         /* chest */
    BODY_JOINT_C_KUBI,         /* neck */
    BODY_JOINT_L_KUBI,         /* neck */
    BODY_JOINT_K_KAO,          /* face */
    BODY_JOINT_K_WAKI_L,       /* armpit */
    BODY_JOINT_C_KATA_L,       /* shoulder */
    BODY_JOINT_UDE_L,          /* arm */
    BODY_JOINT_L_TE_L,         /* hand */
    BODY_JOINT_K_TE_L,         /* hand */
    BODY_JOINT_K_WAKI_R,       /* armpit */
    BODY_JOINT_C_KATA_R,       /* shoulder */
    BODY_JOINT_UDE_R,          /* arm */
    BODY_JOINT_L_TE_R,         /* hand */
    BODY_JOINT_K_TE_R,         /* hand */
    BODY_JOINT_C_KOSI,         /* hips */
    BODY_JOINT_L_KOSI,         /* hips */
    BODY_JOINT_C_MOMO_R,       /* thigh */
    BODY_JOINT_SUNE_R,         /* shin */
    BODY_JOINT_L_ASI_R,        /* foot */
    BODY_JOINT_K_ASI_R,        /* foot */
    BODY_JOINT_K_TOE_R,        /* toes */
    BODY_JOINT_C_MOMO_L,       /* thigh */
    BODY_JOINT_SUNE_L,         /* shin */
    BODY_JOINT_L_ASI_L,        /* foot */
    BODY_JOINT_K_ASI_L,        /* foot */
    BODY_JOINT_K_TOE_L         /* toes */
};

/*
 * The lip and eye skeletons hold two parts of the face again: the lip skeleton starts like the face one, and joint n of the
 * eyes is joint n + FACE_TO_EYE_JOINT of the face.
 */
enum {
    FACE_JOINT_FACE = 0,
    FACE_JOINT_AGO_B,
    FACE_JOINT_SC_B_RIP_L,
    FACE_JOINT_B_RIP_L_A,
    FACE_JOINT_B_RIP_L_B,
    FACE_JOINT_B_RIP_L_C,
    FACE_JOINT_SC_B_RIP_R,
    FACE_JOINT_B_RIP_R_A,
    FACE_JOINT_B_RIP_R_B,
    FACE_JOINT_B_RIP_R_C,
    FACE_JOINT_AGO_U,
    FACE_JOINT_SC_U_RIP_L,
    FACE_JOINT_U_RIP_L_A,
    FACE_JOINT_U_RIP_L_B,
    FACE_JOINT_U_RIP_L_C,
    FACE_JOINT_SC_U_RIP_R,
    FACE_JOINT_U_RIP_R_A,
    FACE_JOINT_U_RIP_R_B,
    FACE_JOINT_U_RIP_R_C,
    FACE_JOINT_MAYU,
    FACE_JOINT_SC_MAYU_R,
    FACE_JOINT_MAYU_R_A,
    FACE_JOINT_MAYU_R_B,
    FACE_JOINT_MAYU_R_C,
    FACE_JOINT_SC_MAYU_L,
    FACE_JOINT_MAYU_L_A,
    FACE_JOINT_MAYU_L_B,
    FACE_JOINT_MAYU_L_C,
    FACE_JOINT_MABUTA_U,
    FACE_JOINT_SC_MABUTA_U_L,
    FACE_JOINT_MABUTA_U_L_A,
    FACE_JOINT_MABUTA_U_L_B,
    FACE_JOINT_MABUTA_U_L_C,
    FACE_JOINT_SC_MABUTA_U_R,
    FACE_JOINT_MABUTA_U_R_A,
    FACE_JOINT_MABUTA_U_R_B,
    FACE_JOINT_MABUTA_U_R_C,
    FACE_JOINT_MABUTA_B,
    FACE_JOINT_SC_MABUTA_B_L,
    FACE_JOINT_MABUTA_B_L_A,
    FACE_JOINT_MABUTA_B_L_B,
    FACE_JOINT_MABUTA_B_L_C,
    FACE_JOINT_SC_MABUTA_B_R,
    FACE_JOINT_MABUTA_B_R_A,
    FACE_JOINT_MABUTA_B_R_B,
    FACE_JOINT_MABUTA_B_R_C,
    FACE_JOINT_EYE,
    FACE_JOINT_EYE_R,
    FACE_JOINT_EYE_L
};
#define FACE_TO_EYE_JOINT (FACE_JOINT_MABUTA_U - 1)

#endif
