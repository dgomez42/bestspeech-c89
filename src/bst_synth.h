#ifndef BST_SYNTH_H
#define BST_SYNTH_H
#include "bst_int.h"

struct synth_state {
    s16 k[10];      /* reflection coefficients (Q8)           0x10019000.. */
    s32 b[10];      /* lattice delay line                      0x10019028.. */
    s16 phase;      /* position in pitch period, 1/16 sample   0x10019050 */
    s16 amp;        /* excitation gain                         0x10019054 */
    int pulse;      /* index of glottal pulse in t_pulse       0x10019058 */
    s8 count;       /* pitch periods left in this frame        0x1001905c */
    s16 period;     /* pitch period, 1/16 sample               0x10019060 */
    u16 seed;       /* noise generator state                   0x10019064 */
    u8 mode;        /* excitation mode                         0x10019068 */
    /* speed split (not in the original): beyond the engine's own range the
       synthesiser plays each frame for more or fewer pitch periods */
    s32 rs_q;       /* frame-length factor, Q12 (4096 = as the engine spoke) */
    int rs_smooth;  /* smooth pitch: glide period, gain and spectrum at every rate */
    s16 rs_pt, rs_ps; /* smooth pitch: the period asked for, and the period played */
    s32 rs_acc;     /* fractional periods carried to the next frame, Q12 */
    int rs_n;       /* periods this frame plays (when rs_q != 4096)    */
    int rs_j;       /* periods played so far                            */
    int rs_glide;   /* gliding from the previous frame (slower rates)   */
    s16 rs_k0[10], rs_k1[10], rs_a0, rs_a1, rs_p0, rs_p1;
};


void synth_reset(CTX);
int synth_load_frame(CTX_ const u8 *f);
int synth_render(CTX_ int bits, u8 **out, u16 *remaining);

#endif
