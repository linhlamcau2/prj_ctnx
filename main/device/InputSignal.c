#include "InputSignal.h"    
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "esp_timer.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_log.h"

#define DEBOUNCE_TIME_MS 50

EventGroupHandle_t input_event_group;

static uint32_t last_button_time[4] = {0, 0, 0, 0};

static void IRAM_ATTR button_isr(void *arg)
{
    uint32_t btn = (uint32_t)arg;

    uint32_t current_time = xTaskGetTickCountFromISR() * portTICK_PERIOD_MS;

    if ((current_time - last_button_time[btn]) > DEBOUNCE_TIME_MS   || btn == 3) 
    {
    
        last_button_time[btn] = current_time;

        BaseType_t hp_task_woken = pdFALSE;

        xEventGroupSetBitsFromISR(input_event_group,
                                  1 << btn,
                                  &hp_task_woken);

        if (hp_task_woken == pdTRUE) {
            portYIELD_FROM_ISR();
        }
    }
}

static const int8_t enc_table[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

static void IRAM_ATTR encoder_isr(void *arg)
{
    static uint8_t last_state = 0;
    static int8_t step = 0;

    uint8_t a = gpio_get_level(ENCODER_A_GPIO);
    uint8_t b = gpio_get_level(ENCODER_B_GPIO);

    uint8_t state = (a << 1) | b;

    uint8_t index = (last_state << 2) | state;
    int8_t movement = enc_table[index];

    if (movement != 0)
    {
        step += movement;

        if (step >= 4)
        {
            BaseType_t hp_task_woken = pdFALSE;

            xEventGroupSetBitsFromISR(input_event_group,
                                    EVT_ENCODER_LEFT,
                                    &hp_task_woken);
            if (hp_task_woken)
                portYIELD_FROM_ISR();

            step = 0;
        }
        else if (step <= -4)
        {
            BaseType_t hp_task_woken = pdFALSE;
            xEventGroupSetBitsFromISR(input_event_group,
                                    EVT_ENCODER_RIGHT,
                                    &hp_task_woken);
            if (hp_task_woken)
                portYIELD_FROM_ISR();

            step = 0;
        }
    }

    last_state = state;
}

static void input_task(void *arg)
{
    while(1)
    {
        EventBits_t bits = xEventGroupWaitBits(
                                input_event_group,
                                EVT_BUTTON1 |
                                EVT_BUTTON2 |
                                EVT_BUTTON3 |
                                EVT_BUTTON4 |
                                EVT_ENCODER_LEFT |
                                EVT_ENCODER_RIGHT,
                                pdTRUE,      // clear bit
                                pdFALSE,     // OR
                                portMAX_DELAY);

        if(bits & EVT_BUTTON1)
            printf("BUTTON1 PRESSED\n");

        if(bits & EVT_BUTTON2)
            printf("BUTTON2 PRESSED\n");

        if(bits & EVT_BUTTON3)
            printf("BUTTON3 PRESSED\n");

        if(bits & EVT_BUTTON4)
            printf("BUTTON4 PRESSED\n");
        if(bits & EVT_ENCODER_LEFT)
            printf("ENCODER LEFT\n");
        if(bits & EVT_ENCODER_RIGHT)
            printf("ENCODER RIGHT\n");
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void input_manager_init(void)
{
    input_event_group = xEventGroupCreate();
    gpio_install_isr_service(0);
    gpio_config_t io = {
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        // .intr_type = GPIO_INTR_NEGEDGE
        .intr_type = GPIO_INTR_POSEDGE
    };

    int buttons[] = {BUTTON1_GPIO, BUTTON2_GPIO, BUTTON3_GPIO, BUTTON4_GPIO};

    for(int i = 0; i < 4; i++)
    {
        io.pin_bit_mask = 1ULL << buttons[i];
        gpio_config(&io);

        gpio_isr_handler_add(buttons[i], button_isr, (void*)i);
    }

    gpio_config_t enc = {
        .pin_bit_mask = (1ULL << ENCODER_A_GPIO) |
                        (1ULL << ENCODER_B_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE
    };

    gpio_config(&enc);

    // gpio_install_isr_service(ESP_INTR_FLAG_IRAM);

    gpio_isr_handler_add(ENCODER_A_GPIO, encoder_isr, NULL);
    gpio_isr_handler_add(ENCODER_B_GPIO, encoder_isr, NULL);

    // xTaskCreate(input_task, "input_task", 2048, NULL, 10, NULL);
}
