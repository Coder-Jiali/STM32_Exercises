#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Peripherals/Timer.h"
#include "../Peripherals/Key.h"
#include "../Peripherals/OLED.h"
#include "../Bus/I2C.H"
#include "../Utils/delay.h"

void init_Peripherals(){
    Timer4_PWM_init(led_pwm);
    I2C_init();
    Key_init();

    delay_ms(500); // 等待OLED屏初始化
    OLED_init();
    OLED_LIT(100); // 设置OLED屏亮度
    OLED_CLR();    // 清屏
    OLED_ON();     // 开启OLED屏
}

int main(void) {
    // 初始化外设
    init_Peripherals();
    // 开启PWM输出
    Timer4_PWM_on();

    while(1){
    
    }

}

// // 按键调节PWM来控制LED亮度
// int main(void) {
//     // 初始化外设
//     init_Peripherals();
//     // 开启PWM输出
//     Timer4_PWM_on();

//     // 显示PWM初始数值
//     unsigned char str[20]; 
//     sprintf((char*)str, "PWM: %d %%", led_pwm);
//     OLED_ASCII_0816_STR(3, 4*8, str);

//     while(1){
//         if(pwm_changed_flag){
//             pwm_changed_flag = 0;
//             // 刷新PWM信号
//             Timer4_PWM_set(led_pwm);
//             // 刷新PWM数值显示
//             OLED_CLR_PAGE(3);    // 清显示行
//             OLED_CLR_PAGE(4);    // 清显示行
//             sprintf((char*)str, "PWM: %d %%", led_pwm);
//             OLED_ASCII_0816_STR(3, 4*8, str);
//         }
//     }
// }

// // 主循环控制PWM实现LED呼吸灯
// int main(void) {
//     // 初始化外设
//     init_Peripherals();
//     // 开启PWM输出
//     Timer4_PWM_on();

//     uint8_t flag = 0;
//     while(1){
//         if(led_pwm == 255){
//             flag = 1;
//         }
//         if(led_pwm == 0){
//             flag = 0;
//         }
        
//         if(flag){
//             led_pwm--;
//         }else{
//             led_pwm++;
//         }
//         Timer4_PWM_set(led_pwm);
//         delay_ms(5);
//     }
// }


