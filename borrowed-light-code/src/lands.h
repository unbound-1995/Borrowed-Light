// made by lands.py
#define ASH_S 11093,41472
#define ASH_F 11776,2901
#define ASH_a 9386,22698
#define ASH_c 2901,30208
#define ASH_d 18944,14506
#define ASH_w 16213,24746
#define ASH_l 4949,11434
#define ASH_p 13141,35669
#define ASH_q 7680,28842
#define ASH_r 13824,18602
#define ASH_s 10410,13824
#define ASH_t 8362,7680
#define ASH_u 15189,8362
#define ASH_k 18944,5973
#define GREY_S 11093,41472
#define GREY_F 11093,42496
#define GREY_V 13824,27477
#define GREY_v 10069,27136
#define GREY_m 3242,31914
#define GREY_k 2218,22698
#define GREY_l 17578,33621
#define GREY_n 8704,37376
#define GREY_r 4608,36352
#define GREY_i 18261,19968
#define GREY_j 13824,13141
#define GREY_Y 15530,9728
#define GREY_g 5973,2901
#define GREY_o 3242,15530
#define GREY_q 19626,26112
#define GREY_a 8362,19626
#define GREY_b 12800,33280
#define GREY_c 2560,7680
#define GREY_d 19968,4949
#define GREY_e 8021,12117
#define GREY_f 14848,29525
#define GREY_h 19968,15872
#define SNOW_S 10410,41472
#define SNOW_N 11093,2901
#define SNOW_a 12458,23381
#define SNOW_r 8021,32938
#define SNOW_s 14165,13824
#define SNOW_c 2560,21333
#define SNOW_d 19626,29525
#define SNOW_p 12458,37034
#define SNOW_q 6997,27477
#define SNOW_t 15872,19285
#define SNOW_u 9728,10410
#define SNOW_v 13141,6997
#define SNOW_w 4266,13141
#define SNOW_h 19968,15872
#define GLASS_S 11093,41472
#define GLASS_N 11093,3242
#define GLASS_a 10069,21333
#define GLASS_v 12458,35328
#define GLASS_w 8704,28160
#define GLASS_x 13141,15872
#define GLASS_y 10752,8704
#define GLASS_c 2560,24746
#define GLASS_d 19626,17920
#define GLASS_p 14506,31573
#define GLASS_q 6997,24064
#define GLASS_r 15189,19968
#define GLASS_t 8362,12458
#define GLASS_h 3242,14165
typedef struct{const u32*v,*i,*g;const u8*vb;const u16*o,*gp;}Land;
extern const u32 l_ASH_t[],l_ASH_t_end[],l_ASH_m[],l_ASH_w[],l_ASH_bm[],l_ASH_s[],l_ASH_v[],l_ASH_i[],l_ASH_g[],l_ASH_g_end[]; extern const u8 l_ASH_vb[]; extern const u16 l_ASH_o[],l_ASH_gp[],l_ASH_p[];
extern const u32 l_GREY_t[],l_GREY_t_end[],l_GREY_m[],l_GREY_w[],l_GREY_bm[],l_GREY_s[],l_GREY_v[],l_GREY_i[],l_GREY_g[],l_GREY_g_end[]; extern const u8 l_GREY_vb[]; extern const u16 l_GREY_o[],l_GREY_gp[],l_GREY_p[];
extern const u32 l_SNOW_t[],l_SNOW_t_end[],l_SNOW_m[],l_SNOW_w[],l_SNOW_bm[],l_SNOW_s[],l_SNOW_v[],l_SNOW_i[],l_SNOW_g[],l_SNOW_g_end[]; extern const u8 l_SNOW_vb[]; extern const u16 l_SNOW_o[],l_SNOW_gp[],l_SNOW_p[];
extern const u32 l_GLASS_t[],l_GLASS_t_end[],l_GLASS_m[],l_GLASS_w[],l_GLASS_bm[],l_GLASS_s[],l_GLASS_v[],l_GLASS_i[],l_GLASS_g[],l_GLASS_g_end[]; extern const u8 l_GLASS_vb[]; extern const u16 l_GLASS_o[],l_GLASS_gp[],l_GLASS_p[];
static const Area landa[4]={{l_ASH_t,l_ASH_t_end,l_ASH_m,l_ASH_w,l_ASH_t,l_ASH_t_end,l_ASH_bm,l_ASH_s,l_ASH_p,256,512},{l_GREY_t,l_GREY_t_end,l_GREY_m,l_GREY_w,l_GREY_t,l_GREY_t_end,l_GREY_bm,l_GREY_s,l_GREY_p,256,512},{l_SNOW_t,l_SNOW_t_end,l_SNOW_m,l_SNOW_w,l_SNOW_t,l_SNOW_t_end,l_SNOW_bm,l_SNOW_s,l_SNOW_p,256,512},{l_GLASS_t,l_GLASS_t_end,l_GLASS_m,l_GLASS_w,l_GLASS_t,l_GLASS_t_end,l_GLASS_bm,l_GLASS_s,l_GLASS_p,256,512}};
static const Land lands[4]={{l_ASH_v,l_ASH_i,l_ASH_g,l_ASH_vb,l_ASH_o,l_ASH_gp},{l_GREY_v,l_GREY_i,l_GREY_g,l_GREY_vb,l_GREY_o,l_GREY_gp},{l_SNOW_v,l_SNOW_i,l_SNOW_g,l_SNOW_vb,l_SNOW_o,l_SNOW_gp},{l_GLASS_v,l_GLASS_i,l_GLASS_g,l_GLASS_vb,l_GLASS_o,l_GLASS_gp}};
extern const u32 lm0_g[]; extern const u16 lm0_p[];
extern const u32 lm1_g[]; extern const u16 lm1_p[];
extern const u32 lm2_g[]; extern const u16 lm2_p[];
extern const u32 lm3_g[]; extern const u16 lm3_p[];
extern const u32 lm4_g[]; extern const u16 lm4_p[];
extern const u32 lm5_g[]; extern const u16 lm5_p[];
extern const u32 lm6_g[]; extern const u16 lm6_p[];
extern const u32 lm7_g[]; extern const u16 lm7_p[];
extern const u32 lm8_g[]; extern const u16 lm8_p[];
extern const u32 lm9_g[]; extern const u16 lm9_p[];
extern const u32 lm10_g[]; extern const u16 lm10_p[];
extern const u32 lm11_g[]; extern const u16 lm11_p[];
static const u32*const lmg[12]={lm0_g,lm1_g,lm2_g,lm3_g,lm4_g,lm5_g,lm6_g,lm7_g,lm8_g,lm9_g,lm10_g,lm11_g}; static const u16*const lmp[12]={lm0_p,lm1_p,lm2_p,lm3_p,lm4_p,lm5_p,lm6_p,lm7_p,lm8_p,lm9_p,lm10_p,lm11_p};
static const u16 spots[4][44][2]={{{10154,23466},{7424,30293},{18517,16810},{7936,21589},{11520,26026},{14250,24320},{8960,33706},{11690,11520},{12544,21418},{14933,39509},{12885,41386},{19882,6058},{15786,27221},{3840,9642},{10666,5717},{15104,20736},{2474,28757},{6058,25856},{17493,23296},{6570,10837},{7424,13738},{3498,13056},{11690,36096},{16298,5034},{7082,5546},{13738,3157},{13738,7765},{9130,39680},{12714,14250},{19882,14250},{14592,11349},{10666,2133},{15104,36608},{8960,27733},{12885,18688},{12202,31658},{16128,18346},{10325,17664},{17493,9472},{9472,9642},{16298,14421},{6229,8106},{4522,31146},{13909,34048}},{{12373,25173},{13909,28416},{2474,9642},{19541,6912},{9813,29440},{19200,20565},{5888,33706},{7936,6741},{2304,34218},{19882,14933},{2304,15957},{15445,25685},{15957,18517},{8618,40021},{16981,29269},{14250,37290},{16469,5717},{10325,11690},{6400,18005},{11861,41898},{16128,21930},{14421,14933},{19029,34730},{5034,2133},{4010,38485},{3157,29781},{11690,32853},{6229,10496},{18858,3157},{15616,32341},{8448,3157},{3157,5546},{8789,25856},{2304,23808},{12544,20224},{13909,11520},{8448,36437},{16469,9301},{9472,16640},{3328,19370},{7765,21077},{18688,26538},{11178,37973},{5376,14250}},{{14933,19370},{14421,16469},{12373,41216},{16128,22954},{7765,29269},{13738,11178},{14080,36949},{5034,9813},{10325,12714},{16640,30634},{18858,27733},{12202,6570},{19882,30805},{14421,33536},{2816,14250},{6570,12373},{8448,40874},{11008,33024},{12885,14080},{6229,23466},{13738,25173},{9130,2986},{6400,32682},{12544,21418},{4352,28074},{11349,9813},{9984,26538},{16298,13568},{9301,37290},{9301,7253},{13397,2986},{17664,17152},{18176,20394},{19712,14592},{9642,23296},{6912,26197},{15616,6741},{2474,23978},{4352,30805},{8277,34560},{8618,10154},{8960,31658},{2645,19882},{17664,34218}},{{4522,21760},{11349,21248},{9984,11861},{8618,23808},{5546,15274},{11349,36096},{8618,4693},{12202,13056},{1962,25514},{6229,12544},{10666,33194},{12032,9642},{11861,41898},{12373,30634},{9130,18005},{13738,20053},{8789,26197},{18517,20224},{8789,30976},{15274,22101},{6058,27562},{12885,6229},{14592,14592},{10154,6400},{8618,8106},{9984,39168},{14592,29781},{13568,3328},{13909,17493},{3840,12885},{10666,2133},{10837,27392},{8106,13909},{11178,15786},{4864,24661},{7765,20906},{2645,23296},{7765,10837},{16810,17493},{14592,38826},{15616,32000},{14080,34730},{19541,16810},{2986,16298}}};
