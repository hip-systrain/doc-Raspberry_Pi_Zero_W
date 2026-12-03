# 10章再修正版

## 10. Python編

この章では、Pythonを使用してこれまでの課題で与えられたことを再度実装することで、C言語とPythonの違いを確認する。
Raspberry Pi OSにはあらかじめPythonがインストールされており、コンパイル(ビルド)を行わずに実行できるため、ハードウェア制御の動作検証を素早く実施できる。

### 10.1 準備

ここでは、本課題を達成するのに必要なPythonの環境確認と外部ライブラリの導入を行う。

### 10.1.1 Pythonと外部ライブラリの確認・インストール

前提条件として下記コマンドを実行し、想定しているバージョン`Python 3.13.x`が出力されていることを確認する。

```bash
python --version
```

![pythonバージョン確認](images/python_version.png)
> 確認: 上記実行結果のようにPython <バージョン> と表示されていれば、問題なし。

#### 外部ライブラリのインストール

**・gpiozero** : Raspberry Pi上のGPIO(I/Oポート)を制御する為に必要なライブラリ<br>
**・serial** : Pythonでシリアル通信を行うのに必要なライブラリ<br>

```bash
sudo apt install -y python3-gpiozero python3-serial
```

![ライブラリインストール](images/library.png)
> 確認: 上記実行結果のようにエラーが表示されず、実行結果が表示されていれば、問題なし。

#### プロジェクトの作成

[3.1新規プロジェクトの作成 - 開発PCに作業フォルダを作成する](#31-新規プロジェクトの作成)と同じ手順を実施し、開発PCに新規プロジェクトを作成する。

![プロジェクト作成_python](images/python_project.png)
ここでは、Python というフォルダをプロジェクト名とした。
このフォルダに、Python のソースコードを置く。

### 10.1.2 サンプルプログラムの実行

[IOT教材HATのサンプルプログラム](https://akizukidenshi.com/goodsaffix/lhat5_20240520.zip)をダウンロードし、ZIPファイルを解凍する。
解凍したフォルダ```lhat5_20240520\lhat5```の
WinSCPでRaspberry Piに転送する。
![winscp転送](images/sample_tensou.png)

- buzzer5.py (ブザーのテスト)
- lcdtest5.py (LCDのテスト ※同一ディレクトリにdisplay.pyが入ってないと動かないので確認すること)
- ledtest5.py (LEDのテスト)
- sw1test5.py (SW1※白スイッチのテスト)

転送が完了したら、Raspberry Pi上でコマンドを実行する

``` bash
python buzzer5.py
```

![ブザーテスト](images/buzzertest.png)

> 確認:LEDとブザーが点灯することを確認する。

他のスクリプトもそれぞれ実行する

``` bash
python lcdtest5.py
```

> 確認: LCDのバックライトが点灯すること、LCDに"Welcome IoTLHAT"と表示されることを確認する。

``` bash
python ledtest5.py
```

> 確認: LED1(赤),LED2(黄),LED3(緑)が点灯することを確認する。

``` bash
python sw1test5.py
```

> 確認: SW1(白スイッチ)が押されるたびにCLI上に"Trigger SW Detected!"と表示されることを確認する。

### 10.1.3 Pythonプログラムのデバッグ

Pythonのプログラムをデバッグするためには手段が大きく二つに分かれている。

- Pythonのデバッグ機能であるpbdを使う
- print()のログ出力を使ったデバッグ。

ここでは、pbd機能を使ってPythonのデバッグを実施することを説明する。

1.以下のコマンドを実行してpdbを起動する。

```bash
python -m pdb sw1test5.py
```

2.pdbのコマンド入力画面が表示されることを確認する。
>確認 : ```(Pdb)```と表示されれば成功

![pdb起動](images/pdb_launch.png)

#### プログラムの実行

1. 以下のコマンドを実行してプログラムを開始する。

```bash
r
```

2. プログラムが最後まで実行されることを確認する。

![pdb実行](images/pdb_run.png)
>確認 : sys.exit()が表示され、プログラムが正常に停止したことを確認できれば成功。 

3. デバッグの終了
以下のコマンドを実施してpdbを終了する。

```bash
q
```

#### ブレークポイントの設定

pdbのデバッグでは、デバッグ対象のPythonソースにbreakpoint()を追加し、ブレークポイントを設定する。

<details>
    <summary>sw1test5.py</summary>

```py
import gpiozero
import time
import sys
import os

# 出力ピン番号をBCMで指定する
LED1 = gpiozero.DigitalOutputDevice(pin=17)   # LED1のBCM番号の指定
LED2 = gpiozero.DigitalOutputDevice(pin=27)   # LED2のBCM番号の指定
LED3 = gpiozero.DigitalOutputDevice(pin=22)   # LED3のBCM番号の指定
SW1 = gpiozero.DigitalInputDevice(pin=24, pull_up=False)   # 白のタクトSW(SW1)

# 白のタクトSW(SW1)を押すことによりLEDが順番に点灯
while True:
    time.sleep(0.5)
    breakpoint()            #ここで置くことでボタン押下前のSW1の状態を把握したい。
    if ( SW1.value == True ):
        breakpoint()        #ここで置くことでボタン押下後のSW1の状態を把握したい。
        print("Trigger SW Detected!")
        LED1.on()       # LED1のBCM番号に1を出力（LED点灯）
        time.sleep(1.0)
        LED1.off()      # LED1のBCM番号に0を出力（LED消灯）
        LED2.on()       # LED2のBCM番号に1を出力（LED点灯）
        time.sleep(1.0)
        LED2.off()      # LED2のBCM番号に0を出力（LED消灯）
        LED3.on()       # LED3のBCM番号に1を出力（LED点灯）
        time.sleep(1.0)
        LED3.off()      # LED3のBCM番号に0を出力（LED消灯）
        # クリーンアップして終了
        LED1.close()                 # クリーンアップ（初期設定に戻す）
        LED2.close()                 # クリーンアップ（初期設定に戻す）
        LED3.close()                 # クリーンアップ（初期設定に戻す）
        sys.exit()
```

</details>

上記のプログラムと同様にbrakepoint()を設定し、下記コマンドを実行する。

![デバッグ](images/pdb_brakepoint.png)

pdbで使用するコマンドは下記となっている。

- **``` r ``` (run) :** プログラムを実行する
- **```n```（next）:** 現在の行を実行し、次の行へ進む（関数の中に入らない）
- **```s```（step）:** 次の行へ進む（関数呼び出しがあれば中に入る）
- **```p <変数名>``` （print）:** 指定した変数や式の値を表示する
- **```l```（list）:** 現在位置周辺のソースコードを表示する
- **```c```（continue）:** 次のブレークポイント（または終了）まで実行を続ける
- **```q```（quit）:** デバッガを終了する

![デバッグ](images/pdb.png)

ここでは、SW1(白スイッチ)押下時に ```p SW1.value```を実行することで、値の変化を確認している。

### 10.2 Pythonでの実装と実行

ここでは、第4,9章でC言語を使用して書かれたプログラムをPythonで実装し、実行する。
題材は次に示す。

- **題材1 :** 赤LEDを0.5秒ごとに点滅
- **題材2 :** 白スイッチを押している間だけ赤LEDを点灯
- **題材3 :** 白スイッチを押した回数をパソコンに表示
- **題材4 :** 一定の周期で赤LEDを点滅
- **題材5 :** LEDとスイッチを別々のスレッドで動かす
- **題材6 :** 白スイッチでLEDの点滅の速さを切り替える

C言語で作成したプログラム同様、開発PC上でプログラムを作成し、SCP(WinSCP)を使用してRaspberry Pi上へ転送。 Raspberry Pi OS上でプログラムを実行する流れとなっている。

### 10.2.1 題材1 : LED 点滅

- **①作るもの :** aspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 0.5 秒ずつ点灯と消灯を繰り返す。
- **②配線 :** [4.1 題材1 : LED 点滅](#41-題材-1-led-点滅)を参考にすること。
- **③プログラム :** 
1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python ``` 内に、ソースファイル ```no1.py``` を作成する。

![デバッグ](images/no1_python.png)

3. ```no1.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- ```from gpiozero import LED``` LEDを扱う為の機能を```gpiozero```から読み込む。
- ```LED(17)``` 赤LEDのBCM番号を指定。
- ```<var>.on()``` LEDのオン
- ```<var>.off()``` LEDのオフ
- ```.close()``` 使い終わったGPIOリソースを解放する。

もしくは、次のコードを記述して保存する。

<details>
    <summary>no1.py</summary>

```py
# no1.py
import time
from gpiozero import LED

r_led = LED(17)  # LED1のBCM番号の指定

try:
    print("LED点灯テスト（Ctrl+Cで停止）")
    count = 0
    while True:
        try:
            r_led.on()
            time.sleep(0.5)
            r_led.off()
            time.sleep(0.5)
        except KeyboardInterrupt:
            # Ctrl+C は外側へ渡してループを抜ける
            raise
        except Exception as e:
            # それ以外の例外では止まらず、ログを出して続行
            print("エラーが発生しましたが継続します:", e)
            time.sleep(0.5)
except KeyboardInterrupt:
    print("\nCtrl+C を検知したため停止します")
finally:
    r_led.off()
    r_led.close()
```

</details>

- **④実行:**
![No1_転送](images/no1_tensou.png)

WinSCP上でソースコードをRaspberry Pi上の任意のディレクトリに転送し、Raspberry Pi上のディレクトリで実行。

```bash
python no1.py
```

- **⑤動作確認:**
![題材1_動作結果](images/no1_result.png)

   > 確認:IoT 学習 HAT の赤 LED が約 0.5 秒ずつ点灯と消灯を繰り返すことを確認したら成功。

   動作を停止する場合は、Tera Term の SSH 画面で `Ctrl+C` を入力する。

   > 確認: 赤 LED が消灯し、Tera Term の SSH 画面がコマンド入力待ちに戻れば成功。

### 10.2.2 題材2:白スイッチを押している間だけ赤LEDを点灯

- **①作るもの:** IoT 学習 HAT の白スイッチを押している間だけ赤 LED が点灯し、スイッチを離すと消灯する。
- **②配線 :** [4.1 題材1 : LED 点滅]()を参考にすること。
- **③プログラム :** 
1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python ``` 内に、ソースファイル ```no1.py``` を作成する。

<details>
    <summary>no2.py</summary>

```py
# no2.py
# coding: UTF-8
from gpiozero import LED, Button
import time
import sys

# 出力ピン番号をBCMで指定する
LED1 = 17  # 赤のLED
SW1 = 24   # 白のタクトSW(SW1)
SLEEP_TIME = 0.05

# デバイスの初期化
led = LED(LED1)
button = Button(SW1, pull_up=False)
last_state = False

try:
    print("SW1を押す:LED1(赤)点灯\nCtrl+C:プログラム終了 ")
    while True:
        current_state = button.is_pressed
        if current_state:
            led.on()
            if not last_state:
                print("LED点灯")
        else:
            led.off()

        last_state = current_state
        time.sleep(SLEEP_TIME)

except KeyboardInterrupt:
    print("\n動作を終了します。")

finally:
    # クリーンアップして終了
    led.close()
    button.close()
    sys.exit()
```

</details>

- **④実行:** [題材1](#1021-題材1赤ledを05秒ごとに点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no2.py
```

- **⑤動作確認:**

![題材2_動作結果](images/no2_result.png)

> 確認: 白スイッチを押すとRaspberry Pi基盤上の赤LEDが点灯し、CLI上に"LED点灯"と出力されることを確認する。

### 10.2.3 題材3:白スイッチを押した回数をパソコンに表示

- **①作るもの:** 白スイッチを押した回数をパソコンに表示する
- **②配線:** SW1(白スイッチ) = BCM 24(およびUART接続)
- **③プログラム:** 使うライブラリ gpiozero, pyserial

<details>
    <summary>no3.py</summary>

```py
# no3.py
import serial
from gpiozero import Button
import traceback
import time

SW1 = 24
MESSEAGE = "ボタン押下検知"
count = 0

button = Button(SW1, pull_up=False)

class UART:
    def __init__(self):
        try:
            self.uartport = serial.Serial('/dev/ttyS0', 115200, timeout=10)
        except serial.SerialException:
            print(traceback.format_exc())
            exit(1)
        
        self.uartport.reset_output_buffer()
        time.sleep(1)
    def send_serial(self, count):
        try:
            print(MESSEAGE)
            data = f"Count:{count}\n".encode("utf-8")
            self.uartport.write(data)            
        except serial.SerialException:
            print(traceback.format_exc())
    def close(self):
        if hasattr(self, "uartport") and self.uartport.is_open:
            self.uartport.close()

def main(count):
    uart = UART()
    try:
        while True:
            time.sleep(0.1)
            if button.is_pressed:
                count +=1
                uart.send_serial(count)
                while button.is_pressed:
                    time.sleep(0.05)
    except KeyboardInterrupt:
        print("\n終了")
    finally:
        button.close()
        uart.close()

if __name__ == '__main__':
    main(count)
```

</details>

- **④実行:** [題材1](#1021-題材1赤ledを05秒ごとに点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no3.py
```

- **⑤動作確認:**

![題材3_動作結果](images/no3_result.png)

> 確認: 白スイッチを押すと、CLI上に"ボタン押下検知"と出力されることを確認する。シリアル通信のCLI上に押下回数が出力されることを確認する。

### 10.2.4 題材4:一定の周期で赤LEDを点滅

- **①作るもの:** 一定の周期で赤LEDを点滅
- **②配線:** LED1(赤) = BCM 17
- **③プログラム:** 使うライブラリ gpiozero

<details>
    <summary>no4.py</summary>

```py
# no4.py
# coding: UTF-8
import struct
from gpiozero import LED
import time
import sys
import os

# 出力ピン番号をBCMで指定する
LED1 = 17  # 赤のLED
SLEEP_TIME = 0.05
clock = time.CLOCK_MONOTONIC
sec_initial  = 0.5
sec_interval = 0.5
bite = 8

# デバイスの初期化
led = LED(LED1)

def main():
    fd = os.timerfd_create(clock)
    os.timerfd_settime(fd, initial=sec_initial, interval=sec_interval)
    led_state = False
    led.off()

    try:
        print("Ctrl+C:プログラム終了\n")
        while True:
            buf = os.read(fd, bite)
            total = struct.unpack("Q", buf)[0]

            if (0 != total):
                led_state = not led_state
                led.value = led_state
    except KeyboardInterrupt:
        print("\n動作を終了します。")
        led.close()
        sys.exit()

if __name__ == '__main__':
    main()
```

</details>

- **④実行:** [題材1](#1021-題材1赤ledを05秒ごとに点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no4.py
```

- **⑤動作確認:**

![題材4_動作結果](images/no4_result.png)

> 確認: 一定周期で赤LEDが点灯できていることを確認する。

### 10.2.5 題材5:LEDとスイッチを別々のスレッドで動かす

- **①作るもの:** LEDとスイッチを別々のスレッドで動かす
- **②配線:** LED1(赤) = BCM 17, スイッチ1(SW1) = BCM 24
- **③プログラム:** 使うライブラリ gpiozero, pthread

<details>
    <summary>no5.py</summary>

```py
# no5.py
from gpiozero import LED, Button
import threading
import time
import sys

LED1 = 17                                                   # LED1のBCM番号の指定
SW1 = 24                                                    # 白のタクトSW(SW1)

led = LED(LED1)
button = Button(SW1, pull_up=False)

def sw_check(stop_event):
    last_state = False
    while not stop_event.is_set():
        current_state = button.is_pressed
        if current_state and not last_state :
            print("ボタン押下検知")
        last_state = current_state
        time.sleep(0.1)

def led_check(stop_event):
    led_state = False
    while not stop_event.is_set():
        led_state = not led_state
        led.value = led_state
        if True == led_state:
            print("LED点灯")
        else:
            print("LED消灯")
        stop_event.wait(timeout=0.5)
        
def main():
    stop_event = threading.Event()                         #イベント停止フラグ(初期値はFalse)を新規作成する
    thread1 = threading.Thread(target=sw_check,            #スレッド生成(スイッチ監視)
                               args=(stop_event,))
    thread2 = threading.Thread(target=led_check,           #スレッド生成(LED監視)
                               args=(stop_event,))
    
    try:
        print("Ctrl+C:プログラム終了\n")
        thread1.start()                                     #スレッド開始(スイッチ監視)
        thread2.start()                                     #スレッド開始(LED監視)
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("\n動作を終了します。")
        stop_event.set()
        thread1.join()                                      #スレッド停止(スイッチ監視)
        thread2.join()   
        led.close()                                   #スレッド停止(LED監視)
        button.close()
        sys.exit()

if __name__ == '__main__':
    main()
```

</details>

- **④実行:** [題材1](#1021-題材1赤ledを05秒ごとに点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no5.py
```

- **⑤動作確認:**

![題材5_動作結果](images/no5_result.png)

> 確認: 一定周期で赤LEDが点滅できていることを確認する。

### 10.2.6 題材6:白スイッチでLEDの点滅の速さを切り替える

- **①作るもの:** 白スイッチでLEDの点滅の速さを切り替える
- **②配線:** LED1(赤) = BCM 17, スイッチ1(SW1) = BCM 24
- **③プログラム:** 使うライブラリ gpiozero, pthread

<details>
    <summary>no6.py</summary>

```py
from gpiozero import LED, Button
import threading
import queue
import time
import sys

LED1 = 17                                                   # LED1のBCM番号の指定
SW1 = 24                                                    # 白のタクトSW(SW1)
led = LED(LED1)
button = Button(SW1, pull_up=False)

interval = [0.5, 0.2, 1.0]

def sw_check(stop_event, cmd_queue):
    raw = 1
    last_state = False
    while not stop_event.is_set():
        current_state = button.is_pressed
        if current_state and not last_state :
            print(f"ボタン押下検知\n点灯間隔:{interval[raw]}秒\n")
            cmd_queue.put(interval[raw])                   #キューにプッシュ
            raw = (raw + 1) % len(interval)
        last_state = current_state
        time.sleep(0.1)
        

def led_check(stop_event, cmd_queue):
    led_state = False
    current_interval = interval[0]
    last_toggle = time.monotonic()
    while not stop_event.is_set():
        try:
            new_interval = cmd_queue.get(timeout=0.05)     #キューから取得する(0.05秒おきに現在の点灯間隔を取得する)
            current_interval = new_interval            
        except queue.Empty:
            pass
        
        if (current_interval <= time.monotonic() - last_toggle):
            led_state = not led_state
            led.value = led_state
            last_toggle = time.monotonic()
        
def main():
    stop_event = threading.Event()                         #イベント停止フラグ(初期値はFalse)を新規作成する
    cmd_queue  = queue.Queue()                             #スレッド間通信用のキューを生成
    thread1 = threading.Thread(target=sw_check,            #スレッド生成(スイッチ監視)
                               args=(stop_event, cmd_queue))
    thread2 = threading.Thread(target=led_check,           #スレッド生成(LED監視)
                               args=(stop_event, cmd_queue))
    
    try:
        print("Ctrl+C:プログラム終了\n")
        thread1.start()                                     #スレッド開始(スイッチ監視)
        thread2.start()                                     #スレッド開始(LED監視)
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("\n動作を終了します。")
    finally:
        stop_event.set()
        thread1.join()                                      #スレッド停止(スイッチ監視)
        thread2.join()                                      #スレッド停止(LED監視)
        led.close()                                   
        button.close()
        sys.exit()

if __name__ == '__main__':
    main()
```

</details>

- **④実行:** [題材1](#1021-題材1赤ledを05秒ごとに点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no6.py
```

- **⑤動作確認:**

![題材6_動作結果](images/no6_result.png)

> 確認: 白スイッチを押すとLEDの点灯間隔が変わることを確認する。
> CLI上に"ボタン押下検知 点灯間隔:x秒と"出力されることを確認する

## 10.3. C言語との違い

本章で実装した題材を通して確認できる、C言語とPythonの主な違いは以下のとおりである。

| **特徴** | **C言語** | **Python** |
| --- | --- | --- |
| **ビルド不要で実行・デバッグを開始できる** | C言語ではGCCやGDBなどの開発ツールを導入し、ソースコードをコンパイルしてから実行する必要がある | PythonはRaspberry Pi OSにインタプリタと標準デバッガ（`pdb`）が最初から含まれており、コンパイルを行わずにスクリプトをそのまま実行できる（GPIOやシリアル通信を行う場合のみ、必要なライブラリを追加する）|
| **デバッガで確認できる範囲が異なる** | C言語のGDBでは変数に加えてメモリアドレスやCPUレジスタの値まで確認できる | `pdb`ではメモリやレジスタを直接参照することはできず、主に処理の流れや変数の値を確認するために使用する。 |
| **少ないコード量で実装できる** | 初期化やリソース解放・排他制御などの前処理・後処理を明示的に記述する必要があり、コード量が増えやすい。 | `gpiozero` や標準ライブラリ（`threading`、`queue` など）を利用することで、GPIOの初期化・解放やスレッド間の排他制御を簡潔に記述でき、C言語に比べてコードの行数を抑えて実装できる。 |

---
