// made by packrooms.py
enum{RM_HOME=8,RM_STREET=9,RM_SQUARE=10,RM_YARD=11,RM_ORSO=12,RM_STAIR=13,RM_LAMPTOP=14,RM_CHUTE1=15,RM_CHUTE2=16,RM_CAMP=17,RM_TAMSIN=18,RM_HOLLOW=19,RM_SOREN=20,RM_TUNNEL=21,RM_GARDEN=22,RM_TERRACE=23,RM_DOWN1=24,RM_DOWN2=25,RM_DOWN3=26,RM_DUEL=27,RM_THRONE=28,RM_TENTH=32,RM_KILN=33,RM_MILL=34,RM_CHAPEL=35,RM_MIRROR=36,RM_END};
typedef struct{const u32*t,*k,*m,*w,*l;const u16*p;s16 w_,h_,oy;u8 gw,gh,ba;}RoomD;
#define HOME_door 1331,1920
#define HOME_mira 768,435
#define HOME_table 1178,1165
#define HOME_bed 691,486
#define HOME_mbed 2099,1254
#define HOME_start 768,666
#define HOME_stove 1536,448
#define HOME_shelf 2022,333
extern const u32 r_HOME_t[],r_HOME_k[],r_HOME_m[],r_HOME_w[],r_HOME_l[]; extern const u16 r_HOME_p[];
#define STREET_home 896,1152
#define STREET_orso 3302,1203
#define STREET_w 179,2867
#define STREET_e 5990,1843
#define STREET_a 2355,1894
#define STREET_b 4454,1997
#define STREET_c 1664,2202
#define STREET_d 5018,1485
extern const u32 r_STREET_t[],r_STREET_k[],r_STREET_m[],r_STREET_w[],r_STREET_l[]; extern const u16 r_STREET_p[];
#define SQUARE_w 154,2765
#define SQUARE_lift 5888,1536
#define SQUARE_meter 3328,1101
#define SQUARE_stall 1434,2458
#define SQUARE_stall2 1126,3533
#define SQUARE_a 2611,1894
#define SQUARE_b 4250,2816
#define SQUARE_c 5018,1843
#define SQUARE_s 3814,4147
#define SQUARE_fount 3328,2918
#define SQUARE_d 2253,2714
extern const u32 r_SQUARE_t[],r_SQUARE_k[],r_SQUARE_m[],r_SQUARE_w[],r_SQUARE_l[]; extern const u16 r_SQUARE_p[];
#define YARD_w 179,1638
#define YARD_pell 3174,1638
#define YARD_hatch 4506,742
#define YARD_guard 5094,1894
#define YARD_beg 1075,2099
#define YARD_a 2048,1690
#define YARD_b 3942,2458
extern const u32 r_YARD_t[],r_YARD_k[],r_YARD_m[],r_YARD_w[],r_YARD_l[]; extern const u16 r_YARD_p[];
#define ORSO_door 1331,1920
#define ORSO_orso 896,563
#define ORSO_table 1382,1459
extern const u32 r_ORSO_t[],r_ORSO_k[],r_ORSO_m[],r_ORSO_w[],r_ORSO_l[]; extern const u16 r_ORSO_p[];
#define STAIR_start 1178,5581
#define STAIR_hask 1638,5478
#define STAIR_a 4301,4608
#define STAIR_wick 4045,3738
#define STAIR_note 3558,3251
#define STAIR_foe 1946,3482
#define STAIR_chest 717,3533
#define STAIR_foe2 768,2048
#define STAIR_shadow 2458,1254
#define STAIR_up 3226,1126
extern const u32 r_STAIR_t[],r_STAIR_k[],r_STAIR_m[],r_STAIR_w[],r_STAIR_l[]; extern const u16 r_STAIR_p[];
#define LAMPTOP_start 2304,3123
#define LAMPTOP_valve 2304,1357
#define LAMPTOP_top 2304,2150
#define LAMPTOP_side 3226,2150
extern const u32 r_LAMPTOP_t[],r_LAMPTOP_k[],r_LAMPTOP_m[],r_LAMPTOP_w[],r_LAMPTOP_l[]; extern const u16 r_LAMPTOP_p[];
#define CHUTE1_start 410,3328
#define CHUTE1_cage 1485,1178
#define CHUTE1_wick 2406,3226
#define CHUTE1_foe1 4454,3072
#define CHUTE1_chest 1178,1894
#define CHUTE1_foe2 3482,1587
#define CHUTE1_note 2918,1254
#define CHUTE1_mirror 4685,742
#define CHUTE1_next 5786,3328
#define CHUTE1_foe3 5325,1638
extern const u32 r_CHUTE1_t[],r_CHUTE1_k[],r_CHUTE1_m[],r_CHUTE1_w[],r_CHUTE1_l[]; extern const u16 r_CHUTE1_p[];
#define CHUTE2_start 2560,3584
#define CHUTE2_boss 2560,1894
#define CHUTE2_exit 2560,614
#define CHUTE2_chest 4506,1638
#define CHUTE2_wick 1894,3379
extern const u32 r_CHUTE2_t[],r_CHUTE2_k[],r_CHUTE2_m[],r_CHUTE2_w[],r_CHUTE2_l[]; extern const u16 r_CHUTE2_p[];
#define CAMP_start 2304,2970
#define CAMP_fire 2304,1971
#define CAMP_ida 1690,1510
#define CAMP_joss 2048,1126
#define CAMP_wren 2970,1434
#define CAMP_toby 2867,2150
#define CAMP_exit 4045,1690
extern const u32 r_CAMP_t[],r_CAMP_k[],r_CAMP_m[],r_CAMP_w[],r_CAMP_l[]; extern const u16 r_CAMP_p[];
#define TAMSIN_start 3072,3891
#define TAMSIN_farmer 3072,1254
#define TAMSIN_scare 1434,3738
#define TAMSIN_n 5939,1638
#define TAMSIN_well 3379,2714
#define TAMSIN_a 2253,1894
#define TAMSIN_b 4096,3226
#define TAMSIN_chest 5274,1382
extern const u32 r_TAMSIN_t[],r_TAMSIN_k[],r_TAMSIN_m[],r_TAMSIN_w[],r_TAMSIN_l[]; extern const u16 r_TAMSIN_p[];
#define HOLLOW_start 3328,4403
#define HOLLOW_soren 3328,1536
#define HOLLOW_seat 3328,2714
#define HOLLOW_house 1280,614
#define HOLLOW_gate 3328,614
#define HOLLOW_shaft 5478,614
#define HOLLOW_m1 768,3482
#define HOLLOW_m2 5786,3533
#define HOLLOW_m3 2202,3942
#define HOLLOW_shop 1382,1741
#define HOLLOW_a 2304,3123
#define HOLLOW_b 4608,3021
#define HOLLOW_wick 4147,4045
#define HOLLOW_chest 614,4096
extern const u32 r_HOLLOW_t[],r_HOLLOW_k[],r_HOLLOW_m[],r_HOLLOW_w[],r_HOLLOW_l[]; extern const u16 r_HOLLOW_p[];
#define SOREN_door 1331,1920
#define SOREN_book 1331,1254
#define SOREN_soren 922,922
extern const u32 r_SOREN_t[],r_SOREN_k[],r_SOREN_m[],r_SOREN_w[],r_SOREN_l[]; extern const u16 r_SOREN_p[];
#define TUNNEL_start 2304,3328
#define TUNNEL_gate 2304,1178
#define TUNNEL_kray 2611,870
#define TUNNEL_lever 3482,1152
extern const u32 r_TUNNEL_t[],r_TUNNEL_k[],r_TUNNEL_m[],r_TUNNEL_w[],r_TUNNEL_l[]; extern const u16 r_TUNNEL_p[];
#define GARDEN_start 3328,4915
#define GARDEN_n 3328,691
#define GARDEN_hanne 1587,2662
#define GARDEN_dad 5222,2662
#define GARDEN_tam 1280,3738
#define GARDEN_corin 5427,3738
#define GARDEN_note 2355,1485
#define GARDEN_foe1 4352,1536
#define GARDEN_foe2 2202,3840
#define GARDEN_wick 4045,4454
#define GARDEN_chest 6093,2202
extern const u32 r_GARDEN_t[],r_GARDEN_k[],r_GARDEN_m[],r_GARDEN_w[],r_GARDEN_l[]; extern const u16 r_GARDEN_p[];
#define TERRACE_start 2560,3328
#define TERRACE_mira 2560,1331
#define TERRACE_noon 2560,819
#define TERRACE_exit 2560,691
extern const u32 r_TERRACE_t[],r_TERRACE_k[],r_TERRACE_m[],r_TERRACE_w[],r_TERRACE_l[]; extern const u16 r_TERRACE_p[];
#define DOWN1_start 2304,3379
#define DOWN1_valve 2304,1382
#define DOWN1_next 2304,205
#define DOWN1_wick 2970,2406
extern const u32 r_DOWN1_t[],r_DOWN1_k[],r_DOWN1_m[],r_DOWN1_w[],r_DOWN1_l[]; extern const u16 r_DOWN1_p[];
#define DOWN2_start 2048,3123
#define DOWN2_table 2048,2125
#define DOWN2_mira 1638,1126
#define DOWN2_next 2048,256
#define DOWN2_mira2 2406,1536
extern const u32 r_DOWN2_t[],r_DOWN2_k[],r_DOWN2_m[],r_DOWN2_w[],r_DOWN2_l[]; extern const u16 r_DOWN2_p[];
#define DOWN3_start 2304,3123
#define DOWN3_gate 2304,922
#define DOWN3_chest 3942,2406
#define DOWN3_foe 2304,1997
extern const u32 r_DOWN3_t[],r_DOWN3_k[],r_DOWN3_m[],r_DOWN3_w[],r_DOWN3_l[]; extern const u16 r_DOWN3_p[];
#define DUEL_start 2560,3584
#define DUEL_vesper 2560,1382
#define DUEL_mid 2560,1946
#define DUEL_next 2560,205
extern const u32 r_DUEL_t[],r_DUEL_k[],r_DUEL_m[],r_DUEL_w[],r_DUEL_l[]; extern const u16 r_DUEL_p[];
#define THRONE_start 2816,3840
#define THRONE_thrace 2816,1434
#define THRONE_mid 2816,2202
#define THRONE_wick 3635,3482
extern const u32 r_THRONE_t[],r_THRONE_k[],r_THRONE_m[],r_THRONE_w[],r_THRONE_l[]; extern const u16 r_THRONE_p[];
#define TENTH_start 2560,3584
#define TENTH_maud 1971,1638
#define TENTH_fire 2560,2253
#define TENTH_wick 3482,2509
#define TENTH_board 1638,2509
#define TENTH_forge 3738,2022
#define TENTH_a 1946,2816
extern const u32 r_TENTH_t[],r_TENTH_k[],r_TENTH_m[],r_TENTH_w[],r_TENTH_l[]; extern const u16 r_TENTH_p[];
#define KILN_start 2560,3584
#define KILN_who 2560,1178
#define KILN_chest 4454,3226
#define KILN_chest2 614,2918
#define KILN_foe1 1382,2048
#define KILN_foe2 3789,2099
#define KILN_boss 2560,1587
#define KILN_wick 870,3328
#define KILN_note 3430,870
extern const u32 r_KILN_t[],r_KILN_k[],r_KILN_m[],r_KILN_w[],r_KILN_l[]; extern const u16 r_KILN_p[];
#define MILL_start 2304,3328
#define MILL_who 1741,2048
#define MILL_chest 4096,1997
#define MILL_chest2 666,1741
#define MILL_foe1 1280,1690
#define MILL_foe2 3328,1690
#define MILL_boss 2304,1792
#define MILL_wick 3277,3123
#define MILL_note 2918,768
extern const u32 r_MILL_t[],r_MILL_k[],r_MILL_m[],r_MILL_w[],r_MILL_l[]; extern const u16 r_MILL_p[];
#define CHAPEL_start 2560,3840
#define CHAPEL_who 2560,1203
#define CHAPEL_chest 4454,2202
#define CHAPEL_chest2 666,3328
#define CHAPEL_foe1 2560,2970
#define CHAPEL_foe2 3840,1434
#define CHAPEL_boss 2560,1690
#define CHAPEL_wick 717,1997
#define CHAPEL_note 3558,1382
extern const u32 r_CHAPEL_t[],r_CHAPEL_k[],r_CHAPEL_m[],r_CHAPEL_w[],r_CHAPEL_l[]; extern const u16 r_CHAPEL_p[];
#define MIRROR_start 2304,3328
#define MIRROR_who 2304,870
#define MIRROR_chest 3789,922
#define MIRROR_chest2 768,973
#define MIRROR_foe1 1434,1894
#define MIRROR_foe2 3226,1894
#define MIRROR_boss 2304,2048
#define MIRROR_wick 3072,2560
#define MIRROR_note 1587,922
extern const u32 r_MIRROR_t[],r_MIRROR_k[],r_MIRROR_m[],r_MIRROR_w[],r_MIRROR_l[]; extern const u16 r_MIRROR_p[];
static const RoomD rooms[]={{r_HOME_t,r_HOME_k,r_HOME_m,r_HOME_w,r_HOME_l,r_HOME_p,256,184,68,41,32,AR_HOME},
{r_STREET_t,r_STREET_k,r_STREET_m,r_STREET_w,r_STREET_l,r_STREET_p,592,344,152,96,52,AR_RIM},
{r_SQUARE_t,r_SQUARE_k,r_SQUARE_m,r_SQUARE_w,r_SQUARE_l,r_SQUARE_p,640,408,160,104,68,AR_RIM},
{r_YARD_t,r_YARD_k,r_YARD_m,r_YARD_w,r_YARD_l,r_YARD_p,544,328,128,88,56,AR_RIM},
{r_ORSO_t,r_ORSO_k,r_ORSO_m,r_ORSO_w,r_ORSO_l,r_ORSO_p,256,184,68,41,32,AR_HOME},
{r_STAIR_t,r_STAIR_k,r_STAIR_m,r_STAIR_w,r_STAIR_l,r_STAIR_p,496,448,100,80,96,AR_TOWER},
{r_LAMPTOP_t,r_LAMPTOP_k,r_LAMPTOP_m,r_LAMPTOP_w,r_LAMPTOP_l,r_LAMPTOP_p,448,360,172,72,52,AR_TOWER},
{r_CHUTE1_t,r_CHUTE1_k,r_CHUTE1_m,r_CHUTE1_w,r_CHUTE1_l,r_CHUTE1_p,592,312,92,96,60,AR_CHUTES},
{r_CHUTE2_t,r_CHUTE2_k,r_CHUTE2_m,r_CHUTE2_w,r_CHUTE2_l,r_CHUTE2_p,496,360,140,80,60,AR_CHUTES},
{r_CAMP_t,r_CAMP_k,r_CAMP_m,r_CAMP_w,r_CAMP_l,r_CAMP_p,448,280,88,72,52,AR_GREY},
{r_TAMSIN_t,r_TAMSIN_k,r_TAMSIN_m,r_TAMSIN_w,r_TAMSIN_l,r_TAMSIN_p,592,352,120,96,64,AR_GREY},
{r_HOLLOW_t,r_HOLLOW_k,r_HOLLOW_m,r_HOLLOW_w,r_HOLLOW_l,r_HOLLOW_p,640,376,112,104,72,AR_HOLLOW},
{r_SOREN_t,r_SOREN_k,r_SOREN_m,r_SOREN_w,r_SOREN_l,r_SOREN_p,256,192,72,41,32,AR_HOLLOW},
{r_TUNNEL_t,r_TUNNEL_k,r_TUNNEL_m,r_TUNNEL_w,r_TUNNEL_l,r_TUNNEL_p,448,320,120,72,56,AR_HOLLOW},
{r_GARDEN_t,r_GARDEN_k,r_GARDEN_m,r_GARDEN_w,r_GARDEN_l,r_GARDEN_p,640,416,124,104,80,AR_CROWN},
{r_TERRACE_t,r_TERRACE_k,r_TERRACE_m,r_TERRACE_w,r_TERRACE_l,r_TERRACE_p,496,376,172,80,56,AR_CROWN},
{r_DOWN1_t,r_DOWN1_k,r_DOWN1_m,r_DOWN1_w,r_DOWN1_l,r_DOWN1_p,448,304,100,72,56,AR_LAMP},
{r_DOWN2_t,r_DOWN2_k,r_DOWN2_m,r_DOWN2_w,r_DOWN2_l,r_DOWN2_p,400,272,80,64,52,AR_LAMP},
{r_DOWN3_t,r_DOWN3_k,r_DOWN3_m,r_DOWN3_w,r_DOWN3_l,r_DOWN3_p,448,312,120,72,52,AR_LAMP},
{r_DUEL_t,r_DUEL_k,r_DUEL_m,r_DUEL_w,r_DUEL_l,r_DUEL_p,496,320,100,80,60,AR_LAMP},
{r_THRONE_t,r_THRONE_k,r_THRONE_m,r_THRONE_w,r_THRONE_l,r_THRONE_p,544,408,180,88,64,AR_LAMP},
{r_TENTH_t,r_TENTH_k,r_TENTH_m,r_TENTH_w,r_TENTH_l,r_TENTH_p,496,376,160,80,60,AR_GREY},
{r_KILN_t,r_KILN_k,r_KILN_m,r_KILN_w,r_KILN_l,r_KILN_p,496,328,108,80,60,AR_CHUTES},
{r_MILL_t,r_MILL_k,r_MILL_m,r_MILL_w,r_MILL_l,r_MILL_p,448,312,112,72,56,AR_HOME},
{r_CHAPEL_t,r_CHAPEL_k,r_CHAPEL_m,r_CHAPEL_w,r_CHAPEL_l,r_CHAPEL_p,496,368,136,80,64,AR_CROWN},
{r_MIRROR_t,r_MIRROR_k,r_MIRROR_m,r_MIRROR_w,r_MIRROR_l,r_MIRROR_p,448,312,108,72,56,AR_LAMP}};
extern const u32 st_0[],st_1[],st_2[],st_3[],st_4[],st_5[],st_6[],st_7[],st_8[],st_9[]; extern const u16 st_0_p[],st_1_p[],st_2_p[],st_3_p[],st_4_p[],st_5_p[],st_6_p[],st_7_p[],st_8_p[],st_9_p[];
static const u32*const stills[]={st_0,st_1,st_2,st_3,st_4,st_5,st_6,st_7,st_8,st_9}; static const u16*const stillp[]={st_0_p,st_1_p,st_2_p,st_3_p,st_4_p,st_5_p,st_6_p,st_7_p,st_8_p,st_9_p};
