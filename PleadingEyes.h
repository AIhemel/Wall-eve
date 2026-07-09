#ifndef PLEADING_EYES_H
#define PLEADING_EYES_H

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;


// Bitmap frame declarations
extern const unsigned char epd_bitmap__a_frm0_90[];
extern const unsigned char epd_bitmap__a_frm2_90[];
extern const unsigned char epd_bitmap__a_frm4_90[];
extern const unsigned char epd_bitmap__a_frm6_90[];
extern const unsigned char epd_bitmap__a_frm8_90[];
extern const unsigned char epd_bitmap__a_frm10_90[];
extern const unsigned char epd_bitmap__a_frm12_90[];
extern const unsigned char epd_bitmap__a_frm14_90[];
extern const unsigned char epd_bitmap__a_frm16_90[];
extern const unsigned char epd_bitmap__a_frm18_90[];
extern const unsigned char epd_bitmap__a_frm20_90[];
extern const unsigned char epd_bitmap__a_frm22_90[];
extern const unsigned char epd_bitmap__a_frm24_90[];
extern const unsigned char epd_bitmap__a_frm26_90[];
extern const unsigned char epd_bitmap__a_frm28_90[];
extern const unsigned char epd_bitmap__a_frm30_90[];
extern const unsigned char epd_bitmap__a_frm32_90[];
extern const unsigned char epd_bitmap__a_frm34_90[];
extern const unsigned char epd_bitmap__a_frm36_90[];
extern const unsigned char epd_bitmap__a_frm38_90[];
extern const unsigned char epd_bitmap__a_frm40_90[];
extern const unsigned char epd_bitmap__a_frm41_90[];
extern const unsigned char epd_bitmap__a_frm43_90[];
extern const unsigned char epd_bitmap__a_frm45_90[];
extern const unsigned char epd_bitmap__a_frm47_90[];
extern const unsigned char epd_bitmap__a_frm49_90[];
extern const unsigned char epd_bitmap__a_frm51_90[];
extern const unsigned char epd_bitmap__a_frm53_90[];
extern const unsigned char epd_bitmap__a_frm55_90[];
extern const unsigned char epd_bitmap__a_frm57_90[];
extern const unsigned char epd_bitmap__a_frm59_90[];


extern const unsigned char *pleadingEyesFrames[];
extern const int totalFrames;

void displayPleadingEyes();


#endif
