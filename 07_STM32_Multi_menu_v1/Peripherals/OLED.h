#ifndef OLDE_H
#define OLDE_H

void OLED_init (void);
void OLED_LIT (unsigned char x);
void OLED_ON (void);
void OLED_OFF (void);
void OLED_CLR(void);
void OLED_CLR_PAGE(unsigned char page_num);
void OLED_CLR_PAGES(unsigned char startpage_num, unsigned char endpage_num);
void OLED_ASCII_0816(unsigned char x, unsigned char y, unsigned int w);
void OLED_ASCII_0816_STR(unsigned char x,unsigned char y,unsigned char *str);
void OLED_GBK_1616(unsigned char x, unsigned char y, unsigned int w);
void OLED_BMP_12864_PIC1(void);

#endif
