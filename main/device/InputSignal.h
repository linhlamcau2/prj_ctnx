#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define BUTTON1_GPIO  6
#define BUTTON2_GPIO  7
#define BUTTON3_GPIO  42
#define BUTTON4_GPIO  18

#define BUTTON_NUM 4

#define ENCODER_A_GPIO 15
#define ENCODER_B_GPIO 16

#define EVT_BUTTON1   (1 << 0)
#define EVT_BUTTON2   (1 << 1)
#define EVT_BUTTON3   (1 << 2)
#define EVT_BUTTON4   (1 << 3)
#define EVT_ENCODER_LEFT  (1 << 4)
#define EVT_ENCODER_RIGHT (1 << 5)

void input_manager_init(void);

#ifdef __cplusplus
}
#endif