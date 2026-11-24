#pragma once

// struct trapframe

#define TF_SIZE         144

#define TF_KERNEL_SATP  0
#define TF_KERNEL_SP    4
#define TF_KERNEL_TRAP  8
#define TF_USER_PC      12
#define TF_KERNEL_TP    16
#define TF_RA           20
#define TF_SP           24
#define TF_GP           28
#define TF_TP           32
#define TF_T0           36
#define TF_T1           40
#define TF_T2           44
#define TF_S0           48
#define TF_S1           52
#define TF_A0           56
#define TF_A1           60
#define TF_A2           64
#define TF_A3           68
#define TF_A4           72
#define TF_A5           76
#define TF_A6           80
#define TF_A7           84
#define TF_S2           88
#define TF_S3           92
#define TF_S4           96
#define TF_S5           100
#define TF_S6           104
#define TF_S7           108
#define TF_S8           112
#define TF_S9           116
#define TF_S10          120
#define TF_S11          124
#define TF_T3           128
#define TF_T4           132
#define TF_T5           136
#define TF_T6           140

