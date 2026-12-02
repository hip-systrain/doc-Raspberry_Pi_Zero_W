<!--
  手順書テンプレート(全ボード共通)
  - このファイルをコピーして、ボードごとのフォルダに保存してから書き始める。
  - 章の番号と名前は変えない。該当しない章は消さずに「本ボードでは作成しない(理由:〜)」と書く。
  - ボード独自の内容は、第9章以降に追加章として書く。
  - このコメントはプレビューには表示されない。消さずに残してよい。
-->

# 【ボード名】開発手順書

| 項目 | 内容 |
|---|---|
| 対象ボード | |
| 開発言語 | |
| IDE・ツール | (名称とバージョン) |
| SDK・ライブラリ | (名称とバージョン) |
| 開発PCのOS | (例:Windows 11 24H2) |
| 最終検証日 | (yyyy/mm/dd) |

## 改版履歴

| 版 | 日付 | 担当者 | 内容 |
|---|---|---|---|
| 0.1 | (yyyy/mm/dd) | | 新規作成 |

---

## 0. 概要

### 0.1 この手順書でできること
<!-- 読者がこの手順書を最後まで進めると何ができるようになるかを書く -->

### 0.2 必要な機材

| 品名 | 数量 | 備考 |
|---|---|---|
| | | |

### 0.3 前提知識・事前準備
<!-- 既存の Git/GitHub 運用・Redmine 運用を参考に、前提とする知識と準備を書く -->

---

## 1. 開発環境構築

### 1.1 ツールのインストール
### 1.2 ドライバのインストール
### 1.3 インストールできたことの確認

## 2. シリアルターミナルの使い方

### 2.1 使用するツールと接続方法
### 2.2 通信設定(ポート、ボーレートなど)
### 2.3 動作確認

## 3. プロジェクト作成
本手順書でいう**プロジェクト**とは、プログラムの開発に使うファイルを1つの作業フォルダにまとめたものである。

### 3.1 新規プロジェクトの作成

開発 PC に作業フォルダを作成し、その中に `Makefile` と`ソースファイル(.c)`を用意する。<br>WinSCP で作業を Raspberry Pi Zero W に転送し、 WinSCP の両方のファイルが届いたことを確認する。
<br>

#### 【新規プロジェクトの作成手順】<br>
　今回の手順では、例として作業フォルダ名を `sample` 、ソースファイル名を `sample.c` とする。<br>

 > **手順前の準備**：Raspberry Pi Zero W に SSH 接続していない場合は、第 1 章の手順で開発 PC から接続する。<br>　　　　　　　※Raspberry Pi Zero W のターミナルは、転送したファイルの確認が終わるまで開いたままにする。
 <br>

#### 開発 PC に作業フォルダを作成する

1. 開発 PC のエクスプローラーを開く。<br>


2. 作業フォルダを作成する任意の場所に移動する。<br>
![任意のエクスプローラー](../pi_zero_w/images/z2_exp.png)<br>

3. エクスプローラーのファイル一覧の空いている場所を右クリックし、タブを開く。<br>
![タブ](../pi_zero_w/images/z2_file_tab.png)<br>

4. 新規作成を選択する。<br>
![新規作成](../pi_zero_w/images/z2_new_file.png)<br>

5. フォルダーを選択する。<br>
![フォルダー](../pi_zero_w/images/z2_new_file_create.png)<br>

6. 名前を `sample` でフォルダを作成する。<br>
![sampleフォルダ](../pi_zero_w/images/z2_sample_file.png)<br>

#### VS Code で作業フォルダを開く

1. 開発 PC で VS Code を起動する。<br>

2. メニューバーの[ファイル]を選択する。<br>
![メニューバーファイル](../pi_zero_w/images/z2_vscode_file.png)<br>

3. [フォルダーを開く]を選択する。<br>
![](../pi_zero_w/images/z2_vscode_folder.png)<br>

4. フォルダー選択画面で `sample` フォルダを選択する。<br>
![](../pi_zero_w/images/z2_vscode_folder_open.png)<br>

5. [フォルダーの選択]をクリックする。<br>
![](../pi_zero_w/images/z2_vscode_folder_open_click.png)<br>
　
   >　確認： VS Code のエクスプローラーに `sample` フォルダが表示されれば成功。<br><br>
   ![](../pi_zero_w/images//z2_check_vscode_folder.png)
<br>

#### Makefile と ソースファイル(.c)を作成する

1. VS Code のエクスプローラーで、作業フォルダ名の横にある[新しいファイル]をクリックする。<br>
![](../pi_zero_w/images/z2_vscode_file_create.png)<br>

2. ファイル名を `Makefile` で作成する。<br>※ファイル名は大文字の `M` で始め、拡張子は不要とする。<br>
![](../pi_zero_w/images/z2_vscode_makefile_create.png)<br>

3.  `Makefile` の編集画面に、次の内容を記述し、保存する。

      ```makefile
      # C のコンパイラ、言語規格、警告、デバッグ情報の設定
      CC = gcc
      CFLAGS += -std=c11 -Wall -Wextra -g

      # Raspberry Pi Zero W の GRaspberry Pi Zero WO を操作するライブラリの設定
      CPPFLAGS += $(shell pkg-config --cflags libgpiod)
      LDLIBS += $(shell pkg-config --libs libgpiod)

      # 作業フォルダ直下のソースファイル(.c)から実行ファイル名を求める
      SOURCES := $(wildcard *.c)
      PROGRAMS := $(SOURCES:.c=)

      .PHONY: all
      all: $(PROGRAMS)

      # .c からコンパイルされた .o とライブラリをリンクして実行ファイルを作る
      $(PROGRAMS): %: %.o ; $(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
      ```

      >　確認： `Makefile` の内容が次のようになっていれば成功。<br>
      ![](../pi_zero_w/images/z2_check_vscode_makefile.png)<br>

<br>

4. VS Code のエクスプローラーで、再度[新しいファイル]をクリックする。<br>
![](../pi_zero_w/images/z2_vscode_cfile_create.png)<br>

5. ファイル名を `sample.c` で作成する。<br>※プログラムは後で記述するため、この時点では空のファイルでよい。<br>
![](../pi_zero_w/images/z2_vscode_c_file_create.png)<br>

   >　確認： 作業フォルダの直下に `Makefile` と `sample.c` が並んで表示されていれば成功。<br><br>
   ![](../pi_zero_w/images/z2_check_vscode_files.png)<br>


####  WinSCP で Raspberry Pi Zero W に接続する

1. 開発 PC で WinSCP を起動する。<br>

2. ログイン画面で[新しいサイト]を選択する。<br>
![](../pi_zero_w/images/z2_winscp_login.png)<br>

3. セッションの[転送プロトコル]で `SCP` を選択する。<br>
![](../pi_zero_w/images/z2_winscp_session.png)<br>

4. [ホスト名]に、**1.1.1 Raspberry Pi Imager のインストール**で設定した `hostname` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_hostname.png)<br>

5. [ポート番号]に、標準のSSHポートである `22` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_poot.png)<br>

6. [ユーザー名]に、**1.1.1 Raspberry Pi Imager のインストール**で設定した `username` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_username.png)<br>

7. [保存]をクリックする。
<br>![](../pi_zero_w/images/z2_winscp_save.png)<br>

8. [セッションの保存名]を入力する。<br>※今回の手順では、 `Raspberry Pi Zero W` と入力する。
<br>![](../pi_zero_w/images/z2_winscp_savename.png)<br>

9. [OK]をクリックしてセッションを保存する。<br>
![](../pi_zero_w/images/z2_winscp_session_save.png)<br>

   >　確認： ログイン画面の左側の一覧から、保存した `Raspberry Pi Zero W` が表示されていれば成功。<br><br>
   ![](../pi_zero_w/images//z2_check_winscp_session.png)<br>

10. ログイン画面の左側の一覧から、保存した `Raspberry Pi Zero W` を選択する。
<br>![](../pi_zero_w/images/z2_winscp_login_raspizero.png)<br>

11. [ログイン]をクリックする。<br>
※パスワードの入力を求められた場合は、**1.1.1 Raspberry Pi Imager のインストール**で設定したログインユーザーのパスワードを入力する。<br>
![](../pi_zero_w/images/z2_winscp_login_click.png)<br>

      >　確認：  WinSCP のリモート側(右側)に Raspberry Pi Zero W のファイル一覧が表示されれば接続成功。<br>
      ![](../pi_zero_w/images/z2_check_winscp.png)<br>

####  作業フォルダを転送する
1. WinSCP のリモート側で、ログインユーザーのホームフォルダを表示する。今回の手順では、ユーザー名を `pi` 、ホームフォルダを `/home/pi` とする。<br>
 別の場所が表示されている場合は、リモート側の一覧をクリックして `Ctrl` + `O` を押し、表示されたダイアログにホームフォルダのパスを入力して開く。<br>
![](../pi_zero_w/images/z2_winscp_pi.png)<br>

<br>

2. 開発 PC のエクスプローラーで、`sample` フォルダが見えるように、その 1 つ上のフォルダを表示する。<br>
![](../pi_zero_w/images/z2_winscp_samplefolder.png)<br>

3. エクスプローラーから `sample` フォルダをドラッグし、WinSCP のリモート側のファイル一覧の空いている場所にドロップする。<br>
![](../pi_zero_w/images/z2_winscp_sample_folder_cd.png)<br>
      >　注意： 別のフォルダのアイコンに重ねると、そのフォルダが転送先になる。転送先に同名のファイルがある場合は、上書きするファイルを確認する。<br>




4. アップロード画面の「OK」を選択し、転送を開始する。<br>
![](../pi_zero_w/images/z2_winscp_forward_OK.png)<br>

   >　確認： 転送先のリモートディレクトリのパスがあっているかを確認。<br>
   ![](../pi_zero_w/images/z2_winscp_forward.png)<br>

5. 転送が終わったら、WinSCP のリモート側に sample フォルダが表示されたことを確認する。<br>
![](../pi_zero_w/images/z2_check_winscp_sample_folder.png)<br>
      >　確認： Raspberry Pi Zero W 側の `sample` フォルダに `Makefile` と `sample.c` の両方が表示されれば、新規プロジェクトの作成は完了。<br><br>![](../pi_zero_w/images/z2_check_winscp_file.png)

####  Raspberry Pi Zero W 側で転送したファイルを確認する

1. WinSCP のリモート側で、転送した `sample` フォルダを開く。<br>
![](../pi_zero_w/images//z2_winscp_remote_folder.png)<br>

2. 開発 PC のエクスプローラーで `sample` フォルダを開く。<br>
![](../pi_zero_w/images/z2_winscp_pc_folder.png)<br>

3. 開発 PC と WinSCP のリモート側のファイル一覧を見比べる。<br>
![](../pi_zero_w/images/z2_check_winscp_sample_files.png)<br>



### 3.2 プロジェクトの構成（フォルダ・ファイルの役割）
本節では、プロジェクトの構成についてを記載する。
プロジェクトは、開発 PC でプログラムを作成・編集し、Raspberry Pi Zero W 上でビルドして動作を確認する。<br>`ソースファイル(.c)`と `Makefile` を 1 つの作業フォルダにまとめ、それぞれのファイルを Raspberry Pi Zero W に転送できるように構成している。<br>

| フォルダ | 備考 |
| --- | --- |
| 作業フォルダ | プロジェクトで使うファイルを管理する。<br>Raspberry Pi Zero W に WinSCP で転送する際、ファイルをまとめて転送することができる。 |
<br>

| ファイル | 備考 |
| --- | --- |
| `Makefile` | ビルドの手順を記述するファイル。<br>**1つのプロジェクトにつき、作業フォルダの直下に1つ作成し、各題材で共用する。** <br> Tera Term で `make` を実行すると、このファイルに従ってビルドが行われる。 |
|　ソースファイル(`.c`) | C 言語でプログラムを記述する。 |
| オブジェクトファイル(`.o`) | Raspberry Pi Zero W でソースファイル(`.c`)をコンパイルすると生成される中間ファイル。 |
| 実行ファイル | オブジェクトファイルと、必要なライブラリを組み合わせて作るファイル。この処理をリンクという。生成されたファイルを Tera Term の SSH 画面から起動し、動作を確認する。 |
<br>

## 4. コーディング・ビルド・書込み(RTOSなし)

本章では、IoT 学習 HAT を取り付けた Raspberry Pi Zero W で、次の 4 つの題材を実施する。本ボードでの「書込み」は、開発 PC からソースファイルを転送し、Raspberry Pi Zero W 上でビルドして実行することにあたる。


### 各題材に共通する作業の流れ

```mermaid
flowchart TD
    subgraph prep["題材を実施する前の準備"]
        connect["Raspberry Pi Zero W に接続する"]
        folder["作業フォルダと Makefile を用意する"]
        copy["作業フォルダを転送する"]
        version["libgpiod のバージョンを確認する"]
        connect --> folder --> copy --> version
    end

　　subgraph work["各題材の作業"]
        goal["① 作るもの"] --> wiring["② 配線"]
        wiring --> program["③ プログラム"]
        program --> build["④ ビルドと書込み"]
        build --> check["⑤ 動作確認"]
    end

    version --> goal

    classDef prepStep fill:#F2F7FC,stroke:#7498B8,color:#173650
    classDef workStep fill:#F1F8F5,stroke:#75A28E,color:#1B4337
    class connect,folder,copy,version prepStep
    class goal,wiring,program,build,check workStep
```

### 題材を実施する前の準備

#### Raspberry Pi Zero W に接続する

IoT 学習 HAT を取り付け、第 1 章の方法で起動した Raspberry Pi Zero W を使用する。

1. 開発 PC の WinSCP で、Raspberry Pi Zero W にログインする。

   > 確認: Raspberry Pi Zero W 側のファイル一覧が表示されれば成功。

2. 開発 PC の Tera Term で、同じ Raspberry Pi Zero W に WinSCP と同じユーザー名で SSH 接続する。

   > 確認: ログインしたユーザー名とホスト名が表示され、コマンドを入力できれば成功。

WinSCP はファイルの転送に、Tera Term の SSH 画面はビルドと実行に使用する。作業中は両方の接続を維持する。

#### 作業フォルダと Makefile を用意する

1. 開発 PC のエクスプローラーで、任意の保存先に作業フォルダ `pi_zero_w` を作成する。

   ![開発 PC に作成した作業フォルダ](images/z2_desktop_folder.png)

2. VS Code の［ファイル］→［フォルダーを開く］で、`pi_zero_w` を開く。
3. VS Code の［新しいファイル］で、作業フォルダの直下に `Makefile` を作成する。

   > 確認: `pi_zero_w` の下に、大文字の `M` で始まる拡張子のない `Makefile` が表示されれば成功。

   ![VS Code で作業フォルダに作成した Makefile](images/z2_vscode_create_makefile.png)

4. `Makefile` に次の内容を記述し保存する。

   ```makefile
   # C のコンパイラ、言語規格、警告、デバッグ情報の設定
   CC = gcc
   CFLAGS += -std=c11 -Wall -Wextra -g

   # Raspberry Pi Zero W の GPIO を操作するライブラリの設定
   CPPFLAGS += $(shell pkg-config --cflags libgpiod)
   LDLIBS += $(shell pkg-config --libs libgpiod)

   # 作業フォルダ直下のソースファイル(.c)から実行ファイル名を求める
   SOURCES := $(wildcard *.c)
   PROGRAMS := $(SOURCES:.c=)

   .PHONY: all
   all: $(PROGRAMS)

   # .c からコンパイルされた .o とライブラリをリンクして実行ファイルを作る
   $(PROGRAMS): %: %.o ; $(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
   ```


この `Makefile` は 4 つの題材で共用する。Raspberry Pi Zero W 上で `make` を実行すると、その時点で作業フォルダにある各 `.c` ファイルを対象に、必要な実行ファイルをビルドする。

#### 作業フォルダを転送する

1. WinSCP の開発 PC 側で、作成した `pi_zero_w` が一覧に表示されるように、1 つ上のフォルダを開く。
2. WinSCP の Raspberry Pi Zero W 側で、ログインしたユーザーのホームフォルダを開く。

   ![WinSCP で開いた Raspberry Pi Zero W 側のホームフォルダ](images/z2_winscp_home.png)

3. 開発 PC 側の `pi_zero_w` を、Raspberry Pi Zero W 側のホームフォルダにドラッグ＆ドロップする。

   ![WinSCP で作業フォルダごと転送する操作](images/z2_winscp_drag_and_drop.png)

   > 確認: 転送後、Raspberry Pi Zero W 側の一覧に `pi_zero_w` が表示されれば成功。

   ![Raspberry Pi Zero W 側に表示された作業フォルダ](images/z2_winscp_forward_check.png)

4. Raspberry Pi Zero W 側に届いた `pi_zero_w` を開く。

   > 確認: フォルダ内に `Makefile` が表示されれば成功。

   ![転送先にある Makefile](images/z2_winscp_folder_forward_check.png)

#### libgpiod のバージョンを確認する

1. Tera Term の **SSH 画面**で、HAT の GPIO 操作に使うライブラリ `libgpiod` のバージョンを確認する。

   ```bash
   pkg-config --modversion libgpiod
   ```

   > 確認: `2.2.1` など、`2.` で始まるバージョンが表示されれば成功。この章のコードは `libgpiod` 2 系を使用する。

   ![Tera Term の SSH 画面に表示された libgpiod のバージョン](images/z2_teratrem_ver.png)

   > 注意: `1.` で始まる場合やパッケージが見つからない場合は、第 1 章で開発パッケージの設定を確認する。

### 4.1 題材 1: LED 点滅

#### ① 作るもの

Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 0.5 秒ずつ点灯と消灯を繰り返す。

#### ② 配線

IoT 学習 HAT に搭載されている赤 LED（LED1）を使用する。赤 LED は GPIO17（物理ピン 11）に接続されている。HAT が取り付け済みの場合、この題材での追加配線は不要である。<br>

![alt text](images/z2_led_blink.png)

#### ③ プログラム

1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
1. 作業フォルダ `pi_zero_w` 内に、ソースファイル `no1.c` を作成する。 <br>
![alt text](images/z2_vscode_create_no1_c.png)
2. `no1.c` に次のコードを記述して保存する。


    ```c
    #define _POSIX_C_SOURCE 200809L

    #include <gpiod.h>
    #include <signal.h>
    #include <stdlib.h>
    #include <time.h>

    #define CHIP_PATH "/dev/gpiochip0"
    #define LED_PIN 17U
    #define HALF_SECOND_NS 500000000L

    static volatile sig_atomic_t stop_requested = 0;

    static void request_stop(int signal_number)
    {
        (void)signal_number;
        stop_requested = 1;
    }

    static int blink_led(struct gpiod_line_request *request)
    {
        const struct timespec interval = { .tv_sec = 0, .tv_nsec = HALF_SECOND_NS };
        enum gpiod_line_value value = GPIOD_LINE_VALUE_ACTIVE;

        // 終了操作があるまで、0.5 秒ごとに点灯と消灯を切り替える。
        while (!stop_requested) {
            if (gpiod_line_request_set_value(request, LED_PIN, value) < 0) {
                return EXIT_FAILURE;
            }
            if (nanosleep(&interval, NULL) < 0 && !stop_requested) {
                return EXIT_FAILURE;
            }

            value = value == GPIOD_LINE_VALUE_ACTIVE
                ? GPIOD_LINE_VALUE_INACTIVE
                : GPIOD_LINE_VALUE_ACTIVE;
        }
        return EXIT_SUCCESS;
    }

    int main(void)
    {
        const unsigned int offset = LED_PIN;
        struct sigaction stop_action = { .sa_handler = request_stop };

        // Ctrl+C を受け取ったら、点滅処理を終える。
        if (sigemptyset(&stop_action.sa_mask) < 0 ||
            sigaction(SIGINT, &stop_action, NULL) < 0) {
            return EXIT_FAILURE;
        }

        struct gpiod_chip *chip = gpiod_chip_open(CHIP_PATH);
        if (chip == NULL) {
            return EXIT_FAILURE;
        }

        struct gpiod_line_settings *settings = gpiod_line_settings_new();
        struct gpiod_line_config *config = gpiod_line_config_new();
        struct gpiod_line_request *request = NULL;
        int result = EXIT_FAILURE;

        // GPIO17 を出力に設定し、最初は消灯する。
        if (settings == NULL || config == NULL ||
            gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT) < 0 ||
            gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE) < 0 ||
            gpiod_line_config_add_line_settings(config, &offset, 1U, settings) < 0) {
            goto cleanup;
        }

        request = gpiod_chip_request_lines(chip, NULL, config);
        if (request != NULL) {
            result = blink_led(request);
        }

    cleanup:
        // 終了時に LED を消灯し、確保した GPIO を解放する。
        if (request != NULL) {
            if (gpiod_line_request_set_value(request, LED_PIN, GPIOD_LINE_VALUE_INACTIVE) < 0) {
                result = EXIT_FAILURE;
            }
            gpiod_line_request_release(request);
        }
        if (config != NULL) {
            gpiod_line_config_free(config);
        }
        if (settings != NULL) {
            gpiod_line_settings_free(settings);
        }
        gpiod_chip_close(chip);
        return result;
    }
    ```


#### ④ ビルドと書込み


1. 題材を実施する前の準備で転送した、 Raspberry Pi Zero W 側の `pi_zero_w` を WinSCP で開く。<br>
![alt text](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no1.c` を保存した `pi_zero_w` を開く。<br>
![alt text](images/z2_winscp_pc_pi_zero_w.png)

3. `no1.c` を開発 PC 側から WinSCP の Raspberry Pi Zero W 側のファイル一覧にドラッグ＆ドロップする。<br>
  ![alt text](images/z2_winscp_no1_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no1_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no1.c` であることを確認して［はい］をクリックする。<br>
    ![alt text](images/z2_winscp_no1_overwrite.png)
   

   <!-- 画像を追加。WinSCP の Raspberry Pi Zero W 側で、作業フォルダと転送後の no1.c が見える画面。 -->

6. Raspberry Pi Zero W に SSH 接続した Tera Term の画面で、作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

7. 同じ SSH 画面で、`no1.c` をビルドする。

   ```bash
   make
   ```

8. 実行ファイル `no1` があることを確認する。

   ```bash
   ls 
   ```

   > 確認: ビルド時にエラーが表示されず、`ls ` の結果に実行ファイル `no1` が表示されれば成功。<br>
    ![alt text](images/z2_teratrem_no1.png)

9. 実行ファイル `no1` を起動する。

   ```bash
   ./no1
   ```

#### ⑤ 動作確認

   > 確認:IoT 学習 HAT の赤 LED が約 0.5 秒ずつ点灯と消灯を繰り返すことを確認したら成功。

   動作を停止する場合は、Tera Term の SSH 画面で `Ctrl+C` を入力する。

   > 確認: 赤 LED が消灯し、Tera Term の SSH 画面がコマンド入力待ちに戻れば成功。

<br><br>

### 4.2 題材 2: ボタン入力

#### ① 作るもの

IoT 学習 HAT の白スイッチを押している間だけ赤 LED が点灯し、スイッチを離すと消灯する。

#### ② 配線

白スイッチ（SW1）は GPIO24（物理ピン 18）の入力、赤 LED（LED1）は GPIO17（物理ピン 11）の出力を使う。どちらも HAT の内部で接続されているため、取り付け済みの HAT をそのまま使用する。

![白スイッチから GPIO24 へ入力し、GPIO17 から赤 LED へ出力する接続図](images/z2_button_photo.png)

#### ③ プログラム
1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
2. VS Code の［新しいファイル］で、`pi_zero_w` の直下に `no2.c` を作成する。<br>
![alt text](images/z2_vscode_create_no2_c.png)
3. `no2.c` に次のコードを記述し保存する。

   ```c
   #define _POSIX_C_SOURCE 200809L

   #include <stdio.h>
   #include <stdbool.h>
   #include <signal.h>
   #include <time.h>
   #include <gpiod.h>

   #define CHIP_PATH   "/dev/gpiochip0"
   #define LED1        17U
   #define SW1         24U
   #define SLEEP_TIME  50000000L

   static volatile sig_atomic_t stop_flag = 0;

   void signal_handler(int signal_number)
   {
       (void)signal_number;
       stop_flag = 1;
   }

   int main(void)
   {
       const unsigned int led_offset = LED1;
       const unsigned int sw_offset = SW1;
       const struct timespec interval = {
           .tv_sec = 0,
           .tv_nsec = SLEEP_TIME
       };

       struct gpiod_chip *chip = gpiod_chip_open(CHIP_PATH);
       struct gpiod_line_settings *settings = gpiod_line_settings_new();
       struct gpiod_line_config *config = gpiod_line_config_new();
       struct gpiod_line_request *request = NULL;

       bool current_state;
       bool last_state = false;

       // LEDを出力に設定
       gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
       gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
       gpiod_line_config_add_line_settings(config, &led_offset, 1U, settings);

       // SWを入力に設定
       gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_INPUT);
       gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
       gpiod_line_config_add_line_settings(config, &sw_offset, 1U, settings);

       // GPIOラインを要求
       request = gpiod_chip_request_lines(chip, NULL, config);

       signal(SIGINT, signal_handler);

       printf("SW1を押す:LED1(赤)点灯\n");
       printf("Ctrl+C:プログラム終了\n");

       while (!stop_flag) {

           // SWの状態を取得
           int sw_value = gpiod_line_request_get_value(request, sw_offset);

           current_state = (sw_value == GPIOD_LINE_VALUE_ACTIVE);

           // LEDの状態を設定
           int led_value = current_state
               ? GPIOD_LINE_VALUE_ACTIVE
               : GPIOD_LINE_VALUE_INACTIVE;

           gpiod_line_request_set_value(request, led_offset, led_value);

           // OFFからONに変化した場合
           if (current_state && !last_state) {
               printf("LED点灯\n");
           }

           last_state = current_state;

           // 50ms待機
           nanosleep(&interval, NULL);
       }

       printf("\n動作を終了します。\n");

       // cleanup
       gpiod_line_request_set_value(request, led_offset, GPIOD_LINE_VALUE_INACTIVE);
       gpiod_line_request_release(request);
       gpiod_line_config_free(config);
       gpiod_line_settings_free(settings);
       gpiod_chip_close(chip);

       return 0;
   }
   ```


#### ④ ビルドと書込み

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no2.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no2.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ＆ドロップする。<br>
![alt text](images/z2_winscp_no2_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no2_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no2.c` であることを確認して［はい］をクリックする。<br>
   ![alt text](images/z2_winscp_no2_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no2.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を表示する。

   ```bash
   ls 
   ```

   > 確認: ビルド時にエラーが表示されず、`ls ` の結果に実行ファイル `no2` が表示されれば成功。<br>
    ![alt text](images/z2_teratrem_no2.png)

   <!-- 画像を追加。Tera Term の SSH 画面で、make の結果と ls で表示した no2 が見える画面。 -->

7. SSH 画面で、実行ファイル `no2` を起動する。

   ```bash
   ./no2
   ```

#### ⑤ 動作確認

1. HAT の白スイッチ（SW1）を押したままにする。

   > 確認: 押している間は赤 LED が点灯し、SSH 画面に `LED点灯` と 1 回表示されれば成功。

2. 白スイッチを離す。

   > 確認: 赤 LED が消灯すれば成功。

3. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。

<br><br>

### 4.3 題材 3: UART 出力

#### ① 作るもの

IoT 学習 HAT の白スイッチを 1 回押すごとに、Raspberry Pi Zero W が押した回数を UART で送信する。開発 PC のシリアル受信画面には `Count:1`、`Count:2` の順に表示される。

#### ② 配線

> **配線前の注意**  
> ジャンパワイヤを取り付けたり外したりする前に、必ず Raspberry Pi Zero W をシャットダウンする。シャットダウンが完了したら、Raspberry Pi Zero W の電源ケーブルと、CH340E を開発 PC につなぐ USB ケーブルを外してから作業する。

メス－メスのジャンパワイヤ 2 本を使い、Raspberry Pi Zero W と USB シリアル変換モジュール（CH340E）を下図のとおり接続する。白スイッチ（SW1）は、HAT 上で GPIO24（物理ピン 18）に接続済みである。

![物理ピン 8 の TXD から CH340E の RXD へ、物理ピン 6 の GND から CH340E の GND へ接続する配線図](images/z2_uart_photo%20.png)

> **注意**  
> 本研修で使用する CH340E の TXD は 5 V の信号を出力する。Raspberry Pi Zero W の GPIO は 3.3 V のため、CH340E の TXD と VCC は未接続にする。

#### ③ プログラム

1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
2. VS Code の［新しいファイル］で、`pi_zero_w` の直下に `no3.c` を作成する。
![alt text](images/z2_vscode_create_no3_c.png)

3. `no3.c` に次のコードを記述し保存する。

   ```c
   #define _POSIX_C_SOURCE 200809L
   #define _DEFAULT_SOURCE

   #include <gpiod.h>
   #include <stdio.h>
   #include <signal.h>
   #include <fcntl.h>
   #include <unistd.h>
   #include <termios.h>
   #include <time.h>

   #define CHIP_PATH   "/dev/gpiochip0"
   #define SW1         24U
   #define UART_PATH   "/dev/serial0"
   #define BAUDRATE    B115200

   #define MESSAGE     "ボタン押下検知"

   volatile sig_atomic_t stop_flag = 0;

   void signal_handler(int signal_no)
   {
       (void)signal_no;
       stop_flag = 1;
   }

   int main(void)
   {
       unsigned int sw1 = SW1;

       struct gpiod_chip *chip = NULL;
       struct gpiod_line_settings *settings = NULL;
       struct gpiod_line_config *config = NULL;
       struct gpiod_line_request *request = NULL;
       struct gpiod_request_config *request_config = NULL;

       struct termios uart_settings;
       int uart_fd = -1;
       int value;
       int count = 0;
       char data[32];
       int data_size;

       struct timespec delay = {0, 100000000L};

       signal(SIGINT, signal_handler);

       /* UART初期化 */
       uart_fd = open(UART_PATH, O_RDWR | O_NOCTTY);
       if (uart_fd < 0) {
           perror(UART_PATH);
           return 1;
       }

       if (tcgetattr(uart_fd, &uart_settings) < 0) {
           close(uart_fd);
           return 1;
       }

       cfmakeraw(&uart_settings);
       cfsetispeed(&uart_settings, BAUDRATE);
       cfsetospeed(&uart_settings, BAUDRATE);

       uart_settings.c_cflag |= (CLOCAL | CREAD);
       uart_settings.c_cflag &= ~(CSTOPB | CRTSCTS);
       uart_settings.c_cflag &= ~PARENB;
       uart_settings.c_cflag &= ~CSIZE;
       uart_settings.c_cflag |= CS8;

       if (tcsetattr(uart_fd, TCSANOW, &uart_settings) < 0) {
           close(uart_fd);
           return 1;
       }

       tcflush(uart_fd, TCOFLUSH);
       nanosleep(&(struct timespec){1, 0}, NULL);

       /* GPIO初期化 */
       chip = gpiod_chip_open(CHIP_PATH);
       settings = gpiod_line_settings_new();
       config = gpiod_line_config_new();

       gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_INPUT);
       gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
       gpiod_line_config_add_line_settings(config, &sw1, 1, settings);
       request = gpiod_chip_request_lines(chip, request_config, config);

       /* ボタン押下検知 */
       while (!stop_flag) {
           nanosleep(&delay, NULL);

           value = gpiod_line_request_get_value(request, SW1);

           if (value == 1) {
               count++;

               printf("%s\n", MESSAGE);

               data_size = snprintf(data, sizeof(data),"Count:%d\r\n", count);

               write(uart_fd, data, (size_t)data_size);

               /* ボタンが離されるまで待機 */
               while (!stop_flag) {
                   value = gpiod_line_request_get_value(request, SW1);

                   if (value == 0) {
                       break;
                   }

                   nanosleep(&(struct timespec){0, 50000000L}, NULL);
               }
           }
       }

       printf("\n終了\n");

       // clean up
       gpiod_line_request_release(request);
       gpiod_line_config_free(config);
       gpiod_line_settings_free(settings);
       gpiod_chip_close(chip);
       close(uart_fd);

       return 0;
   }
   ```


#### ④ ビルドと書込み

配線を確認した後、Raspberry Pi Zero W の電源ケーブルをつないで起動する。WinSCP で Raspberry Pi Zero W に接続し、Tera Term で SSH 接続する。以下、Tera Term のこのウィンドウを **SSH 画面**と呼ぶ。

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no3.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no3.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ＆ドロップする。<br>
  ![alt text](images/z2_winscp_no3_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no3_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no3.c` であることを確認して［はい］をクリックする。<br>
    ![alt text](images/z2_winscp_no3_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no3.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を表示する。

   ```bash
   ls
   ```

   > 確認: ビルドがエラーなく終了し、一覧に拡張子のない実行ファイル `no3` が表示されれば成功。

   <!-- 画像を追加。Tera Term の SSH 画面で、make の結果と ls で表示した no3 が見える画面。 -->

7. SSH 画面で、次のコマンドを実行し、UART の送信に使う `/dev/serial0` が表示されることを確認する。

   ```bash
   ls -l /dev/serial0
   ```
   > 確認: UART に送信できることが確認できれば成功。
   ![alt text](images/z2_serial.png)


   > 注意: 上記が確認できない場合は、第 2 章の Raspberry Pi Zero W 側の UART 設定を確認する。<br>
   ![alt text](images/z2_teratrem_no3_no_such.png)

8. SSH 画面で、実行ファイル `no3` を起動する。

   ```bash
   ./no3
   ```

#### ⑤ 動作確認

1. CH340E を USB ケーブルで開発 PC に接続する。Tera Term の別ウィンドウを開き、第 2 章に従って CH340E の COM ポートを選び、シリアル通信を設定する。以下、このウィンドウを **シリアル受信画面**と呼ぶ。

2. HAT の白スイッチ（SW1）を押したままにする。

   > 確認: SSH 画面に `ボタン押下検知`、シリアル受信画面に `Count:1` と表示され、押し続けても回数が増えなければ成功。

3. 白スイッチを離す。
4. もう一度、白スイッチを押す。

   > 確認: シリアル受信画面に次の 2 行が順に表示されれば成功。

   ```text
   Count:1
   Count:2
   ```

   <!-- 画像を追加。SSH 画面の「ボタン押下検知」と、別のシリアル受信画面の Count:1、Count:2 が見える画面。 -->

5. **SSH 画面**で `Ctrl+C` を押してプログラムを終了する。

   > 確認: SSH 画面に `終了` と表示され、コマンド入力待ちに戻れば成功。

<br><br>

### 4.4 題材 4: タイマ割込み

#### ① 作るもの

Raspberry Pi Zero W が Linux の周期タイマ（`timerfd`）から 0.5 秒ごとに通知を受け取り、IoT 学習 HAT の赤 LED の点灯と消灯を切り替える。

#### ② 配線

4.1 と同じ赤 LED（LED1）を使用する。GPIO17（物理ピン 11）は HAT の内部で赤 LED に接続されているため、追加の配線は不要である。<br>
   ![IoT 学習 HAT の赤 LED と GPIO17（物理ピン 11）](images/z2_led_blink.png)

#### ③ プログラム

周期タイマを起動し、`read` でタイマの満了を待つ。通常は 0.5 秒ごとに満了が 1 回届き、そのたびに赤 LED が切り替わる。

1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
2. VS Code の［新しいファイル］で、`pi_zero_w` の直下に `no4.c` を作成する。<br>
![alt text](images/z2_vscode_create_no4_c.png)
3. `no4.c` に次のコードを記述し保存する。

   ```c
   #define _POSIX_C_SOURCE 200809L

   #include <stdio.h>
   #include <stdbool.h>
   #include <signal.h>
   #include <stdint.h>
   #include <unistd.h>
   #include <errno.h>
   #include <time.h>
   #include <sys/timerfd.h>
   #include <gpiod.h>

   #define CHIP_PATH       "/dev/gpiochip0"
   #define LED1            17U
   #define TIMER_SEC       0
   #define TIMER_NSEC      500000000L

   static volatile sig_atomic_t stop_flag = 0;

   void signal_handler(int signal_number)
   {
       (void)signal_number;
       stop_flag = 1;
   }

   int main(void)
   {
       const unsigned int led_offset = LED1;

       const struct itimerspec timer = {
           .it_value = {
               .tv_sec = TIMER_SEC,
               .tv_nsec = TIMER_NSEC
           },
           .it_interval = {
               .tv_sec = TIMER_SEC,
               .tv_nsec = TIMER_NSEC
           }
       };

       struct gpiod_chip *chip = gpiod_chip_open(CHIP_PATH);
       struct gpiod_line_settings *settings = gpiod_line_settings_new();
       struct gpiod_line_config *config = gpiod_line_config_new();
       struct gpiod_line_request *request = NULL;

       bool led_state = false;
       uint64_t total;
       int timer_fd = -1;

       // LEDを出力に設定し、初期状態を消灯にする
       gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
       gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
       gpiod_line_config_add_line_settings(config, &led_offset, 1U, settings);

       // GPIOラインを要求
       request = gpiod_chip_request_lines(chip, NULL, config);

       // タイマーを作成
       timer_fd = timerfd_create(CLOCK_MONOTONIC, 0);

       // 初回0.5秒、以降0.5秒間隔でタイマーを設定
       timerfd_settime(timer_fd, 0, &timer, NULL);

       signal(SIGINT, signal_handler);

       printf("Ctrl+C:プログラム終了\n");

       while (!stop_flag) {

           // タイマー通知を読み取る
           ssize_t read_size = read(timer_fd, &total, sizeof(total));

           // Ctrl+C で読み取りが中断されたときは、LED を切り替えずに終了する。
           if (stop_flag || read_size != (ssize_t)sizeof(total)) {
               break;
           }

           // 満了回数が奇数なら、前回の出力から LED の状態が反転する。
           if (total % 2U != 0U) {
               led_state = !led_state;

               int led_value = led_state
                   ? GPIOD_LINE_VALUE_ACTIVE
                   : GPIOD_LINE_VALUE_INACTIVE;

               gpiod_line_request_set_value(request, led_offset, led_value);
           }
       }

       printf("\n動作を終了します。\n");

       // cleanup
       gpiod_line_request_set_value(request, led_offset, GPIOD_LINE_VALUE_INACTIVE);
       gpiod_line_request_release(request);
       close(timer_fd);
       gpiod_line_config_free(config);
       gpiod_line_settings_free(settings);
       gpiod_chip_close(chip);

       return 0;
   }
   ```


#### ④ ビルドと書込み

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no4.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no4.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ＆ドロップする。<br>
![alt text](images/z2_winscp_no4_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no4_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no4.c` であることを確認して［はい］をクリックする。<br>
   ![alt text](images/z2_winscp_no4_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no4.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を表示する。

   ```bash
   ls
   ```

   > 確認: ビルドがエラーなく終了し、一覧に拡張子のない実行ファイル `no4` が表示されれば成功。<br>
   ![alt text](images/z2_teratrem_no4.png)

7. SSH 画面で、実行ファイル `no4` を起動する。

   ```bash
   ./no4
   ```

#### ⑤ 動作確認

1. HAT の赤 LED を数秒間観察する。

   > 確認: 約 0.5 秒の点灯と約 0.5 秒の消灯を繰り返し、点灯してから次に点灯するまでが約 1 秒であれば成功。

2. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。


## 5. コーディング・ビルド・書込み(FreeRTOS)

### 5.1 FreeRTOSの導入・設定
### 5.2 題材5:複数タスク
### 5.3 題材6:タスク間通信

## 6. デバッグ

### 6.1 デバッガの接続(配線図・写真)
### 6.2 デバッグの開始
### 6.3 ブレークポイント・ステップ実行
### 6.4 変数・メモリ・レジスタの確認

## 7. トラブルシューティング

| 症状 | 原因 | 対処 |
|---|---|---|
| | | |

## 8. 参考資料

- 

<!-- ボード独自の追加章がある場合は、ここから「## 9. 〜」として追加する -->

<!--
  記述ルール(書きぶりを全章でそろえる)
  1. 見出し:章は「## 1. 開発環境構築」、節は「### 1.1 ツールのインストール」の形にする。
  2. 手順:番号付きリストで書き、1つの番号に1つの操作。文末は「〜する。」にそろえる。
  3. 確認:手順のあとに「> 確認:〜れば成功」と、成功したかどうかの判断方法を書く。
  4. 注意:まちがえやすい所は「> 注意:〜」と書く。
  5. 画像:画面操作にはスクリーンショットを付ける。images/ に置き、名前は担当番号から始める(例:p1_ext.png)。
  6. 図:処理の流れやタスクの関係は Mermaid で書く。配線は図か写真で、ピン番号と信号名を書く。
  7. プログラム:手順書の中にコードブロックで書き、日本語のコメントを付ける。
  8. バージョン:ツールと SDK のバージョンを書く。
  9. 用語:同じものは同じことばで書く。英数字は半角で、日本語との間に半角スペースを入れる。
  10. つまずいた点:第7章に必ず記録する。
-->
