
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <gpiod.h>

#define LED_GPIO       17U
#define SWITCH_GPIO    24U

/* スレッド間で共有する情報 */
typedef struct {
    pthread_mutex_t mutex;
    int stop_flag;
} thread_data_t;

/* 指定時間待機する */
static void sleep_ms(unsigned int milliseconds)
{
    struct timespec ts;

    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (long)(milliseconds % 1000) * 1000000L;

    nanosleep(&ts, NULL);
}

/* GPIOを入力または出力として要求する */
static struct gpiod_line_request *request_gpio(
    struct gpiod_chip *chip,
    unsigned int offset,
    enum gpiod_line_direction direction)
{
    struct gpiod_line_settings *settings;
    struct gpiod_line_config *line_config;
    struct gpiod_line_request *request;

    settings = gpiod_line_settings_new();
    gpiod_line_settings_set_direction(settings, direction);

    if (direction == GPIOD_LINE_DIRECTION_OUTPUT) {
        gpiod_line_settings_set_output_value(
            settings, GPIOD_LINE_VALUE_INACTIVE);
    } else {
        gpiod_line_settings_set_bias(
            settings, GPIOD_LINE_BIAS_PULL_DOWN);
    }

    line_config = gpiod_line_config_new();
    gpiod_line_config_add_line_settings(
        line_config, &offset, 1, settings);

    request = gpiod_chip_request_lines(chip, NULL, line_config);

    gpiod_line_config_free(line_config);
    gpiod_line_settings_free(settings);

    return request;
}

/* LED制御スレッド */
static void *led_thread(void *arg)
{
    thread_data_t *data = arg;
    struct gpiod_chip *chip;
    struct gpiod_line_request *request;
    int stop;

    chip = gpiod_chip_open("/dev/gpiochip0");
    request = request_gpio(chip, LED_GPIO, GPIOD_LINE_DIRECTION_OUTPUT);

    while (1) {
        pthread_mutex_lock(&data->mutex);
        stop = data->stop_flag;
        pthread_mutex_unlock(&data->mutex);

        if (stop) {
            break;
        }

        gpiod_line_request_set_value(
            request, LED_GPIO, GPIOD_LINE_VALUE_ACTIVE);
        sleep(1);

        gpiod_line_request_set_value(
            request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);
        sleep(1);
    }

    gpiod_line_request_set_value(
        request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

    gpiod_line_request_release(request);
    gpiod_chip_close(chip);

    return NULL;
}

/* スイッチ入力スレッド */
static void *switch_thread(void *arg)
{
    thread_data_t *data = arg;
    struct gpiod_chip *chip;
    struct gpiod_line_request *request;
    enum gpiod_line_value value;
    int previous_pressed = 0;
    int stop;

    chip = gpiod_chip_open("/dev/gpiochip0");
    request = request_gpio(chip, SWITCH_GPIO, GPIOD_LINE_DIRECTION_INPUT);

    while (1) {
        pthread_mutex_lock(&data->mutex);
        stop = data->stop_flag;
        pthread_mutex_unlock(&data->mutex);

        if (stop) {
            break;
        }

        value = gpiod_line_request_get_value(request, SWITCH_GPIO);

        if (value == GPIOD_LINE_VALUE_ACTIVE) {
            if (!previous_pressed) {
                printf("スイッチが押されました。\n");
                previous_pressed = 1;
            }
        } else {
            previous_pressed = 0;
        }

        sleep_ms(100);
    }

    gpiod_line_request_release(request);
    gpiod_chip_close(chip);

    return NULL;
}

int main(void)
{
    pthread_t led_id;
    pthread_t switch_id;

    thread_data_t data = {
        .mutex = PTHREAD_MUTEX_INITIALIZER,
        .stop_flag = 0
    };

    pthread_create(&led_id, NULL, led_thread, &data);
    pthread_create(&switch_id, NULL, switch_thread, &data);

    printf("30秒間、並行処理を実行します。\n");
    sleep(30);

    /* スレッドに終了を通知する */
    pthread_mutex_lock(&data.mutex);
    data.stop_flag = 1;
    pthread_mutex_unlock(&data.mutex);

    pthread_join(led_id, NULL);
    pthread_join(switch_id, NULL);

    pthread_mutex_destroy(&data.mutex);

    printf("プログラムを終了します。\n");

    return 0;
}
