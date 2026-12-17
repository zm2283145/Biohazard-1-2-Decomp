// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > sony > dnas > copy in insdnas > insdnas_extra_tables_f2.c */
/* INSDNAS.BIN: remaining non-obfuscated RSA RCOM and installer tables. */
// src: OPENBN ref/rcom-1.1.0 method tables and constants

extern unsigned char AIFeedbackCipherNewHandler[];
extern unsigned char AIT4ByteAddInfo[];
extern unsigned char AITECBNewHandler[];
extern unsigned char AITFeedbackCipherAddInfo[];
extern unsigned char AIT_AESAddInfo[];
extern unsigned int AIT_ECAcceleratorTablePointer[];
extern unsigned int AIT_INIT_VECTOR[];
extern unsigned int AM_FAUX_AIT[];
extern unsigned char DESDecryptBlock[];
extern unsigned char DESDecryptSetup[];
extern unsigned char DESEDEDecryptBlock[];
extern unsigned char DESEDEDecryptSetup[];
extern unsigned char DESEDEEncryptBlock[];
extern unsigned char DESEDEEncryptSetup[];
extern unsigned char DESEncryptBlock[];
extern unsigned char DESEncryptSetup[];
extern unsigned int D_006D8D70[];
extern unsigned int D_006D8FB8[];
extern unsigned int D_006D8FF8[];
extern unsigned int D_006D9220[];
extern unsigned int D_006D9250[];
extern unsigned int D_006D9280[];
extern unsigned int D_006D92B0[];
extern unsigned int D_006D9340[];
extern unsigned int D_006D9370[];
extern unsigned int D_006D93A0[];
extern unsigned char PKCSRSAFinal[];
extern unsigned char PKCSRSAInit[];
extern unsigned char PKCSRSAQuery[];
extern unsigned char PKCSRSAUpdate[];
extern unsigned char RC6DecryptOp[];
extern unsigned char RC6EncryptOp[];
extern unsigned int _A_BeginConstructed[];
extern unsigned int bsafe_alg_bsafeAlgObjTag[];
extern unsigned int bsafe_key_bsafeKeyObjTag[];
extern unsigned char func_006B5608[];
extern unsigned char func_006B6538[];
extern unsigned char func_006B6588[];
extern unsigned char func_006B65F0[];
extern unsigned char func_006B6688[];
extern unsigned char func_006B6720[];
extern unsigned char func_006B6C78[];
extern unsigned char func_006B6D90[];
extern unsigned char func_006B6E78[];

unsigned int D_006D8D70[4] = {
    (unsigned int)AIT_AESAddInfo, (unsigned int)AITECBNewHandler, (unsigned int)func_006B5608, 0x00000000U,
};

unsigned int D_006D8FB8[8] = {
    (unsigned int)AITFeedbackCipherAddInfo, (unsigned int)AIFeedbackCipherNewHandler,
    (unsigned int)func_006B5608, 0x00000000U, (unsigned int)D_006D8FB8, 0x00000000U, 0x00000000U,
    0x00000000U,
};

unsigned int D_006D8FF8[4] = {
    (unsigned int)AIT4ByteAddInfo, 0x00000000U, (unsigned int)func_006B5608, 0x00000000U,
};

unsigned int AIT_ECAcceleratorTablePointer[4] = { 0 };

unsigned int AIT_INIT_VECTOR[4] = { 0 };

unsigned int bsafe_alg_bsafeAlgObjTag[2] = { 0 };

unsigned int D_006D9220[8] = {
    (unsigned int)func_006B6538, (unsigned int)DESDecryptSetup, (unsigned int)func_006B6588,
    (unsigned int)DESDecryptBlock, 0x006B6590U, 0x00000000U, 0x00000001U, 0x00000000U,
};

unsigned int D_006D9250[8] = {
    0x006B65A0U, (unsigned int)DESEncryptSetup, (unsigned int)DESEncryptBlock, (unsigned int)func_006B65F0,
    0x006B65F8U, 0x00000000U, 0x00000001U, 0x00000000U,
};

unsigned int D_006D9280[8] = {
    0x006B6608U, (unsigned int)DESEDEDecryptSetup, (unsigned int)func_006B6688,
    (unsigned int)DESEDEDecryptBlock, 0x006B6690U, 0x00000000U, 0x00000005U, 0x00000000U,
};

unsigned int D_006D92B0[8] = {
    0x006B66A0U, (unsigned int)DESEDEEncryptSetup, (unsigned int)DESEDEEncryptBlock,
    (unsigned int)func_006B6720, 0x006B6728U, 0x00000000U, 0x00000005U, 0x00000000U,
};

unsigned int D_006D9340[8] = {
    0x006B6B78U, 0x006B6BA0U, (unsigned int)RC6EncryptOp, (unsigned int)func_006B6C78, 0x006B6C80U,
    0x00000000U, 0x00000009U, 0x00000000U,
};

unsigned int D_006D9370[8] = {
    0x006B6C90U, 0x006B6CB8U, (unsigned int)func_006B6D90, (unsigned int)RC6DecryptOp, 0x006B6D98U,
    0x00000000U, 0x00000009U, 0x00000000U,
};

unsigned int D_006D93A0[8] = {
    (unsigned int)PKCSRSAQuery, (unsigned int)PKCSRSAInit, (unsigned int)PKCSRSAUpdate,
    (unsigned int)PKCSRSAFinal, (unsigned int)func_006B6E78, 0x006B6EB0U, 0x006B6EC0U, 0x00000000U,
};

unsigned int _A_BeginConstructed[2] = { 0 };

unsigned int AM_FAUX_AIT[4] = { 0 };

unsigned int bsafe_key_bsafeKeyObjTag[2] = { 0 };
