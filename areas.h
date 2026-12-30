// made by areas.py
#define TOWER_V 2901,512
#define TOWER_a 2901,853
#define TOWER_b 3925,3242
#define TOWER_E 3925,3584
#define TOWER_c 4266,3925
#define TOWER_d 1877,6656
#define TOWER_D 1877,6997
#define TOWER_S 3242,9045
#define TOWER_T 2901,9386
#define TOWER_e 2560,9728
#define HOME_b 1536,853
#define HOME_c 3242,853
#define HOME_a 1536,1536
#define HOME_M 3242,1536
#define HOME_S 2560,2218
#define HOME_X 2218,2560
#define RIM_g 1194,853
#define RIM_h 1877,853
#define RIM_n 5290,853
#define RIM_k 9386,853
#define RIM_i 8362,1877
#define RIM_q 3242,2560
#define RIM_s 1194,3242
#define RIM_o 5632,3242
#define RIM_j 9728,3584
#define RIM_u 2560,4266
#define RIM_P 3925,4266
#define RIM_t 2218,4949
#define RIM_l 5632,4949
#define RIM_m 8021,5290
#define RIM_f 1536,6314
#define RIM_H 5290,6314
#define RIM_w 8704,6656
#define RIM_S 3584,7338
#define CHUTES_B 3584,512
#define CHUTES_Z 3584,1194
#define CHUTES_c 2218,3242
#define CHUTES_e 5290,3242
#define CHUTES_b 2218,5290
#define CHUTES_d 5290,5290
#define CHUTES_a 1877,7338
#define CHUTES_k 5632,7338
#define CHUTES_S 3584,9386
#define HOLLOW_g 2901,853
#define HOLLOW_h 6656,853
#define HOLLOW_k 1194,2560
#define HOLLOW_j 9386,2560
#define HOLLOW_o 4608,4266
#define HOLLOW_p 7338,4266
#define HOLLOW_a 1536,4608
#define HOLLOW_T 5973,4608
#define HOLLOW_q 4608,5290
#define HOLLOW_s 7338,5290
#define HOLLOW_c 8704,6656
#define HOLLOW_b 1536,6997
#define HOLLOW_S 4608,8704
#define CROWN_N 5290,853
#define CROWN_g 1536,2218
#define CROWN_h 9045,2218
#define CROWN_k 2218,3925
#define CROWN_i 8362,3925
#define CROWN_m 2218,6656
#define CROWN_l 8362,6656
#define CROWN_a 4608,8704
#define CROWN_S 4949,8704
#define CROWN_b 5290,8704
#define LAMP_S 3242,853
#define LAMP_a 2218,2901
#define LAMP_b 2218,5632
#define LAMP_c 2901,8362
#define LAMP_d 3242,11093
#define LAMP_T 2901,14848
extern const u32 dawn[]; extern const u16 dawn_p[];
enum{AR_TOWER,AR_HOME,AR_RIM,AR_CHUTES,AR_GREY,AR_HOLLOW,AR_CROWN,AR_LAMP};
typedef struct{const u32*t,*te,*m,*w,*bt,*bte,*bm,*s;const u16*p;int cw,ch;}Area;
extern const u32 a_TOWER_t[],a_TOWER_t_end[],a_TOWER_m[],a_TOWER_m_end[],a_TOWER_w[],a_TOWER_w_end[],a_TOWER_bt[],a_TOWER_bt_end[],a_TOWER_bm[],a_TOWER_bm_end[],a_TOWER_s[],a_TOWER_s_end[]; extern const u16 a_TOWER_p[];
extern const u32 a_HOME_t[],a_HOME_t_end[],a_HOME_m[],a_HOME_m_end[],a_HOME_w[],a_HOME_w_end[],a_HOME_bt[],a_HOME_bt_end[],a_HOME_bm[],a_HOME_bm_end[],a_HOME_s[],a_HOME_s_end[]; extern const u16 a_HOME_p[];
extern const u32 a_RIM_t[],a_RIM_t_end[],a_RIM_m[],a_RIM_m_end[],a_RIM_w[],a_RIM_w_end[],a_RIM_bt[],a_RIM_bt_end[],a_RIM_bm[],a_RIM_bm_end[],a_RIM_s[],a_RIM_s_end[]; extern const u16 a_RIM_p[];
extern const u32 a_CHUTES_t[],a_CHUTES_t_end[],a_CHUTES_m[],a_CHUTES_m_end[],a_CHUTES_w[],a_CHUTES_w_end[],a_CHUTES_bt[],a_CHUTES_bt_end[],a_CHUTES_bm[],a_CHUTES_bm_end[],a_CHUTES_s[],a_CHUTES_s_end[]; extern const u16 a_CHUTES_p[];
extern const u32 a_GREY_t[],a_GREY_t_end[],a_GREY_m[],a_GREY_m_end[],a_GREY_w[],a_GREY_w_end[],a_GREY_bt[],a_GREY_bt_end[],a_GREY_bm[],a_GREY_bm_end[],a_GREY_s[],a_GREY_s_end[]; extern const u16 a_GREY_p[];
extern const u32 a_HOLLOW_t[],a_HOLLOW_t_end[],a_HOLLOW_m[],a_HOLLOW_m_end[],a_HOLLOW_w[],a_HOLLOW_w_end[],a_HOLLOW_bt[],a_HOLLOW_bt_end[],a_HOLLOW_bm[],a_HOLLOW_bm_end[],a_HOLLOW_s[],a_HOLLOW_s_end[]; extern const u16 a_HOLLOW_p[];
extern const u32 a_CROWN_t[],a_CROWN_t_end[],a_CROWN_m[],a_CROWN_m_end[],a_CROWN_w[],a_CROWN_w_end[],a_CROWN_bt[],a_CROWN_bt_end[],a_CROWN_bm[],a_CROWN_bm_end[],a_CROWN_s[],a_CROWN_s_end[]; extern const u16 a_CROWN_p[];
extern const u32 a_LAMP_t[],a_LAMP_t_end[],a_LAMP_m[],a_LAMP_m_end[],a_LAMP_w[],a_LAMP_w_end[],a_LAMP_bt[],a_LAMP_bt_end[],a_LAMP_bm[],a_LAMP_bm_end[],a_LAMP_s[],a_LAMP_s_end[]; extern const u16 a_LAMP_p[];
static const Area areas[]={{a_TOWER_t,a_TOWER_t_end,a_TOWER_m,a_TOWER_w,a_TOWER_bt,a_TOWER_bt_end,a_TOWER_bm,a_TOWER_s,a_TOWER_p,64,120},{a_HOME_t,a_HOME_t_end,a_HOME_m,a_HOME_w,a_HOME_bt,a_HOME_bt_end,a_HOME_bm,a_HOME_s,a_HOME_p,48,40},{a_RIM_t,a_RIM_t_end,a_RIM_m,a_RIM_w,a_RIM_bt,a_RIM_bt_end,a_RIM_bm,a_RIM_s,a_RIM_p,128,88},{a_CHUTES_t,a_CHUTES_t_end,a_CHUTES_m,a_CHUTES_w,a_CHUTES_bt,a_CHUTES_bt_end,a_CHUTES_bm,a_CHUTES_s,a_CHUTES_p,80,120},{a_GREY_t,a_GREY_t_end,a_GREY_m,a_GREY_w,a_GREY_bt,a_GREY_bt_end,a_GREY_bm,a_GREY_s,a_GREY_p,256,224},{a_HOLLOW_t,a_HOLLOW_t_end,a_HOLLOW_m,a_HOLLOW_w,a_HOLLOW_bt,a_HOLLOW_bt_end,a_HOLLOW_bm,a_HOLLOW_s,a_HOLLOW_p,128,112},{a_CROWN_t,a_CROWN_t_end,a_CROWN_m,a_CROWN_w,a_CROWN_bt,a_CROWN_bt_end,a_CROWN_bm,a_CROWN_s,a_CROWN_p,128,112},{a_LAMP_t,a_LAMP_t_end,a_LAMP_m,a_LAMP_w,a_LAMP_bt,a_LAMP_bt_end,a_LAMP_bm,a_LAMP_s,a_LAMP_p,64,200}};
