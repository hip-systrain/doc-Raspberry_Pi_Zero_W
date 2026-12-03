# 【Raspberry Pi Zero W】開発手順書

| 項目 | 内容 |
| ---- | ---- |
| 対象ボード | Raspberry Pi Zero W |
| 開発言語 | C / Python |
| IDE・ツール | TeraTerm 5.7.1 / Raspberry Pi Imager v2.0.12 / <br>OpenSSH_10 / GCC 14.2.0 / <br>GNU Make 4.4.1 / GDB 16.2 / <br>WinSCP-6.5.5 / Visual Studio Code v1.148.0 |
| SDK・ライブラリ | libgpiod 2.2.1 |
| 開発PCのOS | Windows 11 26H2 |
| 最終検証日 | 2026/11/24 |

## 改版履歴

| 版 | 日付 | 担当者 | 内容 |
|---|---|---|---|
| 0.1 | (2026/11/13) | 長島 翔 | 新規作成 |
| 0.2 | (2026/11/25) | 谷口 亮太郎 | 0章追加 |
| 0.3 | (2026/11/25) | 谷口 亮太郎 | 1章追加 |
| 0.4 | (2026/11/25) | 谷口 亮太郎 | 2章追加 |
| 0.5 | (2026/11/25) | 谷口 亮太郎 | 5章追加 |
| 0.6 | (2026/11/25) | 谷口 亮太郎 | 6章追加 |
| 0.7 | (2026/11/25) | 谷口 亮太郎 | 7章追加 |
| 0.8 | (2026/11/25) | 谷口 亮太郎 | 8章追加 |
| 0.9 | (2026/11/25) | 谷口 亮太郎 | 9章追加 |
| 0.10 | (2026/11/27) | 長島 翔 | 10章追加 |
| 0.11 | (2026/11/27) | 熊谷 琉希 | 3章追加 |
| 0.12 | (2026/12/1) | 熊谷 琉希 | 4章追加 |
| 0.13 | (2026/12/3) | 谷口 亮太郎 | 第0章/第1章/第2章/第6章/第9章記載修正 |
| 0.14 | (2026/12/3) | 熊谷 琉希 | 第3章/第4章記載修正 |
| 0.15 | (2026/12/3) | 長島　翔 | 第10章記載修正 |

---

## 0. 概要

本手順書では、Raspberry Pi Zero W を使用した開発環境の構築から、プログラムの作成・ビルド・実行、デバッグまでの手順を説明する。

Raspberry Pi Zero W では、 Linux ベースの Raspberry Pi OS 上でプログラムを実行する。PC から SSH やシリアル通信を利用して操作し、 GPIO などの機能を使用した開発を行う。

### 0.1 この手順書でできること

本手順書は、Raspberry Pi Zero W を使用した基本的なプログラム開発を習得することを目的とする。

具体的には、次の内容を学習する。

- Raspberry Pi OS の導入と開発環境の構築
- PC から Raspberry Pi Zero W への SSH 接続
- シリアルターミナルを使用した通信と出力の確認
- プロジェクトの作成
- C 言語・ Python によるプログラムの作成、ビルド、実行
- GPIO を使用した LED やスイッチの制御
- UART を使用したシリアル通信
- GDB を使用したプログラムのデバッグ
- pthread を使用したマルチスレッド処理

### 0.2 必要な機材

| 品名                             | 数量     | 備考                                          |
| -------------------------------- | -------- | --------------------------------------------- |
| Raspberry Pi Zero W              | 1台      | 開発対象のボード                              |
| IoT 学習 HAT キット                 | 1個      | LED・スイッチなどの制御に使用                 |
| microSD カード（16 GB 以上）        | 1枚      | OS とプログラムの保存に使用                    |
| USBケーブル（micro-B）と電源     | 1式      | Raspberry Pi Zero W への給電に使用             |
| CH340E USB シリアル変換モジュール | 1個 | PCとRaspberry Pi Zero W 間のシリアル通信に使用 |
| ジャンパワイヤ（メス-メス）      | 2本      | Raspberry Pi Zero W と CH340E の接続に使用       |
| USB ケーブル（Type-C）            | 1本      | CH340E と PC の接続に使用                        |

### 0.3 前提知識・事前準備

本手順書を進めるにあたり、次の知識と準備をが必要となる。

#### 前提知識

| 項目              | 説明                                                                 |
| ----------------- | -------------------------------------------------------------------- |
| Windows の基本操作 | アプリケーションの起動、ファイル操作、デバイスマネージャーの確認など |
| コマンド操作      | Linux のターミナルでコマンドを入力する基本操作                        |
| C 言語の基礎       | 変数、条件分岐、繰り返し、関数などの基本的な文法                     |
| Python の基礎      | 変数、条件分岐、繰り返し、関数などの基本的な文法                     |

#### 用語の説明

| 用語            | 説明                                                                               |
| --------------- | ---------------------------------------------------------------------------------- |
| Raspberry Pi OS | Raspberry Pi で動作する Linux ベースの OS                                              |
| microSD カード   | OS やプログラムなどのデータを保存する記憶媒体                                       |
| SSH             | ネットワークを経由して、別のコンピュータに接続し、コマンド操作を行うための通信方式 |
| GPIO            | LED やスイッチなどの外部機器と信号の入出力を行うための端子                          |
| UART            | 送信線と受信線を使用して、データを1ビットずつ順番に送受信するシリアル通信方式      |

#### 事前準備

-   開発用 PC を用意する。
- Raspberry Pi Zero W と必要な周辺機器を用意する。
- Raspberry Pi Zero W を接続する Wi-Fi の SSID とパスワードを確認する。
- PC にソフトウェアをインストールできる環境を用意する。

#### シリアル通信の通信条件

本手順書の UART によるシリアル通信の通信条件は次の通りである。

| 通信条件       | 設定値     | 説明                                               |
| -------------- | ---------- | -------------------------------------------------- |
| ボーレート     | 115200 bps | 1秒間に送信するビット数を表す                      |
| データ長       | 8 bit      | 1回のデータ送信で使用するデータビット数を表す      |
| パリティ       | None       | パリティビットによる誤り検出を行わない設定         |
| ストップビット | 1 bit      | 1回のデータ送信の終了を示すビット数を表す          |
| フロー制御     | None       | 送受信のタイミングを制御する仕組みを使用しない設定 |

#### IoT 学習 HAT のピン割り当て

IoT 学習 HAT のピン割り当ては次の通りである。

| 部品       | GPIO(ピン番号)    |
| ---------- | ----------------- |
| 赤 LED      | GPIO17 (11番ピン) |
| 黄 LED      | GPIO27 (13番ピン) |
| 緑 LED      | GPIO22 (15番ピン) |
| 白スイッチ | GPIO24 (18番ピン) |
| 黒スイッチ | GPIO21 (40番ピン) |
| ブザー     | GPIO23 (16番ピン) |
| LCD        | GPIO26 (37番ピン) |

## 1. 開発環境構築

本章では、Raspberry Pi Zero W で C 言語のプログラムを開発するためのツールとドライバを準備する。

### 1.1 ツールのインストール

開発 PC から Raspberry Pi Zero W を操作し、Raspberry Pi 上でプログラムのビルドやデバッグを行う。

#### 1.1.1 Raspberry Pi Imager のインストール

Raspberry Pi Zero W に OS を書き込むため、Raspberry Pi Imager をインストールする。

1. 下記のリンクより、Raspberry Pi 公式ソフトウェアページにアクセスする。

[Raspberry Pi 公式ソフトウェアページ](https://www.raspberrypi.com/software/)

2. Windows 用の Raspberry Pi Imager をダウンロードする。

![Raspberry Pi Imager ダウンロード画面](images/z1_RaspberryPiImagerDownload.png)

3. ダウンロードしたインストーラーをダブルクリックする。

4. インストール画面が表示されたら、画面の指示に従ってインストールする。

![Raspberry Pi Imager インストール画面](images/z1_RaspberryPiImagerInstall.png)

5. インストール完了後、スタートメニューから Raspberry Pi Imager を起動する。

![Raspberry Pi Imager 起動画面](images/z1_RaspberryPiImagerStart.png)

> 確認 : Raspberry Pi Imager のメイン画面が表示されればインストール成功。

> 注意 : ホスト名・ユーザー名・パスワードは、後で SSH 接続するときに使用するため、控えておく

#### 1.1.2 Raspberry Pi OS の書き込み・初期設定

1. Raspberry Pi Zero W の microSD カードを PC に挿入する。

2. Raspberry Pi Imager を起動する。

3. Device を設定する。

Raspberry Pi Zero を選択し、次へを押下する。

![Raspberry Pi Imager(1)](images/動確_1.1_RasPiOS(1).png)

4. OS を設定する。

Raspberry Pi OS (32-bit) を選択し、次へを押下する。

![Raspberry Pi Imager(2)](images/動確_1.1_RasPiOS(2).png)

5. ストレージを設定する。

表示されているストレージデバイスから選択し、次へを押下する。

**※ Exclude system drives のチェックはつけておく。**

![Raspberry Pi Imager(3)](images/動確_1.1_RasPiOS(3).png)

6. hostname を設定する。

文字、数字、ハイフンのみで入力し、次へを押下する。

![Raspberry Pi Imager(4)](images/動確_1.1_RasPiOS(4).png)

7. Localisation を設定する。

![Raspberry Pi Imager(5)](images/動確_1.1_RasPiOS(5).png)

8. username を設定する。

小文字で、文字、数字、アンダースコア、ハイフンのみで入力、パスワードも入力を行い、次へを押下する。

![Raspberry Pi Imager(6)](images/動確_1.1_RasPiOS(6).png)

9. Wi-Fi を設定する。

![Raspberry Pi Imager(7)](images/動確_1.1_RasPiOS(7).png)

> 確認 : 研修用 Wi-Fi の SSID とパスワードを講師から受け取る。

10. SSH authentication を設定する。

![Raspberry Pi Imager(8)](images/動確_1.1_RasPiOS(08).png)

> 確認 : SSH は有効に設定する。

11. Raspberry Pi Connect を設定する。

![Raspberry Pi Imager(09)](images/動確_1.1_RasPiOS(09).png)

> 確認 : Raspberry Pi Connect は無効に設定する。

12. Write を押下し、書き込みを始める。

![Raspberry Pi Imager(10)](images/動確_1.1_RasPiOS(10).png)

13. I UNDERSTAND, ERASE AND WRITE を押下する。

書き込み時に、現在 microSD カードに書かれている内容を削除してから書き込むことを確認されているため、理解していることを伝える。

![Raspberry Pi Imager(11)](images/動確_1.1_RasPiOS(11).png)

14. 書き込みが終了したら FINISH を押下する。

![Raspberry Pi Imager(12)](images/動確_1.1_RasPiOS(12).png)

15. microSD カードを抜く。

#### 1.1.3 TeraTerm のインストール
本節では、PC とマイコンをシリアル通信で接続し、データの送受信や確認をするために使用する TeraTerm のインストール手順を記載する。<br>
なお、Tera TermがPCにインストールされていない場合のみ、本節の手順を実施すること。  
1. 下記のリンクより、 TeraTerm 公式 GitHub にアクセスする。  
[TeraTerm 公式 GitHub](https://github.com/TeraTermProject/teraterm/releases)
1. TeraTerm 5.7.1の Assets から **teraterm-5.7.1-x64.exe** をダウンロードする。  
![TeraTermダウンロード画面](images/S1_TeraTermDownLoad.png)  
1. ダウンロードした**teraterm-5.7.1-x64.exe** をダブルクリックする。
![TeraTermダウンロード選択画面](images/S1_TeraTermDownLoadSelect.png)  
1. 「インストールモードの選択」画面が開かれ、**現在のユーザー用にインストール(M)(推奨)** を押下する。  
![インストールモードの選択画面](images/S1_TeraTermInstallMode.png)  
1. 「セットアップに使用する言語の選択」画面が開かれ、インストール中に使用する言語として、**日本語**を選択する。
![セットアップ言語選択画面](images/S1_SetupLanguageSelect.png)  
1. 「使用許諾契約書の同意」画面が開かれ、同意する(A)を押下する。  
![使用許諾契約書画面](images/S1_TeraTermLicense.png)  
1. 次へ(N)を押下する。  
![使用許諾契約書次へ画面](images/S1_TeraTermLicenseNext.png)    
1. 「インストール先の指定」画面が開かれ、次へ(N)を押下する。  
![インストール先指定画面](images/S1_TeraTermInstallLocate.png)  
1. 「コンポーネントの選択」画面が開かれ、次へ(N)を押下する。  
![コンポーネントの選択画面](images/S1_TeraTermComponent.png)  
1. 「言語の選択」画面が開かれ、日本語(J)を押下する。  
![言語の選択画面](images/S1_TeraTermLangugae.png)  
1. 「スタートメニューフォルダーの指定」画面が開かれ、次へ(N)を押下する。  
![スタートメニューフォルダーの指定画面](images/S1_TeraTermStartMenu.png)  
1. 「追加タスクの選択」画面が開かれ、次へ(N)を押下する。  
![追加タスクの選択画面](images/S1_TeraTermAddTask.png)  
1. 「インストールの準備完了」画面が開かれ、インストール(I)を押下する。  
![インストール準備完了](images/S1_TeraTermSetupOK.png)  
    >確認 : TeraTerm セットアップウィザードの完了が表示されればインストール成功。  
    ![インストール完了画面](images/S1_TeraTermInstallOK.png)  

#### 1.1.4 Windows OpenSSH のインストール

Windows OpenSSH は、開発 PC から Raspberry Pi Zero W に SSH 接続したり、ファイルを転送したりするために使用する。

Windows OpenSSH はインストール済みのため、本章ではインストール作業を行わない。

#### 1.1.5 WinSCP のインストール

WinSCP が未インストールの場合は、次の手順でインストールする。

1. 下記のリンクより、 WinSCP の公式ダウンロードページにアクセスする。

[WinSCP 公式](https://winscp.net/download/WinSCP-6.5.5-Setup.exe/download)

2. **WinSCP-6.5.5-Setup.exe** をダウンロードする。

![WinSCPダウンロード画面](images/z1_WinScpDownload.png) 

3. ダウンロードした **WinSCP-6.5.5-Setup.exe** をダブルクリックする。

![WinSCPダウンロード選択画面](images/z1_WinScpDownLoadSelect.png) 

4. 「使用許諾契約書の同意」画面が開かれ、許諾(A)を押下する。

![使用許諾契約書画面](images/z1_WinScpLicense.png) 

5. 「セットアップ形式」画面が開かれ、次へ(N)を押下する。

![セットアップ形式画面](images/z1_WinScpSetupStlye.png) 

> 確認 : インターフェーススタイルはコマンダーを選択すること。

6. 「インストール準備完了」画面が開かれ、インストール(I)を押下する。

![インストール準備完了画面](images/z1_WinScpSetupOk.png) 

> 確認 : WinSCP セットアップウィザードの完了が表示されればインストール成功。

![インストール完了画面](images/z1_WinScpInstallOk.png) 

> 確認 : WinSCP で Raspberry Pi Zero W に接続する際は、SSH 接続に使用するホスト名、IP アドレス、ユーザー名、パスワードを使用すること。

#### 1.1.6 Visual Studio Code のインストール

Visual Studio Code（以下、VS Code）は、プログラムの作成や編集を行うために使用する。

1. 下記のリンクより、公式サイトにアクセスする。

[Visual Studio Code ダウンロードページ](https://code.visualstudio.com/download)

2. Windows 用の **VSCodeUserSetup-x64-1.148.0.exe** を選択し、ダウンロードする。

![インストーラをダウンロード](images/z1_VsCodeDownload.png) 

3. ダウンロードしたインストーラー **VSCodeUserSetup-x64-1.148.0.exe** を実行する。

![インストーラを実行](images/z1_VsCodeDownLoadSelect.png) 

4. 使用許諾契約書を確認し、同意する。

![使用許諾契約書を確認](images/z1_VsCodeLicense.png) 

5. インストール先を確認し、「次へ」をクリックする。

![インストール先を選択](images/z1_VsCodeInstallLocate.png) 

6. スタートメニューフォルダーの指定を確認し、「次へ」をクリックする。

![スタートメニューフォルダーを選択](images/z1_VsCodeStartMenu.png) 

7. 追加タスクの選択画面を確認し、「次へ」をクリックする。

![追加タスクを選択](images/z1_VsCodeAddTask.png) 

8. GitHub Copilot CLI を確認し、「次へ」をクリックする。
![GitHubCopilot確認](images/z1_VsCodeGitHubCopilot.png)

9. 「インストール」をクリックする。

![インストール画面](images/z1_VsCodeSetupOK.png) 

10. インストール完了後、「完了」をクリックする。

![インストール完了画面](images/z1_VsCodeInstallOK.png) 



#### 1.1.7 Raspberry Pi Zero W の電源操作

Raspberry Pi Zero W の電源を入れる方法と、安全に電源を切る方法を説明する。

**電源の入れ方**

1. OS を書き込んだ microSD カードを Raspberry Pi Zero W に挿入する。

2. 必要な周辺機器を接続する。

3. 配線が正しく接続されていることを確認する。

4. USB ケーブルを接続する。

5. Raspberry Pi Zero W の起動が完了するまで待つ。

> 確認 : OS の起動が完了し、SSH 接続できれば起動成功。

> 注意 : 電源を接続する前に、ジャンパワイヤなどの配線が正しく接続されていることを確認する。

**安全な電源の切り方**

Raspberry Pi Zero W の電源を切る際は、OS を正常に終了してから電源を取り外す。

1. Raspberry Pi Zero W に SSH 接続する。

2. 次のコマンドを実行する。

```bash
sudo shutdown -h now
```

3. OS の終了処理が完了するまで待つ。

4. 終了したことを確認してから、USB ケーブルを取り外す。

> 確認 : SSH 接続が切断され、OS の終了処理が完了していれば電源を取り外すことができる。

> 注意 : OS の終了処理中に電源を取り外すと、microSD カード内のデータが破損するおそれがある。必ず終了処理が完了してから電源を取り外す。

#### 1.1.8 SSH 接続の準備・接続

SSH 接続を使用すると、開発 PC から Raspberry Pi Zero W にコマンドを入力し、プログラムのビルドや実行を行える。

**起動とネットワークの確認**

Raspberry Pi Zero W の電源を入れ、OS の起動が完了していることを確認する。電源操作は「1.1.7 Raspberry Pi Zero W の電源操作」を参照する。

開発 PC のコマンドプロンプトで以下を実行し、Raspberry Pi Zero W に接続できることを確認する。

```bash
ping ホスト名.local
```
> 確認 : 開発 PC と Raspberry Pi Zero W が同じネットワークに接続されていることを確認する。

**SSH 接続**

1. 開発 PC で Tera Term を起動する。

2. 「新しい接続」画面で「TCP/IP」を選択する。

3. ホストに Raspberry Pi Zero W のホスト名または IP アドレスを入力する。

4. サービスに「SSH」を選択する。

5. TCP ポートに「22」を入力する。

6. 「OK」を押下する。

![tera_term設定画面](images/z1_TeraTermSetting.png) 

7. SSH 認証画面で、Raspberry Pi Imager で設定したユーザー名とパスワードを入力する。

![tera_termログイン画面](images/z1_TeraTermLogin.png) 

> 確認 : Raspberry Pi Zero W のコマンド入力画面が表示されれば SSH 接続成功。

> 注意 : SSH 接続には、Raspberry Pi Imager の初期設定で SSH を有効にしておく必要がある。


#### 1.1.9 Raspberry Pi 側の開発ツールの準備

Raspberry Pi 上で C 言語のプログラムをビルド・デバッグするため、下記のツールを使用する。

| ツール   | 用途                 |
| -------- | -------------------- |
| GCC      | C 言語のコンパイル   |
| GNU Make | ビルド作業の自動化   |
| GDB      | プログラムのデバッグ |
| libgpiod | GPIO の操作          |

1. Tera Term を起動する。

2. Raspberry Pi Zero W に SSH 接続する。

3. パッケージ情報を更新する。

```bash
sudo apt update
```

4. 必要な開発ツールをインストールする。

```bash
sudo apt install -y build-essential
```

```bash
sudo apt install -y libgpiod-dev
```

> 確認 : インストールが完了し、エラーが表示されなければ成功。

#### 1.1.10 I2C の設定

I2C は、センサーなどの周辺機器と通信するためのインターフェースである。

**I2C の有効化**

1. Tera Term を起動する。

2. Raspberry Pi Zero W に SSH 接続する。

3. 次のコマンドを実行する。

```bash
sudo raspi-config
```

4. 設定画面から「Interface Options」を選択する。

![tera_termログイン画面](images/z1_TeraTermInterfaceOptions.png) 

5. 「I2C」を選択する。

![tera_termログイン画面](images/z1_TeraTermSelectI2C.png) 

6. I2C を有効にする。

![tera_termログイン画面](images/z1_TeraTermI2C_Enable.png) 

7. 設定を終了する。

![tera_term設定画面](images/z1_TeraTermFinSetting.png) 

8. 次のコマンドを実行して、Raspberry Pi Zero W を再起動する。

```bash
sudo reboot
```

**I2C の動作確認**

1. Raspberry Pi Zero W に SSH 接続する。

2. 次のコマンドを実行する。

```bash
ls /dev/i2c*
```

3. I2C デバイスファイルが表示されることを確認する。

![I2C デバイス確認画面](images/z1_TeraTermCheckI2Cdiv.png) 

> 確認 : `/dev/i2c-1` などのデバイスファイルが表示されれば、I2C が有効になっていることを確認できる。

**I2C 接続機器の確認**

I2C 対応機器を接続している場合は、次のコマンドで接続機器のアドレスを確認する。

```bash
sudo i2cdetect -y 1
```

![I2Cアドレス確認](images/z1_TeraTermCheckI2CdivAddr.png) 

> 確認 : 接続した I2C 機器のアドレスが表示されれば、検出できている。

> 注意 : I2C 機器を接続していない場合は、アドレスが表示されない。表示がないことだけを理由に、設定失敗と判断しない。

### 1.2 ドライバのインストール

本手順では、CH340E USB シリアル変換モジュールが開発PC上で認識されているかどうか確認する。

1. CH340E USB シリアル変換モジュールを開発 PC に接続する。

2. Windows のデバイスマネージャーを起動する。

3. 「ポート（COM と LPT）」に接続した機器が表示されるか確認する。

4. 機器が認識されない場合は、CH340E 用ドライバを入手する。

5. ダウンロードしたドライバのインストーラーを実行する。

6. 画面の指示に従ってインストールする。

7. 必要に応じて USB シリアル変換モジュールを接続し直す。

> 確認 : 「ポート（COM と LPT）」に USB-SERIAL CH340 などの機器が表示されれば成功。

![デバイスマネージャーの確認](images/z1_check_USBport.png)

> 注意 : ドライバの名称や表示内容は、ドライバのバージョンによって異なる場合がある。

### 1.3 インストールできたことの確認

インストールしたツールが使用できることを確認する。

#### 1.3.1 開発 PC 側の確認

1. コマンドプロンプトを起動する。

2. 次のコマンドを実行する。

```cmd
ssh -V
```

3. OpenSSH のバージョンが表示されることを確認する。

![ssh -V確認](images/z1_check_ssh-V.png)

4. Tera Term を起動できることを確認する。

5. デバイスマネージャーで CH340E が認識されていることを確認する。

> 確認 : 各ツールが起動でき、CH340E が認識されていれば成功。

![デバイスマネージャーの確認](images/z1_check_USBport.png)

#### 1.3.2 Raspberry Pi 側の確認

1. Tera Term を起動する。

2. Raspberry Pi Zero W に SSH 接続する。

3. GCC のバージョンを確認する。

```bash
gcc --version
```

4. GNU Make のバージョンを確認する。

```bash
make --version
```

5. GDB のバージョンを確認する。

```bash
gdb --version
```

6. libgpiod のバージョンを確認する。

```bash
pkg-config --modversion libgpiod
```

> 確認 : 各ツールのバージョンが表示されれば成功。

![各ツールのバージョン確認](images/z1_checkToolVer.png)

## 2. シリアルターミナルの使い方

本章では、CH340E USB シリアル変換モジュールを使用して、開発 PC と Raspberry Pi Zero W をシリアル通信で接続し、TeraTerm から操作する方法を説明する。

### 2.1 使用するツールと接続方法

本手順では、TeraTerm と CH340E USBシリアル変換モジュールを使用して、Raspberry Pi Zero W と開発 PC を接続する。

#### 2.1.1 使用するツール

| ツール                            | 用途                                     |
| --------------------------------- | ---------------------------------------- |
| TeraTerm                          | シリアル通信によるコマンド入力・出力確認 |
| CH340E USB シリアル変換モジュール | PC と Raspberry Pi 間のシリアル通信         |
| USB ケーブル                       | CH340E と開発 PC の接続                     |
| ジャンパーワイヤー                | CH340E と Raspberry Pi の接続               |

#### 2.1.2 Raspberry Pi と CH340E の接続

1. Raspberry Pi Zero W の電源が OFF になっていることを確認する。

2. CH340E USB シリアル変換モジュールと Raspberry Pi Zero W の GPIO ピンをジャンパーワイヤーで接続する。

| CH340E側 | Raspberry Pi Zero W側 | 物理ピン番号 | 接続状態 |
| -------- | --------------------- | ------------ | -------- |
| RXD      | GPIO14（TXD）         | 8            | 接続   |
| GND      | GND                   | 6            | 接続     |
| TXD      | GPIO15（RXD）         | 10           | 非接続     |

> 注意 : CH340E の信号は 5 V、Raspberry Pi Zero W は 3.3 Vである。CH340E の TXD を Raspberry Pi Zero W につなぐと、Raspberry Pi Zero W が壊れるおそれがあるため接続しない。

![Raspberry Pi Zero WとCH340Eの接続図](images/z1_SerialConnection.png)

3. CH340E USB シリアル変換モジュールを USB ケーブルで開発 PC に接続する。

4. Raspberry Pi Zero W の電源を ON にする。

> 確認 : CH340E が開発 PC に接続され、Raspberry Pi Zero W の電源が ON になっていれば成功。

#### 2.1.3 TeraTerm の起動と接続

1. TeraTerm を起動する。

2. 「新しい接続」画面で「シリアル」を選択する。

3. 接続先として CH340E に割り当てられた COM ポートを選択する。

4. 「OK」を押下する。

> 確認 : TeraTerm が起動し、選択した COM ポートに接続できれば成功。

### 2.2 通信設定

Raspberry Pi Zero W とシリアル通信を行うため、TeraTerm の通信設定を行う。

1. TeraTerm のメニューから「設定」→「シリアルポート」を選択する。

2. 下記の通信設定を行う。

| 設定項目       | 設定値                             |
| -------------- | ---------------------------------- |
| ポート         | CH340E に割り当てられた COM ポート |
| スピード       | 115200                             |
| データ         | 8 bit                              |
| パリティ       | none                               |
| ストップビット | 1 bit                              |
| フロー制御     | none                               |

![TeraTermシリアルポート設定画面](images/z1_TeraTermSerialSetting.png)

3. 設定内容を確認して「OK」を押下する。

> 確認 : 各通信設定が表の値と一致していれば成功。

4. TeraTerm のメニューから「設定」→「端末」を選択する。

5. 改行コードを「AUTO」に設定する。

![TeraTerm端末設定画面](images/z1_TeraTermDevSetting.png)

### 2.3 動作確認

シリアル通信によって Raspberry Pi Zero W の起動メッセージが開発 PC に表示されることを確認する。

シリアル通信による起動メッセージを確認するため、先に SSH 接続を行い、Raspberry Pi Zero W を再起動できる状態にする。

1. TeraTerm を起動する。

2. まずはRaspberry Pi Zero W と SSH 接続する。

3. 「ファイル」->「新しい接続」画面で「シリアル」を選択する。

4. 接続先として CH340E に割り当てられた COM ポートを選択する。

5. 「OK」を押下する。

6. SSH 接続側の画面で次のコマンドを実行して再起動する。

```bash
sudo reboot
```

![TeraTerm新しい接続画面](images/z1_TeraTermNewConnection.png)

> 確認 : TeraTerm の画面に Raspberry Pi Zero W の起動メッセージが表示されれば成功。

> 注意 : 本手順では CH340E の TXD を Raspberry Pi Zero W に接続しないため、TeraTerm からコマンドを入力することはできない。起動メッセージの表示確認のみを行う。

## 3. プロジェクト作成
本手順書でいう**プロジェクト**とは、プログラムの開発に使うファイルを1つの作業フォルダにまとめたものである。

### 3.1 新規プロジェクトの作成

開発 PC に作業フォルダを作成し、その中に `Makefile` と`ソースファイル(.c)`を用意する。<br>WinSCP で作業を Raspberry Pi Zero W に転送し、 WinSCP の両方のファイルが届いたことを確認する。
<br>

#### 【新規プロジェクトの作成手順】<br>
　今回の手順では、例として作業フォルダ名を `sample` 、ソースファイル名を `sample.c` とする。<br>

 > **手順前の準備** : Raspberry Pi Zero W に SSH 接続していない場合は、第 1 章の手順で開発 PC から接続する。<br>　　　　　　　※Raspberry Pi Zero W のターミナルは、転送したファイルの確認が終わるまで開いたままにする。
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
　
   >　確認 :  VS Code のエクスプローラーに `sample` フォルダが表示されれば成功。<br><br>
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

      >　確認 :  `Makefile` の内容が次のようになっていれば成功。<br>
      ![](../pi_zero_w/images/z2_check_vscode_makefile.png)<br>

<br>

4. VS Code のエクスプローラーで、再度[新しいファイル]をクリックする。<br>
![](../pi_zero_w/images/z2_vscode_cfile_create.png)<br>

5. ファイル名を `sample.c` で作成する。<br>※プログラムは後で記述するため、この時点では空のファイルでよい。<br>
![](../pi_zero_w/images/z2_vscode_c_file_create.png)<br>

   >　確認 :  作業フォルダの直下に `Makefile` と `sample.c` が並んで表示されていれば成功。<br><br>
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

   >　確認 :  ログイン画面の左側の一覧から、保存した `Raspberry Pi Zero W` が表示されていれば成功。<br><br>
   ![](../pi_zero_w/images//z2_check_winscp_session.png)<br>

10. ログイン画面の左側の一覧から、保存した `Raspberry Pi Zero W` を選択する。
<br>![](../pi_zero_w/images/z2_winscp_login_raspizero.png)<br>

11. [ログイン]をクリックする。<br>
※パスワードの入力を求められた場合は、**1.1.1 Raspberry Pi Imager のインストール**で設定したログインユーザーのパスワードを入力する。<br>
![](../pi_zero_w/images/z2_winscp_login_click.png)<br>

      >　確認 :   WinSCP のリモート側(右側)に Raspberry Pi Zero W のファイル一覧が表示されれば接続成功。<br>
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
      >　注意 :  別のフォルダのアイコンに重ねると、そのフォルダが転送先になる。転送先に同名のファイルがある場合は、上書きするファイルを確認する。<br>




4. アップロード画面の「OK」を選択し、転送を開始する。<br>
![](../pi_zero_w/images/z2_winscp_forward_OK.png)<br>

   >　確認 :  転送先のリモートディレクトリのパスがあっているかを確認。<br>
   ![](../pi_zero_w/images/z2_winscp_forward.png)<br>

5. 転送が終わったら、WinSCP のリモート側に sample フォルダが表示されたことを確認する。<br>
![](../pi_zero_w/images/z2_check_winscp_sample_folder.png)<br>
      >　確認 :  Raspberry Pi Zero W 側の `sample` フォルダに `Makefile` と `sample.c` の両方が表示されれば、新規プロジェクトの作成は完了。<br><br>![](../pi_zero_w/images/z2_check_winscp_file.png)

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

## 3. プロジェクト作成
本手順書でいう**プロジェクト**とは、プログラムの開発に使うファイルを1つの作業フォルダにまとめたものである。

### 3.1 新規プロジェクトの作成

本節では、新規プロジェクトの作成手順を記載する。プロジェクトの作成とは、開発 PC に作業フォルダを作成し、その中に `Makefile` を用意するまでのことである。<br>

#### 開発 PC に作業フォルダを作成する<br>
1. 開発 PC のエクスプローラーを開く。<br>

2. 作業フォルダを作成する任意の場所に移動する。<br>
![任意のエクスプローラー](../pi_zero_w/images/z2_exp.png)<br>

3. エクスプローラーのファイル一覧の空いている場所を右クリックし、タブを開く。<br>
![タブ](../pi_zero_w/images/z2_new_folder_tab.png)<br>

4. 新規作成を選択する。<br>
![新規作成](../pi_zero_w/images/z2_new_create.png)<br>

5. フォルダーを選択する。<br>
![フォルダー](../pi_zero_w/images/z2_new_folder_create.png)<br>

6. フォルダの名前を入力してフォルダを作成する。<br>
※今回の手順では、例として `pi_zero_w` とする。<br>
![pi_zero_wフォルダ](../pi_zero_w/images/z2_new_folder_name.png)<br>

#### VS Code で作業フォルダを開く<br>

1. 開発 PC で VS Code を起動する。<br>

2. メニューバーの[ファイル]を選択する。<br>
![メニューバーファイル](../pi_zero_w/images/z2_vscode_file.png)<br>

3. [フォルダーを開く]を選択する。<br>
![フォルダーを開く](../pi_zero_w/images/z2_vscode_folder.png)<br>

4. フォルダー選択画面でフォルダを選択する。<br>
![作業フォルダを選択](../pi_zero_w/images/z2_vscode_folder_open.png)<br>

5. [フォルダーの選択]をクリックする。<br>
![](../pi_zero_w/images/z2_vscode_folder_open_click.png)<br>
　
   >　確認： VS Code のエクスプローラーに選択したフォルダが表示されれば成功。<br><br>
   ![](../pi_zero_w/images/z2_vscode_pi_zero_w.png)
<br>

#### Makefile を作成する

1. VS Code のエクスプローラーで、作業フォルダ名の横にある[新しいファイル]をクリックする。<br>
![](../pi_zero_w/images//z2_vscode_file_create.png)<br>

2. ファイル名を `Makefile` で作成する。<br>※ファイル名は大文字の `M` で始め、拡張子は不要とする。<br>
![](../pi_zero_w/images/z2_vscode_create_makefile.png)<br>

   >　確認： VS Code のエクスプローラーが次のようになっていれば成功。<br>
   ![](../pi_zero_w/images/z2_vscode_check_project.png)<br>

<br>


### 3.2 プロジェクトの構成（フォルダ・ファイルの役割）
本節では、プロジェクトの構成についてを記載する。<br>
本プロジェクトは、必要なファイルを1つの作業フォルダにまとめ、Raspberry Pi Zero W に転送して作業する。<br>

| フォルダ | 備考 |
| --- | --- |
| `作業フォルダ` | プロジェクトで使うファイルを管理する。<br> |
<br>

| ファイル | 備考 |
| --- | --- |
| `Makefile` | ビルドの手順を記述するファイル。<br> |
| `ソースファイル(.c)` | C 言語でプログラムを記述するファイル。 |
| `オブジェクトファイル(.o)` | Raspberry Pi Zero W でソースファイル( .c )をコンパイルすると生成される中間ファイル。 |
| `実行ファイル` | オブジェクトファイルと、必要なライブラリを組み合わせて作るファイル。 |
<br>

## 4. コーディング・ビルド・書込み(RTOSなし)

本章では、IoT 学習 HAT を取り付けた Raspberry Pi Zero W で、次の 4 つの題材を実施する。


### 各題材に共通する作業の流れ
```mermaid
flowchart TD
    subgraph prep["題材を実施する前の準備"]
        connect["Raspberry Pi Zero W に接続する"]
        folder["作業フォルダを用意する"]
        makefile["Makefile を作成する"]
        winscp["WinSCP で接続する"]
        ssh["Tera Term で SSH 接続する"]
        version["libgpiod のバージョンを確認する"]

        connect --> folder --> makefile --> winscp --> ssh --> version
    end

    subgraph work["各題材の作業"]
        goal["① 作るもの"]
        wiring["② 配線"]
        program["③ プログラム"]
        build["④ ビルドと書き込み"]
        check["⑤ 動作確認"]

        goal --> wiring --> program --> build --> check
    end

    version --> goal

    classDef prepStep fill:#F2F7FC,stroke:#7498B8,color:#173650
    classDef workStep fill:#F1F8F5,stroke:#75A28E,color:#1B4337
    class connect,folder,makefile,winscp,ssh,version prepStep
    class goal,wiring,program,build,check workStep
```

### 題材を実施する前の準備

#### Raspberry Pi Zero W に接続する
- Raspberry Pi Zero W の接続方法については、[1. 電源の入れ方](#1-電源の入れ方)を参照する。<br>

#### 作業フォルダを用意する

- 開発 PC のエクスプローラーで、任意の保存先に作業フォルダを作成する。<br>
題材では、例としてフォルダ名を `pi_zero_w`とする。 <br>

   ![開発 PC に作成した作業フォルダ](images/z2_new_folder_name.png)

#### Makefileを作成する
1. [3.1 新規プロジェクトの作成](#31-新規プロジェクトの作成)を参照して Makefile を作成する。

2. `Makefile` に次の内容を記述して保存する。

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

   この `Makefile` は、4 つの題材で共用する。<br>
   Raspberry Pi Zero W の作業フォルダでを実行すると、フォルダ直下の `ソースファイル (.c) ` がビルドの対象となる。ビルドでは、ソースファイルをコンパイルして `オブジェクトファイル (.o) ` を生成し、そのオブジェクトファイルを `libgpiod` とリンクして実行ファイルを作成する。

#### WinSCP で転送する

1. 開発 PC で WinSCP を起動する。<br>

2. ログイン画面で[新しいサイト]を選択する。<br>
![](../pi_zero_w/images/z2_winscp_login.png)<br>

3. セッションの[転送プロトコル]で `SCP` を選択する。<br>
![](../pi_zero_w/images/z2_winscp_session.png)<br>

4. [ホスト名]に、**1.1.1 Raspberry Pi Imager のインストール**で設定した `hostname` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_hostname.png)<br>

5. [ポート番号]に、標準のSSHポートである `22` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_port.png)<br>

6. [ユーザー名]に、**1.1.1 Raspberry Pi Imager のインストール**で設定した `username` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_username.png)<br>

7. [ログイン]をクリックする。<br>
![](../pi_zero_w/images/z2_winscp_login_click.png)

8. パスワードの入力を求められた場合は、**1.1.1 Raspberry Pi Imager のインストール**で設定したログインユーザーのパスワードを入力する。<br>
![WinSCPのログイン時パスワード](../pi_zero_w/images/z2_winscp_login_passward.png)

9. [OK]をクリックする。

      >　確認：  WinSCP のリモート側(右側)に Raspberry Pi Zero W のファイル一覧が表示されれば接続成功。<br>
      ![](../pi_zero_w/images/z2_check_winscp.png)<br>

10. 開発 PC 側の作業フォルダを、Raspberry Pi Zero W 側のフォルダ・ファイル一覧の空いている場所にドラッグ & ドロップする。<br>
※題材のRaspberry Pi Zero W 側のパスは、`/home/pi` とする。( `pi` はユーザーフォルダを示す。)
![](../pi_zero_w/images/z2_winscp_forward_folder.png)<br>


      >確認： 両方のフォルダ・ファイル一覧に、作業フォルダがあることを確認できたら成功。<br>
      ![](../pi_zero_w/images/z2_winscp_folder_forward_check.png)<br>


#### Tera Term で SSH 接続する
- Tera Term で SSH 接続する方法については、[1.1.8 SSH 接続の準備・接続](#118-ssh-接続の準備接続)を参照する。

#### libgpiod のバージョンを確認する
- Tera Term の **SSH 画面**で、IoT 学習 HAT の GPIO 操作に使うライブラリ `libgpiod` のバージョンを次のコマンドで確認する。

   ```bash
   pkg-config --modversion libgpiod
   ```

   > 確認: `2.2.1` など、`2.` で始まるバージョンが表示されれば成功。この章のコードは `libgpiod` 2 系を使用する。<br>
   ![Tera Term の SSH 画面に表示された libgpiod のバージョン](images/z2_teratrem_ver.png)

   > 注意: `1.` で始まる場合やパッケージが見つからない場合は、○○で開発パッケージの設定を確認する。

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

<details>
<summary>no1.c</summary>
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
</details>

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

<details>
<summary>no2.c</summary>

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
</details>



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

> 注意:
> ジャンパワイヤを取り付けたり外したりする前に、必ず Raspberry Pi Zero W をシャットダウンする。シャットダウンが完了したら、Raspberry Pi Zero W の電源ケーブルと、CH340E を開発 PC につなぐ USB ケーブルを外してから作業する。

メス－メスのジャンパワイヤ 2 本を使い、Raspberry Pi Zero W と USB シリアル変換モジュール（CH340E）を下図のとおり接続する。白スイッチ（SW1）は、HAT 上で GPIO24（物理ピン 18）に接続済みである。

![物理ピン 8 の TXD から CH340E の RXD へ、物理ピン 6 の GND から CH340E の GND へ接続する配線図](images/z2_uart_photo.png)

> **注意**  
> 本研修で使用する CH340E の TXD は 5 V の信号を出力する。Raspberry Pi Zero W の GPIO は 3.3 V のため、CH340E の TXD と VCC は未接続にする。

#### ③ プログラム

1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
2. VS Code の［新しいファイル］で、`pi_zero_w` の直下に `no3.c` を作成する。
![alt text](images/z2_vscode_create_no3_c.png)

3. `no3.c` に次のコードを記述し保存する。

<details>
<summary>no3.c</summary>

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
</details>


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

<details>
<summary>no4.c</summary>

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

</details>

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

## 5. コーディング・ビルド・書込み（FreeRTOS）

本手順書で使用する Raspberry Pi Zero W は、Linux が動作するボードである。

そのため、リアルタイム OS である FreeRTOS の導入・設定は行わない。

また、FreeRTOS を使用した複数タスクの実行やタスク間通信についても、本手順書では実施しない。

なお、複数の処理を並行して実行する方法については、Linux の pthread を使用し、第9章「マルチスレッド（pthread）」で説明する。

### 5.1 FreeRTOSの導入・設定

Raspberry Pi Zero W では Linux を使用するため、FreeRTOS の導入・設定は実施しない。

### 5.2 題材5 : 複数タスク

FreeRTOS を使用しないため、複数タスクの作成・実行は実施しない。

複数の処理を並行して実行する方法については、第9章「マルチスレッド（pthread）」で説明する。

### 5.3 題材6 : タスク間通信

FreeRTOS を使用しないため、FreeRTOS によるタスク間通信は実施しない。

pthread を使用したスレッド間のデータ共有と排他制御については、第9章「マルチスレッド（pthread）」で説明する。

## 6. デバッグ

デバッグとは、プログラムに含まれる不具合（バグ）の原因を調査し、修正する作業である。

プログラムの実行中に処理の流れや変数の値を確認することで、想定どおりに動作していない箇所を特定する。

本研修では、デバッガとして GDB を使用する。

##### GDB とは

GDB（GNU Debugger）は、プログラムの実行状態を確認しながらデバッグを行うためのツールである。

ブレークポイントの設定、ステップ実行、変数やメモリの値の確認などを、コマンドで操作できる。

GCC と同様に Linux 環境で利用でき、コマンドラインから操作する。

IDE に搭載されたデバッガを使用できない環境でも利用できるため、本研修では GDB を使用する。

### 6.1 デバッガの接続（配線図・写真）

GDB を使用するために、Raspberry Pi Zero W への SSH 接続と、デバッグ対象プログラムのビルドを行う。

##### SSH 接続

パソコンから SSH を使用して Raspberry Pi Zero W に接続する。

##### GDB のインストール確認

1. 次のコマンドを実行する。

   ```bash
   gdb --version
   ```

2. GDB のバージョン情報が表示されることを確認する。

   > 確認 : GDB のバージョン情報が表示されれば成功。

   ![GDBのバージョン確認](images/z3_GdbVer.png)

3. GDB がインストールされていない場合は、次のコマンドでインストールする。

   ```bash
   sudo apt update
   sudo apt install gdb
   ```

##### デバッグ対象のディレクトリへ移動

デバッグ対象のソースコードが保存されているディレクトリに移動する。

```bash
cd ディレクトリ名
```

##### デバッグ用ビルド

1. コンパイル時にデバッグ情報を付加するため、`-g` オプションを指定してビルドする。

   ```bash
   gcc -g -o 実行ファイル名 ソースファイル名 -lgpiod
   ```

   pthread を使用するプログラムの場合は、`-pthread` を追加する。

   ```bash
   gcc -g -pthread -o 実行ファイル名 ソースファイル名 -lgpiod
   ```

   ※ `-g` は、GDB でソースコードや変数の情報を確認するためのデバッグ情報を実行ファイルに付加するオプションである。

2. ビルド結果を確認する。

   > 確認 : コンパイルエラーが発生せず、実行ファイルが作成されれば成功。

   ![デバッグビルド](images/z3_DebugBuld.png)

### 6.2 デバッグの開始

GDB を起動し、デバッグ対象のプログラムを実行する。

##### GDB の起動

1. 次のコマンドを実行してGDB を起動する。

   ```bash
   gdb ./実行ファイル名
   ```

2. GDB のコマンド入力画面が表示されることを確認する。

   > 確認 : `(gdb)` と表示されれば成功。

   ![デバッグ開始](images/z3_GdbStart.png)

##### プログラムの実行

1. 次のコマンドを実行してプログラムを開始する。

   ```gdb
   run
   ```

2. プログラムが最後まで実行されることを確認する。

   > 確認 : プログラムが正常に終了すれば成功。

   ![デバッグ終了](images/z3_DebugEnd.png)

#### デバッグの終了

次のコマンドを実行して GDB を終了する。

```gdb
quit
```

### 6.3 ブレークポイント・ステップ実行

ブレークポイントを設定してプログラムの実行を一時停止し、ステップ実行によって処理の流れを確認する。

##### ブレークポイントの設定

ブレークポイントは、プログラムの実行を一時停止させる位置を指定する機能である。

1. 次のコマンドを実行し、デバッグ対象のプログラムに含まれる関数を確認する。

   ```gdb
   info functions
   ```

   ![関数情報](images/z3_DebugInfoFunc.png)

2. 次のコマンドを実行し、指定した関数にブレークポイントを設定する。

   ```gdb
   break 関数名
   ```

   例 : `main` 関数にブレークポイントを設定する場合

   ```gdb
   break main
   ```

3. 次のコマンドを実行し、ブレークポイントが設定されたことを確認する。

   ```gdb
   info breakpoints
   ```

   > 確認 : 指定した関数にブレークポイントが設定されていれば成功。

   ![ブレークポイント情報](images/z3_DebugInfoBreakpoints.png)

また、ファイル名と行番号を指定してブレークポイントを設定することもできる。

```gdb
break ファイル名:行番号
```

例 : `main.c`の20行目にブレークポイントを設定する場合

```gdb
break main.c:20
```

##### プログラムの実行・停止

1. ブレークポイントを設定後、次のコマンドを実行してプログラムを開始する。

   ```gdb
   run
   ```

2. プログラムがブレークポイントの位置で停止することを確認する。

   > 確認 : 設定した位置で実行が停止すれば成功。

   ![ブレークポイントでの停止](images/z3_DebugRunToBreakpoints.png)

##### ステップ実行

プログラムがブレークポイントで停止した状態から、ソースコードを確認し、ステップ実行によって処理の流れを確認する。

###### ソースコードの確認

`list` コマンドを使用すると、デバッグ対象のソースコードを表示できる。

```gdb
list
```

行番号を指定して表示することもできる。

```gdb
list 行番号
```

例 : 20行目を表示する場合

```gdb
list 20
```

###### ステップ実行

次のコマンドを使用して、プログラムを1行ずつ実行する。

| コマンド          | 内容                                                       |
| ----------------- | ---------------------------------------------------------- |
| `next`（`n`）     | 次の行へ進む。関数呼び出しがあっても関数の中には入らない。 |
| `step`（`s`）     | 次の行へ進む。関数呼び出しがある場合は関数の中に入る。     |
| `continue`（`c`） | 次のブレークポイントまで実行を再開する。                   |

##### ブレークポイントの削除

設定されているブレークポイントは、次のコマンドで確認できる。

```gdb
info breakpoints
```

ブレークポイントを削除する場合は、次のコマンドを実行する。

```gdb
delete ブレークポイント番号
```

例 : 1番のブレークポイントを削除する場合

```gdb
delete 1
```

> 確認 : 指定したブレークポイントが削除されていれば成功。

![ブレークポイントの削除](images/z3_DelBreakpoints.png)

### 6.4 変数・メモリ・レジスタの確認

プログラムの実行を一時停止した状態で、変数やメモリ、CPU のレジスタに格納されている値を確認する。

##### 変数の確認

`print` コマンドを使用すると、指定した変数の値を確認できる。

```gdb
print 変数名
```

![変数情報](images/z3_DebugInfoLocals.png)

`info locals` コマンドを使用すると、現在の関数内で使用されているローカル変数を確認できる。

```gdb
info locals
```

`display` コマンドを使用すると、プログラムが停止するたびに指定した変数の値を自動的に表示できる。

```gdb
display 変数名
```

##### メモリの確認

`x` コマンドを使用すると、指定したメモリアドレスに格納されているデータを確認できる。

```gdb
x/4xb アドレス
```

例 : 変数のアドレスから4バイト分のデータを確認する場合

```gdb
x/4xb &変数名
```

![メモリ情報](images/z3_DebugInfoMem.png)

指定したメモリアドレスから4バイト分のデータを16進数で表示する。

変数のアドレスを指定する場合は、変数名の前に `&` を付ける。

| 指定      | 内容                 |
| --------- | -------------------- |
| `4`       | 表示するデータの個数 |
| `x`       | 16進数で表示         |
| `b`       | 1バイト単位で表示    |
| `&変数名` | 変数のメモリアドレス |

※ 変数名だけを指定すると、変数の値が表示される。変数自体が格納されているメモリを確認する場合は、`&` を付けてアドレスを指定する。

##### レジスタの確認

レジスタとは、CPU 内部にある高速な記憶領域であり、演算やデータの受け渡しなどに使用される。

`info registers` コマンドを使用すると、CPU のレジスタに格納されている値を確認できる。

```gdb
info registers
```

> 確認 : レジスタ名と格納されている値が表示されれば成功。

![レジスタ情報](images/z3_DebugInfoReg.png)

※ 表示されるレジスタの種類はCPUのアーキテクチャによって異なる。

## 7. トラブルシューティング

| 症状 | 原因 | 対処 |
|---|---|---|
| Raspberry Pi Zero W の電源を入れられない | 電源用 USB ケーブルが接続されていないため。 | micro-B USB ケーブルと電源を確認する。Raspberry Pi Zero W の電源端子に接続する。(GPIOピンからは給電できない。) |
| SSH 接続できない | Wi-Fi の SSID やパスワードが正しく設定されていないため。 | Raspberry Pi Imager でWi-Fi の SSID・パスワードを再設定する。PCとRaspberry Pi Zero Wの両方で研修で指定されたネットワークを使用する。 |
| ping コマンドでは応答があるが、SSH 接続できない | Raspberry Pi Zero W がネットワークに接続されていても、接続の準備が完了していないため。 | Raspberry Pi Zero Wの起動完了を待ち、再度 SSH 接続する。 |
| SSH 接続先が想定と異なる Raspberry Pi Zero W になる | 複数の Raspberry Pi Zero W に同じホスト名を設定しているため。 | Raspberry Pi Zero W ごとに異なるホスト名を設定する。接続先の IP アドレスやホスト名を確認してから SSH 接続する。 |
| GPIO 制御プログラムをコンパイルすると `fatal error: gpiod.h: No such file or directory` が表示される | libgpiod の開発用ヘッダーファイルがインストールされていないため。 | Raspberry Pi Zero W のターミナルで次のコマンドを実行する。<br>`sudo apt install -y libgpiod-dev`<br>インストール後、再度コンパイルする。 |
| GDB の `info locals` や `info registers` で変数・レジスタを確認できない | プログラムが終了している、または確認対象の処理位置に停止していないため。 | ブレークポイントを設定し、プログラムの実行中に停止させてから確認する。 |
| GPIO 制御プログラムを実行しても LED が点灯しない | 直前に実行した GPIO 操作コマンドが GPIO を使用したままになっている可能性があるため。 | GPIO を操作しているコマンドやプログラムを終了する。改善しない場合は Raspberry Pi Zero W を再起動する。プログラムでは GPIO の使用終了処理を行う。 |
| シリアル接続の Tera Term 画面に何も表示されない | Raspberry Pi Zero W のシリアルポートやシリアルログインが無効になっているため | SSH 接続で Raspberry Pi Zero W に接続し、`sudo raspi-config` を実行する。`Interface Options` → `Serial Port` を選択し、シリアルログインとシリアルポートの設定を有効にする。設定後、Raspberry Pi Zero W を再起動する。 |
| シリアル接続で `login:` は表示されるが、ユーザー名を入力できない | CH340E の TXD を Raspberry Pi Zero W の GPIO15 RXD に接続していないため。 | Raspberry Pi Zero W の GPIO15 RXD（物理ピン10）と CH340E の TXD は接続しない。CH340E の TXD は 5V 信号であり、Raspberry Pi Zero W の GPIO は 3.3V 信号のため、接続すると Raspberry Pi Zero W が破損するおそれがある。シリアル接続では Raspberry Pi Zero W から PC への出力のみを使用する。 |
| Tera Term で新しい接続を作成すると、シリアルを選択できない | 別のアプリケーションが使用しているため。 | Tera Term の接続をすべて閉じてから再度接続する。 |
| HAT 用のサンプルプログラム lhat3_20230326\lhat3\buzzer.py を実行すると、エラーが発生して途中で止まる。 | 休符相当の周波数指定（Q = 0.001 など）に問題があり、ChangeFrequency でエラーになる。 | lhat5_20240520\lhat5\buzzer5.py を使う（または休符箇所を pin23.stop() に変更する）。 |
| ブザー／PWM プログラムの終了時に TypeError: unsupported operand type(s) for &: 'NoneType' and 'int' が出る。 | GPIO.cleanup() の後に PWM オブジェクトが破棄され、解放済みリソースへアクセスしている。 | GPIO.cleanup() を呼ぶ前に del pin23 を実行する。 |

## 8. 参考資料

- [製品紹介 : Raspberry Pi Zero W](https://www.raspberrypi.com/products/raspberry-pi-zero-w/)
- [Started Guide](https://www.raspberrypi.com/documentation/computers/getting-started.html)
- [CH340E使用　USBシリアル変換モジュール](https://akizukidenshi.com/goodsaffix/AE-CH340E-TYPEC.pdf?utm_source=chatgpt.com)
- [BOOT UART設定](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html?utm_source=chatgpt.com)
- [GDB Documentation](https://www.sourceware.org/gdb/documentation/)
- [pthreads(7) - Linux Programmer's Manual](https://linuxjm.sourceforge.io/html/LDP_man-pages/man7/pthreads.7.html)
- [Raspberry PiのセットアップからPython環境のインストールまで](https://qiita.com/nsuhara/items/05a2b41d94ced1f54316)
- [おまいらのthreading.Eventの使い方は間違っている](https://qiita.com/tag1216/items/2dcb112f8018eb19a999)
- [threading --- スレッドベースの並列処理](https://docs.python.org/ja/3/library/threading.html)
- [queue --- 同期キュークラス](https://docs.python.org/ja/3/library/queue.html)

## 9. マルチスレッド(pthread)

本章では、pthread を使用したマルチスレッド処理について説明する。

pthreadの基本的な仕組みと関数の使い方を確認し、複数のスレッドで処理を実行するプログラムを作成する。

あわせて、スレッド間のデータ共有と排他制御について学習する。

### 9.1 pthread とは

pthread（POSIX Threads）とは、Linux などの OS でマルチスレッド処理を実現するためのライブラリである。

#### 9.1.1 プロセスとスレッドの違い

プロセスとは、実行中のプログラムと、その実行に必要なメモリなどの資源を管理する単位である。

スレッドとは、プロセス内で処理を実行する単位である。

1つのプロセス内に複数のスレッドを作成すると、複数の処理を並行して進められる。

同じプロセス内のスレッドはメモリなどの資源を共有するため、スレッド間でデータを共有できる。

ただし、複数のスレッドが同じデータに同時にアクセスすると、意図しない結果になる場合がある。共有データを扱う際は、排他制御が必要になる。

#### 9.1.2 pthread と FreeRTOS のタスクの違い

pthreadとFreeRTOSのタスクは、どちらも複数の処理を実行するために使用するが、動作環境や管理方法が異なる。

| 項目 | pthread | FreeRTOSのタスク |
| ---- | ---- | ---- |
| 動作環境 | Linux などの OS 上で動作する | FreeRTOS 上で動作する |
| 処理単位 | スレッド | タスク |
| 管理方法 | OS によってスレッドが管理される | FreeRTOS のスケジューラによってタスクが管理される |
| 使用例 | Linux 上で複数の処理を実行する | 組み込みシステムで複数の処理を実行する |

Raspberry Pi Zero W では Linux が動作しているため、本手順書では pthread を使用する。

本手順書では FreeRTOS のタスクは作成せず、pthread で複数の処理を実行して、両者の違いを確認する。

### 9.2 pthread を使用するプログラムの作成

pthread を使用すると、1つのプログラム内に複数のスレッドを作成し、それぞれで処理を実行できる。

本節では、pthread の基本的な関数とプログラムのコンパイル方法を説明する。

#### 9.2.1 pthreadの基本的な関数

pthreadでは、主に次の関数を使用する。

| 関数 | 役割 |
| ---- | ---- |
| `pthread_create()` | 新しいスレッドを作成し、処理を開始する |
| `pthread_join()` | 指定したスレッドの終了を待つ |
| `pthread_mutex_lock()` | mutex をロックし、共有データへの同時アクセスを防ぐ |
| `pthread_mutex_unlock()` | mutex のロックを解除する |

#### 9.2.2 pthread と FreeRTOS で使用する関数の違い

FreeRTOS にも pthread と似た目的で使用する関数がある。ただし、機能が完全に一致するわけではない。

| 処理 | pthread | FreeRTOS |
| ---- | ---- | ---- |
| スレッド・タスクの作成 | `pthread_create()` | `xTaskCreate()` |
| スレッドの終了待ち | `pthread_join()` | 直接対応する標準関数はない |
| 排他制御 | `pthread_mutex_lock()`、`pthread_mutex_unlock()` | `xSemaphoreTake()`、`xSemaphoreGive()` |

`pthread_join()`は、指定したスレッドが終了するまで待つ関数である。

一方、FreeRTOS の`vTaskDelete()`はタスクを削除する関数であり、`pthread_join()`と同じ機能ではない。

FreeRTOS では、mutex をセマフォの仕組みを利用して扱う。関数名や使用方法は異なるが、共有データへの同時アクセスを防ぐという目的は共通している。

#### 9.2.3 pthread を使用したプログラムの作成

pthread を使用するには、`pthread.h`をインクルードする。

```c
#include <stdio.h>
#include <pthread.h>
#include <string.h>

/* スレッドで実行する関数 */
void* thread_func(void* arg)
{
    /* 使用しない引数を明示する */
    (void)arg;

    printf("スレッドで処理を実行します。\n");

    return NULL;
}

int main(void)
{
    pthread_t thread;
    int result;

    /* スレッドを作成する */
    result = pthread_create(&thread, NULL, thread_func, NULL);

    /* スレッドの終了を待つ */
    result = pthread_join(thread, NULL);

    printf("メインスレッドの処理を終了します。\n");

    return 0;
}
```

このプログラムでは、`pthread_create()`で新しいスレッドを作成し、`thread_func()`を実行する。

`pthread_create()`の第3引数には、スレッドで実行する関数を指定する。

その後、`pthread_join()`で作成したスレッドの終了を待つ。

スレッドの作成や終了待ちに失敗した場合は、各関数の戻り値を確認してエラー処理を行う。

#### 9.2.4 コンパイル方法

pthread を使用するプログラムは、コンパイル時に`-pthread`オプションを指定する。

```bash
gcc -g -pthread -o 実行ファイル名 ファイル名.c -lgpiod
```

| オプション | 役割 |
| ---- | ---- |
| `-g` | デバッグ情報を生成する |
| `-pthread` | pthread を使用するためのコンパイル・リンク設定を行う |
| `-o 実行ファイル名` | 出力する実行ファイル名を指定する |

コンパイル後、次のコマンドでプログラムを実行する。

```bash
./実行ファイル名
```

### 9.3 題材5 : 複数タスク

#### ① 作るもの
Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。

IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知するとターミナルにテキストを出力する。

#### ② 配線
IoT 学習 HAT に搭載されている赤 LED、白スイッチを使用する。
| 部品       | GPIO(ピン番号)    |
| ---------- | ----------------- |
| 赤LED      | GPIO17 (11番ピン) |
| 白スイッチ | GPIO24 (18番ピン) |

![題材:5の接続図](images/z2_button_photo.png)

#### ③ プログラム

##### プログラムの説明

各スレッドの処理は次の通りである。

| スレッド | 処理内容 |
| ---- | ---- |
| スレッド1 | LED を一定間隔で点灯・消灯する |
| スレッド2 | スイッチの入力状態を監視する |

メインスレッドで2つのスレッドを作成し、各処理を並行して実行する。

<details>
<summary>題材5のテストコード</summary> 

```C
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <gpiod.h>

/* GPIO番号の定義 */
#define LED_GPIO       17U
#define SWITCH_GPIO    24U

/* スレッド間で共有する情報を管理する構造体 */
typedef struct {
    pthread_mutex_t mutex;  /* 共有データへの同時アクセスを防ぐmutex */
    int stop_flag;          /* スレッドの終了を通知するフラグ */
} thread_data_t;

/*
 * 関数名：sleep_ms
 * 概要  ：指定された時間だけ処理を待機させる。
 * 引数  ：milliseconds - 待機時間（ミリ秒）
 * 戻り値：なし
 */
static void sleep_ms(unsigned int milliseconds)
{
    struct timespec ts;

    /* ミリ秒を秒とナノ秒に変換する */
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (long)(milliseconds % 1000) * 1000000L;

    /* 指定した時間だけ処理を待機させる */
    nanosleep(&ts, NULL);
}

/*
 * 関数名：request_gpio
 * 概要  ：指定されたGPIOを入力または出力として要求する。
 * 引数  ：chip      - GPIOチップ
 *         offset    - GPIO番号
 *         direction - 入力または出力の方向
 * 戻り値：GPIO要求情報へのポインタ
 *         失敗した場合はNULL
 */
static struct gpiod_line_request* request_gpio(
    struct gpiod_chip* chip,
    unsigned int offset,
    enum gpiod_line_direction direction)
{
    /* GPIOの設定を管理する変数 */
    struct gpiod_line_settings* settings = NULL;

    /* GPIOの設定をまとめる変数 */
    struct gpiod_line_config* line_config = NULL;

    /* GPIOの要求結果を格納する変数 */
    struct gpiod_line_request* request = NULL;

    /* GPIOの設定を作成する */
    settings = gpiod_line_settings_new();

    /* GPIOの入出力方向を設定する */
    gpiod_line_settings_set_direction(settings, direction);

    /* GPIOを出力として使用する場合 */
    if (direction == GPIOD_LINE_DIRECTION_OUTPUT) {

        /* 初期状態をLOW（消灯）に設定する */
        gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
    } else {

        /* GPIOを入力として使用する場合 */
        /* 内部プルダウン抵抗を有効にする */
        gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
    }

    /* GPIOの設定をまとめるための領域を作成する */
    line_config = gpiod_line_config_new();

    /* 指定したGPIO番号に設定を適用する */
    gpiod_line_config_add_line_settings(line_config, &offset, 1, settings);

    /* GPIOチップに対してGPIOの使用を要求する */
    request = gpiod_chip_request_lines(chip, NULL, line_config);

    // cleanup
    /* 使用が終わった設定情報を解放する */
    gpiod_line_config_free(line_config);
    gpiod_line_settings_free(settings);

    /* GPIOの要求結果を呼び出し元に返す */
    return request;
}

/*
 * 関数名：is_stopping
 * 概要  ：スレッドの終了要求が出ているか確認する。
 * 引数  ：data - スレッド間で共有する情報
 * 戻り値：1 - 終了要求あり
 *         0 - 終了要求なし
 */
static int is_stopping(thread_data_t* data)
{
    int stop;

    /* stop_flagを安全に読み取るためmutexをロックする */
    pthread_mutex_lock(&data->mutex);

    /* 終了フラグの値を取得する */
    stop = data->stop_flag;

    /* 読み取りが終わったためmutexを解除する */
    pthread_mutex_unlock(&data->mutex);

    return stop;
}

/*
 * 関数名：led_thread
 * 概要  ：LEDの点灯・消灯を繰り返すスレッド。
 * 引数  ：arg - スレッド間で共有する情報
 * 戻り値：NULL
 */
static void* led_thread(void* arg)
{
    /* メインスレッドから渡された共有情報を取得する */
    thread_data_t* data = arg;

    /* GPIOチップとLEDの要求情報 */
    struct gpiod_chip* chip = NULL;
    struct gpiod_line_request* request = NULL;

    /* GPIOチップを開く */
    chip = gpiod_chip_open("/dev/gpiochip0");

    /* LED用GPIOを出力として要求する */
    request = request_gpio(chip, LED_GPIO, GPIOD_LINE_DIRECTION_OUTPUT);

    /* 終了要求が出るまでLEDの点灯・消灯を繰り返す */
    while (!is_stopping(data)) {

        /* LEDを点灯する（HIGH） */
        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_ACTIVE);

        /* 1秒間待機する */
        sleep(1);

        /* LEDを消灯する（LOW） */
        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

        /* 1秒間待機する */
        sleep(1);
    }

    /* スレッド終了時にLEDが点灯したままにならないよう消灯する */
    gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

    /* LED用GPIOの使用を終了する */
    gpiod_line_request_release(request);

    /* GPIOチップを閉じる */
    gpiod_chip_close(chip);

    return NULL;
}

/*
 * 関数名：switch_thread
 * 概要  ：スイッチの入力状態を監視するスレッド。
 * 引数  ：arg - スレッド間で共有する情報
 * 戻り値：NULL
 */
static void* switch_thread(void* arg)
{
    /* メインスレッドから渡された共有情報を取得する */
    thread_data_t* data = arg;

    /* GPIOチップとスイッチの要求情報 */
    struct gpiod_chip* chip = NULL;
    struct gpiod_line_request* request = NULL;

    /* スイッチの現在の入力値 */
    enum gpiod_line_value value;

    /* 直前のスイッチ状態（0：未押下、1：押下中） */
    int previous_pressed = 0;

    /* GPIOチップを開く */
    chip = gpiod_chip_open("/dev/gpiochip0");

    /* スイッチ用GPIOを入力として要求する */
    request = request_gpio(chip, SWITCH_GPIO, GPIOD_LINE_DIRECTION_INPUT);

    /* 終了要求が出るまでスイッチの入力を監視する */
    while (!is_stopping(data)) {

        /* スイッチの現在の入力状態を取得する */
        value = gpiod_line_request_get_value(request, SWITCH_GPIO);

        /* スイッチが押されている場合 */
        if (value == GPIOD_LINE_VALUE_ACTIVE) {
        
            /* 前回は押されていなかった場合 */
            if (!previous_pressed) {
                printf("スイッチが押されました。\n");
                fflush(stdout);
            
                /* 押下状態を記録する */
                previous_pressed = 1;
            }
        
        } else {
        
            /* スイッチが離されたため未押下状態に戻す */
            previous_pressed = 0;
        }

        /* 100ミリ秒待機してから次の入力確認を行う */
        sleep_ms(100);
    }

    /* スイッチ用GPIOの使用を終了する */
    gpiod_line_request_release(request);

    /* GPIOチップを閉じる */
    gpiod_chip_close(chip);

    return NULL;
}

/*
 * 関数名：main
 * 概要  ：スレッドを作成し、終了処理を行う。
 */
int main(void)
{
    /* 各スレッドを識別するためのID */
    pthread_t led_id;
    pthread_t switch_id;

    /* スレッド間で共有する情報を初期化する */
    thread_data_t data = {
        .mutex = PTHREAD_MUTEX_INITIALIZER,
        .stop_flag = 0
    };

    int ret;

    /* LED制御用スレッドを作成する */
    ret = pthread_create(&led_id, NULL, led_thread, &data);
    if (ret != 0) {
        fprintf(stderr, "led_thread の作成に失敗しました: %s\n", strerror(ret));
        pthread_mutex_destroy(&data.mutex);
        return 1;
    }

    /* スイッチ入力用スレッドを作成する */
    ret = pthread_create(&switch_id, NULL, switch_thread, &data);
    if (ret != 0) {
        fprintf(stderr, "switch_thread の作成に失敗しました: %s\n", strerror(ret));
        pthread_mutex_lock(&data.mutex);
        data.stop_flag = 1;
        pthread_mutex_unlock(&data.mutex);
        pthread_join(led_id, NULL);
        pthread_mutex_destroy(&data.mutex);
        return 1;
    }

    /* 2つのスレッドによる並行処理を30秒間実行する */
    printf("30秒間、並行処理を実行します。\n");
    sleep(30);

    /*
     * 30秒経過したため、各スレッドに終了を通知する。
     * stop_flagは複数スレッドから参照されるため、
     * mutexを使用して安全に変更する。
     */

    /* 終了フラグを変更するためmutexをロックする */
    pthread_mutex_lock(&data.mutex);

    /* 各スレッドに終了を通知する */
    data.stop_flag = 1;

    /* 終了フラグの変更が終わったためmutexを解除する */
    pthread_mutex_unlock(&data.mutex);

    /*
     * pthread_join()で各スレッドの終了を待つ。
     * スレッドが終了する前に共有データを破棄しないようにする。
     */

    /* LED制御用スレッドの終了を待つ */
    pthread_join(led_id, NULL);

    /* スイッチ入力用スレッドの終了を待つ */
    pthread_join(switch_id, NULL);

    /* 共有データの保護に使用したmutexを破棄する */
    pthread_mutex_destroy(&data.mutex);

    printf("プログラムを終了します。\n");

    return 0;
}
```
</details>

<details>
<summary>題材5のシーケンス図</summary>

```mermaid
sequenceDiagram
    autonumber
    participant Main as メインスレッド
    participant LED as LED制御スレッド
    participant SW as スイッチ入力スレッド
    participant GPIO as GPIO(libgpiod)

    Main->>Main: mutex・stop_flag初期化

    Main->>LED: pthread_create()
    activate LED
    LED->>GPIO: gpiod_chip_open()
    LED->>GPIO: request_gpio(GPIO17, OUTPUT)
    GPIO-->>LED: request

    Main->>SW: pthread_create()
    activate SW
    SW->>GPIO: gpiod_chip_open()
    SW->>GPIO: request_gpio(GPIO24, INPUT)
    GPIO-->>SW: request

    Main->>Main: 30秒間 sleep()

    par LED制御
        loop 終了要求まで繰り返す
            LED->>GPIO: GPIO17をHIGH
            LED->>LED: sleep(1秒)
            LED->>GPIO: GPIO17をLOW
            LED->>LED: sleep(1秒)
            LED->>Main: is_stopping()で終了確認
        end
    and スイッチ監視
        loop 終了要求まで繰り返す
            SW->>GPIO: GPIO24の入力値を取得
            GPIO-->>SW: 入力値
            alt スイッチが押された
                SW->>SW: 前回の状態を確認
                alt 前回は未押下
                    SW->>Main: 押下メッセージを表示
                    Note over SW: previous_pressed = 1
                end
            else スイッチが離された
                SW->>SW: previous_pressed = 0
            end
            SW->>SW: usleep(100ms)
        end
    end

    Main->>Main: mutexをロック
    Main->>Main: stop_flag = 1
    Main->>Main: mutexをアンロック

    Main->>LED: pthread_join()
    LED->>GPIO: GPIO17をLOW
    LED->>GPIO: gpiod_line_request_release()
    LED->>GPIO: gpiod_chip_close()
    LED-->>Main: スレッド終了
    deactivate LED

    Main->>SW: pthread_join()
    SW->>GPIO: gpiod_line_request_release()
    SW->>GPIO: gpiod_chip_close()
    SW-->>Main: スレッド終了
    deactivate SW

    Main->>Main: pthread_mutex_destroy()
    Main->>Main: プログラム終了
```

</details>

##### 処理の流れ

プログラム全体の処理の流れを以下に示す。

1. メインスレッドで LED 制御用のスレッドを作成する。
2. メインスレッドでスイッチ入力用のスレッドを作成する。
3. LED 制御用のスレッドで LED の点灯・消灯を繰り返す。
4. スイッチ入力用のスレッドでスイッチの状態を繰り返し確認する。
5. メインスレッドから終了を通知し、`pthread_join()`で各スレッドの終了を待つ。

##### プログラムの作成

`pthread_create()`を使用して、LED 制御用とスイッチ入力用のスレッドを作成する。

それぞれのスレッドでは、専用の関数を実行する。

また、`pthread_join()`を使用して、作成したスレッドの終了を待つ。

#### ④ ビルドと書込み

pthread を使用するため、コンパイル時に`-pthread`オプションを指定する。

```bash
gcc -g -pthread -o no5 no5.c -lgpiod
```

コンパイル後、次のコマンドでプログラムを実行する。

```bash
./no5
```

#### ⑤ 動作確認

以下の動作を確認する。

- LED が一定間隔で点灯・消灯すること。
- LED の点灯・消灯中もスイッチの入力を受け付けること。
- プログラムを終了した際に、各スレッドが終了すること。

### 9.4 題材6 : タスク間通信

#### ① 作るもの

Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。

IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知すると LED の点滅間隔を変更する。

#### ② 配線

IoT 学習 HAT に搭載されている赤 LED、白スイッチを使用する。

| 部品       | GPIO(ピン番号)    |
| ---------- | ----------------- |
| 赤 LED      | GPIO17 (11番ピン) |
| 白スイッチ | GPIO24 (18番ピン) |

![題材:6の接続図](images/z2_button_photo.png)

#### ③ プログラム

##### プログラムの説明

各スレッドの処理は下記の通りである。

| スレッド | 処理内容 |
| ---- | ---- |
| スレッド1 | LED を点灯・消灯する |
| スレッド2 | スイッチの入力を監視し、LED の点滅間隔を変更する |

スイッチ入力用スレッドが変更した点滅間隔を LED 制御用スレッドが参照し、スレッド間でデータを共有する。

<details>
<summary>題材6のテストコード</summary>

```C
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <gpiod.h>

/* GPIO設定 */
#define LED_GPIO       17
#define SWITCH_GPIO    24

/* LEDの点滅間隔 */
#define SLOW_INTERVAL  1.0
#define FAST_INTERVAL  0.2

/* スレッド間で共有する情報 */
typedef struct {
    pthread_mutex_t mutex;  /* 共有変数への同時アクセスを防ぐ */
    int stop_flag;          /* スレッドの終了要求：0=継続、1=終了 */
    double blink_interval;  /* LEDの点滅間隔（秒） */
} thread_data_t;


/* 関数プロトタイプ宣言 */
static int is_stopping(thread_data_t* data);

/*
 * 関数名：sleep_ms
 * 概要  ：指定された時間だけ処理を待機させる。
 * 引数  ：milliseconds - 待機時間（ミリ秒）
 * 戻り値：なし
 */
static void sleep_ms(unsigned int milliseconds)
{
    struct timespec ts;

    /* ミリ秒を秒とナノ秒に変換する */
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (long)(milliseconds % 1000) * 1000000L;

    /* 指定した時間だけ処理を待機させる */
    nanosleep(&ts, NULL);
}

/*
 * 関数名：request_gpio
 * 概要  ：指定されたGPIOを入力または出力として要求する。
 * 引数  ：chip      - GPIOチップ
 *         offset    - GPIO番号
 *         direction - 入力または出力の方向
 * 戻り値：GPIO要求情報へのポインタ
 *         失敗した場合はNULL
 */
static struct gpiod_line_request* request_gpio(
    struct gpiod_chip* chip,
    unsigned int offset,
    enum gpiod_line_direction direction)
{
    struct gpiod_line_settings* settings = NULL;
    struct gpiod_line_config* line_config = NULL;
    struct gpiod_line_request* request = NULL;

    /* GPIOの設定を作成する */
    settings = gpiod_line_settings_new();

    /* GPIOの入出力方向を設定する */
    gpiod_line_settings_set_direction(settings, direction);

    if (direction == GPIOD_LINE_DIRECTION_OUTPUT) {
        /* 出力の場合は初期状態をLOWにする */
        gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
    } else {
        /* 入力の場合はプルダウンを設定する */
        gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
    }

    /* GPIOの設定をまとめるための設定オブジェクトを作成する */
    line_config = gpiod_line_config_new();

    /* 指定したGPIO番号に設定を適用する */
    gpiod_line_config_add_line_settings(line_config, &offset, 1, settings);

    /* GPIOの使用を要求する */
    request = gpiod_chip_request_lines(chip, NULL, line_config);

    // cleanup
    /* 設定オブジェクトを解放する */
    gpiod_line_config_free(line_config);
    gpiod_line_settings_free(settings);

    return request;
}

/*
 * 関数名：led_thread
 * 概要  ：LEDを指定された間隔で点滅させる。
 *         終了要求を受け取ると、LEDを消灯して終了する。
 * 引数  ：arg - スレッド間で共有する情報へのポインタ
 * 戻り値：なし
 */
static void* led_thread(void* arg)
{
    thread_data_t* data = arg;
    struct gpiod_chip* chip = NULL;
    struct gpiod_line_request* request = NULL;
    double interval;
    int stop;

    /* GPIOチップを開く */
    chip = gpiod_chip_open("/dev/gpiochip0");

    /* LED用GPIOを出力として要求する */
    request = request_gpio(chip, LED_GPIO, GPIOD_LINE_DIRECTION_OUTPUT);

    while (1) {
        /* 共有変数を取得するため、ミューテックスをロックする */
        pthread_mutex_lock(&data->mutex);

        stop = data->stop_flag;
        interval = data->blink_interval;

        /* 共有変数の取得が終わったため、ロックを解除する */
        pthread_mutex_unlock(&data->mutex);

        /* 終了要求があれば、点滅処理を終了する */
        if (stop) {
            break;
        }

        /* LEDを点灯する */
        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_ACTIVE);

        /* 点灯状態を指定時間維持する */
        sleep_ms((unsigned int)(interval * 1000));

        /* LEDを消灯する */
        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

        /* 消灯状態を指定時間維持する */
        sleep_ms((unsigned int)(interval * 1000));
    }

    /* スレッド終了時にLEDを消灯する */
    gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

    /* GPIOの要求を解除する */
    gpiod_line_request_release(request);

    /* GPIOチップを閉じる */
    gpiod_chip_close(chip);

    return NULL;
}

/*
 * 関数名：switch_thread
 * 概要  ：スイッチの入力状態を監視する。
 *         スイッチが押されると、LEDの点滅間隔を切り替える。
 * 引数  ：arg - スレッド間で共有する情報へのポインタ
 * 戻り値：なし
 */
static void* switch_thread(void* arg)
{
    thread_data_t* data = arg;
    struct gpiod_chip* chip = NULL;
    struct gpiod_line_request* request = NULL;
    enum gpiod_line_value value;
    double interval;
    int previous_pressed = 0;

    /* GPIOチップを開く */
    chip = gpiod_chip_open("/dev/gpiochip0");

    /* スイッチ用GPIOを入力として要求する */
    request = request_gpio(chip, SWITCH_GPIO, GPIOD_LINE_DIRECTION_INPUT);

    while (1) {
        /* 終了要求があれば、入力監視を終了する */
        if (is_stopping(data)) {
            break;
        }

        /* スイッチの現在の入力値を取得する */
        value = gpiod_line_request_get_value(request, SWITCH_GPIO);

        /*
         * Active High：
         * GPIOがHIGHになったときにスイッチ押下と判断する。
         */
        if (value == GPIOD_LINE_VALUE_ACTIVE) {
            /* 前回押されていなかった場合のみ、押下処理を行う */
            if (!previous_pressed) {
                /* チャタリング対策として少し待機する */
                sleep_ms(30);

                /* 待機後にスイッチの状態を再確認する */
                value = gpiod_line_request_get_value(request, SWITCH_GPIO);

                /* 待機後もHIGHであれば、押下を確定する */
                if (value == GPIOD_LINE_VALUE_ACTIVE) {
                    /* 共有変数を変更するため、ミューテックスをロックする */
                    pthread_mutex_lock(&data->mutex);

                    /* 点滅間隔を遅い状態と速い状態で切り替える */
                    if (data->blink_interval == SLOW_INTERVAL) {
                        data->blink_interval = FAST_INTERVAL;
                    } else {
                        data->blink_interval = SLOW_INTERVAL;
                    }

                    /* 切り替え後の点滅間隔を取得する */
                    interval = data->blink_interval;

                    /* 共有変数の変更が終わったため、ロックを解除する */
                    pthread_mutex_unlock(&data->mutex);

                    /* 切り替え後の点滅間隔を表示する */
                    printf("LED点滅間隔：%.1f秒\n", interval);

                    /* 押下済みとして記録し、連続検出を防ぐ */
                    previous_pressed = 1;
                }
            }
        } else {
            /* スイッチが離されたら、次の押下を検出できるようにする */
            previous_pressed = 0;
        }

        /* 次の入力確認まで少し待機する */
        sleep_ms(50);
    }

    /* GPIOの要求を解除する */
    gpiod_line_request_release(request);

    /* GPIOチップを閉じる */
    gpiod_chip_close(chip);

    return NULL;
}

/*
 * 関数名：is_stopping
 * 概要  ：スレッドの終了要求状態を確認する。
 *         共有変数を安全に読み取るため、ミューテックスを使用する。
 * 引数  ：data - スレッド間で共有する情報へのポインタ
 * 戻り値：終了要求がある場合は1、ない場合は0
 */
static int is_stopping(thread_data_t* data)
{
    int stop;

    /* 共有変数を読み取るため、ミューテックスをロックする */
    pthread_mutex_lock(&data->mutex);

    stop = data->stop_flag;

    /* 読み取りが終わったため、ロックを解除する */
    pthread_mutex_unlock(&data->mutex);

    return stop;
}

/*
 * 関数名：main
 * 概要  ：スレッドを作成し、終了処理を行う。
 */
int main(void)
{
    pthread_t led_id;
    pthread_t switch_id;

    /* スレッド間で共有する情報を初期化する */
    thread_data_t data = {
        .mutex = PTHREAD_MUTEX_INITIALIZER,
        .stop_flag = 0,
        .blink_interval = SLOW_INTERVAL
    };

    int ret;

    /* LED制御用スレッドを作成する */
    ret = pthread_create(&led_id, NULL, led_thread, &data);
    if (ret != 0) {
        fprintf(stderr, "led_thread の作成に失敗しました: %s\n", strerror(ret));
        pthread_mutex_destroy(&data.mutex);
        return 1;
    }

    /* スイッチ入力用スレッドを作成する */
    ret = pthread_create(&switch_id, NULL, switch_thread, &data);
    if (ret != 0) {
        fprintf(stderr, "switch_thread の作成に失敗しました: %s\n", strerror(ret));
        pthread_mutex_lock(&data.mutex);
        data.stop_flag = 1;
        pthread_mutex_unlock(&data.mutex);
        pthread_join(led_id, NULL);
        pthread_mutex_destroy(&data.mutex);
        return 1;
    }

    /* 並行処理の実行開始を表示する */
    printf("30秒間、並行処理を実行します。\n");

    /* 30秒間、メインスレッドを待機させる */
    sleep(30);

    /* 各スレッドに終了を通知する */
    pthread_mutex_lock(&data.mutex);
    data.stop_flag = 1;
    pthread_mutex_unlock(&data.mutex);

    /* 各スレッドの終了を待つ */
    pthread_join(led_id, NULL);
    pthread_join(switch_id, NULL);

    /* ミューテックスを破棄する */
    pthread_mutex_destroy(&data.mutex);

    /* プログラムの終了を表示する */
    printf("プログラムを終了します。\n");

    return 0;
}
```
</details>

<details>
<summary>題材6のシーケンス図</summary>

```mermaid
sequenceDiagram
    autonumber
    participant Main as メインスレッド
    participant LED as LED制御スレッド
    participant SW as スイッチ入力スレッド
    participant Mutex as mutex
    participant GPIO as GPIO(libgpiod)

    Main->>Main: mutex・stop_flag初期化
    Note over Main: blink_interval = 1.0秒

    Main->>LED: pthread_create()
    activate LED
    LED->>GPIO: gpiod_chip_open()
    LED->>GPIO: request_gpio(GPIO17, OUTPUT)
    GPIO-->>LED: request

    Main->>SW: pthread_create()
    activate SW
    SW->>GPIO: gpiod_chip_open()
    SW->>GPIO: request_gpio(GPIO24, INPUT)
    GPIO-->>SW: request

    Main->>Main: 30秒間 sleep()

    par LED制御
        loop 終了要求まで繰り返す
            LED->>Mutex: pthread_mutex_lock()
            LED->>LED: stop_flag・blink_interval取得
            LED->>Mutex: pthread_mutex_unlock()

            alt stop_flag == 1
                LED->>LED: ループ終了
            else stop_flag == 0
                LED->>GPIO: GPIO17をHIGH
                LED->>LED: interval秒待機
                LED->>GPIO: GPIO17をLOW
                LED->>LED: interval秒待機
            end
        end
    and スイッチ監視
        loop 終了要求まで繰り返す
            SW->>Mutex: is_stopping()で終了状態を確認
            SW->>Mutex: pthread_mutex_lock()
            SW->>Mutex: stop_flag取得・unlock

            alt 終了要求あり
                SW->>SW: ループ終了
            else 終了要求なし
                SW->>GPIO: GPIO24の入力値を取得
                GPIO-->>SW: 入力値

                alt スイッチが押された
                    SW->>SW: previous_pressedを確認
                    alt 前回は未押下
                        SW->>SW: 30ms待機（チャタリング対策）
                        SW->>GPIO: GPIO24の入力値を再取得
                        GPIO-->>SW: 入力値

                        alt 再確認でも押下中
                            SW->>Mutex: pthread_mutex_lock()
                            SW->>SW: blink_intervalを切り替え
                            Note over SW: 1.0秒 ⇔ 0.2秒
                            SW->>Mutex: pthread_mutex_unlock()
                            SW->>SW: 点滅間隔を表示
                            SW->>SW: previous_pressed = 1
                        end
                    end
                else スイッチが離された
                    SW->>SW: previous_pressed = 0
                end

                SW->>SW: 50ms待機
            end
        end
    end

    Main->>Mutex: pthread_mutex_lock()
    Main->>Main: stop_flag = 1
    Main->>Mutex: pthread_mutex_unlock()

    Main->>LED: pthread_join()
    LED->>GPIO: GPIO17をLOW
    LED->>GPIO: gpiod_line_request_release()
    LED->>GPIO: gpiod_chip_close()
    LED-->>Main: スレッド終了
    deactivate LED

    Main->>SW: pthread_join()
    SW->>GPIO: gpiod_line_request_release()
    SW->>GPIO: gpiod_chip_close()
    SW-->>Main: スレッド終了
    deactivate SW

    Main->>Mutex: pthread_mutex_destroy()
    Main->>Main: プログラム終了
```

</details>

##### スレッド間のデータ共有

同じプロセス内のスレッドはメモリを共有するため、複数のスレッドから同じ変数にアクセスできる。

本プログラムでは、LED の点滅間隔を共有変数として管理する。

| 共有変数 | 役割 |
| ---- | ---- |
| LED の点滅間隔 | LED 制御用スレッドが点滅間隔を参照し、スイッチ入力用スレッドが値を変更する |

複数のスレッドから同じ変数にアクセスすると、読み書きが競合する可能性がある。

そのため、共有変数にアクセスする際には排他制御を行う。

##### 排他制御

排他制御とは、複数のスレッドが共有データに同時にアクセスしないようにする仕組みである。

pthread では、mutex を使用して排他制御を行う。

| 関数 | 役割 |
| ---- | ---- |
| `pthread_mutex_lock()` | mutex をロックし、共有データへのアクセスを開始する |
| `pthread_mutex_unlock()` | mutex のロックを解除する |

共有変数を読み書きする際は、下記の順番で処理する。

1. `pthread_mutex_lock()`で mutex をロックする。
2. 共有変数の値を読み取る、または変更する。
3. `pthread_mutex_unlock()`で mutex のロックを解除する。

これにより、共有変数への同時アクセスを防ぐことができる。

##### 処理の流れ

プログラム全体の処理の流れを以下に示す。

1. メインスレッドで共有変数と mutex を初期化する。
2. LED 制御用のスレッドを作成する。
3. スイッチ入力用のスレッドを作成する。
4. LED 制御用のスレッドで共有変数から点滅間隔を取得する。
5. スイッチ入力用のスレッドでスイッチの状態を確認する。
6. スイッチが操作された場合、mutex で排他制御を行い、共有変数の点滅間隔を変更する。
7. メインスレッドから終了を通知し、`pthread_join()`で各スレッドの終了を待つ。

##### プログラムの作成

LED 制御用のスレッドとスイッチ入力用のスレッドを作成する。

共有変数へのアクセスには mutex を使用する。

LED 制御用スレッドでは、点滅間隔を取得した後に mutex のロックを解除し、LED の点灯・消灯や待機処理を行う。

#### ④ ビルドと書込み

pthread を使用するため、コンパイル時に`-pthread`オプションを指定する。

```bash
gcc -g -pthread -o no6 no6.c -lgpiod
```

コンパイル後、次のコマンドでプログラムを実行する。

```bash
./no6
```

#### ⑤ 動作確認

以下の動作を確認する。

- LED が点滅すること。
- 白スイッチを操作すると LED の点滅速度が切り替わること。
- スイッチの操作を繰り返しても正常に動作すること。

<!--
### 9.5 GDBを使用したマルチスレッドのデバッグ

#### デバッグの説明

第6章で学習したGDBの操作を、pthread を使用したプログラムにも適用する。

マルチスレッドのプログラムでは、複数のスレッドがそれぞれ処理を実行するため、GDBを使用して各スレッドの状態や実行位置を確認する。

#### GDBの操作

マルチスレッドのデバッグでは、主に次のコマンドを使用する。

| コマンド | 役割 |
| ---- | ---- |
| `info threads` | スレッドの一覧を表示する |
| `thread 2` | スレッドIDが2のスレッドに切り替える |
| `thread apply all bt` | すべてのスレッドのバックトレースを表示する |
| `break 関数名` | 指定した関数にブレークポイントを設定する |
| `continue` | 次のブレークポイントまで実行する |

#### 動作確認

以下の操作を行い、マルチスレッドのデバッグ方法を確認する。

1. デバッグ情報付きでプログラムをコンパイルする。
2. GDBを起動する。
3. `break`コマンドでスレッド内の関数にブレークポイントを設定する。
4. `run`コマンドでプログラムを実行する。
5. `info threads`コマンドでスレッドの一覧を確認する。
6. `thread`コマンドで確認したいスレッドに切り替える。
7. `thread apply all bt`コマンドですべてのスレッドの実行位置を確認する。
8. `continue`コマンドで次のブレークポイントまで実行する。
-->

## 10. Python編

この章では、Python を使用してこれまでの課題で与えられたことを再度実装することで、C言語と Python の違いを確認する。
Raspberry Pi OS にはあらかじめ Python がインストールされており、コンパイル(ビルド)を行わずに実行できるため、ハードウェア制御の動作検証を素早く実施できる。

### 10.1 準備

ここでは、本課題を達成するのに必要な Python の環境確認と外部ライブラリの導入を行う。

### 10.1.1 Python と外部ライブラリの確認・インストール

前提条件として次のコマンドを実行し、想定しているバージョン`Python 3.13.x`が出力されていることを確認する。

```bash
python --version
```

![pythonバージョン確認](images/python_version.png)
> 確認: 上記実行結果のようにPython <バージョン> と表示されていれば、問題なし。

#### 外部ライブラリのインストール

**・gpiozero** : Raspberry Pi 上のGPIO(I/Oポート)を制御する為に必要なライブラリ<br>
**・serial** : Python でシリアル通信を行うのに必要なライブラリ<br>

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
WinSCPで Raspberry Pi に転送する。
![winscp転送](images/sample_tensou.png)

- buzzer5.py (ブザーのテスト)
- lcdtest5.py (LCDのテスト ※同一ディレクトリにdisplay.pyが入ってないと動かないので確認すること)
- ledtest5.py (LEDのテスト)
- sw1test5.py (SW1※白スイッチのテスト)

転送が完了したら、Raspberry Pi上で次のコマンドを実行する

``` bash
python buzzer5.py
```

![ブザーテスト](images/buzzertest.png)

> 確認: LED とブザーが点灯することを確認する。

他のスクリプトもそれぞれ実行する

``` bash
python lcdtest5.py
```

> 確認: LCD のバックライトが点灯すること、LCDに"Welcome IoTLHAT"と表示されることを確認する。

``` bash
python ledtest5.py
```

> 確認: 赤LED,黄LED,緑LED3が点灯することを確認する。

``` bash
python sw1test5.py
```

> 確認: SW1(白スイッチ)が押されるたびにCLI上に"Trigger SW Detected!"と表示されることを確認する。

### 10.1.3 Pythonプログラムのデバッグ

Python のプログラムをデバッグするためには手段が大きく二つに分かれている。

- Python のデバッグ機能である pbd を使う
- print() のログ出力を使ったデバッグ。

ここでは、pbd 機能を使って Python のデバッグを実施することを説明する。

1. 以下のコマンドを実行して pdb を起動する。

```bash
python -m pdb sw1test5.py
```

2. pdb のコマンド入力画面が表示されることを確認する。
>確認 : ```(Pdb)```と表示されれば成功。

![pdb起動](images/pdb_launch.png)

#### プログラムの実行

1. 次のコマンドを実行してプログラムを開始する。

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

pdb のデバッグでは、デバッグ対象の Python ソースコードに breakpoint() を追加し、ブレークポイントを設定する。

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

上記のプログラムと同様に brakepoint() を設定し、下記コマンドを実行する。

![デバッグ](images/pdb_brakepoint.png)

pdbで使用するコマンドは次の通りとなっている。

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

ここでは、第4,9章でC言語を使用して書かれたプログラムを Python で実装し、実行する。
題材は次に示す。

- **題材1 :** LED 点滅
- **題材2 :** ボタン入力
- **題材3 :** UART 出力
- **題材4 :** タイマ割込み
- **題材5 :** 複数タスク
- **題材6 :** タスク間通信

C言語で作成したプログラム同様、開発PC上でプログラムを作成し、SCP(WinSCP)を使用してRaspberry Pi 上へ転送。 Raspberry Pi OS 上でプログラムを実行する流れとなっている。

### 10.2.1 題材1 : LED 点滅

- **①作るもの :** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 0.5 秒ずつ点灯と消灯を繰り返す。
- **②配線 :** [4.1 題材 1 : LED 点滅](#41-題材-1-led-点滅)を参考にすること。
- **③プログラム :**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no1.py``` を作成する。

![デバッグ](images/no1_python.png)

3. ```no1.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- ```from gpiozero import LED``` LE を扱う為の機能を```gpiozero```から読み込む。
- ```LED(17)``` 赤LED の BCM 番号を指定。
- ```<var>.on()``` LED のオン
- ```<var>.off()``` LED のオフ
- ```.close()``` 使い終わった GPIOリソース を解放する。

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

WinSCP上でソースコードを Raspberry Pi 上の任意のディレクトリに転送し、Raspberry Pi 上のディレクトリで実行。

```bash
python no1.py
```

- **⑤動作確認:**

![題材1_動作結果](images/no1_result.png)

   > 確認:IoT 学習 HAT の赤 LED が約 0.5 秒ずつ点灯と消灯を繰り返すことを確認したら成功。

   動作を停止する場合は、Tera Term の SSH 画面で `Ctrl+C` を入力する。

   > 確認: 赤 LED が消灯し、Tera Term の SSH 画面がコマンド入力待ちに戻れば成功。

### 10.2.2 題材 2 : ボタン入力

- **①作るもの:** IoT 学習 HAT の白スイッチを押している間だけ赤 LED が点灯し、スイッチを離すと消灯する。
- **②配線 :** [4.2 題材 2 : ボタン入力](#42-題材-2-ボタン入力)を参考にすること。
- **③プログラム :**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no2.py``` を作成する。
3. ```no2.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- ```from gpiozero import LED, Button``` LED とボタンを扱う為の機能を```gpiozero```から読み込む。
- ```LED = 17``` 赤LED の BCM 番号を指定。
- ```SW1 = 24``` 白スイッチのBCM 番号を指定。
- ```<var>.on()``` LED のオン
- ```<var>.off()``` LED のオフ
- ```.close()``` 使い終わった GPIO リソースを解放する。

もしくは、次のコードを記述して保存する。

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

- **④実行:** [題材1](#1021-題材1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて下記コマンドを実行する

```bash
python no2.py
```

- **⑤動作確認:**

1. HAT の白スイッチ（SW1）を押したままにする。

   > 確認: 押している間は赤 LED が点灯し、SSH 画面に `LED点灯` と 1 回表示されれば成功。

   ![題材2_動作結果](images/no2_result.png)

2. 白スイッチを離す。

   > 確認: 赤 LED が消灯すれば成功。

3. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。

### 10.2.3 題材3 : UART 出力

- **①作るもの:** IoT 学習 HAT の白スイッチを 1 回押すごとに、Raspberry Pi Zero W が押した回数を UART で送信する。開発 PC のシリアル受信画面には `Count:1`、`Count:2` の順に表示される。
- **②配線:** [4.3 題材 3 : UART 出力](#43-題材-3-uart-出力)を参考にすること。
- **③プログラム:**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no3.py``` を作成する。
3. ```no3.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- **`import serial`**：シリアル通信（UART）を行うための機能を読み込む。**`serial.Serial('/dev/ttyS0', 115200, ...)`** でシリアルポートを開き、**`.write(...)`** でデータを送信する。
- **`from gpiozero import Button`**：スイッチ入力を扱うための **`Button`** クラスを読み込む。
- **```SW1 = 24```** 白スイッチのBCM番号を指定。
- **`Button(24, pull_up=False)`** : で SW1（BCM 24）を指定し、**`is_pressed`** で押下状態を判定する。
- **```.close()```** 使い終わったGPIOリソースを解放する。

もしくは、次のコードを記述して保存する。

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

- **④実行:** [題材1](#1021-題材1--led-点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi 上にて下記コマンドを実行する

    ```bash
    python no3.py
    ```

- **⑤動作確認:**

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

   ![題材3_動作結果](images/no3_result.png)

5. **SSH 画面**で `Ctrl+C` を押してプログラムを終了する。

   > 確認: SSH 画面に `終了` と表示され、コマンド入力待ちに戻れば成功。

### 10.2.4 題材 4 : タイマ割込み

- **①作るもの:** Raspberry Pi Zero W が Linux の周期タイマ（`timerfd`）から 0.5 秒ごとに通知を受け取り、IoT 学習 HAT の赤 LED の点灯と消灯を切り替える。
- **②配線:** [4.4 題材 4 : タイマ割込み](#44-題材-4-タイマ割込み)を参考にすること。
- **③プログラム:**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no4.py``` を作成する。
3. ```no4.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- **`from gpiozero import LED`**：LED を制御するための `LED` クラスを読み込む。<br>`led.value` に `True` / `False` を代入して点灯・消灯を切り替えることもできる。
- **`os.timerfd_create()` / `os.timerfd_settime()`**：一定周期のタイマを作成する<br>開始までの待ち時間（`initial`）と繰り返し周期（`interval`）を設定する。
- **`os.read()` / `struct.unpack()`**：タイマの通知を `os.read()` で受け取る<br>バイト列を `struct.unpack("Q", buf)[0]` で数値に変換して周期経過を判定する。
- **終了処理（`close()`）**：`Ctrl+C`（`KeyboardInterrupt`）で停止したときに、GPIOリソース（`led.close()`）を解放して終了する（C言語の終了・解放処理と対応）。<br>別スレッドで動かす場合は `pthread` ではなく `threading` の利用を検討する。

もしくは、次のコードを記述して保存する。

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

- **④実行:** [題材1](#1021-題材1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて下記コマンドを実行する

```bash
python no4.py
```

- **⑤動作確認:**

![題材4_動作結果](images/no4_result.png)

1. HAT の赤 LED を数秒間観察する。

   > 確認: 約 0.5 秒の点灯と約 0.5 秒の消灯を繰り返し、点灯してから次に点灯するまでが約 1 秒であれば成功。

2. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。

### 10.2.5 題材 5 : 複数タスク

- **①作るもの:** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。<br>IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知するとターミナルにテキストを出力する。
- **②配線:** [9.3 題材5 : 複数タスク](#93-題材5複数タスク)を参考にすること。
- **③プログラム:**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no5.py``` を作成する。
3. ```no5.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

    - **`from gpiozero import LED, Button`**：赤LED（BCM 17）と白スイッチ（BCM 24、`pull_up=False`）を操作するためのクラスを読み込む。
    - **`threading.Thread`**：スイッチ監視とLED点滅を別々のスレッドで動かす（C言語の `pthread` に対応）。`.start()` で開始し、終了時は `.join()` でスレッドの終了を待つ。
    - **`threading.Event`**：スレッドに停止を伝えるフラグ（`set()` / `is_set()` / `wait()`）として利用する。複数スレッドで共有データを更新する場合は `threading.Lock` などの排他制御も検討する。
    - **押下瞬間の判定と後片付け**：前回の状態（`last_state`）を保持して押した瞬間を検出し、停止後は `close()` でLED・ボタンのGPIOリソースを解放する。

もしくは、次のコードを記述して保存する。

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

<details>
<summary>題材5のシーケンス図(Python版)</summary>

```mermaid

sequenceDiagram
    autonumber
    participant Main as メインスレッド
    participant LED as LED制御スレッド(led_check)
    participant SW as スイッチ監視スレッド(sw_check)
    participant GPIO as GPIO(gpiozero)

    Main->>GPIO: LED(17) / Button(24, pull_up=False) 生成
    Main->>Main: stop_event = threading.Event() 生成
    Main->>Main: Thread(target=sw_check) / Thread(target=led_check) 生成

    Main->>SW: thread1.start()
    activate SW
    Main->>LED: thread2.start()
    activate LED

    Main->>Main: while True ループで待機(time.sleep(1))

    par LED制御
        loop not stop_event.is_set()
            LED->>LED: led_state を反転
            LED->>GPIO: led.value = led_state
            LED->>Main: 「LED点灯」または「LED消灯」を表示
            LED->>Main: stop_event.wait(timeout=0.5)
        end
    and スイッチ監視
        loop not stop_event.is_set()
            SW->>GPIO: button.is_pressed を取得
            GPIO-->>SW: 現在状態(current_state)
            alt current_state and not last_state
                SW->>Main: 「ボタン押下検知」を表示
            end
            SW->>SW: last_state = current_state
            SW->>SW: time.sleep(0.1)
        end
    end

    Note over Main: Ctrl+C (KeyboardInterrupt) を検知
    Main->>Main: 「動作を終了します。」を表示
    Main->>Main: stop_event.set()

    Main->>SW: thread1.join()
    SW-->>Main: スレッド終了
    deactivate SW

    Main->>LED: thread2.join()
    LED-->>Main: スレッド終了
    deactivate LED

    Main->>GPIO: led.close() / button.close()
    Main->>Main: sys.exit()
```

</details>

- **④実行:** [題材1](#1021-題材1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて次のコマンドを実行する

```bash
python no5.py
```

- **⑤動作確認:**

![題材5_動作結果](images/no5_result.png)

> 確認 : <br> ・LEDが一定間隔で点灯・消灯すること。<br> ・LEDの点灯・消灯中もスイッチの入力を受け付けること。<br>・プログラムを終了した際に、各スレッドが終了すること。

### 10.2.6 題材6 : タスク間通信

- **①作るもの:** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。<br>IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知するとLEDの点滅間隔を変更する。
- **②配線:** [9.4 題材6 : 複数タスク](#94-題材6タスク間通信)を参考にすること。
- **③プログラム:**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no6.py``` を作成する。
3. ```no6.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

    - **`queue.Queue`**：スイッチ監視スレッドからLED制御スレッドへ、新しい点滅間隔を安全に渡すためのキュー（`put()` / `get(timeout=...)`）を利用する（第9章のスレッド間連携・排他制御の考え方と対応）。
    - **`time.monotonic()`**：前回状態を切り替えた時刻を記録し、経過時間が現在の点滅間隔に達したタイミングで点灯・消灯を切り替える。
    - **点滅間隔の切り替えと終了処理**：点滅間隔のリストと剰余（`%`）を使って順番に切り替え、`Ctrl+C` 時は `stop_event.set()` と `join()` でスレッドを停止したあと、`finally` で `led.close()` と `button.close()` を実行する。

もしくは、次のコードを記述して保存する。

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

<details>
    <summary>題材6のシーケンス図(Python版)</summary>

```mermaid
sequenceDiagram
    autonumber
    participant Main as メインスレッド
    participant LED as LED制御スレッド(led_check)
    participant SW as スイッチ監視スレッド(sw_check)
    participant Queue as キュー(cmd_queue)
    participant GPIO as GPIO(gpiozero)

    Main->>GPIO: LED(17) / Button(24, pull_up=False) 生成
    Main->>Main: stop_event = threading.Event() 生成
    Main->>Queue: cmd_queue = queue.Queue() 生成
    Main->>Main: Thread(target=sw_check) / Thread(target=led_check) 生成

    Main->>SW: thread1.start()
    activate SW
    Main->>LED: thread2.start()
    activate LED

    Main->>Main: while True ループで待機(time.sleep(1))

    par LED制御
        loop not stop_event.is_set()
            LED->>Queue: cmd_queue.get(timeout=0.05)
            alt 新しい間隔を取得
                Queue-->>LED: new_interval
                LED->>LED: current_interval = new_interval
            else キューが空(queue.Empty)
                Queue-->>LED: タイムアウト(継続)
            end

            alt 経過時間 >= current_interval
                LED->>LED: led_state を反転
                LED->>GPIO: led.value = led_state
                LED->>LED: last_toggle = time.monotonic()
            end
        end
    and スイッチ監視
        loop not stop_event.is_set()
            SW->>GPIO: button.is_pressed を取得
            GPIO-->>SW: 現在状態(current_state)

            alt current_state and not last_state
                SW->>Main: 点灯間隔メッセージを表示
                SW->>Queue: cmd_queue.put(interval[raw])
                SW->>SW: raw = (raw + 1) % len(interval)
            end

            SW->>SW: last_state = current_state
            SW->>SW: time.sleep(0.1)
        end
    end

    Note over Main: Ctrl+C (KeyboardInterrupt) を検知
    Main->>Main: 「動作を終了します。」を表示
    Main->>Main: stop_event.set()

    Main->>SW: thread1.join()
    SW-->>Main: スレッド終了
    deactivate SW

    Main->>LED: thread2.join()
    LED-->>Main: スレッド終了
    deactivate LED

    Main->>GPIO: led.close() / button.close()
    Main->>Main: sys.exit()
```

</details>

- **④実行:** [題材1](#1021-題材1--led-点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて下記コマンドを実行する

```bash
python no6.py
```

- **⑤動作確認:**

![題材6_動作結果](images/no6_result.png)

> 確認:
> - LEDが点滅すること。
> - 白スイッチを操作するとLEDの点滅速度が切り替わること。
> - スイッチの操作を繰り返しても正常に動作すること。

### 10.3. C言語との違い

本章で実装した題材を通して確認できる、C言語 と Python の主な違いは次のとおりである。

| **C言語** | **Python** | **Pythonの特徴** |
| --- | --- | --- |
| GCC や GDB などの開発ツールを導入し、ソースコードをコンパイルしてから実行する必要がある | Python は Raspberry Pi OS にインタプリタと標準デバッガ（`pdb`）が最初から含まれており、コンパイルを行わずにスクリプトをそのまま実行できる（ GPIO やシリアル通信を行う場合のみ、必要なライブラリを追加する）| **ビルド不要で実行・デバッグを開始できる** |
| GDB では変数に加えてメモリアドレスや CPUレジスタ の値まで確認できる | `pdb`ではメモリやレジスタを直接参照することはできず、主に処理の流れや変数の値を確認するために使用する。 | **デバッガで確認できる範囲が異なる** |
| 初期化やリソース解放・排他制御などの前処理・後処理を明示的に記述する必要があり、コード量が増えやすい。 | `gpiozero` や標準ライブラリ（`threading`、`queue` など）を利用することで、GPIO の初期化・解放やスレッド間の排他制御を簡潔に記述でき、C言語に比べてコードの行数を抑えて実装できる。 | **少ないコード量で実装できる** |

---
