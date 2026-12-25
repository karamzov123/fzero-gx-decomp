/* Built-in machine name strings and 41-entry MachineParameterRecord table. */
#include "types.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/globals.h"


/* 32-byte aligned in every region: PAL leaves 8 bytes after burner.c for it. */
char car_param_str_red_gazelle[12] __attribute__((aligned(32))) = "Red Gazelle";

char car_param_str_white_cat[10] __attribute__((aligned(4))) = "White Cat";

char car_param_str_golden_fox[11] __attribute__((aligned(8))) = "Golden Fox";

char car_param_str_iron_tiger[11] __attribute__((aligned(4))) = "Iron Tiger";

char car_param_str_fire_stingray[14] __attribute__((aligned(8))) = "Fire Stingray";

char car_param_str_wild_goose[11] __attribute__((aligned(8))) = "Wild Goose";

char car_param_str_blue_falcon[12] __attribute__((aligned(4))) = "Blue Falcon";

char car_param_str_deep_claw[10] __attribute__((aligned(8))) = "Deep Claw";

char car_param_str_great_star[11] __attribute__((aligned(4))) = "Great Star";

char car_param_str_little_wyvern[14] __attribute__((aligned(8))) = "Little Wyvern";

char car_param_str_mad_wolf[9] __attribute__((aligned(8))) = "Mad Wolf";

char car_param_str_super_piranha[14] __attribute__((aligned(4))) = "Super Piranha";

char car_param_str_death_anchor[13] __attribute__((aligned(4))) = "Death Anchor";

char car_param_str_astro_robin[12] __attribute__((aligned(4))) = "Astro Robin";

char car_param_str_big_fang[9] __attribute__((aligned(8))) = "Big Fang";

char car_param_str_sonic_phantom[14] __attribute__((aligned(4))) = "Sonic Phantom";

char car_param_str_green_panther[14] __attribute__((aligned(4))) = "Green Panther";

char car_param_str_hyper_speeder[14] __attribute__((aligned(4))) = "Hyper Speeder";

char car_param_str_space_angler[13] __attribute__((aligned(4))) = "Space Angler";

char car_param_str_king_meteor[12] __attribute__((aligned(4))) = "King Meteor";

char car_param_str_queen_meteor[13] __attribute__((aligned(8))) = "Queen Meteor";

char car_param_str_twin_noritta[13] __attribute__((aligned(8))) = "Twin Noritta";

char car_param_str_night_thunder[14] __attribute__((aligned(8))) = "Night Thunder";

char car_param_str_wild_boar[10] __attribute__((aligned(8))) = "Wild Boar";

char car_param_str_blood_hawk[11] __attribute__((aligned(4))) = "Blood Hawk";

char car_param_str_wonder_wasp[12] __attribute__((aligned(8))) = "Wonder Wasp";

char car_param_str_mighty_typhoon[15] __attribute__((aligned(4))) = "Mighty Typhoon";

char car_param_str_mighty_hurricane[17] __attribute__((aligned(4))) = "Mighty Hurricane";

char car_param_str_crazy_bear[11] __attribute__((aligned(8))) = "Crazy Bear";

char car_param_str_black_bull[11] __attribute__((aligned(4))) = "Black Bull";

char car_param_str_dark_schneider[15] __attribute__((aligned(8))) = "Dark Schneider";

char car_param_str_fat_shark[10] __attribute__((aligned(8))) = "Fat Shark";

char car_param_str_cosmic_dolphin[15] __attribute__((aligned(4))) = "Cosmic Dolphin";

char car_param_str_pink_spider[12] __attribute__((aligned(4))) = "Pink Spider";

char car_param_str_magic_seagull[14] __attribute__((aligned(8))) = "Magic Seagull";

char car_param_str_silver_rat[11] __attribute__((aligned(8))) = "Silver Rat";

char car_param_str_spark_moon[11] __attribute__((aligned(4))) = "Spark Moon";

char car_param_str_bunny_flash[12] __attribute__((aligned(8))) = "Bunny Flash";

char car_param_str_groovy_taxi[12] __attribute__((aligned(4))) = "Groovy Taxi";

char car_param_str_rolling_turtle[15] __attribute__((aligned(8))) = "Rolling Turtle";

char car_param_str_rainbow_phoenix[16] __attribute__((aligned(8))) = "Rainbow Phoenix";

u8 machine_table_pad_1[8] __attribute__((aligned(8))) = {0};

MachineParameterTable machine_parameters __attribute__((aligned(8))) = {
    {
    {
        car_param_str_red_gazelle, 1330.0f,
        0.5f, 0.198f, 0.51f, 0.15f, 0.12f, 1.8f, 175.0f, 15.0f, 30.0f, 0.0f, 0.5f, 13.3f, 1.8f, 0.036f, 0.01f, 1.3f,
        2, 2, {0, 0}, 1.0f, 0.4f,
        {{0.7f, 0.0f, -1.8f}, {-0.7f, 0.0f, -1.8f}, {0.9f, 0.0f, 1.8f}, {-0.9f, 0.0f, 1.8f}},
        {{0.9f, -0.1f, -2.0f}, {-0.9f, -0.1f, -2.0f}, {1.1f, -0.1f, 2.0f}, {-1.1f, -0.1f, 2.0f}},
    },
    {
        car_param_str_white_cat, 1150.0f,
        0.45f, 0.14f, 4.5f, 0.32f, 0.008f, 1.75f, 130.0f, 20.0f, 30.0f, 0.0f, 0.8f, 12.8f, 1.7f, 0.01f, 0.01f, 1.0f,
        3, 3, {0, 0}, 0.9f, 1.0f,
        {{0.8f, 0.0f, -1.6f}, {-0.8f, 0.0f, -1.6f}, {0.8f, 0.0f, 1.6f}, {-0.8f, 0.0f, 1.6f}},
        {{1.0f, -0.1f, -1.8f}, {-1.0f, -0.1f, -1.8f}, {1.0f, -0.1f, 1.8f}, {-1.0f, -0.1f, 1.8f}},
    },
    {
        car_param_str_golden_fox, 1420.0f,
        0.6f, 0.13f, 0.6f, 0.1f, 0.06f, 1.3f, 120.0f, 20.0f, 17.0f, 10.0f, 0.8f, 13.5f, 1.8f, 0.014f, 0.01f, 1.1f,
        7, 2, {0, 0}, 1.0f, 0.8f,
        {{0.9f, 0.0f, -1.6f}, {-0.9f, 0.0f, -1.6f}, {0.9f, 0.0f, 1.5f}, {-0.9f, 0.0f, 1.5f}},
        {{1.1f, -0.1f, -1.8f}, {-1.1f, -0.1f, -1.8f}, {1.1f, -0.1f, 1.7f}, {-1.1f, -0.1f, 1.7f}},
    },
    {
        car_param_str_iron_tiger, 1780.0f,
        0.45f, 0.14f, 0.69f, 0.15f, 0.12f, 0.4f, 170.0f, 30.0f, 28.0f, 17.0f, 0.75f, 13.9f, 1.5f, 0.015f, 0.01f, 0.8f,
        1, 2, {0, 0}, 0.9f, 1.2f,
        {{1.1f, 0.0f, -1.6f}, {-1.1f, 0.0f, -1.6f}, {1.1f, 0.0f, 1.8f}, {-1.1f, 0.0f, 1.8f}},
        {{1.3f, -0.1f, -1.8f}, {-1.3f, -0.1f, -1.8f}, {1.3f, -0.1f, 2.0f}, {-1.3f, -0.1f, 2.0f}},
    },
    {
        car_param_str_fire_stingray, 1960.0f,
        0.3f, 0.15f, 0.8f, 0.2f, 0.1f, 0.7f, 155.0f, 25.0f, 35.0f, 15.0f, 0.7f, 14.2f, 1.7f, 0.04f, 0.01f, 0.8f,
        1, 2, {0, 0}, 0.7f, 0.9f,
        {{1.0f, 0.0f, -1.7f}, {-1.0f, 0.0f, -1.7f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.2f, -0.1f, -1.9f}, {-1.2f, -0.1f, -1.9f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_wild_goose, 1620.0f,
        0.43f, 0.1f, 0.65f, 0.1f, 0.14f, 0.9f, 165.0f, 15.0f, 18.0f, 28.0f, 0.7f, 12.7f, 1.1f, 0.03f, 0.01f, 0.4f,
        2, 1, {0, 0}, 1.5f, 1.0f,
        {{1.0f, 0.0f, -1.9f}, {-1.0f, 0.0f, -1.9f}, {1.0f, 0.0f, 1.8f}, {-1.0f, 0.0f, 1.8f}},
        {{1.2f, -0.1f, -2.1f}, {-1.2f, -0.1f, -2.1f}, {1.2f, -0.1f, 2.0f}, {-1.2f, -0.1f, 2.0f}},
    },
    {
        car_param_str_blue_falcon, 1260.0f,
        0.45f, 0.1f, 0.47f, 0.2f, 0.12f, 0.4f, 145.0f, 20.0f, 35.0f, 10.0f, 0.7f, 14.0f, 1.5f, 0.02f, 0.01f, 0.85f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.1f, 0.0f, 1.7f}, {-1.1f, 0.0f, 1.7f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.3f, -0.1f, 1.9f}, {-1.3f, -0.1f, 1.9f}},
    },
    {
        car_param_str_deep_claw, 990.0f,
        0.4f, 0.1f, 0.6f, 0.3f, 0.06f, 0.5f, 90.0f, 25.0f, 30.0f, 10.0f, 0.75f, 12.3f, 1.6f, 0.02f, 0.01f, 0.9f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_great_star, 1870.0f,
        0.61f, 0.12f, 0.6f, 0.16f, 0.07f, 0.9f, 140.0f, 35.0f, 40.0f, 10.0f, 0.5f, 13.6f, 1.55f, 0.03f, 0.01f, 1.3f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{1.1f, 0.0f, -1.6f}, {-1.1f, 0.0f, -1.6f}, {1.1f, 0.0f, 1.6f}, {-1.1f, 0.0f, 1.6f}},
        {{1.3f, -0.1f, -1.8f}, {-1.3f, -0.1f, -1.8f}, {1.3f, -0.1f, 1.8f}, {-1.3f, -0.1f, 1.8f}},
    },
    {
        car_param_str_little_wyvern, 1390.0f,
        0.45f, 0.13f, 0.55f, 0.17f, 0.14f, 0.65f, 160.0f, 35.0f, 20.0f, 12.0f, 0.78f, 14.0f, 1.3f, 0.015f, 0.01f, 1.0f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.6f}, {-0.8f, 0.0f, -1.6f}, {1.0f, 0.0f, 1.8f}, {-1.0f, 0.0f, 1.8f}},
        {{1.0f, -0.1f, -1.8f}, {-1.0f, -0.1f, -1.8f}, {1.2f, -0.1f, 2.0f}, {-1.2f, -0.1f, 2.0f}},
    },
    {
        car_param_str_mad_wolf, 1490.0f,
        0.42f, 0.13f, 0.66f, 0.11f, 0.11f, 1.9f, 155.0f, 20.0f, 18.0f, 27.0f, 0.4f, 13.7f, 1.2f, 0.038f, 0.01f, 0.8f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{1.0f, 0.0f, -1.5f}, {-1.0f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.6f}, {-1.0f, 0.0f, 1.6f}},
        {{1.2f, -0.1f, -1.7f}, {-1.2f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.8f}, {-1.2f, -0.1f, 1.8f}},
    },
    {
        car_param_str_super_piranha, 1010.0f,
        0.53f, 0.18f, 0.7f, 0.24f, 0.12f, 1.6f, 146.0f, 20.0f, 30.0f, 23.0f, 0.4f, 13.6f, 1.25f, 0.039f, 0.01f, 0.9f,
        3, 2, {0, 0}, 1.0f, 1.0f,
        {{0.7f, 0.0f, -1.3f}, {-0.7f, 0.0f, -1.3f}, {0.8f, 0.0f, 1.3f}, {-0.8f, 0.0f, 1.3f}},
        {{0.9f, -0.1f, -1.5f}, {-0.9f, -0.1f, -1.5f}, {1.0f, -0.1f, 1.5f}, {-1.0f, -0.1f, 1.5f}},
    },
    {
        car_param_str_death_anchor, 1620.0f,
        0.38f, 0.14f, 0.3f, 0.18f, 0.21f, 1.0f, 180.0f, 35.0f, 36.0f, 8.0f, 0.95f, 14.7f, 1.68f, 0.021f, 0.01f, 1.2f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{1.0f, 0.0f, -1.8f}, {-1.0f, 0.0f, -1.8f}, {1.0f, 0.0f, 1.6f}, {-1.0f, 0.0f, 1.6f}},
        {{1.2f, -0.1f, -2.0f}, {-1.2f, -0.1f, -2.0f}, {1.2f, -0.1f, 1.8f}, {-1.2f, -0.1f, 1.8f}},
    },
    {
        car_param_str_astro_robin, 1050.0f,
        0.65f, 0.21f, 0.7f, 0.07f, 0.087f, 1.3f, 123.0f, 20.0f, 20.0f, 15.0f, 1.0f, 18.0f, 1.5f, 0.035f, 0.01f, 0.9f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.7f}, {-1.0f, 0.0f, 1.7f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.9f}, {-1.2f, -0.1f, 1.9f}},
    },
    {
        car_param_str_big_fang, 1520.0f,
        0.31f, 0.22f, 0.525f, 0.2f, 0.1f, 1.0f, 153.0f, 20.0f, 25.0f, 15.0f, 0.44f, 14.5f, 1.65f, 0.04f, 0.01f, 0.9f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.4f}, {-0.8f, 0.0f, -1.4f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.6f}, {-1.0f, -0.1f, -1.6f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_sonic_phantom, 1010.0f,
        0.38f, 0.14f, 0.25f, 0.12f, 0.22f, 0.9f, 140.0f, 30.0f, 30.0f, 5.0f, 0.8f, 13.6f, 1.7f, 0.014f, 0.01f, 1.0f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.9f, 0.0f, -1.7f}, {-0.9f, 0.0f, -1.7f}, {0.9f, 0.0f, 1.7f}, {-0.9f, 0.0f, 1.7f}},
        {{1.1f, -0.1f, -1.9f}, {-1.1f, -0.1f, -1.9f}, {1.1f, -0.1f, 1.9f}, {-1.1f, -0.1f, 1.9f}},
    },
    {
        car_param_str_green_panther, 2060.0f,
        0.7f, 0.17f, 0.565f, 0.12f, 0.06f, 1.05f, 160.0f, 30.0f, 20.0f, 15.0f, 0.7f, 13.3f, 1.8f, 0.02f, 0.01f, 0.5f,
        4, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.4f}, {-0.8f, 0.0f, -1.4f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.6f}, {-1.0f, -0.1f, -1.6f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_hyper_speeder, 1460.0f,
        0.33f, 0.2f, 0.9f, 0.15f, 0.2f, 0.9f, 155.0f, 60.0f, 16.0f, 25.0f, 0.55f, 17.5f, 1.7f, 0.02f, 0.01f, 0.9f,
        1, 2, {0, 0}, 0.9f, 1.0f,
        {{1.1f, 0.0f, -1.6f}, {-1.1f, 0.0f, -1.6f}, {1.1f, 0.0f, 1.8f}, {-1.1f, 0.0f, 1.8f}},
        {{1.3f, -0.1f, -1.8f}, {-1.3f, -0.1f, -1.8f}, {1.3f, -0.1f, 2.0f}, {-1.3f, -0.1f, 2.0f}},
    },
    {
        car_param_str_space_angler, 910.0f,
        0.3f, 0.14f, 0.57f, 0.12f, 0.1f, 1.0f, 75.0f, 5.0f, 28.0f, 12.0f, 0.6f, 13.9f, 1.6f, 0.032f, 0.011f, 1.1f,
        2, 2, {0, 0}, 0.9f, 1.0f,
        {{1.1f, 0.0f, -1.6f}, {-1.1f, 0.0f, -1.6f}, {1.1f, 0.0f, 1.4f}, {-1.1f, 0.0f, 1.4f}},
        {{1.3f, -0.1f, -1.8f}, {-1.3f, -0.1f, -1.8f}, {1.3f, -0.1f, 1.6f}, {-1.3f, -0.1f, 1.6f}},
    },
    {
        car_param_str_king_meteor, 860.0f,
        0.5f, 0.185f, 0.44f, 0.1f, 0.12f, 1.8f, 110.0f, 20.0f, 15.0f, 10.0f, 0.65f, 12.5f, 1.8f, 0.035f, 0.01f, 1.0f,
        1, 2, {0, 0}, 1.1f, 1.0f,
        {{0.6f, 0.0f, -1.6f}, {-0.6f, 0.0f, -1.6f}, {0.9f, 0.0f, 1.8f}, {-0.9f, 0.0f, 1.8f}},
        {{0.8f, -0.1f, -1.8f}, {-0.8f, -0.1f, -1.8f}, {1.1f, -0.1f, 2.0f}, {-1.1f, -0.1f, 2.0f}},
    },
    {
        car_param_str_queen_meteor, 1140.0f,
        0.5f, 0.21f, 0.48f, 0.14f, 0.1f, 1.7f, 125.0f, 20.0f, 20.0f, 5.0f, 0.45f, 12.7f, 1.8f, 0.035f, 0.01f, 1.2f,
        1, 2, {0, 0}, 0.8f, 1.0f,
        {{0.6f, 0.0f, -1.6f}, {-0.6f, 0.0f, -1.6f}, {0.9f, 0.0f, 1.6f}, {-0.9f, 0.0f, 1.6f}},
        {{0.8f, -0.1f, -1.8f}, {-0.8f, -0.1f, -1.8f}, {1.1f, -0.1f, 1.8f}, {-1.1f, -0.1f, 1.8f}},
    },
    {
        car_param_str_twin_noritta, 780.0f,
        0.6f, 0.2f, 0.46f, 0.07f, 0.1f, 1.0f, 115.0f, 15.0f, 20.0f, 15.0f, 1.0f, 20.0f, 1.5f, 0.04f, 0.01f, 1.3f,
        1, 2, {0, 0}, 1.9f, 1.5f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {0.8f, 0.0f, 1.5f}, {-0.8f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.0f, -0.1f, 1.7f}, {-1.0f, -0.1f, 1.7f}},
    },
    {
        car_param_str_night_thunder, 1530.0f,
        0.7f, 0.17f, 0.42f, 0.1f, 0.07f, 1.3f, 123.0f, 25.0f, 20.0f, 10.0f, 0.26f, 13.5f, 1.75f, 0.016f, 0.01f, 1.0f,
        3, 2, {0, 0}, 1.0f, 1.0f,
        {{0.7f, 0.0f, -1.6f}, {-0.7f, 0.0f, -1.6f}, {1.0f, 0.0f, 1.7f}, {-1.0f, 0.0f, 1.7f}},
        {{0.9f, -0.1f, -1.8f}, {-0.9f, -0.1f, -1.8f}, {1.2f, -0.1f, 1.9f}, {-1.2f, -0.1f, 1.9f}},
    },
    {
        car_param_str_wild_boar, 2110.0f,
        0.36f, 0.1f, 0.46f, 0.16f, 0.06f, 1.0f, 135.0f, 15.0f, 17.5f, 12.0f, 0.5f, 13.25f, 1.8f, 0.02f, 0.01f, 0.78f,
        3, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_blood_hawk, 1170.0f,
        0.54f, 0.1f, 0.515f, 0.08f, 0.07f, 1.4f, 110.0f, 15.0f, 21.0f, 10.0f, 0.3f, 13.5f, 1.7f, 0.01f, 0.01f, 0.9f,
        5, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.6f}, {-0.8f, 0.0f, -1.6f}, {0.8f, 0.0f, 1.6f}, {-0.8f, 0.0f, 1.6f}},
        {{1.0f, -0.1f, -1.8f}, {-1.0f, -0.1f, -1.8f}, {1.0f, -0.1f, 1.8f}, {-1.0f, -0.1f, 1.8f}},
    },
    {
        car_param_str_wonder_wasp, 900.0f,
        0.43f, 0.1f, 4.5f, 0.32f, 0.01f, 1.4f, 120.0f, 15.0f, 20.0f, 0.0f, 0.7f, 13.2f, 1.65f, 0.01f, 0.01f, 1.2f,
        1, 3, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.4f}, {-0.8f, 0.0f, -1.4f}, {1.0f, 0.0f, 1.4f}, {-1.0f, 0.0f, 1.4f}},
        {{1.0f, -0.1f, -1.6f}, {-1.0f, -0.1f, -1.6f}, {1.2f, -0.1f, 1.6f}, {-1.2f, -0.1f, 1.6f}},
    },
    {
        car_param_str_mighty_typhoon, 950.0f,
        0.4f, 0.12f, 1.4f, 0.1f, 0.06f, 0.8f, 75.0f, 25.0f, 30.0f, 30.0f, 0.7f, 13.8f, 1.5f, 0.01f, 0.01f, 1.0f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_mighty_hurricane, 1780.0f,
        0.41f, 0.13f, 1.35f, 0.3f, 0.06f, 0.8f, 135.0f, 30.0f, 28.0f, 28.0f, 0.8f, 13.6f, 1.5f, 0.01f, 0.01f, 1.0f,
        1, 2, {0, 0}, 0.9f, 0.8f,
        {{0.8f, 0.0f, -1.4f}, {-0.8f, 0.0f, -1.4f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.6f}, {-1.0f, -0.1f, -1.6f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_crazy_bear, 2220.0f,
        0.7f, 0.13f, 0.44f, 0.18f, 0.07f, 1.3f, 175.0f, 33.0f, 21.0f, 10.0f, 0.43f, 12.5f, 1.8f, 0.013f, 0.01f, 0.65f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{0.8f, 0.0f, -1.5f}, {-0.8f, 0.0f, -1.5f}, {1.0f, 0.0f, 1.5f}, {-1.0f, 0.0f, 1.5f}},
        {{1.0f, -0.1f, -1.7f}, {-1.0f, -0.1f, -1.7f}, {1.2f, -0.1f, 1.7f}, {-1.2f, -0.1f, 1.7f}},
    },
    {
        car_param_str_black_bull, 2340.0f,
        0.38f, 0.17f, 0.63f, 0.12f, 0.06f, 1.3f, 160.0f, 10.0f, 38.0f, 15.0f, 0.3f, 15.5f, 1.85f, 0.025f, 0.01f, 0.7f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{1.1f, 0.0f, -2.0f}, {-1.1f, 0.0f, -2.0f}, {1.2f, 0.0f, 2.0f}, {-1.2f, 0.0f, 2.0f}},
        {{1.3f, -0.1f, -2.2f}, {-1.3f, -0.1f, -2.2f}, {1.5f, -0.1f, 2.2f}, {-1.5f, -0.1f, 2.2f}},
    },
    {
        car_param_str_dark_schneider, 2080.0f,
        0.39f, 0.35f, 1.1f, 0.25f, 0.12f, 1.2f, 180.0f, 70.0f, 40.0f, 20.0f, 0.65f, 17.5f, 1.5f, 0.026f, 0.015f, 0.7f,
        3, 0, {0, 0}, 0.9f, 1.0f,
        {{1.2f, 0.0f, -2.0f}, {-1.2f, 0.0f, -2.0f}, {1.4f, 0.0f, 2.0f}, {-1.4f, 0.0f, 2.0f}},
        {{1.4f, -0.1f, -2.2f}, {-1.4f, -0.1f, -2.2f}, {1.6f, -0.1f, 2.2f}, {-1.6f, -0.1f, 2.2f}},
    },
    {
        car_param_str_fat_shark, 2490.0f,
        0.52f, 0.4f, 0.6f, 0.2f, 0.12f, 0.75f, 175.0f, 100.0f, 40.0f, 17.0f, 0.6f, 22.0f, 2.0f, 0.07f, 0.01f, 0.35f,
        4, 2, {0, 0}, 0.9f, 1.0f,
        {{1.0f, 0.0f, -1.9f}, {-1.0f, 0.0f, -1.9f}, {1.4f, 0.0f, 1.9f}, {-1.4f, 0.0f, 1.9f}},
        {{1.2f, -0.1f, -2.1f}, {-1.2f, -0.1f, -2.1f}, {1.6f, -0.1f, 2.1f}, {-1.6f, -0.1f, 2.1f}},
    },
    {
        car_param_str_cosmic_dolphin, 900.0f,
        0.46f, 0.1f, 0.38f, 0.15f, 0.18f, 0.2f, 135.0f, 35.0f, 25.0f, 8.0f, 0.65f, 12.0f, 1.65f, 0.028f, 0.011f, 1.3f,
        3, 2, {0, 0}, 1.1f, 1.1f,
        {{1.1f, 0.0f, -1.7f}, {-1.1f, 0.0f, -1.7f}, {1.1f, 0.0f, 1.7f}, {-1.1f, 0.0f, 1.7f}},
        {{1.3f, -0.1f, -1.9f}, {-1.3f, -0.1f, -1.9f}, {1.3f, -0.1f, 1.9f}, {-1.3f, -0.1f, 1.9f}},
    },
    {
        car_param_str_pink_spider, 1100.0f,
        0.49f, 0.11f, 0.45f, 0.22f, 0.09f, 1.3f, 160.0f, 35.0f, 28.0f, 5.0f, 0.65f, 13.8f, 1.65f, 0.015f, 0.01f, 1.0f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{1.4f, 0.0f, -1.8f}, {-1.4f, 0.0f, -1.8f}, {1.4f, 0.0f, 2.0f}, {-1.4f, 0.0f, 2.0f}},
        {{1.6f, -0.1f, -2.0f}, {-1.6f, -0.1f, -2.0f}, {1.6f, -0.1f, 2.2f}, {-1.6f, -0.1f, 2.2f}},
    },
    {
        car_param_str_magic_seagull, 1330.0f,
        0.5f, 0.1f, 0.52f, 0.35f, 0.09f, 0.78f, 150.0f, 40.0f, 17.0f, 5.0f, 0.8f, 14.0f, 1.6f, 0.02f, 0.01f, 0.8f,
        2, 2, {0, 0}, 0.8f, 1.2f,
        {{1.5f, 0.0f, -1.9f}, {-1.5f, 0.0f, -1.9f}, {2.0f, 0.0f, 1.9f}, {-2.0f, 0.0f, 1.9f}},
        {{1.7f, -0.1f, -2.1f}, {-1.7f, -0.1f, -2.1f}, {2.2f, -0.1f, 2.1f}, {-2.2f, -0.1f, 2.1f}},
    },
    {
        car_param_str_silver_rat, 880.0f,
        0.5f, 0.1f, 0.6f, 0.3f, 0.09f, 0.33f, 85.0f, 25.0f, 20.0f, 13.0f, 0.6f, 11.2f, 1.3f, 0.03f, 0.01f, 1.2f,
        4, 2, {0, 0}, 1.2f, 1.3f,
        {{0.9f, 0.0f, -1.0f}, {-0.9f, 0.0f, -1.0f}, {0.9f, 0.0f, 1.2f}, {-0.9f, 0.0f, 1.2f}},
        {{1.1f, -0.1f, -1.2f}, {-1.1f, -0.1f, -1.2f}, {1.1f, -0.1f, 1.4f}, {-1.1f, -0.1f, 1.4f}},
    },
    {
        car_param_str_spark_moon, 1620.0f,
        0.52f, 0.13f, 0.46f, 0.12f, 0.08f, 1.05f, 175.0f, 40.0f, 20.0f, 15.0f, 0.68f, 13.7f, 1.62f, 0.012f, 0.01f, 0.9f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{1.0f, 0.0f, -1.4f}, {-1.0f, 0.0f, -1.4f}, {1.0f, 0.0f, 1.8f}, {-1.0f, 0.0f, 1.8f}},
        {{1.2f, -0.1f, -1.6f}, {-1.2f, -0.1f, -1.6f}, {1.2f, -0.1f, 2.0f}, {-1.2f, -0.1f, 2.0f}},
    },
    {
        car_param_str_bunny_flash, 1414.0f,
        0.55f, 0.13f, 0.65f, 0.15f, 0.12f, 0.8f, 138.0f, 40.0f, 25.0f, 23.0f, 0.8f, 13.9f, 1.55f, 0.011f, 0.01f, 1.2f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{1.1f, 0.0f, -1.1f}, {-1.1f, 0.0f, -1.1f}, {1.1f, 0.0f, 1.4f}, {-1.1f, 0.0f, 1.4f}},
        {{1.3f, -0.1f, -1.3f}, {-1.3f, -0.1f, -1.3f}, {1.3f, -0.1f, 1.6f}, {-1.3f, -0.1f, 1.6f}},
    },
    {
        car_param_str_groovy_taxi, 1280.0f,
        0.47f, 0.11f, 0.5f, 0.1f, 0.16f, 0.4f, 160.0f, 30.0f, 20.0f, 12.0f, 0.8f, 13.7f, 1.6f, 0.01f, 0.011f, 0.9f,
        1, 2, {0, 0}, 1.2f, 1.0f,
        {{1.1f, 0.0f, -1.8f}, {-1.1f, 0.0f, -1.8f}, {1.1f, 0.0f, 1.8f}, {-1.1f, 0.0f, 1.8f}},
        {{1.3f, -0.1f, -2.0f}, {-1.3f, -0.1f, -2.0f}, {1.3f, -0.1f, 2.0f}, {-1.3f, -0.1f, 2.0f}},
    },
    {
        car_param_str_rolling_turtle, 999.0f,
        0.4f, 0.115f, 0.465f, 0.14f, 0.1f, 0.7f, 120.0f, 25.0f, 20.0f, 10.0f, 0.75f, 11.3f, 1.55f, 0.035f, 0.01f, 0.65f,
        2, 2, {0, 0}, 1.0f, 1.0f,
        {{1.1f, 0.0f, -1.6f}, {-1.1f, 0.0f, -1.6f}, {1.1f, 0.0f, 1.8f}, {-1.1f, 0.0f, 1.8f}},
        {{1.3f, -0.1f, -1.8f}, {-1.3f, -0.1f, -1.8f}, {1.3f, -0.1f, 2.0f}, {-1.3f, -0.1f, 2.0f}},
    },
    {
        car_param_str_rainbow_phoenix, 1080.0f,
        0.42f, 0.14f, 0.51f, 0.25f, 0.1f, 0.6f, 175.0f, 32.0f, 25.0f, 10.0f, 0.7f, 16.0f, 1.5f, 0.018f, 0.01f, 0.85f,
        1, 2, {0, 0}, 1.0f, 1.0f,
        {{1.2f, 0.0f, -1.7f}, {-1.2f, 0.0f, -1.7f}, {1.7f, 0.0f, 2.0f}, {-1.7f, 0.0f, 2.0f}},
        {{1.4f, -0.1f, -1.9f}, {-1.4f, -0.1f, -1.9f}, {1.9f, -0.1f, 2.2f}, {-1.9f, -0.1f, 2.2f}},
    }
    },
    {0},
};
