#include <stdint.h>
typedef int16_t i16; typedef uint16_t u16; typedef uint8_t u8; typedef uint32_t u32;
u8 M[1<<20]; enum { DSEG=0x2305, DB=0x23050 };
#define MA(a) (M+((((u32)(u16)DS)<<4)+(u16)(a)&0xFFFFF))
#define FA(s,o) (M+((((u32)(u16)(s))<<4)+(u16)(o)&0xFFFFF))
#define MW(a) (*(i16*)MA(a))
#define MB(a) (*(u8*)MA(a))
#define MD(a) (*(int32_t*)MA(a))
#define W(x) (*(i16*)MA(A_##x))
#define B(x) (*(u8*)MA(A_##x))
#define D(x) (*(int32_t*)MA(A_##x))
#define WF(s,o) (*(i16*)FA(s,o))
#define BF(s,o) (*(u8*)FA(s,o))
#define cs_mem (M+((((u32)CS)<<4)&0xFFFFF))
#define MK_FP(s,o) ((int32_t)((((u32)(u16)(s))<<16)|(u16)(o)))
#define SEG(x) ((u16)((u32)(x)>>16))
#define OFF(x) ((u16)(x))
#define MK_LONG(h,l) ((int32_t)((((u32)(u16)(h))<<16)|(u16)(l)))
#define LOWORD(x) ((u16)(x))
#define HIWORD(x) ((u16)((u32)(x)>>16))
#define LOBYTE(x) ((u8)(x))
#define HIBYTE(x) ((u8)((x)>>8))
#define SIGN(x) ((x)<0?-1:0)
i16 ax,bx,cx,dx,si,di,bp,sp,carry;
#define al (((u8*)&ax)[0])
#define ah (((u8*)&ax)[1])
#define bl (((u8*)&bx)[0])
#define bh (((u8*)&bx)[1])
#define cl (((u8*)&cx)[0])
#define ch (((u8*)&cx)[1])
#define dl (((u8*)&dx)[0])
#define dh (((u8*)&dx)[1])
 u16 ES=DSEG,DS=DSEG,SS=DSEG,CS=0x1000;
#define es ES
#define ds DS
#define ss SS
#define cs CS
enum {A_bitmap_count=0x6ecc,A_box_x1=0x8358,A_box_x2=0x835a,A_box_y1=0x835e,A_box_y2=0x8360,A_cam_tile_x=0x5656,A_cam_tile_y=0x5b12,A_cam_x_hi=0x6ed2,A_cam_x_lo=0x6ed0,A_cam_y_hi=0x6ed6,A_cam_y_lo=0x6ed4,A_demo_ptr=0x8362,A_g_last_ascii=0x50ae,A_g_last_scancode=0x50ac,A_g_level_height=0x6c58,A_g_level_width=0x6c08,A_g_plane_ptrs=0x6c48,A_g_sprite_list_ptr=0x7fba,A_g_tick_hi=0x5137,A_g_tick_lo=0x5135,A_g_tile_dirty_ptr=0x5db6,A_g_video_card=0x9730,A_god_mode=0x5daa,A_in_jump=0x7fcc,A_in_pogo=0x7fce,A_input_mode=0x9732,A_invuln_flag=0x8256,A_keen_facing=0x604c,A_masked_tile_count=0x6ed8,A_obj__active=0x8222,A_obj__aux1=0x824c,A_obj__aux2=0x824e,A_obj__contact=0x8254,A_obj__dx=0x823c,A_obj__dy=0x823e,A_obj__sprite=0x8248,A_obj__sprite_base=0x8246,A_obj__supported=0x8250,A_obj__think=0x8252,A_obj__timer=0x824a,A_obj__type=0x8220,A_obj__x1_lo=0x822c,A_obj__x2_lo=0x8234,A_obj__x_hi=0x8226,A_obj__x_lo=0x8224,A_obj__xvel=0x8240,A_obj__y1_lo=0x8230,A_obj__y2_hi=0x823a,A_obj__y2_lo=0x8238,A_obj__y_hi=0x822a,A_obj__y_lo=0x8228,A_obj__yvel=0x8242,A_offscreen_seg=0x35b4,A_plane1_ptr=0x6c4c,A_player__contact=0x6f0e,A_player__sprite=0x6f02,A_player__think=0x6f0c,A_player__timer=0x6f04,A_player__x_hi=0x6ee0,A_player__x_lo=0x6ede,A_player__xvel=0x6efa,A_player__y_hi=0x6ee4,A_player__y_lo=0x6ee2,A_player__yvel=0x6efc,A_prev_pogo=0x7fd4,A_screen_cx=0x24ce,A_screen_cy=0x24d0,A_sound_int8_counter=0x5149,A_sound_priority=0x514c,A_sound_ptr=0x514a,A_sound_seg=0x5141,A_sprite_count=0x6ebe,A_text_left=0x8354,A_text_x=0x8282,A_text_y=0x82f8,A_tick_delta=0x5b14};
#define memcpy_repb(a,b,n) do{ u16 _n=(u16)cx; while(_n--){ *FA(ES,di)=*FA(DS,si); di++; si++; } cx=0; }while(0)
#define memcpy_repw(a,b,n) do{ u16 _n=(u16)cx; while(_n--){ *(i16*)FA(ES,di)=*(i16*)FA(DS,si); di+=2; si+=2; } cx=0; }while(0)
#define memset_repb(a,b,n) do{ u16 _n=(u16)cx; while(_n--){ *FA(ES,di)=(u8)ax; di++; } cx=0; }while(0)
#define memset_repw(a,b,n) do{ u16 _n=(u16)cx; while(_n--){ *(i16*)FA(ES,di)=ax; di+=2; } cx=0; }while(0)
#define stosb(a,b) do{ *FA(ES,di)=(u8)al; di++; }while(0)
#define stosw(a,b) do{ *(i16*)FA(ES,di)=ax; di+=2; }while(0)
#define movsb(a,b) do{ *FA(ES,di)=*FA(DS,si); di++; si++; }while(0)
#define outportb(p,v) ((void)(p),(void)(v),0)
#define outport(p,v) ((void)(p),(void)(v),0)
#define inportb(p) ((void)(p),(al=0))
#define inport(p) ((void)(p),(ax=0))
#define CLI() 0
#define STI() 0
#define int short
int L_ResetDrawLists();
int L_Joystick_ReadButtons();
int L_Yorp_Stand();
int L_Yorp_Stunned();
int L_Garg_Move();
int L_Garg_Stand();
int L_Vort_Jump();
int L_Vort_Stand();
int L_Can_Walk();
int L_Can_Pause();
int L_Tank_Walk();
int L_Tank_Init();
int L_Tank_Pause();
int L_Tank_Contact();
int L_IceChunk_Think();
int L_Obj_Remove();
int L_Obj_BoxesOverlap();
int L_Obj_AccelX();
int L_Obj_AccelY();
int L_Obj_ApplyGravity();
int L_Obj_MoveAndCollide();
int L_Obj_TileCollide();
int L_Obj_ClipToView();
int L_Nop();
int L_Camera_Update();
int L_Player_PogoGround();
int L_Player_DeathFly();
int L_Player_Die();
int L_Player_DieForced();
int L_ShotSplash_Think();
int L_Shot_Think();
int L_Corpse_Think();
int L_Death_Animate();
int L_Demo_StartRecording();
int L_EGA_SetLineCompare();
int L_EGA_SetScreenStart();
int L_Text_DrawBox();
int L_Text_DrawBoxCentered();
int L_Text_FillRect();
int L_Text_OpenBoxAnimated();
int L_Text_GrowWidth();
int L_Text_GrowHeight();
int L_Text_DrawStyledFrame();
int L_Text_WaitKey();
int L_Text_InputLine();
int L_RLEW_Compress_UNUSED();
int L_RlewDecode();
int L_WorldMap_ScanMarkers();
int L_Text_ClearLastBox();
int L_TextPager_ScrollEGA();
int L_TileCache_Invalidate();
int L_EGA_ComputePageOffsets();
int L_EGA_DrawTile8_Latch();
int L_Keyboard_GetKey();
int L_Sound_Play();
int L_Sound_Stop();
int L_Sound_Push();
int L_Sound_Pop();
int L_Rnd_Next();
int L_WaitVBL();
int L_EGA_SelectPlane();
int L_Video_ProbeCRTC();
int L_Rle_Init();
int L_Rle_FlushRun();
int L_Rle_FlushLiterals();
int L_atexit();
int L_printf();
int L_toupper();
int L_brk();
int L___brk();
int L_CritErr_Return();
int L___IOerror();
int L___vprinter();
int L__vprinter_putc();
int L__far_split_block();
int L__F_SCOPY_prolog();
int L_F_SCOPY();
int L__near_unlink_free();
int L__near_insert_free();
int L__fpnormalize();
// ===== L_ResetDrawLists @0x0239 =====
int L_ResetDrawLists() {
    W(masked_tile_count) = 0;
    W(bitmap_count) = 0;
    W(sprite_count) = 0;
    MW(0x6ec6) = 0x604e;
    MW(0x6ece) = 0x6c0a;
    W(g_sprite_list_ptr) = 0x6c64;
    W(g_tile_dirty_ptr) = 0x5660;
    do {
        ax = W(g_tick_lo) - MW(0x563e);
        W(tick_delta) = ax;
    } while ((u16)ax < 6);
    if ((u16)ax > 0xf) {
        W(tick_delta) = 0xf;
    }
    ax = W(g_tick_hi);
    MW(0x563e) = W(g_tick_lo);
    MW(0x5640) = ax;
    return ax;
}


// ===== L_Joystick_ReadButtons @0x08b2 =====
int L_Joystick_ReadButtons() {
    int sv_si;
    sv_si = si;
    ax = inportb(0x201);
    si = al;
    if ((al & 0x10) == 0) {
        ax = 1;
        si = sv_si;
        return ax;
    }
    if ((si & 0x20) == 0) {
        ax = 2;
        si = sv_si;
        return ax;
    }
    ax = 0;
    si = sv_si;
    return ax;
}


// ===== L_Yorp_Stand @0x19d3 =====
int L_Yorp_Stand() {
    W(obj__xvel) = 0;
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 5) & 3) + 0x30;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax >= 0xc8) {
        dx = W(obj__x_lo);
        if (W(obj__x_hi) <= W(player__x_hi) && (W(obj__x_hi) < W(player__x_hi) || (u16)dx < (u16)W(player__x_lo))) {
            W(obj__xvel) = 0x3c;
        } else {
            W(obj__xvel) = 0xffc4;
        }
        W(obj__think) = 0x194f;
    }
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Yorp_Stunned @0x1a2c =====
int L_Yorp_Stunned() {
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 4) & 1) + 0x38;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax >= 0x320) {
        W(obj__timer) = 0;
        W(obj__think) = 0x19d3;
    }
    W(obj__xvel) = 0;
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Garg_Move @0x1aa8 =====
int L_Garg_Move() {
    int sv_si;
    sv_si = si;
    if (W(obj__yvel) == 0 && W(obj__xvel) > -220 && W(obj__xvel) < 0xdc) {
        ax = L_Rnd_Next();
        if ((u16)ax < (u16)W(tick_delta)) {
            W(obj__think) = 0x1b51;
            W(obj__timer) = 0;
        }
    }
    if (W(obj__xvel) > 0) {
        W(obj__sprite) = 0x40;
    } else {
        W(obj__sprite) = 0x42;
    }
    W(obj__sprite) = W(obj__sprite) + ((((u16)W(g_tick_lo)) >> 4) & 1);
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    si = ax;
    if (!(!(ax & 4))) {
        W(obj__xvel) = 0xffc4;
    }
    if (!(!(si & 1))) {
        W(obj__xvel) = 0x3c;
    }
    if (!(!(si & 2))) {
        W(obj__timer) = 0;
        si = sv_si;
        return ax;
    }
    ax = (W(obj__xvel) ^ SIGN(W(obj__xvel))) - SIGN(W(obj__xvel));
    if (((W(obj__xvel) ^ SIGN(W(obj__xvel))) - SIGN(W(obj__xvel))) != 0xdc) {
        si = sv_si;
        return ax;
    }
    if (W(obj__timer) != 0) {
        si = sv_si;
        return ax;
    }
    W(obj__timer) = 1;
    W(obj__yvel) = 0xff38;
L1b4e:;
    si = sv_si;
    return ax;
}


// ===== L_Garg_Stand @0x1b51 =====
int L_Garg_Stand() {
    W(obj__xvel) = 0;
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 5) & 3) + 0x3c;
    W(obj__timer) = W(obj__timer) + W(tick_delta);
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    if (W(obj__timer) < 0x50) return ax;
    dx = LOWORD(D(obj__y_lo) + 0x800L);
    if (HIWORD(D(obj__y_lo) + 0x800L) == W(player__y_hi) && dx == W(player__y_lo)) {
        W(obj__xvel) = 0xdc;
    } else {
        W(obj__xvel) = 0x3c;
    }
    ax = W(obj__x_hi);
    dx = W(obj__x_lo);
    if (W(obj__x_hi) >= W(player__x_hi) && (W(obj__x_hi) > W(player__x_hi) || (u16)dx > (u16)W(player__x_lo))) {
        ax = -W(obj__xvel);
        W(obj__xvel) = ax;
    }
    W(obj__think) = 0x1aa8;
L1bcc:;
    return ax;
}


// ===== L_Vort_Jump @0x1cc8 =====
int L_Vort_Jump() {
    int sv_si;
    sv_si = si;
    if (W(obj__xvel) > 0) {
        W(obj__sprite) = 0x50;
    } else {
        W(obj__sprite) = 0x51;
    }
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    si = ax;
    if (!(!(ax & 2))) {
        W(obj__think) = 0x1d15;
        W(obj__timer) = 0;
    }
    if (!(!(si & 4))) {
        W(obj__xvel) = 0xffa6;
    }
    if (!(si & 1)) {
        si = sv_si;
        return ax;
    }
    W(obj__xvel) = 0x5a;
L1d12:;
    si = sv_si;
    return ax;
}


// ===== L_Vort_Stand @0x1d15 =====
int L_Vort_Stand() {
    W(obj__xvel) = 0;
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 5) & 3) + 0x4e;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax >= 0x50) {
        W(obj__xvel) = 0x5a;
        dx = W(obj__x_lo);
        if (W(obj__x_hi) >= W(player__x_hi) && (W(obj__x_hi) > W(player__x_hi) || (u16)dx > (u16)W(player__x_lo))) {
            W(obj__xvel) = -W(obj__xvel);
        }
        W(obj__think) = 0x1c0e;
    }
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Can_Walk @0x1dc7 =====
int L_Can_Walk() {
    int sv_si;
    sv_si = si;
    if (W(obj__xvel) > 0) {
        W(obj__sprite) = 0x58;
    } else {
        W(obj__sprite) = 0x5c;
    }
    W(obj__sprite) = W(obj__sprite) + ((((u16)W(g_tick_lo)) >> 5) & 3);
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    si = ax;
    if ((ax & 2) == 0) {
        W(obj__dx) = (-W(obj__dx)) << 1;
        W(obj__dy) = 0;
        W(obj__aux1) = -W(obj__xvel);
        W(obj__think) = 0x1e5e;
        W(obj__xvel) = 0;
        W(obj__timer) = 0;
        ax = 0;
    }
    if (!(!(si & 4))) {
        W(obj__aux1) = 0xffa6;
        W(obj__think) = 0x1e5e;
        W(obj__xvel) = 0;
        W(obj__timer) = 0;
        ax = 0;
    }
    if (!(si & 1)) {
        si = sv_si;
        return ax;
    }
    W(obj__aux1) = 0x5a;
    W(obj__think) = 0x1e5e;
    W(obj__xvel) = 0;
    W(obj__timer) = 0;
    ax = 0;
L1e5b:;
    si = sv_si;
    return ax;
}


// ===== L_Can_Pause @0x1e5e =====
int L_Can_Pause() {
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax > 0x32) {
        W(obj__think) = 0x1dc7;
        W(obj__xvel) = W(obj__aux1);
    }
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 5) & 1) + 0x60;
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Tank_Walk @0x1ea9 =====
int L_Tank_Walk() {
    int sv_si;
    sv_si = si;
    if (W(obj__xvel) > 0) {
        W(obj__sprite) = 0x62;
    } else {
        W(obj__sprite) = 0x66;
    }
    W(obj__sprite) = W(obj__sprite) + ((((u16)(((u16)(((u16)W(g_tick_lo)) >> 1)) >> 1)) >> 1) & 3);
    ax = (((u16)(((u16)(((u16)W(g_tick_lo)) >> 1)) >> 1)) >> 1) & 3;
    ax = L_Rnd_Next();
    if ((u16)ax < (u16)W(tick_delta)) {
        W(obj__think) = 0x1fc1;
        W(obj__timer) = 0;
        W(obj__aux1) = 0;
        W(obj__aux2) = W(obj__xvel);
        W(obj__xvel) = 0;
    }
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    si = ax;
    W(obj__yvel) = 0;
    W(obj__dy) = 0;
    ax = 0;
    if ((si & 2) == 0) {
        if (W(obj__sprite) < 0x66) {
            W(obj__dx) = W(tick_delta) * 0xff4c;
            W(obj__aux1) = 0xffa6;
            goto L1f64;
        }
        W(obj__dx) = W(tick_delta) * 0xb4;
    } else {
        if (!(!(si & 4))) {
            W(obj__aux1) = 0xffa6;
            W(obj__think) = 0x1f8f;
            W(obj__xvel) = 0;
            W(obj__timer) = 0;
            ax = 0;
        }
        if (!(si & 1)) {
            si = sv_si;
            return ax;
        }
    }
    W(obj__aux1) = 0x5a;
L1f64:;
    W(obj__think) = 0x1f8f;
    W(obj__xvel) = 0;
    W(obj__timer) = 0;
    ax = 0;
L1f72:;
    si = sv_si;
    return ax;
}


// ===== L_Tank_Init @0x1f75 =====
int L_Tank_Init() {
    int sv_si;
    sv_si = si;
    L_Obj_ApplyGravity();
    ax = L_Obj_MoveAndCollide();
    si = ax;
    if (!(ax & 2)) {
        si = sv_si;
        return ax;
    }
    W(obj__think) = 0x1ea9;
L1f8c:;
    si = sv_si;
    return ax;
}


// ===== L_Tank_Pause @0x1f8f =====
int L_Tank_Pause() {
    W(obj__timer) = W(obj__timer) + W(tick_delta);
    ax = ((((u16)W(g_tick_lo)) >> 4) & 1) + 0x6a;
    W(obj__sprite) = ax;
    if (W(obj__timer) <= 0x32) return ax;
    W(obj__think) = 0x1ea9;
    ax = W(obj__aux1);
    W(obj__xvel) = ax;
L1fbf:;
    return ax;
}


// ===== L_Tank_Contact @0x2045 =====
int L_Tank_Contact() {
    return ax;
}


// ===== L_IceChunk_Think @0x2151 =====
int L_IceChunk_Think() {
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax > 0x3c) {
        W(obj__type) = 0;
        return ax;
    }
    L_Obj_ApplyGravity();
    W(obj__dx) = W(obj__dx) + (W(obj__xvel) * W(tick_delta));
    ax = W(obj__yvel) * W(tick_delta);
    W(obj__dy) = W(obj__dy) + (W(obj__yvel) * W(tick_delta));
    return ax;
}


// ===== L_Obj_Remove @0x290e =====
int L_Obj_Remove() {
    W(obj__type) = 0;
    return ax;
}


// ===== L_Obj_BoxesOverlap @0x29bd =====
int L_Obj_BoxesOverlap(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = P.arg0;
    si = P.arg1;
    if (!(!(!(MW(di + 0xc) | MW(di + 0xe)))) || (MW(si + 0xc) | MW(si + 0xe)) == 0) {
        ax = 0;
        di = sv_di; si = sv_si;
        return ax;
    }
    dx = MW(di + 0x14);
    if (MW(di + 0x16) <= MW(si + 0xe) && (MW(di + 0x16) < MW(si + 0xe) || (u16)dx < (u16)MW(si + 0xc))) {
        ax = 0;
        di = sv_di; si = sv_si;
        return ax;
    }
    dx = MW(di + 0x18);
    if (MW(di + 0x1a) <= MW(si + 0x12) && (MW(di + 0x1a) < MW(si + 0x12) || (u16)dx < (u16)MW(si + 0x10))) {
        ax = 0;
        di = sv_di; si = sv_si;
        return ax;
    }
    dx = MW(di + 0xc);
    if (MW(di + 0xe) >= MW(si + 0x16) && (MW(di + 0xe) > MW(si + 0x16) || (u16)dx > (u16)MW(si + 0x14))) {
        ax = 0;
        di = sv_di; si = sv_si;
        return ax;
    }
    dx = MW(di + 0x10);
    if (MW(di + 0x12) >= MW(si + 0x1a) && (MW(di + 0x12) > MW(si + 0x1a) || (u16)dx > (u16)MW(si + 0x18))) {
        ax = 0;
        di = sv_di; si = sv_si;
        return ax;
    }
    ax = 1;
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Obj_AccelX @0x2b9a =====
int L_Obj_AccelX(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = P.arg0;
    si = 1;
    while ((u16)si <= (u16)W(tick_delta)) {
        W(obj__xvel) += di;
        if (W(obj__xvel) > 0x78) {
            W(obj__xvel) = 0x78;
        } else if (W(obj__xvel) < -120) {
            W(obj__xvel) = 0xff88;
        }
        if (si != W(tick_delta)) {
            ax = W(obj__xvel);
            W(obj__dx) += W(obj__xvel);
        }
        si++;
    }
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Obj_AccelY @0x2bdf =====
int L_Obj_AccelY(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = P.arg0;
    si = 1;
    dx = P.arg1;
    while ((u16)si <= (u16)W(tick_delta)) {
        W(obj__yvel) += dx;
        ax = dx;
        if (W(obj__yvel) > di) {
            W(obj__yvel) = di;
        } else {
            ax = -di;
            if ((-di) > W(obj__yvel)) {
                W(obj__yvel) = -di;
                ax = -di;
            }
        }
        if (si != W(tick_delta)) {
            ax = W(obj__yvel);
            W(obj__dy) += W(obj__yvel);
        }
        si++;
    }
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Obj_ApplyGravity @0x2c2a =====
int L_Obj_ApplyGravity() {
    int sv_si;
    sv_si = si;
    si = 1;
    while ((u16)si <= (u16)W(tick_delta)) {
        W(obj__yvel) += 3;
        if (W(obj__yvel) > 0xc8) {
            W(obj__yvel) = 0xc8;
        } else if (W(obj__yvel) < -400) {
            W(obj__yvel) = 0xfe70;
        }
        if (si != W(tick_delta)) {
            ax = W(obj__yvel);
            W(obj__dy) += W(obj__yvel);
        }
        si++;
    }
    si = sv_si;
    return ax;
}


// ===== L_Obj_MoveAndCollide @0x2c6d =====
int L_Obj_MoveAndCollide() {
    W(obj__dx) = W(obj__dx) + (W(obj__xvel) * W(tick_delta));
    W(obj__dy) = W(obj__dy) + (W(obj__yvel) * W(tick_delta));
    ax = W(obj__yvel) * W(tick_delta);
    return L_Obj_TileCollide();
}


// ===== L_Obj_TileCollide @0x2c97 =====
int L_Obj_TileCollide() {
    struct { i16 vc; i16 va; i16 v8; i16 v6; i16 v4; i16 v2; } V = {0};
    int sv_di;
    int sv_si;
    int32_t t14;
    int32_t t27;
    int32_t t35;
    int32_t t6;
    int ts3;
    int ts4;
    int ts5;
    int ts6;






    sv_di = di;
    sv_si = si;
    V.vc = 0;
    if (W(obj__dx) > 0xf00) {
        W(obj__dx) = 0xf00;
    } else if (W(obj__dx) < -3840) {
        W(obj__dx) = 0xf100;
    }
    if (W(obj__dy) > 0xf00) {
        W(obj__dy) = 0xf00;
    } else if (W(obj__dy) < -3840) {
        W(obj__dy) = 0xf100;
    }
    dx = SIGN(W(obj__dy));
    D(obj__y2_lo) += (int32_t)(int16_t)(W(obj__dy)); /* V.v8: carry pair merged */
    dx = SIGN(W(obj__dy));
    D(obj__y1_lo) += (int32_t)(int16_t)(W(obj__dy)); /* V.v8: carry pair merged */
    V.v4 = LOWORD(D(obj__x1_lo) >> 0xc);
    V.v6 = LOWORD(D(obj__x2_lo) >> 0xc);
    cl = 0xc;
    if (W(obj__dy) > 0) {
        ts3 = LOWORD(D(obj__y2_lo) >> 0xc);
        ts4 = HIWORD(D(obj__y2_lo) >> 0xc);
        ts5 = W(obj__dy);
        ts6 = SIGN(W(obj__dy));
        ax = LOWORD((D(obj__y2_lo) - MK_LONG(ts6, ts5)) >> 0xc);
        cl = 0xc;
        ch = HIBYTE(ts5);
        dx = ts3;
        if (ts4 == HIWORD((D(obj__y2_lo) - MK_LONG(ts6, ts5)) >> 0xc) && dx == ax) goto L2e94;
        V.va = LOWORD(D(obj__y2_lo) >> 0xc);
        V.v2 = V.v4;
        cl = 0xc;
        while (V.v2 <= V.v6) {
            ax = ((V.va * W(g_level_width)) + V.v2) << 1;
            t6 = D(g_plane_ptrs); /* far ptr */
            es = SEG(t6);
            if (MW((WF(SEG(t6), OFF(t6) + ax) << 1) + 0xa34) != 0) {
                W(obj__yvel) = 0;
                ts3 = 0;
                ts4 = 0x1000;
                ts5 = HIWORD(D(obj__y2_lo) + 1L);
                ts6 = LOWORD(D(obj__y2_lo) + 1L);
                ax = LOWORD((D(obj__y2_lo) + 1L) % 0x1000L);
                si = LOWORD((D(obj__y2_lo) + 1L) % 0x1000L);
                W(obj__dy) -= ax;
                D(obj__y1_lo) -= (int32_t)(int16_t)(ax); /* V.v8: carry pair merged */
                D(obj__y2_lo) -= (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                V.vc = 2;
                goto L2e94;
            }
            V.v2++;
        }
    } else if (W(obj__dy) < 0) {
        ts3 = LOWORD(D(obj__y1_lo) >> 0xc);
        ts4 = HIWORD(D(obj__y1_lo) >> 0xc);
        ts5 = W(obj__dy);
        ts6 = SIGN(W(obj__dy));
        ax = LOWORD((D(obj__y1_lo) - MK_LONG(ts6, ts5)) >> 0xc);
        cl = 0xc;
        ch = HIBYTE(ts5);
        dx = ts3;
        if (ts4 != HIWORD((D(obj__y1_lo) - MK_LONG(ts6, ts5)) >> 0xc) || dx != ax) {
            V.v8 = LOWORD(D(obj__y1_lo) >> 0xc);
            V.v2 = V.v4;
            cl = 0xc;
            while (V.v2 <= V.v6) {
                ax = ((V.v8 * W(g_level_width)) + V.v2) << 1;
                t14 = D(g_plane_ptrs); /* far ptr */
                es = SEG(t14);
                if (MW((WF(SEG(t14), OFF(t14) + ax) << 1) + 0x13c0) != 0) {
                    W(obj__yvel) = 0;
                    ts3 = 0;
                    ts4 = 0x1000;
                    dx = 0x1000 - LOWORD(D(obj__y1_lo) % 0x1000L);
                    si = 0x1000 - LOWORD(D(obj__y1_lo) % 0x1000L);
                    W(obj__dy) += dx;
                    D(obj__y1_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                    D(obj__y2_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                    V.vc = 8;
                    goto L2e94;
                }
                V.v2++;
            }
        }
    }
L2e94:;
    dx = SIGN(W(obj__dx));
    D(obj__x1_lo) += (int32_t)(int16_t)(W(obj__dx)); /* V.v8: carry pair merged */
    dx = SIGN(W(obj__dx));
    D(obj__x2_lo) += (int32_t)(int16_t)(W(obj__dx)); /* V.v8: carry pair merged */
    V.v8 = LOWORD(D(obj__y1_lo) >> 0xc);
    V.va = LOWORD(D(obj__y2_lo) >> 0xc);
    cl = 0xc;
    if (W(obj__dx) > 0) {
        ts3 = LOWORD(D(obj__x2_lo) >> 0xc);
        ts4 = HIWORD(D(obj__x2_lo) >> 0xc);
        ts5 = W(obj__dx);
        ts6 = SIGN(W(obj__dx));
        ax = LOWORD((D(obj__x2_lo) - MK_LONG(ts6, ts5)) >> 0xc);
        cl = 0xc;
        ch = HIBYTE(ts5);
        dx = ts3;
        if (ts4 == HIWORD((D(obj__x2_lo) - MK_LONG(ts6, ts5)) >> 0xc) && dx == ax) goto L3033;
        V.v6 = LOWORD(D(obj__x2_lo) >> 0xc);
        di = V.v8;
        while (di <= V.va) {
            ax = ((di * W(g_level_width)) + V.v6) << 1;
            t27 = D(g_plane_ptrs); /* far ptr */
            es = SEG(t27);
            if (MW((WF(SEG(t27), OFF(t27) + ax) << 1) + 0x1886) != 0) {
                W(obj__xvel) = 0;
                ts3 = 0;
                ts4 = 0x1000;
                ts5 = HIWORD(D(obj__x2_lo) + 1L);
                ts6 = LOWORD(D(obj__x2_lo) + 1L);
                ax = LOWORD((D(obj__x2_lo) + 1L) % 0x1000L);
                si = LOWORD((D(obj__x2_lo) + 1L) % 0x1000L);
                W(obj__dx) -= ax;
                D(obj__x1_lo) -= (int32_t)(int16_t)(ax); /* V.v8: carry pair merged */
                D(obj__x2_lo) -= (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                V.vc |= 4;
                goto L3033;
            }
            di++;
        }
    } else if (W(obj__dx) < 0) {
        ts3 = LOWORD(D(obj__x1_lo) >> 0xc);
        ts4 = HIWORD(D(obj__x1_lo) >> 0xc);
        ts5 = W(obj__dx);
        ts6 = SIGN(W(obj__dx));
        ax = LOWORD((D(obj__x1_lo) - MK_LONG(ts6, ts5)) >> 0xc);
        cl = 0xc;
        ch = HIBYTE(ts5);
        dx = ts3;
        if (ts4 != HIWORD((D(obj__x1_lo) - MK_LONG(ts6, ts5)) >> 0xc) || dx != ax) {
            V.v4 = LOWORD(D(obj__x1_lo) >> 0xc);
            di = V.v8;
            while (di <= V.va) {
                ax = ((di * W(g_level_width)) + V.v4) << 1;
                t35 = D(g_plane_ptrs); /* far ptr */
                es = SEG(t35);
                if (MW((WF(SEG(t35), OFF(t35) + ax) << 1) + 0xefa) != 0) {
                    W(obj__xvel) = 0;
                    ts3 = 0;
                    ts4 = 0x1000;
                    dx = 0x1000 - LOWORD(D(obj__x1_lo) % 0x1000L);
                    si = 0x1000 - LOWORD(D(obj__x1_lo) % 0x1000L);
                    W(obj__dx) += dx;
                    D(obj__x1_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                    D(obj__x2_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
                    V.vc |= 1;
                    goto L3033;
                }
                di++;
            }
        }
    }
L3033:;
    di = sv_di;
    si = sv_si;
    return V.vc;
}


// ===== L_Obj_ClipToView @0x3296 =====
int L_Obj_ClipToView() {
    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = LOWORD(D(obj__x_lo) >> 0xc);
    si = LOWORD(D(obj__y_lo) >> 0xc);
    if (W(obj__y_hi) <= 0 && (W(obj__y_hi) < 0 || (u16)W(obj__y_lo) < 0)) {
        W(obj__y_lo) = 0;
        W(obj__y_hi) = 0;
    }
    dx = W(obj__x_lo);
    if (W(obj__x_hi) <= MW(0x5644) && (W(obj__x_hi) != MW(0x5644) || (u16)dx <= (u16)MW(0x5642)) && W(obj__x_hi) >= 0 && (W(obj__x_hi) != 0 || (u16)W(obj__x_lo) >= 0)) {
        dx = W(obj__y_lo);
        if (W(obj__y_hi) < MW(0x5648) || (W(obj__y_hi) <= MW(0x5648) && (u16)dx <= (u16)MW(0x5646))) goto L3318;
    }
    W(obj__type) = 0;
    ax = 1;
    di = sv_di; si = sv_si;
    return ax;
L3318:;
    if ((W(cam_tile_x) - 8) > di || (W(cam_tile_y) - 8) > si || (W(cam_tile_x) + 0x1c) < di || (W(cam_tile_y) + 0x12) < si) {
        if (W(obj__type) < 9) {
            W(obj__active) = 0;
        } else {
            W(obj__type) = 0;
        }
        ax = 1;
        di = sv_di; si = sv_si;
        return ax;
    }
    ax = 0;
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Nop @0x3360 =====
int L_Nop() {
    return ax;
}


// ===== L_Camera_Update @0x3418 =====
int L_Camera_Update() {
    struct { i16 v8; i16 v6; i16 v4; i16 v2; } V = {0};
    int sv_di;
    int sv_si;






    sv_di = di;
    sv_si = si;
    if (W(player__think) == 0x40ef) {
        di = sv_di; si = sv_si;
        return ax;
    }
    if (W(player__think) == 0x41f8) {
        di = sv_di; si = sv_si;
        return ax;
    }
    ax = W(player__x_hi);
    V.v4 = W(player__x_lo);
    V.v2 = ax;
    ax = W(player__y_hi);
    V.v8 = W(player__y_lo);
    V.v6 = ax;
    di = MW(0x6ef6);
    si = MW(0x6ef8);
    if (di > 0) {
        ax = HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo));
        dx = LOWORD((*(int32_t*)&V.v4) - D(cam_x_lo));
        if (HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo)) >= 0 && (HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo)) > 0 || (u16)dx > (u16)-20480)) {
            D(cam_x_lo) += (int32_t)(int16_t)(di); /* V.v8: carry pair merged */
            ax = W(cam_x_hi);
            dx = W(cam_x_lo);
            if (W(cam_x_hi) < MW(0x7fc0) || (W(cam_x_hi) <= MW(0x7fc0) && (u16)dx <= (u16)MW(0x7fbe))) goto L34f2;
            ax = MW(0x7fc0);
            W(cam_x_lo) = MW(0x7fbe);
            W(cam_x_hi) = ax;
            goto L34f2;
        }
    }
    if (di < 0) {
        ax = HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo));
        dx = LOWORD((*(int32_t*)&V.v4) - D(cam_x_lo));
        if (HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo)) <= 0 && (HIWORD((*(int32_t*)&V.v4) - D(cam_x_lo)) < 0 || (u16)dx < (u16)-28672)) {
            D(cam_x_lo) += (int32_t)(int16_t)(di); /* V.v8: carry pair merged */
            ax = W(cam_x_hi);
            dx = W(cam_x_lo);
            if (W(cam_x_hi) <= MW(0x564c) && (W(cam_x_hi) < MW(0x564c) || (u16)dx < (u16)MW(0x564a))) {
                ax = MW(0x564c);
                W(cam_x_lo) = MW(0x564a);
                W(cam_x_hi) = ax;
            }
        }
    }
L34f2:;
    if (si > 0) {
        ax = HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo));
        dx = LOWORD((*(int32_t*)&V.v8) - D(cam_y_lo));
        if (HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo)) >= 0 && (HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo)) > 0 || (u16)dx > 0x7000)) {
            D(cam_y_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
            ax = W(cam_y_hi);
            dx = W(cam_y_lo);
            if (W(cam_y_hi) < MW(0x7fc4)) {
                di = sv_di; si = sv_si;
                return ax;
            }
            if (W(cam_y_hi) <= MW(0x7fc4)) {
                if ((u16)dx <= (u16)MW(0x7fc2)) {
                    di = sv_di; si = sv_si;
                    return ax;
                }
            }
            ax = MW(0x7fc4);
            W(cam_y_lo) = MW(0x7fc2);
            W(cam_y_hi) = ax;
            di = sv_di; si = sv_si;
            return ax;
        }
    }
    if (si >= 0) {
        di = sv_di; si = sv_si;
        return ax;
    }
    ax = HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo));
    dx = LOWORD((*(int32_t*)&V.v8) - D(cam_y_lo));
    if (HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo)) > 0) {
        di = sv_di; si = sv_si;
        return ax;
    }
    if (HIWORD((*(int32_t*)&V.v8) - D(cam_y_lo)) >= 0) {
        if ((u16)dx >= 0x3000) {
            di = sv_di; si = sv_si;
            return ax;
        }
    }
    D(cam_y_lo) += (int32_t)(int16_t)(si); /* V.v8: carry pair merged */
    ax = W(cam_y_hi);
    dx = W(cam_y_lo);
    if (W(cam_y_hi) > MW(0x5650)) {
        di = sv_di; si = sv_si;
        return ax;
    }
    if (W(cam_y_hi) >= MW(0x5650)) {
        if ((u16)dx >= (u16)MW(0x564e)) {
            di = sv_di; si = sv_si;
            return ax;
        }
    }
    ax = MW(0x5650);
    W(cam_y_lo) = MW(0x564e);
    W(cam_y_hi) = ax;
L358c:;
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Player_PogoGround @0x4054 =====
int L_Player_PogoGround() {
    W(obj__xvel) = 0;
    W(obj__dx) = 0;
    W(obj__sprite) = W(obj__sprite_base) + 1;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax > 0x16) {
        W(obj__think) = 0x3ec8;
        W(obj__supported) = 0;
        W(obj__yvel) -= 0xc8;
        W(obj__xvel) = W(obj__aux1);
        L_Sound_Play(6);
    }
    if (W(in_pogo) != 0 && W(prev_pogo) == 0) {
        W(obj__think) = 0x3867;
    }
    if (W(in_jump) != 0 && W(in_pogo) != 0) {
        W(obj__think) = 0x3e12;
        W(obj__dx) = 0;
        W(obj__aux1) = 0;
        W(obj__timer) = 0;
        W(obj__think) = 0x3e12;
        if (W(keen_facing) > 0) {
            W(obj__sprite) = 0x14;
        } else {
            W(obj__sprite) = 0x15;
        }
    }
    ax = L_Obj_MoveAndCollide();
    W(obj__supported) = 0;
    return ax;
}


// ===== L_Player_DeathFly @0x41f8 =====
int L_Player_DeathFly() {
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax >= 0xc8) {
        W(obj__timer) = 0xfc19;
        ax = L_Rnd_Next();
        W(obj__xvel) = ax - 128;
        W(obj__yvel) = 0xfe70;
    }
    W(obj__sprite) = ((((u16)W(g_tick_lo)) >> 4) & 1) + 0x16;
    W(obj__dx) = W(obj__xvel) * W(tick_delta);
    W(obj__dy) = W(obj__yvel) * W(tick_delta);
    ax = W(obj__y2_hi);
    dx = W(obj__y2_lo);
    if (W(obj__y2_hi) > W(cam_y_hi)) return ax;
    if (W(obj__y2_hi) >= W(cam_y_hi)) {
        if ((u16)dx >= (u16)W(cam_y_lo)) return ax;
    }
    W(obj__type) = 0;
L425e:;
    return ax;
}


// ===== L_Player_Die @0x4260 =====
int L_Player_Die() {
    struct { i16 v8; } V = {0};

    if (W(god_mode) != 0) return ax;
    if (W(invuln_flag) != 0) return ax;
    W(player__think) = 0x41f8;
    W(player__contact) = 0x3360;
    D(player__y_lo) += 0x800; /* V.v8: carry pair merged */
    W(player__yvel) = 0;
    W(player__xvel) = 0;
    W(player__yvel) = 0;
    W(player__xvel) = 0;
    W(player__timer) = 0;
    W(player__sprite) = 0x16;
    ax = L_Sound_Play(8);
L42aa:;
    return ax;
}


// ===== L_Player_DieForced @0x42ac =====
int L_Player_DieForced() {
    struct { i16 v8; } V = {0};

    W(obj__think) = 0x41f8;
    W(obj__contact) = 0x3360;
    D(obj__y_lo) += 0x800; /* V.v8: carry pair merged */
    W(player__yvel) = 0;
    W(obj__xvel) = 0;
    W(player__yvel) = 0;
    W(player__xvel) = 0;
    W(obj__timer) = 0;
    W(obj__sprite) = 0x16;
    return L_Sound_Play(8);
}


// ===== L_ShotSplash_Think @0x47e8 =====
int L_ShotSplash_Think() {
    W(obj__type) = 0xe;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax <= 0x14) return ax;
    W(obj__type) = 0;
L4806:;
    return ax;
}


// ===== L_Shot_Think @0x4808 =====
int L_Shot_Think() {
    int sv_si;
    sv_si = si;
    ax = L_Obj_MoveAndCollide();
    si = ax;
    if (!ax) {
        si = sv_si;
        return ax;
    }
    L_Sound_Play(0x25);
    W(obj__type) = 0xd;
    W(obj__think) = 0x47e8;
    W(obj__timer) = 0;
    ax = L_Rnd_Next();
    if (ax > 0x80) {
        W(obj__sprite) = 0x6e;
        si = sv_si;
        return ax;
    }
    W(obj__sprite) = 0x6f;
L4846:;
    si = sv_si;
    return ax;
}


// ===== L_Corpse_Think @0x488e =====
int L_Corpse_Think() {
    W(obj__timer)++;
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Death_Animate @0x489d =====
int L_Death_Animate() {
    W(obj__type) = 0xe;
    ax = W(obj__timer) + W(tick_delta);
    W(obj__timer) = ax;
    if (ax > 0x28) {
        W(obj__timer) -= 0x28;
        W(obj__sprite)++;
        W(obj__aux1)--;
        if (W(obj__aux1) == 1) {
            W(obj__think) = 0x488e;
        }
    }
    W(obj__xvel) = 0;
    L_Obj_ApplyGravity();
    return L_Obj_MoveAndCollide();
}


// ===== L_Demo_StartRecording @0x5b3d =====
int L_Demo_StartRecording() {
    MB(0x8370) = MB(0x8304);
    W(demo_ptr) = 0x8371;
    W(input_mode) = 2;
    return ah << 8 | MB(0x8304);
}


// ===== L_EGA_SetLineCompare @0x5e41 =====
int L_EGA_SetLineCompare(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int sv_si;
    int ts3;
    int ts4;
    sv_si = si;
    si = P.arg0;
    ax = L_WaitVBL(1);
    if (W(g_video_card) == 5) {
        ax = si * 2;
        si = si * 2;
    }
    ts3 = ah << 8 | 0x18;
    ts4 = 0x3d4;
    outportb(0x3d4, ah << 8 | 0x18);
    ts3 = si % 0x100;
    ts4 = 0x3d5;
    ax = outportb(0x3d5, si % 0x100);
    ts3 = ah << 8 | 7;
    ts4 = 0x3d4;
    outportb(0x3d4, ah << 8 | 7);
    ts3 = HIBYTE(si / 0x100) << 8 | (LOBYTE(si / 0x100) << 4) + 1;
    ts4 = 0x3d5;
    ax = outportb(0x3d5, HIBYTE(si / 0x100) << 8 | (LOBYTE(si / 0x100) << 4) + 1);
    if (W(g_video_card) != 5) {
        si = sv_si;
        return ax;
    }
    ts3 = ah << 8 | 9;
    ts4 = 0x3d4;
    outportb(0x3d4, ah << 8 | 9);
    ts3 = 0x3d5;
    ax = inportb(0x3d5);
    ts4 = ah << 8 | al & 0xbf;
    ax = outportb(0x3d5, ah << 8 | al & 0xbf);
L5ed1:;
    si = sv_si;
    return ax;
}


// ===== L_EGA_SetScreenStart @0x5ed4 =====
int L_EGA_SetScreenStart(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int ts2;
    int ts3;
    ax = L_WaitVBL(1);
    ts2 = ah << 8 | 0xd;
    ts3 = 0x3d4;
    ax = outportb(0x3d4, ah << 8 | 0xd);
    ts2 = ah << 8 | (*(u8*)&P.arg0) & 0xff;
    ts3 = 0x3d5;
    ax = outportb(0x3d5, ah << 8 | (*(u8*)&P.arg0) & 0xff);
    ts2 = ah << 8 | 0xc;
    ts3 = 0x3d4;
    outportb(0x3d4, ah << 8 | 0xc);
    ts2 = ((u16)P.arg0) >> 8;
    ts3 = 0x3d5;
    return outportb(0x3d5, ((u16)P.arg0) >> 8);
}


// ===== L_Text_DrawBox @0x5f1e =====
int L_Text_DrawBox(p0,p1,p2,p3)
int p0; int p1; int p2; int p3; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3;

    int sv_di;
    int sv_si;
    int ts3;
    int ts4;
    int ts5;
    sv_di = di;
    sv_si = si;
    W(box_x1) = P.arg0;
    W(box_y1) = P.arg1;
    W(box_x2) = P.arg2;
    W(box_y2) = P.arg3;
    ts3 = 1;
    ts4 = ((P.arg1 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg0, ((P.arg1 << 1) << 1) << 1, 1);
    si = P.arg0 + 1;
    while (si < P.arg2) {
        ts3 = 2;
        ts4 = ((P.arg1 << 1) << 1) << 1;
        ts5 = si;
        L_EGA_DrawTile8_Latch(si, ((P.arg1 << 1) << 1) << 1, 2);
        si++;
    }
    ts3 = 3;
    ts4 = ((P.arg1 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg2, ((P.arg1 << 1) << 1) << 1, 3);
    di = P.arg1 + 1;
    while (di < P.arg3) {
        ts3 = 4;
        ts4 = ((di << 1) << 1) << 1;
        L_EGA_DrawTile8_Latch(P.arg0, ((di << 1) << 1) << 1, 4);
        si = P.arg0 + 1;
        while (si < P.arg2) {
            ts3 = 0x20;
            ts4 = ((di << 1) << 1) << 1;
            ts5 = si;
            L_EGA_DrawTile8_Latch(si, ((di << 1) << 1) << 1, 0x20);
            si++;
        }
        ts3 = 5;
        ts4 = ((di << 1) << 1) << 1;
        L_EGA_DrawTile8_Latch(P.arg2, ((di << 1) << 1) << 1, 5);
        di++;
    }
    ts3 = 6;
    ts4 = ((P.arg3 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg0, ((P.arg3 << 1) << 1) << 1, 6);
    si = P.arg0 + 1;
    while (si < P.arg2) {
        ts3 = 7;
        ts4 = ((P.arg3 << 1) << 1) << 1;
        ts5 = si;
        L_EGA_DrawTile8_Latch(si, ((P.arg3 << 1) << 1) << 1, 7);
        si++;
    }
    ts3 = 8;
    ts4 = ((P.arg3 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg2, ((P.arg3 << 1) << 1) << 1, 8);
    W(text_left) = P.arg0 + 1;
    W(text_x) = P.arg0 + 1;
    W(text_y) = P.arg1 + 1;
    di = sv_di;
    si = sv_si;
    return P.arg1 + 1;
}


// ===== L_Text_DrawBoxCentered @0x604e =====
int L_Text_DrawBoxCentered(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = W(screen_cx) - (P.arg0 / 2);
    dx = W(screen_cy) - (P.arg1 / 2);
    si = W(screen_cy) - (P.arg1 / 2);
    ax = L_Text_DrawBox(di, dx, (di + P.arg0) + 1, (si + P.arg1) + 1);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_FillRect @0x608c =====
int L_Text_FillRect(p0,p1,p2,p3,p4)
int p0; int p1; int p2; int p3; int p4; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; i16 arg4; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3; P.arg4=p4;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    di = P.arg1;
    while (di <= P.arg3) {
        si = P.arg0;
        while (si <= P.arg2) {
            ax = L_EGA_DrawTile8_Latch(si, ((di << 1) << 1) << 1, P.arg4);
            si++;
        }
        di++;
    }
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_OpenBoxAnimated @0x60be =====
int L_Text_OpenBoxAnimated(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_di;
    int sv_si;
    int ts3;
    int ts4;
    sv_di = di;
    sv_si = si;
    di = P.arg0;
    si = P.arg1;
    if (di > 2) {
        if (si > 2) {
            ts3 = si - 2;
            ts4 = di - 2;
            L_Text_OpenBoxAnimated();
            /* leftover push si - 2 */
            /* leftover push di - 2 */
            goto L6102;
        }
        ts3 = si;
        ts4 = di - 2;
        L_Text_GrowWidth(di - 2, si);
        goto L6105;
    }
    if (si <= 2) goto L6105;
    ts3 = si - 2;
    ts4 = di;
    L_Text_GrowHeight();
    /* leftover push si - 2 */
    /* leftover push di */
L6102:;
L6105:;
    ts3 = 1;
    L_WaitVBL(1);
    ts4 = si;
    ax = L_Text_DrawBoxCentered(di, si);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_GrowWidth @0x611a =====
int L_Text_GrowWidth(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_si;
    sv_si = si;
    si = P.arg0;
    if (si > 2) {
        L_Text_GrowWidth(si - 2, P.arg1);
    }
    L_WaitVBL(1);
    ax = L_Text_DrawBoxCentered(si, P.arg1);
    si = sv_si;
    return ax;
}


// ===== L_Text_GrowHeight @0x614b =====
int L_Text_GrowHeight(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    int sv_si;
    int ts2;
    sv_si = si;
    si = P.arg1;
    if (si > 2) {
        ts2 = si - 2;
        L_Text_GrowHeight(P.arg0, si - 2);
    }
    ts2 = 1;
    L_WaitVBL(1);
    ax = L_Text_DrawBoxCentered(P.arg0, si);
    si = sv_si;
    return ax;
}


// ===== L_Text_DrawStyledFrame @0x617c =====
int L_Text_DrawStyledFrame(p0,p1,p2,p3,p4)
int p0; int p1; int p2; int p3; int p4; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; i16 arg4; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3; P.arg4=p4;

    int sv_di;
    int sv_si;
    int ts3;
    int ts4;
    int ts5;
    sv_di = di;
    sv_si = si;
    di = P.arg4;
    di = (di * 0x16) + 1;
    si = P.arg0 + 1;
    while (si < P.arg2) {
        ts3 = di + 1;
        ts4 = ((P.arg1 << 1) << 1) << 1;
        ts5 = si;
        L_EGA_DrawTile8_Latch(si, ((P.arg1 << 1) << 1) << 1, di + 1);
        ts3 = di + 6;
        ts4 = ((P.arg3 << 1) << 1) << 1;
        ts5 = si;
        L_EGA_DrawTile8_Latch(si, ((P.arg3 << 1) << 1) << 1, di + 6);
        si++;
    }
    si = P.arg1 + 1;
    while (si < P.arg3) {
        ts3 = di + 3;
        ts4 = ((si << 1) << 1) << 1;
        L_EGA_DrawTile8_Latch(P.arg0, ((si << 1) << 1) << 1, di + 3);
        ts3 = di + 4;
        ts4 = ((si << 1) << 1) << 1;
        L_EGA_DrawTile8_Latch(P.arg2, ((si << 1) << 1) << 1, di + 4);
        si++;
    }
    ts3 = di;
    ts4 = ((P.arg1 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg0, ((P.arg1 << 1) << 1) << 1, di);
    ts3 = (di + 1) + 1;
    ts4 = ((P.arg1 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg2, ((P.arg1 << 1) << 1) << 1, (di + 1) + 1);
    ts3 = di + 7;
    ts4 = ((P.arg3 << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(P.arg2, ((P.arg3 << 1) << 1) << 1, di + 7);
    ts3 = di + 5;
    ts4 = ((P.arg3 << 1) << 1) << 1;
    ax = L_EGA_DrawTile8_Latch(P.arg0, ((P.arg3 << 1) << 1) << 1, di + 5);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_WaitKey @0x6268 =====
int L_Text_WaitKey() {
    int sv_di;
    int sv_si;
    int ts4;
    int ts5;
    sv_di = di;
    sv_si = si;
    do {
        si = 9;
        goto L6293;
    L6272:;
        ax = si;
        si++;
        ts4 = ax;
        ts5 = ((W(text_y) << 1) << 1) << 1;
        L_EGA_DrawTile8_Latch(W(text_x), ((W(text_y) << 1) << 1) << 1, ax);
        ts4 = 5;
        L_WaitVBL(5);
    L6293:;
        ax = L_Keyboard_GetKey(1);
        di = ax & 0xff;
        if ((ax & 0xff) == 0 && si < 0xd) goto L6272;
    } while (!di);
    ts4 = 0x20;
    ts5 = ((W(text_y) << 1) << 1) << 1;
    L_EGA_DrawTile8_Latch(W(text_x), ((W(text_y) << 1) << 1) << 1, 0x20);
    ts4 = 0;
    ax = L_Keyboard_GetKey(0);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_InputLine @0x65b7 =====
int L_Text_InputLine(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;
    struct { i16 v1; } V = {0};

    int sv_di;
    int sv_si;
    int ts4;
    int ts5;

    sv_di = di;
    sv_si = si;
    si = 0;
    /* leftover push si */
    /* leftover push di */
    do {
        ax = L_Text_WaitKey();
        ax = L_toupper(ax & 0xff);
        (*(u8*)&V.v1) = al;
        if ((al == 0x7f || al == 8) && si > 0) {
            si--;
            ts4 = 0x20;
            ts5 = ((W(text_y) << 1) << 1) << 1;
            ax = ((W(text_y) << 1) << 1) << 1;
            ax = L_EGA_DrawTile8_Latch(W(text_x), ((W(text_y) << 1) << 1) << 1, 0x20);
            W(text_x)--;
        }
        if ((*(u8*)&V.v1) >= 0x20 && (*(u8*)&V.v1) <= 0x7a && si < P.arg1) {
            MB(P.arg0 + si) = (*(u8*)&V.v1);
            si++;
            ts4 = (signed char)(*(u8*)&V.v1);
            ts5 = ((W(text_y) << 1) << 1) << 1;
            ax = W(text_x);
            W(text_x)++;
            L_EGA_DrawTile8_Latch(ax, ((W(text_y) << 1) << 1) << 1, (signed char)(*(u8*)&V.v1));
        }
    } while ((*(u8*)&V.v1) != 0x1b && (*(u8*)&V.v1) != 0xd);
    di = si;
    while (di < P.arg1) {
        MB(P.arg0 + di) = 0;
        di++;
    }
    if ((*(u8*)&V.v1) == 0xd) {
        ax = 1;
        di = sv_di; si = sv_si;
        return ax;
    }
    ax = 0;
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_RLEW_Compress_UNUSED @0x778e =====
int L_RLEW_Compress_UNUSED(p0,p1,p2,p3,p4,p5)
int p0; int p1; int p2; int p3; int p4; int p5; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; i16 arg4; i16 arg5; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3; P.arg4=p4; P.arg5=p5;
    struct { i16 ve; i16 vc; i16 va; i16 v8; i16 v6; i16 v4; i16 v2; } V = {0};



    int sv_di;
    int sv_si;
    int32_t t1;
    int32_t t2;
    int32_t t3;
    int32_t t4;
    int32_t t5;
    int32_t t6;
    int32_t t7;









    sv_di = di;
    sv_si = si;
    V.va = P.arg4;
    V.v8 = P.arg5;
    P.arg4 += 4;
    V.ve = P.arg0 + (LOWORD(((*(int32_t*)&P.arg2) + 1L) / 2L) << 1);
    V.vc = P.arg1;
    do {
        si = 1;
        t1 = (*(int32_t*)&P.arg0); /* far ptr */
        es = SEG(t1);
        V.v6 = WF(SEG(t1), OFF(t1));
        goto L77dd;
    L77dc:;
        si++;
    L77dd:;
        P.arg0 += 2;
        t2 = (*(int32_t*)&P.arg0); /* far ptr */
        es = SEG(t2);
        if (WF(SEG(t2), OFF(t2)) == V.v6 && (u16)P.arg0 < (u16)V.ve) goto L77dc;
        if ((u16)si > 3 || V.v6 == -258) {
            t3 = (*(int32_t*)&P.arg4); /* far ptr */
            es = SEG(t3);
            WF(SEG(t3), OFF(t3)) = 0xfefe;
            P.arg4 += 2;
            t4 = (*(int32_t*)&P.arg4); /* far ptr */
            es = SEG(t4);
            WF(SEG(t4), OFF(t4)) = si;
            P.arg4 += 2;
            t5 = (*(int32_t*)&P.arg4); /* far ptr */
            es = SEG(t5);
            WF(SEG(t5), OFF(t5)) = V.v6;
            P.arg4 += 2;
        } else {
            di = 1;
            while ((u16)di <= (u16)si) {
                t6 = (*(int32_t*)&P.arg4); /* far ptr */
                es = SEG(t6);
                WF(SEG(t6), OFF(t6)) = V.v6;
                P.arg4 += 2;
                di++;
            }
        }
    } while ((u16)P.arg0 < (u16)V.ve);
    V.v4 = LOWORD(((((uint32_t)P.arg4) - ((uint32_t)V.va)) / 2L) << 1);
    V.v2 = HIWORD(((((uint32_t)P.arg4) - ((uint32_t)V.va)) / 2L) << 1);
    t7 = (*(int32_t*)&V.va); /* far ptr */
    es = SEG(t7);
    WF(SEG(t7), OFF(t7)) = P.arg2;
    WF(SEG(t7), OFF(t7) + 2) = P.arg3;
    di = sv_di;
    si = sv_si;
    return (*(int32_t*)&V.v4);
}


// ===== L_RlewDecode @0x7881 =====
int L_RlewDecode(p0,p1,p2,p3)
int p0; int p1; int p2; int p3; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3;
    struct { i16 va; i16 v8; i16 v6; i16 v4; i16 v2; } V = {0};


    int sv_di;
    int sv_si;
    int32_t t1;
    int32_t t2;
    int32_t t3;
    int32_t t4;
    int32_t t5;
    int32_t t6;






    sv_di = di;
    sv_si = si;
    t1 = (*(int32_t*)&P.arg0); /* far ptr */
    es = SEG(t1);
    ax = WF(SEG(t1), OFF(t1) + 2);
    V.v4 = WF(SEG(t1), OFF(t1));
    V.v2 = ax;
    V.va = P.arg2 + (LOWORD((*(int32_t*)&V.v4) / 2L) << 1);
    V.v8 = P.arg3;
    P.arg0 += 4;
    do {
        t2 = (*(int32_t*)&P.arg0); /* far ptr */
        es = SEG(t2);
        di = WF(SEG(t2), OFF(t2));
        P.arg0 += 2;
        if (di != -258) {
            t3 = (*(int32_t*)&P.arg2); /* far ptr */
            es = SEG(t3);
            WF(SEG(t3), OFF(t3)) = di;
            P.arg2 += 2;
        } else {
            t4 = (*(int32_t*)&P.arg0); /* far ptr */
            es = SEG(t4);
            V.v6 = WF(SEG(t4), OFF(t4));
            P.arg0 += 2;
            t5 = (*(int32_t*)&P.arg0); /* far ptr */
            es = SEG(t5);
            di = WF(SEG(t5), OFF(t5));
            P.arg0 += 2;
            si = 1;
            while ((u16)si <= (u16)V.v6) {
                t6 = (*(int32_t*)&P.arg2); /* far ptr */
                es = SEG(t6);
                WF(SEG(t6), OFF(t6)) = di;
                P.arg2 += 2;
                si++;
            }
        }
        ax = P.arg2;
    } while ((u16)P.arg2 < (u16)V.va);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_WorldMap_ScanMarkers @0x805e =====
int L_WorldMap_ScanMarkers() {
    struct { i16 v2; } V = {0};
    int sv_di;
    int sv_si;
    int32_t t2;

    sv_di = di;
    sv_si = si;
    V.v2 = 0;
    /* leftover push si */
    /* leftover push di */
    while (V.v2 < 0x10) {
        MW((V.v2 * 6) - 0x58f2) = 0;
        V.v2++;
    }
    cx = 0;
    goto L8121;
L808a:;
    di = 0;
    while (di < W(g_level_width)) {
        ax = ((cx * W(g_level_width)) + di) << 1;
        t2 = D(plane1_ptr); /* far ptr */
        es = SEG(t2);
        ax = WF(SEG(t2), OFF(t2) + ax) & 0x7fff;
        si = WF(SEG(t2), OFF(t2) + ax) & 0x7fff;
        if (ax > 0 && ax < 0x100 && MW((ax * 6) - 0x58f8) == 0) {
            MW((si * 6) - 0x58f8) = di;
            MW((si * 6) - 0x58f6) = cx;
            MW((si * 6) - 0x58f4) = 0;
            if ((WF(es, W(plane1_ptr) + (((di + (cx * W(g_level_width))) + 1) << 1)) & 0x7fff) == si) {
                di++;
                MW((si * 6) - 0x58f4) = 1;
            }
        }
        di++;
    }
    cx = cx + 1;
L8121:;
    ax = cx;
    if (cx >= W(g_level_height)) {
        di = sv_di; si = sv_si;
        return ax;
    }
    goto L808a;
L812c:;
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_Text_ClearLastBox @0x8132 =====
int L_Text_ClearLastBox() {
    return L_Text_FillRect(W(box_x1), W(box_y1), W(box_x2), W(box_y2), 0);
}


// ===== L_TextPager_ScrollEGA @0xb640 =====
int L_TextPager_ScrollEGA(p0,p1,p2)
int p0; int p1; int p2; {
    struct { i16 arg0; i16 arg1; i16 arg2; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2;
    struct { i16 v2; } V = {0};

    int sv_di;
    int sv_si;
    int32_t t1;
    int32_t t2;
    int ts3;
    int ts4;

    sv_di = di;
    sv_si = si;
    V.v2 = ((((P.arg1 - P.arg0) << 1) << 1) << 1) * 0x30;
    ax = P.arg2;
    /* leftover push si */
    /* leftover push di */
    if (P.arg2) {
        if (ax == 1) goto Lb6cd;
        di = sv_di; si = sv_si;
        return ax;
    }
    ts3 = ah << 8 | 5;
    ts4 = 0x3ce;
    ax = outportb(0x3ce, ah << 8 | 5);
    ts3 = ah << 8 | 1;
    ts4 = 0x3cf;
    ax = outportb(0x3cf, ah << 8 | 1);
    ts3 = ah << 8 | 2;
    ts4 = 0x3c4;
    ax = outportb(0x3c4, ah << 8 | 2);
    ts3 = ah << 8 | 0xf;
    ts4 = 0x3c5;
    outportb(0x3c5, ah << 8 | 0xf);
    P.arg0 = P.arg0 * 0x180;
    /* pushf */
    ts3 = si;
    ts4 = di;
    di = P.arg0;
    si = di;
    si = si + 0x180;
    es = W(offscreen_seg);
    ax = W(offscreen_seg);
    t1 = DS;
    DS = ax;
    cx = V.v2;
    memcpy_repb(di, si, cx);
    DS = t1;
    di = ts4;
    si = ts3;
    /* popf */
    di = sv_di; si = sv_si;
    return ax;
Lb6cd:;
    ts3 = ah << 8 | 5;
    ts4 = 0x3ce;
    ax = outportb(0x3ce, ah << 8 | 5);
    ts3 = ah << 8 | 1;
    ts4 = 0x3cf;
    ax = outportb(0x3cf, ah << 8 | 1);
    ts3 = ah << 8 | 2;
    ts4 = 0x3c4;
    ax = outportb(0x3c4, ah << 8 | 2);
    ts3 = ah << 8 | 0xf;
    ts4 = 0x3c5;
    outportb(0x3c5, ah << 8 | 0xf);
    P.arg1 = P.arg1 * 0x180;
    P.arg1 += 0x17f;
    /* pushf */
    ts3 = si;
    ts4 = di;
    di = P.arg1;
    si = di;
    si = si - 0x180;
    es = W(offscreen_seg);
    ax = W(offscreen_seg);
    t2 = DS;
    DS = ax;
    cx = V.v2;
    memcpy_repb(di, si, cx);
    DS = t2;
    di = ts4;
    si = ts3;
    /* popf */
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L_TileCache_Invalidate @0xb736 =====
int L_TileCache_Invalidate() {
    int sv_di;
    sv_di = di;
    es = DS;
    di = 0x5b16;
    cx = 0x126;
    ax = 0xffff;
    memset_repw(di, ax, cx);
    di = 0x5db8;
    cx = 0x126;
    memset_repw(di, ax, cx);
    di = sv_di;
    return ax;
}


// ===== L_EGA_ComputePageOffsets @0xb87c =====
int L_EGA_ComputePageOffsets() {
    MW(0x35ba) = 4;
    if (!(!(W(cam_x_lo) & 0x800))) {
        MW(0x35ba)++;
    }
    MW(0x35b8) = MW(0x6ed1) & 7;
    MW(0x5652) ^= 1;
    if ((MW(0x5652) & 1) == 0) {
        cx = 0xa000;
    } else {
        MW(0x35ba) += 0x3000;
        cx = 0xa300;
    }
    MW(0x35b2) = cx;
    MW(0x35ba) += ((MW(0x6ed5) & 0xf) * 0x30) + 0x600;
    ax = (((u16)(((u16)(((u16)(((u16)MW(0x35ba)) >> 1)) >> 1)) >> 1)) >> 1) + 0xa000;
    W(offscreen_seg) = ax;
    return ax;
}


// ===== L_EGA_DrawTile8_Latch @0xb8e0 =====
int L_EGA_DrawTile8_Latch(p0,p1,p2)
int p0; int p1; int p2; {
    struct { i16 arg0; i16 arg1; i16 arg2; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2;

    int sv_di;
    int sv_si;
    sv_di = di;
    sv_si = si;
    es = W(offscreen_seg);
    di = P.arg0;
    di = di + MW((P.arg1 << 1) + 0x380c);
    CLI();
    outport(0x3ce, 0x105);
    si = P.arg2;
    si <<= 1;
    si <<= 1;
    si <<= 1;
    DS = MW(0x8300);
    cx = di;
    ax = MW(0x8300);
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    movsb(di, si);
    di = di + 0x2f;
    STI();
    DS = SS;
    di = sv_di;
    si = sv_si;
    return MK_LONG(0x3ce, SS);
}


// ===== L_Keyboard_GetKey @0xbdce =====
int L_Keyboard_GetKey(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    ax = P.arg0;
    bh = 0;
    if (!P.arg0) {
        do {
            bl = B(g_last_scancode);
            if (B(g_last_scancode) >= 0) goto Lbdda;
            B(g_last_scancode) = bl & 0x7f;
            al = MB((bh << 8 | bl & 0x7f) + 0x50b0);
            ah = bl & 0x7f;
            bl = bl & 0x7f;
        } while (!MB((bh << 8 | bl & 0x7f) + 0x50b0));
        B(g_last_ascii) = al;
        return ax;
    }
    bl = B(g_last_scancode);
    if ((B(g_last_scancode) & 0x80) == 0) {
        return 0;
    }
    B(g_last_ascii) = MB((bh << 8 | bl & 0x7f) + 0x50b0);
    al = MB((bh << 8 | bl & 0x7f) + 0x50b0);
    ah = bl & 0x7f;
    if (MB((bh << 8 | bl & 0x7f) + 0x50b0) != 0) return ax;
    ah = 0;
Lbe18:;
    return ax;
    Lbdda:;
}

// ===== L_Sound_Play @0xbef3 =====
int L_Sound_Play(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int sv_si;
    sv_si = si;
    if (!(!(MW(0x5151) & 0xffff))) {
        si = sv_si;
        return ax;
    }
    si = P.arg0;
    si <<= 1;
    si <<= 1;
    si <<= 1;
    si <<= 1;
    es = W(sound_seg);
    al = BF(W(sound_seg), si + 2);
    ah = HIBYTE(W(sound_seg));
    if ((u16)BF(W(sound_seg), si + 2) < (u16)B(sound_priority)) {
        si = sv_si;
        return ax;
    }
    B(sound_priority) = al;
    ax = WF(es, si);
    W(sound_ptr) = ax;
Lbf27:;
    si = sv_si;
    return ax;
}


// ===== L_Sound_Stop @0xbf2a =====
int L_Sound_Stop() {
    if (!(!(MW(0x5151) & 0xffff))) {
        return ax;
    }
    W(sound_ptr) = 0;
    B(sound_priority) = LOBYTE(0);
    CLI();
    al = inportb(0x61);
    outportb(0x61, al & 0xfd);
    STI();
    return HIBYTE(0) << 8 | al & 0xfd;
}


// ===== L_Sound_Push @0xbf44 =====
int L_Sound_Push() {
    if (!(!(MW(0x5151) & 0xffff))) {
        return ax;
    }
    ax = W(sound_ptr);
    MW(0x514d) = ax;
    MB(0x514f) = B(sound_priority);
    MB(0x5150) = B(sound_int8_counter);
    return L_Sound_Stop();
}


// ===== L_Sound_Pop @0xbf63 =====
int L_Sound_Pop() {
    if (!(!(MW(0x5151) & 0xffff))) {
        return ax;
    }
    ax = MW(0x514d);
    W(sound_ptr) = ax;
    B(sound_priority) = MB(0x514f);
    B(sound_int8_counter) = MB(0x5150);
    return ah << 8 | MB(0x5150);
}


// ===== L_Rnd_Next @0xc0ce =====
int L_Rnd_Next() {
    bx = (MW(0x5157) + 1) & 0xff;
    MW(0x5157) = bx;
    return MB(bx + 0x5159);
}


// ===== L_WaitVBL @0xc0e2 =====
int L_WaitVBL(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int sv_si;
    sv_si = si;
    cx = P.arg0;
    do {
        al = inportb(0x3da);
        if ((al & 8) != 0) goto Lc0e9;
        do {
            al = inportb(0x3da);
        } while (!(al & 8));
        bx = 0x64;
        do {
            bx = bx - 1;
        } while ((bx - 1) != 0);
        cx--;
    } while (cx != 0);
    si = sv_si;
    return ax;
    Lc0e9:;
}

// ===== L_EGA_SelectPlane @0xc104 =====
int L_EGA_SelectPlane(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    CLI();
    outport(0x3ce, 5);
    outport(0x3ce, ((*(u8*)&P.arg0) << 8 | 4));
    outport(0x3c4, (1 << (*(u8*)&P.arg0) << 8 | 2));
    STI();
    return MK_LONG(0x3c4, 1 << (*(u8*)&P.arg0) << 8 | 2);
}


// ===== L_Video_ProbeCRTC @0xc27d =====
int L_Video_ProbeCRTC() {
    outportb(dx, 0xf);
    al = inportb(dx + 1);
    outportb(dx + 1, 0x66);
    cx = 0x100;
    dx = dx + 1;
    do {
        cx--;
    } while (cx != 0);
    al = inportb(dx);
    /* xchg al,ah */
    outportb(dx, al);
    if (ah == 0x66) return ax;
    /* stc */
Lc296:;
    return ax;
}


// ===== L_Rle_Init @0xc2d5 =====
int L_Rle_Init() {
    MW(0x52c5) = 0;
    MW(0x52c8) = 1;
    MW(0x52c1) = 0;
    MW(0x52c3) = 0;
    si = MW(0x52bb);
    di = MW(0x52b9);
    return ax;
}


// ===== L_Rle_FlushRun @0xc2f6 =====
int L_Rle_FlushRun() {
    struct { i16 v8; } V = {0};
    int sv_si;
    int32_t t1;
    int ts2;

    sv_si = si;
    ts2 = ax;
    t1 = es;
    es = MW(0x52b5);
    al = LOBYTE(MW(0x52c5)) - 2;
    ah = HIBYTE(MW(0x52c5));
    stosb(di, al);
    al = MB(0x52c7);
    stosb(di, al);
    si = MW(0x52bb);
    si++;
    si = si + MW(0x52c5);
    MW(0x52bb) = si;
    MD(0x52c1) += 2; /* V.v8: carry pair merged */
    MW(0x52c5) = 0;
    es = t1;
    si = sv_si;
    return ts2;
}


// ===== L_Rle_FlushLiterals @0xc328 =====
int L_Rle_FlushLiterals() {
    struct { i16 v8; } V = {0};
    int sv_si;
    int32_t t1;
    int32_t t5;
    int ts1;

    sv_si = si;
    ts1 = ax;
    t1 = es;
    es = MW(0x52b5);
    al = LOBYTE(MW(0x52c8)) + 0x7f;
    ah = HIBYTE(MW(0x52c8));
    stosb(di, al);
    cx = MW(0x52c8);
    ax = MW(0x52c8) + 1;
    MD(0x52c1) += (int32_t)(uint16_t)(MW(0x52c8) + 1); /* V.v8: carry pair merged */
    si = MW(0x52bb);
    t5 = DS;
    DS = MW(0x52b7);
    memcpy_repb(di, si, cx);
    DS = t5;
    MW(0x52c8) = 0;
    MW(0x52bb) = si;
    si = sv_si;
    es = t1;
    ax = ts1;
    si = sv_si;
    return ax;
}


// ===== L_atexit @0xc587 =====
int L_atexit(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    if (MW(0x52cc) == 0x20) {
        return 1;
    }
    MW((MW(0x52cc) << 1) - 0x5400) = P.arg0;
    MW(0x52cc)++;
    ax = 0;
    return ax;
}


// ===== L_printf @0xc935 =====
int L_printf(p0,p1)
int p0; int p1; {
    struct { i16 arg0; i16 arg1; } P; P.arg0=p0; P.arg1=p1;

    return L___vprinter();
}


// ===== L_toupper @0xcd36 =====
int L_toupper(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    dx = P.arg0;
    if (P.arg0 == -1) {
        return 0xffff;
    }
    al = dl;
    ah = 0;
    if (!(!(MB(dl + 0x52cf) & 8))) {
        return dl - 32;
    }
    al = dl;
    ah = 0;
    return ax;
}


// ===== L_brk @0xcefe =====
int L_brk(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    ax = P.arg0;
    if ((u16)P.arg0 < (u16)(sp - 0x200)) {
        MW(0x9a) = ax;
        return 0;
    }
    MW(0x92) = 8;
    ax = 0xffff;
    return ax;
}


// ===== L___brk @0xcf51 =====
int L___brk(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    return L_brk(P.arg0);
}


// ===== L_CritErr_Return @0xd20f =====
int L_CritErr_Return(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int ts0;
    int ts1;
    di = ts1;
    si = ts0;
    es = DS;
    return ax; /* iret */
}


// ===== L___IOerror @0xd296 =====
int L___IOerror(p0)
int p0; {
    struct { i16 arg0; } P; P.arg0=p0;

    int sv_si;
    sv_si = si;
    si = P.arg0;
    if (si < 0) goto Ld2b6;
    if (si <= 0x58) goto Ld2a9;
Ld2a6:;
    si = 0x57;
Ld2a9:;
    MW(0x5566) = si;
    si = (signed char)MB(si + 0x5568);
    goto Ld2c7;
Ld2b6:;
    ax = -si;
    si = -si;
    if (ax > 0x23) goto Ld2a6;
    MW(0x5566) = 0xffff;
Ld2c7:;
    MW(0x92) = si;
    si = sv_si;
    return 0xffff;
}


// ===== L___vprinter @0xd7a9 =====
int L___vprinter() {
    struct { i16 v16; i16 v14; i16 v12; } V = {0};



    V.v12 = 0;
    V.v14 = 0x50;
    V.v16 = 0;
    goto Ld809;
    Ld809:;
}

// ===== L__vprinter_putc @0xd7d0 =====
int L__vprinter_putc() {
    struct { i16 v14; } V = {0};

    BF(ss, di) = al;
    di++;
    (*(u8*)&V.v14)--;
    if ((*(u8*)&V.v14) <= 0) goto Ld808;
    Ld808:;
}

// ===== L__far_split_block @0xdec1 =====
int L__far_split_block() {
    MW(0) -= ax;
    bx = dx;
    dx = dx + MW(0);
    DS = dx;
    MW(0) = ax;
    MW(2) = bx;
    DS = dx + MW(0);
    MW(2) = dx;
    return 4;
}


// ===== L__F_SCOPY_prolog @0xe29b =====
int L__F_SCOPY_prolog() {
    es = DS;
    /* leftover push CS */
    /* leftover push ES */
}


// ===== L_F_SCOPY @0xe29e =====
int L_F_SCOPY(p0,p1,p2,p3,p4)
int p0; int p1; int p2; int p3; int p4; {
    struct { i16 arg0; i16 arg1; i16 arg2; i16 arg3; i16 arg4; } P; P.arg0=p0; P.arg1=p1; P.arg2=p2; P.arg3=p3; P.arg4=p4;


    int sv_di;
    int sv_si;
    int32_t t1;
    int32_t t2;
    sv_di = di;
    sv_si = si;
    t1 = (*(int32_t*)&P.arg1); /* far ptr */
    si = OFF(t1);
    t2 = (*(int32_t*)&P.arg3); /* far ptr */
    di = OFF(t2);
    es = SEG(t2);
    cx = ((u16)cx) >> 1;
    memcpy_repw(di, si, cx);
    cx = cx + cx /*carry*/;
    memcpy_repb(di, si, cx);
    di = sv_di;
    si = sv_si;
    return ax;
}


// ===== L__near_unlink_free @0xe380 =====
int L__near_unlink_free() {
    di = MW(bx + 6);
    if (bx != di) {
        MW(0x562e) = di;
        si = MW(bx + 4);
        MW(di + 4) = si;
        MW(si + 6) = di;
        return ax;
    }
    MW(0x562e) = 0;
    return ax;
}


// ===== L__near_insert_free @0xe39c =====
int L__near_insert_free() {
    si = MW(0x562e);
    if (si) {
        di = MW(si + 6);
        MW(si + 6) = bx;
        MW(di + 4) = bx;
        MW(bx + 6) = di;
        MW(bx + 4) = si;
        return ax;
    }
    MW(0x562e) = bx;
    MW(bx + 4) = bx;
    MW(bx + 6) = bx;
    return ax;
}


// ===== L__fpnormalize @0xe57a =====
int L__fpnormalize() {
    int ts0;
    ts0 = cx;
    ax = (bl << 8 | al) & 0xf;
    bx = (HIBYTE(((u16)bx) >> 4) << 8 | bl) & 0xf;
    if ((dx + (((u16)ax) >> 4)) != (ts0 + (((u16)bx) >> 4))) return ax;
Le59a:;
    return ax;
}


#undef int
int32_t w_ResetDrawLists(i16*a){  L_ResetDrawLists(); return ax; }
int32_t w_Joystick_ReadButtons(i16*a){ int32_t r= L_Joystick_ReadButtons(); return r; }
int32_t w_Yorp_Stand(i16*a){ int32_t r= L_Yorp_Stand(); return r; }
int32_t w_Yorp_Stunned(i16*a){ int32_t r= L_Yorp_Stunned(); return r; }
int32_t w_Garg_Move(i16*a){  L_Garg_Move(); return ax; }
int32_t w_Garg_Stand(i16*a){  L_Garg_Stand(); return ax; }
int32_t w_Vort_Jump(i16*a){  L_Vort_Jump(); return ax; }
int32_t w_Vort_Stand(i16*a){ int32_t r= L_Vort_Stand(); return r; }
int32_t w_Can_Walk(i16*a){  L_Can_Walk(); return ax; }
int32_t w_Can_Pause(i16*a){ int32_t r= L_Can_Pause(); return r; }
int32_t w_Tank_Walk(i16*a){  L_Tank_Walk(); return ax; }
int32_t w_Tank_Init(i16*a){  L_Tank_Init(); return ax; }
int32_t w_Tank_Pause(i16*a){  L_Tank_Pause(); return ax; }
int32_t w_Tank_Contact(i16*a){  L_Tank_Contact(); return ax; }
int32_t w_IceChunk_Think(i16*a){  L_IceChunk_Think(); return ax; }
int32_t w_Obj_Remove(i16*a){  L_Obj_Remove(); return ax; }
int32_t w_Obj_BoxesOverlap(i16*a){ int32_t r= L_Obj_BoxesOverlap(a[0],a[1]); return r; }
int32_t w_Obj_AccelX(i16*a){  L_Obj_AccelX(a[0]); return ax; }
int32_t w_Obj_AccelY(i16*a){  L_Obj_AccelY(a[0],a[1]); return ax; }
int32_t w_Obj_ApplyGravity(i16*a){  L_Obj_ApplyGravity(); return ax; }
int32_t w_Obj_MoveAndCollide(i16*a){ int32_t r= L_Obj_MoveAndCollide(); return r; }
int32_t w_Obj_TileCollide(i16*a){ int32_t r= L_Obj_TileCollide(); return r; }
int32_t w_Obj_ClipToView(i16*a){ int32_t r= L_Obj_ClipToView(); return r; }
int32_t w_Nop(i16*a){  L_Nop(); return ax; }
int32_t w_Camera_Update(i16*a){  L_Camera_Update(); return ax; }
int32_t w_Player_PogoGround(i16*a){  L_Player_PogoGround(); return ax; }
int32_t w_Player_DeathFly(i16*a){  L_Player_DeathFly(); return ax; }
int32_t w_Player_Die(i16*a){  L_Player_Die(); return ax; }
int32_t w_Player_DieForced(i16*a){  L_Player_DieForced(); return ax; }
int32_t w_ShotSplash_Think(i16*a){  L_ShotSplash_Think(); return ax; }
int32_t w_Shot_Think(i16*a){  L_Shot_Think(); return ax; }
int32_t w_Corpse_Think(i16*a){ int32_t r= L_Corpse_Think(); return r; }
int32_t w_Death_Animate(i16*a){ int32_t r= L_Death_Animate(); return r; }
int32_t w_Demo_StartRecording(i16*a){ int32_t r= L_Demo_StartRecording(); return r; }
int32_t w_EGA_SetLineCompare(i16*a){  L_EGA_SetLineCompare(a[0]); return ax; }
int32_t w_EGA_SetScreenStart(i16*a){ int32_t r= L_EGA_SetScreenStart(a[0]); return r; }
int32_t w_Text_DrawBox(i16*a){ int32_t r= L_Text_DrawBox(a[0],a[1],a[2],a[3]); return r; }
int32_t w_Text_DrawBoxCentered(i16*a){  L_Text_DrawBoxCentered(a[0],a[1]); return ax; }
int32_t w_Text_FillRect(i16*a){  L_Text_FillRect(a[0],a[1],a[2],a[3],a[4]); return ax; }
int32_t w_Text_OpenBoxAnimated(i16*a){  L_Text_OpenBoxAnimated(a[0],a[1]); return ax; }
int32_t w_Text_GrowWidth(i16*a){  L_Text_GrowWidth(a[0],a[1]); return ax; }
int32_t w_Text_GrowHeight(i16*a){  L_Text_GrowHeight(a[0],a[1]); return ax; }
int32_t w_Text_DrawStyledFrame(i16*a){  L_Text_DrawStyledFrame(a[0],a[1],a[2],a[3],a[4]); return ax; }
int32_t w_Text_WaitKey(i16*a){  L_Text_WaitKey(); return ax; }
int32_t w_Text_InputLine(i16*a){ int32_t r= L_Text_InputLine(a[0],a[1]); return r; }
int32_t w_RLEW_Compress_UNUSED(i16*a){ int32_t r= L_RLEW_Compress_UNUSED(a[0],a[1],a[2],a[3],a[4],a[5]); return r; }
int32_t w_RlewDecode(i16*a){  L_RlewDecode(a[0],a[1],a[2],a[3]); return ax; }
int32_t w_WorldMap_ScanMarkers(i16*a){  L_WorldMap_ScanMarkers(); return ax; }
int32_t w_Text_ClearLastBox(i16*a){  L_Text_ClearLastBox(); return ax; }
int32_t w_TextPager_ScrollEGA(i16*a){  L_TextPager_ScrollEGA(a[0],a[1],a[2]); return ax; }
int32_t w_TileCache_Invalidate(i16*a){  L_TileCache_Invalidate(); return ax; }
int32_t w_EGA_ComputePageOffsets(i16*a){  L_EGA_ComputePageOffsets(); return ax; }
int32_t w_EGA_DrawTile8_Latch(i16*a){ int32_t r= L_EGA_DrawTile8_Latch(a[0],a[1],a[2]); return r; }
int32_t w_Keyboard_GetKey(i16*a){ int32_t r= L_Keyboard_GetKey(a[0]); return r; }
int32_t w_Sound_Play(i16*a){  L_Sound_Play(a[0]); return ax; }
int32_t w_Sound_Stop(i16*a){ int32_t r= L_Sound_Stop(); return r; }
int32_t w_Sound_Push(i16*a){ int32_t r= L_Sound_Push(); return r; }
int32_t w_Sound_Pop(i16*a){ int32_t r= L_Sound_Pop(); return r; }
int32_t w_Rnd_Next(i16*a){ int32_t r= L_Rnd_Next(); return r; }
int32_t w_WaitVBL(i16*a){  L_WaitVBL(a[0]); return ax; }
int32_t w_EGA_SelectPlane(i16*a){ int32_t r= L_EGA_SelectPlane(a[0]); return r; }
int32_t w_Video_ProbeCRTC(i16*a){  L_Video_ProbeCRTC(); return ax; }
int32_t w_Rle_Init(i16*a){  L_Rle_Init(); return ax; }
int32_t w_Rle_FlushRun(i16*a){ int32_t r= L_Rle_FlushRun(); return r; }
int32_t w_Rle_FlushLiterals(i16*a){ int32_t r= L_Rle_FlushLiterals(); return r; }
int32_t w_atexit(i16*a){ int32_t r= L_atexit(a[0]); return r; }
int32_t w_printf(i16*a){  L_printf(a[0],a[1]); return ax; }
int32_t w_toupper(i16*a){ int32_t r= L_toupper(a[0]); return r; }
int32_t w_brk(i16*a){ int32_t r= L_brk(a[0]); return r; }
int32_t w___brk(i16*a){ int32_t r= L___brk(a[0]); return r; }
int32_t w_CritErr_Return(i16*a){  L_CritErr_Return(a[0]); return ax; }
int32_t w___IOerror(i16*a){ int32_t r= L___IOerror(a[0]); return r; }
int32_t w___vprinter(i16*a){  L___vprinter(); return ax; }
int32_t w__vprinter_putc(i16*a){  L__vprinter_putc(); return ax; }
int32_t w__far_split_block(i16*a){ int32_t r= L__far_split_block(); return r; }
int32_t w__F_SCOPY_prolog(i16*a){  L__F_SCOPY_prolog(); return ax; }
int32_t w_F_SCOPY(i16*a){  L_F_SCOPY(a[0],a[1],a[2],a[3],a[4]); return ax; }
int32_t w__near_unlink_free(i16*a){  L__near_unlink_free(); return ax; }
int32_t w__near_insert_free(i16*a){  L__near_insert_free(); return ax; }
int32_t w__fpnormalize(i16*a){  L__fpnormalize(); return ax; }
int32_t call_by_index(int i,i16*a){ switch(i){ case 0: return w_ResetDrawLists(a); case 1: return w_Joystick_ReadButtons(a); case 2: return w_Yorp_Stand(a); case 3: return w_Yorp_Stunned(a); case 4: return w_Garg_Move(a); case 5: return w_Garg_Stand(a); case 6: return w_Vort_Jump(a); case 7: return w_Vort_Stand(a); case 8: return w_Can_Walk(a); case 9: return w_Can_Pause(a); case 10: return w_Tank_Walk(a); case 11: return w_Tank_Init(a); case 12: return w_Tank_Pause(a); case 13: return w_Tank_Contact(a); case 14: return w_IceChunk_Think(a); case 15: return w_Obj_Remove(a); case 16: return w_Obj_BoxesOverlap(a); case 17: return w_Obj_AccelX(a); case 18: return w_Obj_AccelY(a); case 19: return w_Obj_ApplyGravity(a); case 20: return w_Obj_MoveAndCollide(a); case 21: return w_Obj_TileCollide(a); case 22: return w_Obj_ClipToView(a); case 23: return w_Nop(a); case 24: return w_Camera_Update(a); case 25: return w_Player_PogoGround(a); case 26: return w_Player_DeathFly(a); case 27: return w_Player_Die(a); case 28: return w_Player_DieForced(a); case 29: return w_ShotSplash_Think(a); case 30: return w_Shot_Think(a); case 31: return w_Corpse_Think(a); case 32: return w_Death_Animate(a); case 33: return w_Demo_StartRecording(a); case 34: return w_EGA_SetLineCompare(a); case 35: return w_EGA_SetScreenStart(a); case 36: return w_Text_DrawBox(a); case 37: return w_Text_DrawBoxCentered(a); case 38: return w_Text_FillRect(a); case 39: return w_Text_OpenBoxAnimated(a); case 40: return w_Text_GrowWidth(a); case 41: return w_Text_GrowHeight(a); case 42: return w_Text_DrawStyledFrame(a); case 43: return w_Text_WaitKey(a); case 44: return w_Text_InputLine(a); case 45: return w_RLEW_Compress_UNUSED(a); case 46: return w_RlewDecode(a); case 47: return w_WorldMap_ScanMarkers(a); case 48: return w_Text_ClearLastBox(a); case 49: return w_TextPager_ScrollEGA(a); case 50: return w_TileCache_Invalidate(a); case 51: return w_EGA_ComputePageOffsets(a); case 52: return w_EGA_DrawTile8_Latch(a); case 53: return w_Keyboard_GetKey(a); case 54: return w_Sound_Play(a); case 55: return w_Sound_Stop(a); case 56: return w_Sound_Push(a); case 57: return w_Sound_Pop(a); case 58: return w_Rnd_Next(a); case 59: return w_WaitVBL(a); case 60: return w_EGA_SelectPlane(a); case 61: return w_Video_ProbeCRTC(a); case 62: return w_Rle_Init(a); case 63: return w_Rle_FlushRun(a); case 64: return w_Rle_FlushLiterals(a); case 65: return w_atexit(a); case 66: return w_printf(a); case 67: return w_toupper(a); case 68: return w_brk(a); case 69: return w___brk(a); case 70: return w_CritErr_Return(a); case 71: return w___IOerror(a); case 72: return w___vprinter(a); case 73: return w__vprinter_putc(a); case 74: return w__far_split_block(a); case 75: return w__F_SCOPY_prolog(a); case 76: return w_F_SCOPY(a); case 77: return w__near_unlink_free(a); case 78: return w__near_insert_free(a); case 79: return w__fpnormalize(a); } return 0; }
void set_regs(i16*r){ DS=ES=SS=DSEG; sp=(i16)0xFF00; ax=r[0];bx=r[1];cx=r[2];dx=r[3];si=r[4];di=r[5];bp=r[6];carry=0; }
i16 get_ax(void){return ax;} i16 get_dx(void){return dx;} i16 get_si(void){return si;} i16 get_di(void){return di;}
