[1mdiff --git a/boards/pi_zero_w/Raspberry_pi_Zero_W編.md b/boards/pi_zero_w/Raspberry_pi_Zero_W編.md[m
[1mindex 592ad92..f556356 100644[m
[1m--- a/boards/pi_zero_w/Raspberry_pi_Zero_W編.md[m
[1m+++ b/boards/pi_zero_w/Raspberry_pi_Zero_W編.md[m
[36m@@ -2584,11 +2584,27 @@[m [mint main(void)[m
         .stop_flag = 0[m
     };[m
 [m
[32m+[m[32m    int ret;[m
[32m+[m
     /* LED制御用スレッドを作成する */[m
[31m-    pthread_create(&led_id, NULL, led_thread, &data);[m
[32m+[m[32m    ret = pthread_create(&led_id, NULL, led_thread, &data);[m
[32m+[m[32m    if (ret != 0) {[m
[32m+[m[32m        fprintf(stderr, "led_thread の作成に失敗しました: %s\n", strerror(ret));[m
[32m+[m[32m        pthread_mutex_destroy(&data.mutex);[m
[32m+[m[32m        return 1;[m
[32m+[m[32m    }[m
 [m
     /* スイッチ入力用スレッドを作成する */[m
[31m-    pthread_create(&switch_id, NULL, switch_thread, &data);[m
[32m+[m[32m    ret = pthread_create(&switch_id, NULL, switch_thread, &data);[m
[32m+[m[32m    if (ret != 0) {[m
[32m+[m[32m        fprintf(stderr, "switch_thread の作成に失敗しました: %s\n", strerror(ret));[m
[32m+[m[32m        pthread_mutex_lock(&data.mutex);[m
[32m+[m[32m        data.stop_flag = 1;[m
[32m+[m[32m        pthread_mutex_unlock(&data.mutex);[m
[32m+[m[32m        pthread_join(led_id, NULL);[m
[32m+[m[32m        pthread_mutex_destroy(&data.mutex);[m
[32m+[m[32m        return 1;[m
[32m+[m[32m    }[m
 [m
     /* 2つのスレッドによる並行処理を30秒間実行する */[m
     printf("30秒間、並行処理を実行します。\n");[m
[36m@@ -3066,9 +3082,23 @@[m [mint main(void)[m
 [m
     /* LED制御用スレッドを作成する */[m
     ret = pthread_create(&led_id, NULL, led_thread, &data);[m
[32m+[m[32m    if (ret != 0) {[m
[32m+[m[32m        fprintf(stderr, "led_thread の作成に失敗しました: %s\n", strerror(ret));[m
[32m+[m[32m        pthread_mutex_destroy(&data.mutex);[m
[32m+[m[32m        return 1;[m
[32m+[m[32m    }[m
 [m
     /* スイッチ入力用スレッドを作成する */[m
     ret = pthread_create(&switch_id, NULL, switch_thread, &data);[m
[32m+[m[32m    if (ret != 0) {[m
[32m+[m[32m        fprintf(stderr, "switch_thread の作成に失敗しました: %s\n", strerror(ret));[m
[32m+[m[32m        pthread_mutex_lock(&data.mutex);[m
[32m+[m[32m        data.stop_flag = 1;[m
[32m+[m[32m        pthread_mutex_unlock(&data.mutex);[m
[32m+[m[32m        pthread_join(led_id, NULL);[m
[32m+[m[32m        pthread_mutex_destroy(&data.mutex);[m
[32m+[m[32m        return 1;[m
[32m+[m[32m    }[m
 [m
     /* 並行処理の実行開始を表示する */[m
     printf("30秒間、並行処理を実行します。\n");[m
