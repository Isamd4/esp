#ifndef DEFINES_H_
#define DEFINES_H_


#define LCD_H_RES              800
#define LCD_V_RES              480
#define LCD_PIXEL_CLOCK_HZ     (16 * 1000 * 1000)
#define LCD_BK_LIGHT_ON_LEVEL  1
#define LCD_BK_LIGHT_OFF_LEVEL !LCD_BK_LIGHT_ON_LEVEL
#define PIN_NUM_BK_LIGHT       42

#define PIN_NUM_HSYNC          40
#define PIN_NUM_VSYNC          41
#define PIN_NUM_PCLK           39
#define PIN_NUM_DE             1

#define PIN_NUM_DATA0             4 //R3
#define PIN_NUM_DATA1             5  //R4
#define PIN_NUM_DATA2             6  //R5
#define PIN_NUM_DATA3             7  //R6
#define PIN_NUM_DATA4             15 //R7

#define PIN_NUM_DATA5             16 //G2
#define PIN_NUM_DATA6             8  //G3
#define PIN_NUM_DATA7             3  //G4
#define PIN_NUM_DATA8             46 //G5
#define PIN_NUM_DATA9             9  //G6
#define PIN_NUM_DATA10            14  //G7

#define PIN_NUM_DATA11            21 //B3
#define PIN_NUM_DATA12            47 //B4
#define PIN_NUM_DATA13            48 //B5
#define PIN_NUM_DATA14            45 //B6
#define PIN_NUM_DATA15            38 //B7
#define PIN_NUM_DISP_EN        -1

#endif