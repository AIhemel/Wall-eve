#ifndef ANGRY_EYES_H
#define ANGRY_EYES_H

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g3;

// Bitmap frame declarations
extern const unsigned char epd_bitmap__a_frm0_110[];
extern const unsigned char epd_bitmap__a_frm10_110[];
extern const unsigned char epd_bitmap__a_frm11_110[];
extern const unsigned char epd_bitmap__a_frm12_110[];
extern const unsigned char epd_bitmap__a_frm13_110[];
extern const unsigned char epd_bitmap__a_frm14_110[];
extern const unsigned char epd_bitmap__a_frm15_110[];
extern const unsigned char epd_bitmap__a_frm17_110[];
extern const unsigned char epd_bitmap__a_frm19_110[];
extern const unsigned char epd_bitmap__a_frm1_110[];
extern const unsigned char epd_bitmap__a_frm21_110[];
extern const unsigned char epd_bitmap__a_frm22_110[];
extern const unsigned char epd_bitmap__a_frm23_110[];
extern const unsigned char epd_bitmap__a_frm25_110[];
extern const unsigned char epd_bitmap__a_frm27_110[];
extern const unsigned char epd_bitmap__a_frm29_110[];
extern const unsigned char epd_bitmap__a_frm2_110[];
extern const unsigned char epd_bitmap__a_frm32_110[];
extern const unsigned char epd_bitmap__a_frm35_110[];
extern const unsigned char epd_bitmap__a_frm38_110[];
extern const unsigned char epd_bitmap__a_frm40_110[];
extern const unsigned char epd_bitmap__a_frm41_110[];
extern const unsigned char epd_bitmap__a_frm45_110[];
extern const unsigned char epd_bitmap__a_frm46_110[];
extern const unsigned char epd_bitmap__a_frm47_110[];
extern const unsigned char epd_bitmap__a_frm48_110[];
extern const unsigned char epd_bitmap__a_frm4_110[];
extern const unsigned char epd_bitmap__a_frm50_110[];
extern const unsigned char epd_bitmap__a_frm52_110[];
extern const unsigned char epd_bitmap__a_frm6_110[];
extern const unsigned char epd_bitmap__a_frm8_110[];




extern const unsigned char *AngryEyesFrames[];
extern const int totalAngryFrames;

void displayAngryEyes();


#endif

