#ifndef LOVED_EYES_H
#define LOVED_EYES_H

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g4;

extern const unsigned char epd_bitmap__a_frm0_40[];
extern const unsigned char epd_bitmap__a_frm10_40[];
extern const unsigned char epd_bitmap__a_frm11_40[];
extern const unsigned char epd_bitmap__a_frm12_40[];
extern const unsigned char epd_bitmap__a_frm13_40[];
extern const unsigned char epd_bitmap__a_frm14_50[];
extern const unsigned char epd_bitmap__a_frm15_40[];
extern const unsigned char epd_bitmap__a_frm16_40[];
extern const unsigned char epd_bitmap__a_frm17_40[];
extern const unsigned char epd_bitmap__a_frm18_40[];
extern const unsigned char epd_bitmap__a_frm19_40[];
extern const unsigned char epd_bitmap__a_frm1_40[];
extern const unsigned char epd_bitmap__a_frm20_50[];
extern const unsigned char epd_bitmap__a_frm21_40[];
extern const unsigned char epd_bitmap__a_frm22_40[];
extern const unsigned char epd_bitmap__a_frm23_40[];
extern const unsigned char epd_bitmap__a_frm24_40[];
extern const unsigned char epd_bitmap__a_frm25_40[];
extern const unsigned char epd_bitmap__a_frm26_50[];
extern const unsigned char epd_bitmap__a_frm27_50[];
extern const unsigned char epd_bitmap__a_frm2_50[];
extern const unsigned char epd_bitmap__a_frm3_40[];
extern const unsigned char epd_bitmap__a_frm4_40[];
extern const unsigned char epd_bitmap__a_frm5_40[];
extern const unsigned char epd_bitmap__a_frm6_40[];
extern const unsigned char epd_bitmap__a_frm7_40[];
extern const unsigned char epd_bitmap__a_frm8_50[];
extern const unsigned char epd_bitmap__a_frm9_40[];



extern const unsigned char *LovedEyesFrames[];
extern const int totalLovedFrames;

void displayLovedEyes();


#endif