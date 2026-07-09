#ifndef CRYING_EYES_H
#define CRYING_EYES_H

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g1;

// Bitmap frame declarations
extern const unsigned char epd_bitmap__a_frm0_170[];
extern const unsigned char epd_bitmap__a_frm10_170[];
extern const unsigned char epd_bitmap__a_frm11_170[];
extern const unsigned char epd_bitmap__a_frm12_170[];
extern const unsigned char epd_bitmap__a_frm13_170[];
extern const unsigned char epd_bitmap__a_frm14_170[];
extern const unsigned char epd_bitmap__a_frm15_170[];
extern const unsigned char epd_bitmap__a_frm16_170[];
extern const unsigned char epd_bitmap__a_frm17_170[];
extern const unsigned char epd_bitmap__a_frm18_170[];
extern const unsigned char epd_bitmap__a_frm19_170[];
extern const unsigned char epd_bitmap__a_frm1_170[];
extern const unsigned char epd_bitmap__a_frm20_170[];
extern const unsigned char epd_bitmap__a_frm21_170[];
extern const unsigned char epd_bitmap__a_frm22_170[];
extern const unsigned char epd_bitmap__a_frm23_170[];
extern const unsigned char epd_bitmap__a_frm24_170[];
extern const unsigned char epd_bitmap__a_frm25_170[];
extern const unsigned char epd_bitmap__a_frm26_170[];
extern const unsigned char epd_bitmap__a_frm27_170[];
extern const unsigned char epd_bitmap__a_frm28_170[];
extern const unsigned char epd_bitmap__a_frm29_170[];
extern const unsigned char epd_bitmap__a_frm2_170[];
extern const unsigned char epd_bitmap__a_frm3_170[];
extern const unsigned char epd_bitmap__a_frm4_170[];
extern const unsigned char epd_bitmap__a_frm5_170[];
extern const unsigned char epd_bitmap__a_frm6_170[];
extern const unsigned char epd_bitmap__a_frm7_170[];
extern const unsigned char epd_bitmap__a_frm8_170[];
extern const unsigned char epd_bitmap__a_frm9_170[];




extern const unsigned char *CryingEyesFrames[];
extern const int totalCryingFrames;

void displayCryingEyes();


#endif

