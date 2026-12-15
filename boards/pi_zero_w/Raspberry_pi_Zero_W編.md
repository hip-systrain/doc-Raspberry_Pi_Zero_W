# 【Raspberry Pi Zero W】開発手順書

| 項目            | 内容                        |
| --------------- | --------------------------- |
| 対象ボード      | Raspberry Pi Zero W         |
| 開発言語        | C / Python                  |
| IDE・ツール     | TeraTerm 5.7.1              |
|                 | Raspberry Pi Imager v2.0.12 |
|                 | OpenSSH_10                  |
|                 | GCC 14.2.0                  |
|                 | GNU Make 4.4.1              |
|                 | GDB 16.2                    |
|                 | WinSCP-6.5.5                |
|                 | Visual Studio Code v1.148.0 |
| SDK・ライブラリ | libgpiod 2.2.1              |
| 開発 PCのOS     | Windows 11 26H2             |
| 最終検証日      | 2026/12/14                   |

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
| 0.16 | (2026/12/7) | 谷口 亮太郎 | 第0章/第1記載修正 |
| 0.17 | (2026/12/8) | 熊谷 琉希 | 第3章/第4章記載修正 |
| 0.18 | (2026/12/8) | 長島 翔 | 第10章記載修正 |
| 0.19 | (2026/12/9) | 谷口 亮太郎 | 第1章/第2章/第6章記載修正 |
| 0.20 | (2026/12/9) | 熊谷 琉希 | 第8章記載修正 |
| 0.21 | (2026/12/9) | 熊谷 琉希 | 第3,4章記載修正 |
| 0.22 | (2026/12/9) | 谷口 亮太郎 | 項番号の記載統一 |
| 0.23 | (2026/12/10) | 熊谷 琉希 | 第3,4章記載修正 |
| 0.24 | (2026/12/10) | 谷口 亮太郎 | IDE・ツールの記載修正 |
| 0.25 | (2026/12/10) | 谷口 亮太郎 | 6章/9章の記載修正 |
| 0.26 | (2026/12/10) | 熊谷 琉希 | 第7章の記載修正 |
| 0.27 | (2026/12/11) | 谷口 亮太郎 | 第0章の記載修正 |
| 0.28 | (2026/12/14) | 谷口 亮太郎 | 第1章の記載修正 |
| 0.29 | (2026/12/14) | 熊谷 琉希 | 第2章の記載修正 |
| 0.30 | (2026/12/14) | 谷口 亮太郎 | 第0章の記載修正 |
| 0.31 | (2026/12/15) | 谷口 亮太郎 | 文言などの記載統一 |
| 0.32 | (2026/12/15) | 谷口 亮太郎 | 第1章の記載修正 |
---

## 0. 概要

この手順書では、Raspberry Pi Zero W を用いた組み込み開発の手順について記載する。

### 0.1 この手順書でできること

この手順書は、Raspberry Pi Zero W を用いた開発を行う研修生向けに作成したものであり、次の内容を習得することを目的としている。

- Raspberry Pi Zero W の接続方法とプロジェクトの作成
- Raspberry Pi Zero W を用いたプログラムの作成・動作確認

手順どおりに進められない場合や、エラーが発生した場合は、トラブルシューティングを参照すること。

### 0.2 必要な機材

| 品名                             | 数量     | 備考                                          |
| -------------------------------- | -------- | --------------------------------------------- |
| Raspberry Pi Zero W <br> <img src="images/z1_RaspberryPiZeroW.jpg" alt="Raspberry Pi Zero W画像" width="150">              | 1台      | 開発対象のボード。                              |
| IoT 学習 HAT キット <br> <img src="images/z1_IoT_HAT.jpg" alt="Raspberry Pi Zero W画像" width="150">                | 1個      | LED、スイッチ、ブザー、LCD の制御に使用する。                 |
| microSD カード（16 GB 以上）<br> <img src="images/z1_microSD.webp" alt="Raspberry Pi Zero W画像" width="150">        | 1枚      | OS とプログラムの保存に使用する。                    |
| USB ケーブル（micro-B） <br> <img src="images/micro-B.jpg" alt="Raspberry Pi Zero W画像" width="150">    | 1式      | Raspberry Pi Zero W への給電に使用する。             |
| CH340E USB シリアル変換モジュール <br> <img src="images/z1_CH340E.jpg" alt="Raspberry Pi Zero W画像" width="150">| 1個 | 開発 PC とRaspberry Pi Zero W 間のシリアル通信に使用する。 |
| ジャンパワイヤ（メス-メス）<br> <img src="images/z1_JumperWire.jpg" alt="Raspberry Pi Zero W画像" width="150">      | 2本      | Raspberry Pi Zero W と CH340E の接続に使用する。       |
| USB ケーブル（Type-C）<br> <img src="images/z1_TypeC.jpg" alt="Raspberry Pi Zero W画像" width="150">            | 1本      | CH340E と PC の接続に使用する。                        |

> 確認 : IoT 学習 HAT キットは Raspberry Pi Zero W にかぶせて使用する。<br>次のようにつながっていれば成功。<br>
   ![z1_IoT-HAT+Pi](images/z1_IoT-HAT+Pi.jpg)

### 0.3 前提知識・事前準備

この手順書を進めるにあたり、次の知識と準備が必要となる。<br>また各種用語の説明についても記載する。

#### 0.3.1 前提知識

| 項目              | 説明                                                                 |
| ----------------- | -------------------------------------------------------------------- |
| Windows の基本操作 | アプリケーションの起動、ファイル操作、デバイスマネージャーの確認など。 |
| コマンド操作      | Raspberry Pi OS のターミナル(コマンドを入力して操作する画面)上でディレクトリの移動やファイル操作、プログラムのビルド・実行といった基本操作。                        |
| C 言語の基礎       | 変数、条件分岐、繰り返し、関数などの基本的な文法。                     |
| Python の基礎      | 変数、条件分岐、繰り返し、関数などの基本的な文法。                     |

#### 0.3.2 事前準備

- 開発用 PC を用意する。
- [0.2 必要な機材](#02-必要な機材) に記載された機材がすべて揃っていることを確認する。
- Raspberry Pi Zero W に接続する Wi-Fi が 2.4 GHz に対応していることを確認する。

#### 0.3.3 用語の説明

| 用語            | 説明                                                                               |
| --------------- | ---------------------------------------------------------------------------------- |
| Raspberry Pi OS | Raspberry Pi で動作する Linux ベースの OS。                                              |
| microSD カード   | OS やプログラムなどのデータを保存する記憶媒体。                                       |
| SSH             | ネットワークを経由して、別のコンピュータに接続し、コマンド操作を行うための通信方式。 |
| GPIO            | LED やスイッチなどの外部機器と信号の入出力を行うための端子。                          |
| UART            | 送信線と受信線を使用して、データを1ビットずつ順番に送受信するシリアル通信方式。      |

## 1. 開発環境構築

この章では、Raspberry Pi Zero W でプログラム開発を行うために必要な環境を構築する。

環境構築のために次の実施手順を記載する。
- 電源の入れ方
- 電源の切り方
- I2C の設定

この手順書で使用するツールのインストール手順と確認を行う章を次に記載する。

| ツール                                 | インストール手順                                                                    | 確認                                                                |
| -------------------------------------- | ----------------------------------------------------------------------------------- | ------------------------------------------------------------------- |
| Raspberry Pi Imager                    | [1.1.1 Raspberry Pi Imager のインストール](#111-raspberry-pi-imager-のインストール) | [1.3.1 Raspberry Pi Imager の確認](#131-raspberry-pi-imager-の確認) |
| TeraTerm                               | [1.1.2 TeraTerm のインストール](#112-teraterm-のインストール)                       | [1.3.2 TeraTerm の確認](#132-teraterm-の確認)                       |
| Windows OpenSSH                        | [1.1.3 Windows OpenSSH のインストール](#113-Windows-OpenSSH-のインストール)         | [1.3.3 Windows OpenSSH の確認](#133-Windows-OpenSSH-の確認)         |
| WinSCP                                 | [1.1.4 WinSCP のインストール](#114-winscp-のインストール)                           | [1.3.4 WinSCP の確認](#134-winscp-の確認)                           |
| Visual Studio Code                     | [1.1.5 Visual Studio Code のインストール](#115-visual-studio-code-のインストール)   | [1.3.5 Visual Studio Code の確認](#135-visual-studio-code-の確認)   |
| GCC<br>GNU Make<br>GDB<br>libgpiod<br> | [1.1.6 Raspberry Pi 側のインストール](#116-raspberry-pi-側のインストール)           | [1.3.6 Raspberry Pi 側の確認](#136-raspberry-pi-側の確認)           |

ドライバのインストール手順と確認を行う章を次に記載する。

| ドライバ                          | インストール手順                                         | 確認                                        |
| --------------------------------- | -------------------------------------------------------- | ------------------------------------------- |
| CH340E USB シリアル変換モジュール | [1.2 ドライバのインストール](#12-ドライバのインストール) | [1.3.7 ドライバの確認](#137-ドライバの確認) |

**【電源の入れ方】**

Raspberry Pi Zero W を使用するために、電源の入れ方を記載する。

**実施手順**

1. OS を書き込んだ microSD カードを Raspberry Pi Zero W に挿入する。

2. USB ケーブルを電源用 USB 端子（PWR IN）に接続する。

3. Raspberry Pi Zero W 本体の緑色 LED が点灯することを確認する。

    > 確認 : Raspberry Pi Zero W 本体の緑色 LED が点灯していれば成功。<br>
    ![電源On](images/z1_RasPiPwrOn(1).png)

**【電源の切り方】**

Raspberry Pi Zero W を使用するために、電源の切り方を記載する。

**実施手順**

1. Raspberry Pi Zero W に SSH 接続する。

2. 次のコマンドを実行する。

```bash
sudo shutdown -h now
```

3. Raspberry Pi Zero W 本体の緑色 LED が消灯することを確認する。

    > 確認 : Raspberry Pi Zero W 本体の緑色 LED が消灯していれば成功。<br>
    ![電源On](images/z1_RasPiPwrOff(1).png)

4. Raspberry Pi Zero W 本体の緑色 LED が消灯したことを確認してから、USB ケーブルを取り外す。

    > 注意 : LED が点灯中に USB ケーブルを取り外すと、microSD カード内のデータが破損するおそれがある。必ず LED が消灯してから USB ケーブルを取り外す。

**【I2C の設定】**

I2C は、センサーなどの周辺機器と通信するためのインターフェースである。

この手順書では LCD を使用するために設定する。

Raspberry Pi Zero W で I2C 通信を行うために、I2C を有効化する。

**事前準備**

- [1.3.1 Raspberry Pi Imager の確認](#131-Raspberry-Pi-Imager-の確認)が完了していること。
- [1.3.2 TeraTerm の確認](#132-TeraTerm-の確認)が完了していること。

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

6. Yes を選択して I2C を有効にする。

![tera_termログイン画面](images/z1_TeraTermI2C_Enable.png)

7. Finish を選択して設定を終了する。

![tera_term設定画面](images/z1_TeraTermFinSetting.png)

8. 次のコマンドを実行して、Raspberry Pi Zero W を再起動する。

```bash
sudo reboot
```

**I2C デバイスの確認**

1. Raspberry Pi Zero W に SSH 接続する。

2. 次のコマンドを実行する。

```bash
ls /dev/i2c*
```

 > 確認 : `/dev/i2c-1` などのデバイスファイルが表示されれば成功。<br>
 ![I2C デバイス確認画面](images/z1_TeraTermCheckI2Cdiv.png) 



**I2C 接続機器の確認**

I2C 対応機器を接続している場合は、次のコマンドで接続機器のアドレスを確認する。

```bash
sudo i2cdetect -y 1
```

![I2Cアドレス確認](images/z1_TeraTermCheckI2CdivAddr.png) 

> 確認 : 接続した I2C 機器のアドレスが表示されれば成功。

> 注意 : I2C 機器を接続していない場合は、アドレスが表示されない。表示がないことだけを理由に、設定失敗と判断しない。

### 1.1 ツールのインストール

この手順書におけるツールとは、Raspberry Pi Zero W でプログラムの開発を行うために使用するソフトウェアを指す。

この節では、開発に使用する各ツールの概要と、インストール手順を記載する。

#### 1.1.1 Raspberry Pi Imager のインストール

Raspberry Pi Zero W に OS を書き込むため、Raspberry Pi Imager をインストールする。

1. 次のリンクより、Raspberry Pi 公式ソフトウェアページにアクセスする。

[Raspberry Pi 公式ソフトウェアページ](https://www.raspberrypi.com/software/)

2. `Download for Windows` をクリックして Windows 用の Raspberry Pi Imager をダウンロードする。

![Raspberry Pi Imager ダウンロード画面](images/z1_RaspberryPiImagerDownload.png)

3. ダウンロードした**imager_2.0.12.exe**をダブルクリックする。

![Raspberry Pi Imager ダブルクリック](images/z1_RaspberryPiImagerClc.png)

4. 「Select Setup Language」画面が開かれ、インストール中に使用する言語として、 English を選択する。

![z1_RaspberryPiImagerLanguageEnglish](images/z1_RaspberryPiImagerLanguageEnglish.png)

5. OK をクリックする。

![z1_RaspberryPiImagerLanguageEnglish](images/z1_RaspberryPiImagerLanguageEnglishOk.png)

6. 「Welcome to the Raspberry Pi Lmager Setup Wizard」画面が開かれ、 Next をクリックする。

![z1_WelcomeToTheRaspberryPiLmagerSetupWizard](images/z1_WelcomeToTheRaspberryPiLmagerSetupWizard.png)

7. 「License Agreement」画面が開かれ、 I accept the agreement を選択する。

![z1_WelcomeToTheRaspberryPiLmagerSetupWizard](images/z1_LicenseAgreement.png)

8. Next をクリックする。

![z1_WelcomeToTheRaspberryPiLmagerSetupWizard](images/z1_LicenseAgreementNext.png)

9. 「Select Destination Location」画面が開かれ、 Next をクリックする。

![z1_Select_Destination_Location](images/z1_Select_Destination_Location.png)

10. 「Select Additional Tasks」画面が開かれ、 Next をクリックする。

![z1_Select_Destination_Location](images/z1_Select_Additional_Tasks.png)

11. 「このデバイス ソフトウェアをインストールしますか?」画面が開かれ、インストール(I) をクリックする。

![z1_ImagerSoftInstall](images/z1_ImagerSoftInstall.png)

> 確認 : 「Completing the Raspberry Pi Imager SetupWizard」画面が表示されればインストール成功。<br>
![z1_Completing_the_Raspberry_Pi_Imager_Setup_Wizard](images/z1_Completing_the_Rasberry_Pi_Imager_Setup_Wizard.png)

#### 1.1.2 TeraTerm のインストール
この節では、PC とマイコンをシリアル通信で接続し、データの送受信や確認をするために使用する TeraTerm のインストール手順を記載する。<br>
なお、Tera Term が PC にインストールされていない場合のみ、この節の手順を実施すること。<br>
1. 次のリンクより、 TeraTerm 公式 GitHub にアクセスする。<br>
[TeraTerm 公式 GitHub](https://github.com/TeraTermProject/teraterm/releases)
1. TeraTerm 5.7.1 の Assets から **teraterm-5.7.1-x64.exe** をダウンロードする。<br>
![TeraTermダウンロード画面](images/S1_TeraTermDownLoad.png)
1. ダウンロードした **teraterm-5.7.1-x64.exe** をダブルクリックする。<br>
![TeraTermダウンロード選択画面](images/S1_TeraTermDownLoadSelect.png)  
1. 「インストールモードの選択」画面が開かれ、**現在のユーザー用にインストール(M)(推奨)** をクリックする。<br>
![インストールモードの選択画面](images/S1_TeraTermInstallMode.png)  
1. 「セットアップに使用する言語の選択」画面が開かれ、インストール中に使用する言語として、**日本語**を選択する。<br>
![セットアップ言語選択画面](images/S1_SetupLanguageSelect.png) 
1. OK をクリックする。<br>
 ![セットアップ言語選択画面Ok](images/S1_SetupLanguageSelectOk.png) 
1. 「使用許諾契約書の同意」画面が開かれ、同意する(A)をクリックする。<br>
![使用許諾契約書画面](images/S1_TeraTermLicense.png)  
1. 次へ(N)をクリックする。<br>
![使用許諾契約書次へ画面](images/S1_TeraTermLicenseNext.png)    
1. 「インストール先の指定」画面が開かれ、次へ(N)をクリックする。<br>
![インストール先指定画面](images/S1_TeraTermInstallLocate.png)  
1. 「コンポーネントの選択」画面が開かれ、次へ(N)をクリックする。<br>
![コンポーネントの選択画面](images/S1_TeraTermComponent.png)  
1. 「言語の選択」画面が開かれ、日本語(J)をクリックする。<br>
![言語の選択画面](images/S1_TeraTermLangugae.png)  
1. 次へ(N)をクリックする。<br>
![言語の選択画面](images/S1_TeraTermLangugaeNext.png)   
1. 「スタートメニューフォルダーの指定」画面が開かれ、次へ(N)をクリックする。<br>
![スタートメニューフォルダーの指定画面](images/S1_TeraTermStartMenu.png)  
1. 「追加タスクの選択」画面が開かれ、次へ(N)をクリックする。<br>
![追加タスクの選択画面](images/S1_TeraTermAddTask.png)  
1. 「インストールの準備完了」画面が開かれ、インストール(I)をクリックする。<br>
![インストール準備完了](images/S1_TeraTermSetupOK.png)  
    >確認 : TeraTerm セットアップウィザードの完了が表示されればインストール成功。<br>
    ![インストール完了画面](images/S1_TeraTermInstallOK.png)  

#### 1.1.3 Windows OpenSSH のインストール

Windows OpenSSH は、開発 PC から Raspberry Pi Zero W に SSH 接続したり、ファイルを転送したりするために使用する。

Windows 11 環境では Windows OpenSSH がインストール済みのため、この節ではインストール作業を行わない。

#### 1.1.4 WinSCP のインストール

この節では、PC とマイコンを SCP 通信で接続し、ファイルの送受信や確認をするために使用する WinSCP のインストール手順を記載する。

1. 次のリンクより、 WinSCP の公式ダウンロードページにアクセスする。

[WinSCP 公式](https://winscp.net/download/WinSCP-6.5.5-Setup.exe/download)

2. DOWNLOAD をクリックして、**WinSCP-6.5.5-Setup.exe** をダウンロードする。

![WinSCPダウンロード画面](images/z1_WinScpDownload.png) 

3. ダウンロードした **WinSCP-6.5.5-Setup.exe** をダブルクリックする。

![WinSCPダウンロード選択画面](images/z1_WinScpDownLoadSelect.png) 

4. 「使用許諾契約書の同意」画面が開かれ、許諾(A)をクリックする。

![使用許諾契約書画面](images/z1_WinScpLicense.png) 

5. 「セットアップ形式」画面が開かれ、次へ(N)をクリックする。

![セットアップ形式画面](images/z1_WinScpSetupStlye.png) 

6. 「ユーザの初期設定」画面が開かれ、コマンダーを選択する。

![コマンダー](images/z1_コマンダー.png)

7. 次へ(N) をクリックする。

![コマンダーnext](images/z1_コマンダーnext.png)

8. 「インストール準備完了」画面が開かれ、インストール(I)をクリックする。

![インストール準備完了画面](images/z1_WinScpSetupOk.png) 

> 確認 : WinSCP セットアップウィザードの完了が表示されればインストール成功。<br>
![インストール完了画面](images/z1_WinScpInstallOk.png) 

#### 1.1.5 Visual Studio Code のインストール

Visual Studio Code（以下、VS Code）は、プログラムの作成や編集を行うために使用する。

1. 次のリンクより、 VS Code 公式ダウンロードページアクセスする。

[Visual Studio Code ダウンロードページ](https://code.visualstudio.com/download)

2. Windows 用の **VSCodeUserSetup-x64-1.148.0.exe** を選択し、ダウンロードする。

![インストーラをダウンロード](images/z1_VsCodeDownload.png) 

3. ダウンロードした **VSCodeUserSetup-x64-1.148.0.exe** をダブルクリックする。

![インストーラを実行](images/z1_VsCodeDownLoadSelect.png) 

4. 「使用許諾契約書の同意」画面が開かれ、同意する(A)をクリックする。

![使用許諾契約書を確認](images/z1_VsCodeLicense.png) 

5. 次へ(N)をクリックする。

![使用許諾契約書を確認next](images/z1_VsCodeLicenseNext.png) 

6. 「インストール先の指定」画面が開かれ、次へ(N)をクリックする。

![インストール先を選択](images/z1_VsCodeInstallLocate.png) 

7. 「スタートメニューフォルダーの指定」画面が開かれ、次へ(N)をクリックする。

![スタートメニューフォルダーを選択](images/z1_VsCodeStartMenu.png) 

8. 「追加タスクの選択」画面が開かれ、次へ(N)をクリックする。

![追加タスクを選択](images/z1_VsCodeAddTask.png) 

9. 「GitHub Copilot CLI 」画面が開かれ、次へ(N)をクリックする。

![GitHubCopilot確認](images/z1_VsCodeGitHubCopilot.png)

10. 「インストール準備完了」画面が開かれ、インストール(I) をクリックする。

![インストール画面](images/z1_VsCodeSetupOK.png)

> 確認 : Visual Studio Code セットアップウィザードの完了が表れればインストール成功。<br>
![インストール完了画面](images/z1_VsCodeInstallOK.png) 

#### 1.1.6 Raspberry Pi 側のインストール

Raspberry Pi 上で C 言語のプログラムをビルド・デバッグするため、次のツールを使用する。

| ツール   | 用途                 |
| -------- | -------------------- |
| GCC      | C 言語のコンパイルに使用する。   |
| GNU Make | ビルド作業の自動化に使用する。   |
| GDB      | プログラムのデバッグに使用する。 |
| libgpiod | GPIO の操作に使用する。          |

1. [1.3.2 TeraTerm の確認](#132-teraterm-の確認) を参照し、Raspberry Pi Zero W に SSH 接続する。

2. 次のコマンドを実行して、パッケージ情報を更新する。

```bash
sudo apt update
```

3. 次のコマンドを実行して、開発ツールをインストールする。

```bash
sudo apt install -y build-essential
```

```bash
sudo apt install -y libgpiod-dev
```

> 確認 : インストールが完了し、エラーが表示されなければ成功。


### 1.2 ドライバのインストール

この節では、CH340E USB シリアル変換モジュールを使用するために必要なドライバのインストール手順を記載する。

1. 次のリンクより、WCH の公式ドライバダウンロードページにアクセスする。

[WCH の公式ドライバダウンロードページ](https://www.wch.cn/downloads/CH341SER_EXE.html)

2. CH340E 用のインストーラをダウンロードする。

![CH340E 用のインストーラをダウンロード](images/z1_CH340EDownload.png)

3. ダウンロードした **CH341SER.EXE** をダブルクリックする。

![CH341SERダウンロード選択画面](images/z1_CH341SERDownLoadSelect.png)  

4. 「DriverSetup(X64)」画面が開かれ、INSTALLをクリックする。

![z1_DriverSetupInstall.png](images/z1_CH340DriverSetupInstall.png)

 > 確認 : The driver is successfully Pre-installed in advance! と表示されればインストール成功。<br>
 ![z1_CH340E_InstallOk.png](images/z1_CH340E_InstallOk.png)



### 1.3 インストールできたことの確認

この節では、インストールしたツールが使用できることを確認する。

#### 1.3.1 Raspberry Pi Imager の確認

Raspberry Pi Zero W でプログラムを実行するために、microSD カードへ Raspberry Pi OS を書き込みと初期設定を行う。

1. Raspberry Pi Zero W の microSD カードを PC に挿入する。

2. Raspberry Pi Imager を起動する。

![Raspberry Pi Imager(1)](images/z1_RaspberryPiImagerStart(1).png)

3. 「Device」 画面が開かれ、Raspberry Pi Zero を選択する。

![Raspberry Pi Imager(1)](images/z1_ImagerDeviceSelect.png)

4. 次へをクリックする。

![Raspberry Pi Imager(1)](images/z1_ImagerDeviceSelectNext.png)

5. 「OS」画面が開かれ、Raspberry Pi OS (32-bit) を選択する。

![Raspberry Pi Imager(2)](images/z1_ImagerOsSelect.png)

6. 次へをクリックする。

![Raspberry Pi Imager(2)](images/z1_ImagerOsSelectNext.png)

7. 「ストレージ」画面が開かれ、表示されているストレージデバイスを選択する。

![Raspberry Pi Imager(3)](images/z1_ImagerSelectSDHC.png)

7.  Exclude system drives のチェックをつける。

![Raspberry Pi Imager(3)](images/z1_ImagerCheckExcludeSystemDrives.png)

8. 次へをクリックする。

![Raspberry Pi Imager(3)](images/z1_ImagerStorageNext.png)

9. 任意の hostname を設定する。

![Raspberry Pi Imager(4)](images/動確_1.1_RasPiOS(4).png)

> 注意 : ホスト名は SSH 接続するときに使用するため、控えておく。

10. 次へをクリックする。

![Raspberry Pi Imager(4)](images/z1_ImagerHostnameNext.png)

11. 「Localisation」画面が開かれ、次のロケーションを設定する。

| 項目 |設定|
| -------------------- | ------------- |
| Capital city         | Tokyo (Japan) |
| Time Zone            | Asia/Tokyo    |
| キーボードレイアウト | jp            |

![Raspberry Pi Imager(5)](images/動確_1.1_RasPiOS(5).png)

12. 次へをクリックする。

![Raspberry Pi Imager(5)](images/z1_ImagerLocationNext.png)

13. 「User」画面が開かれ、任意のユーザー名とパスワードを設定する。

![Raspberry Pi Imager(6)](images/動確_1.1_RasPiOS(6).png)

> 注意 : ユーザー名、パスワードには空白は含めない。

> 注意 : ユーザー名・パスワードは SSH 接続するときに使用するため、控えておく。

14. 次へをクリックする。

![Raspberry Pi Imager(6)](images/z1_ImagerUsernameNext.png)

15. 「Wi-Fi」画面が開かれ、SSIDとパスワードを入力する。<br>
SSID とパスワードは講師から受け取る。

![Raspberry Pi Imager(7)](images/動確_1.1_RasPiOS(7).png)

16. 次へをクリックする。

![Raspberry Pi Imager(7)](images/z1_ImagerWi-FiNext.png)

17. 「SSH authentication」画面が開かれ、SSHを有効化する。

![Raspberry Pi Imager(8)](images/動確_1.1_RasPiOS(08).png)

18. 次へをクリックする。

![Raspberry Pi Imager(8)](images/z1_ImagerSshNext.png)

19. 「Raspberry Pi Connect」画面が開かれ、Raspberry Pi Connect を無効化する。

![Raspberry Pi Imager(09)](images/動確_1.1_RasPiOS(09).png)

20. 次へをクリックする。

![Raspberry Pi Imager(09)](images/z1_ImagerConnectNext.png)

21. WRITE をクリックする。

![Raspberry Pi Imager(10)](images/z1_ImagerWrite.png)

22. I UNDERSTAND, ERASE AND WRITE をクリックする。

![Raspberry Pi Imager(11)](images/z1_ImagerUnderstandAndWrite.png)

> 確認 : Write complete! と表示されれば os の書き込み成功。

   ![Raspberry Pi Imager(12)](images/z1_ImagerFinn.png)

#### 1.3.2 TeraTerm の確認

開発 PC とマイコンをssh 通信で接続し、データの送受信や確認をするために使用する。

**SSH 接続**

1. 開発 PC で Tera Term を起動する。

2. 「新しい接続」画面で「TCP/IP」を選択する。

![z1_teraterm_新しい接続_TCPIPを選択](images/z1_teraterm_新しい接続_TCPIPを選択.png)

3. ホストに Raspberry Pi Zero W のホスト名または IP アドレスを入力する。

![z1_teraterm_新しい接続_ホスト名入力](images/z1_teraterm_新しい接続_ホスト名入力.png)

4. サービスに「SSH」を選択する。

![z1_teraterm_新しい接続_sshを選択](images/z1_teraterm_新しい接続_sshを選択.png)

5. TCP ポートに「22」を入力する。

![z1_teraterm_新しい接続_tcpポートを設定](images/z1_teraterm_新しい接続_tcpポートを設定.png)

6. 「OK」をクリックする。

![z1_teraterm_新しい接続_okクリック](images/z1_teraterm_新しい接続_okクリック.png)

7. SSH 認証画面で、Raspberry Pi Imager で設定したユーザー名とパスワードを入力する。

![z1_teraterm_ssh認証](images/z1_teraterm_ssh認証.png)
    > 確認 : SSH 認証後、ターミナル上部が［未接続］になっていなければ接続成功。<br>
    ![z1_teratermラズパイ起動時](images/z1_teratermラズパイ起動時.png)

#### 1.3.3 Windows OpenSSH の確認

Windows OpenSSH がインストールされ、使用できることを確認する。

1. コマンドプロンプトを起動する。

2. 次のコマンドを実行する。

```cmd
ssh -V
```

3. OpenSSH のバージョンが表示されることを確認する。

![ssh -V確認](images/z1_check_ssh-V.png)

#### 1.3.4 WinSCP の確認

WinSCP を使用して、開発 PC と Raspberry Pi Zero W 間でファイル転送ができることを確認する。

1. WinSCP を起動する。

2. ログイン画面で、次の接続情報を入力する。

   | 項目 | 設定値 |
   | --- | --- |
   | 転送プロトコル | SCP |
   | ホスト名 | Raspberry Pi Imager で設定したホスト名 |
   | ポート番号 | 22 |
   | ユーザー名 | Raspberry Pi Imager で設定したユーザー名 |
   | パスワード | Raspberry Pi Imager で設定したパスワード |

![z1_WinSCP_ログイン画面1](images/z1_WinSCP_login1.png)

3. 「ログイン」をクリックする。

![z1_WinSCP_ログイン画面2](images/z1_WinSCP_login2.png)

4. 接続後、左ペインに Raspberry Pi Zero W 側のファイル一覧が表示されることを確認する。

5. 開発 PC 側で任意のテキストファイルを作成する。

6. 作成したファイルを Raspberry Pi Zero W 側へ転送する。

7. 転送先にファイルが表示されることを確認する。

> 確認：Raspberry Pi Zero W に接続でき、ファイルを転送できれば成功。


#### 1.3.5 Visual Studio Code の確認

Visual Studio Code を使用して、ソースファイルの作成・編集ができることを確認する。

1. 開発 PC で Visual Studio Code を起動する。

2. メニューバーの「ファイル」から「新しいテキストファイル」を選択する。

3. 次の内容を入力する。

   ```c
   #include <stdio.h>

   int main(void)
   {
       printf("Hello World!\n");
       return 0;
   }
   ```

4. 「ファイル」から「名前を付けて保存」を選択する。

5. ファイル名を `test.c` にして保存する。

6. 保存したファイルを開き、入力した内容が表示されることを確認する。

> 確認：ソースファイルを作成・保存でき、保存した内容を表示できれば成功。

#### 1.3.6 Raspberry Pi 側の確認

Raspberry Pi Zero W でプログラムのビルドやデバッグを行うために必要な開発ツール、および I2C が使用できる状態になっていることを確認する。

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

#### 1.3.7 ドライバの確認

CH340E USB シリアル変換モジュールが開発 PC 上で認識されることを確認する。

1. CH340E USB シリアル変換モジュールを開発 PC に接続する。

2. Windows のデバイスマネージャーを起動する。

3. 「ポート（COM と LPT）」に接続した機器が表示されるか確認する。

    > 確認 : 「ポート（COM と LPT）」に USB-SERIAL CH340 などの機器が    表示されれば成功。<br>
    ![デバイスマネージャーの確認](images/z1_check_USBport.png)

    > 注意 : ドライバの名称や表示内容は、ドライバのバージョンによって異なる場合がある。

## 2. シリアルターミナルの使い方

この章では、CH340E USB シリアル変換モジュールと Tera Term を使用して、Raspberry Pi Zero W が UART で送信した文字を開発 PC で確認する。

### 2.1 使用するツールと接続方法

Raspberry Pi Zero W と開発 PC を CH340E でつなぎ、Tera Term でシリアル接続する。

#### 2.1.1 使用するツールと機材

使用する機材は [0.2 必要な機材](#02-必要な機材)を参照する。Tera Term の準備は [1.1.2 TeraTerm のインストール](#112-teraterm-のインストール)、CH340E の認識確認は [1.2 ドライバのインストール](#12-ドライバのインストール)を参照する。

| ツール・機材 | 用途 |
| --- | --- |
| Tera Term | Raspberry Pi Zero W から受信した文字を表示する。 |
| CH340E USB シリアル変換モジュール | Raspberry Pi Zero W の UART 出力を USB 経由で開発 PC に伝える。 |

#### 2.1.2 Raspberry Pi と CH340E の接続

メス－メスのジャンパワイヤを 2 本使用する。IoT 学習 HAT を取り付けた状態で作業する場合は、HAT 側の 40 ピン端子に配線する。

1. Raspberry Pi Zero W が起動している場合は、[第1章「開発環境構築」](#1-開発環境構築)の「Raspberry Pi Zero W の電源操作」に従ってシャットダウンする。

   ![Raspberry Pi Zero W の電源が切れていることを確認する](images/z1_2_1_2_01.png)

2. Raspberry Pi Zero W の電源ケーブルと、CH340E を開発 PC につなぐ USB ケーブルが外れていることを確認する。

   ![電源ケーブルと USB ケーブルを外す](images/z1_2_1_2_02.png)

3. 次の表に従い、ジャンパワイヤを接続する。

   | Raspberry Pi Zero W 側 | CH340E 側 |
   | --- | --- |
   | GPIO14 TXD（8番ピン） | RXD |
   | GND（6番ピン） | GND |

   > 注意: この配線では、Raspberry Pi Zero W から開発 PC へ文字を送信する。CH340E の TXD と VCC は接続しない。研修で使用する CH340E の TXD は 5 V のため、Raspberry Pi Zero W の GPIO15 RXD（10番ピン）に接続すると破損するおそれがある。

   ![IoT 学習 HAT と CH340E を配線する](images/z1_2_1_2_03.png)

4. CH340E を USB ケーブルで開発 PC に接続する。

   ![CH340E を開発 PC に USB 接続する](images/z1_2_1_2_04.png)

5. Raspberry Pi Zero W に電源ケーブルを接続する。

   ![Raspberry Pi Zero W に電源ケーブルを接続する](images/z1_2_1_2_05.png)

#### 2.1.3 Tera Term の起動と接続

1. 開発 PC で Tera Term を起動する。

   ![Tera Term を起動する](images/z1_2_1_3_01.png)

2. ［新しい接続］画面を開く。起動時に表示されない場合は、［ファイル］→［新しい接続］を選択する。

   ![［新しい接続］画面を開く](images/z1_2_1_3_02.png)

3. ［シリアル］を選択する。

   ![［シリアル］を選択する](images/z1_2_1_3_03.png)

4. ［ポート］で、CH340E に割り当てられた COM ポートを選択する。ポート番号が分からない場合は、[1.2 ドライバのインストール](#12-ドライバのインストール)に従い、デバイスマネージャーで確認する。

   ![CH340E の COM ポートを選択する](images/z1_2_1_3_04.png)

5. ［OK］をクリックする。

   > 確認: 選択した COM ポートに接続したウィンドウが開けば成功。以下、このウィンドウを **シリアル受信画面** と呼ぶ。

   ![［OK］をクリックして接続する](images/z1_2_1_3_05.png)

### 2.2 通信設定

開発 PC 側の受信条件と、Raspberry Pi Zero W 側の UART を設定する。Raspberry Pi Zero W 側では、起動メッセージの確認とプログラムの実行でシリアルコンソールの設定を切り替える。

#### 2.2.1 開発 PC 側の通信設定

1. シリアル受信画面で、［設定］→［シリアルポート］を選択する。

   ![［シリアルポート］を開く](images/z1_2_2_1_01.png)

2. 表示されたポート番号が、2.1.3 で選んだ COM ポートと一致することを確認する。

   ![COM ポート番号が一致していることを確認する](images/z1_2_2_1_02.png)

3. 次の表の値を設定する。

   | 設定項目 | 設定値 |
   | --- | --- |
   | スピード | 115200 |
   | データ | 8 bit |
   | パリティ | none |
   | ストップビット | 1 bit |
   | フロー制御 | none |

   ![通信条件を設定する](images/z1_2_2_1_03.png)

4. ［OK］をクリックする。

   ![［OK］をクリックして通信設定を確定する](images/z1_2_2_1_04.png)

5. シリアル受信画面で、［設定］→［端末］を選択する。

   ![［端末］を開く](images/z1_2_2_1_05.png)

6. 改行コードの［受信］を［AUTO］に設定する。

   ![改行コードの［受信］を［AUTO］に設定する](images/z1_2_2_1_06.png)

7. ［OK］をクリックする。

   ![［OK］をクリックして端末設定を確定する](images/z1_2_2_1_07.png)

#### 2.2.2 Raspberry Pi Zero W 側の UART 設定

1. [第1章「開発環境構築」](#1-開発環境構築)の「SSH 接続の準備・接続」に従い、シリアル受信画面とは別のウィンドウで Raspberry Pi Zero W に SSH 接続する。すでに SSH 接続している場合は、そのウィンドウを使用する。以下、このウィンドウを **SSH 画面** と呼ぶ。

   ![SSH 画面を別のウィンドウで開く](images/z1_2_2_2_01.png)

2. SSH 画面で、次のコマンドを実行する。

   ```bash
   sudo raspi-config
   ```

   ![SSH 画面で設定コマンドを実行する](images/z1_2_2_2_02.png)

3. ［Interface Options］を選択する。

   ![［Interface Options］を選択する](images/z1_2_2_2_03.png)

4. ［Serial Port］を選択する。

   ![［Serial Port］を選択する](images/z1_2_2_2_04.png)

5. シリアル経由でログインシェルを使うか尋ねられたら、用途に応じて選択する。

   | 用途 | 選択 |
   | --- | --- |
   | [2.3 動作確認](#23-動作確認)で起動メッセージを確認する | ［Yes］ |
   | [4.3 題材 3「UART 出力」](#43-題材-3-uart-出力)などでプログラムから文字を送信する | ［No］ |

   ![用途に合わせてシリアルログインを設定する](images/z1_2_2_2_05.png)

6. シリアルポートのハードウェアを有効にするか尋ねられた場合は、［Yes］を選択する。

   > 確認: 結果の画面でシリアルポートが有効になり、シリアルログインの状態が手順 5 の選択と一致すれば成功。

   ![表示された場合は［Yes］を選択する](images/z1_2_2_2_06.png)

7. 結果の画面で［OK］を選択する。

   ![設定結果の画面を［OK］で閉じる](images/z1_2_2_2_07.png)

8. ［Finish］を選択する。

   ![［Finish］を選択する](images/z1_2_2_2_08.png)

   ![再起動の確認で［No］を選択する](images/z1_2_2_2_08_b.png)

> 注意: 設定は再起動後に反映される。起動メッセージを確認する場合は、ここで再起動を求められたら［No］を選び、2.3 で再起動する。プログラムで UART を使う場合は、Raspberry Pi Zero W を再起動してからプログラムを実行する。

### 2.3 動作確認

Raspberry Pi Zero W を再起動し、起動時のメッセージがシリアル受信画面に表示されることを確認する。

1. 2.2.1 で設定したシリアル受信画面を開いた状態にする。

   ![シリアル受信画面を開いたままにする](images/z1_2_3_01.png)

2. [2.2.2 Raspberry Pi Zero W 側の UART 設定](#222-raspberry-pi-zero-w-側の-uart-設定)で、起動メッセージを確認する用途を選択したことを確認する。

   ![起動メッセージ確認用の設定になっていることを確認する](images/z1_2_3_02.png)

3. SSH 画面で、次のコマンドを実行する。

   ```bash
   sudo reboot
   ```

   > 確認: シリアル受信画面に、Raspberry Pi Zero W の起動時のメッセージ、またはログイン待ちを示す `login:` が表示されれば成功。

   > 注意: コマンドは SSH 画面で入力する。起動時のメッセージが表示されない場合は、[第7章「トラブルシューティング」](#7-トラブルシューティング)を参照する。

   ![SSH 画面で再起動コマンドを実行する](images/z1_2_3_03.png)

   ![シリアル受信画面で出力を確認する](images/z1_2_3_03_b.png)

[4.3 題材 3「UART 出力」](#43-題材-3-uart-出力)などに進む場合は、2.2.2 でプログラムから文字を送信する用途を選択し、シリアルコンソールを無効にしてから Raspberry Pi Zero W を再起動する。



## 3. プロジェクト作成
この章では、プロジェクトの作成について記載する。<br>
この手順書でいう**プロジェクト**とは、「プログラムの開発に使うファイルを1つの作業フォルダにまとめたもの」である。<br><br>


### 3.1 新規プロジェクトの作成

この節では、新規プロジェクトの作成手順を記載する。<br>
プロジェクト作成の手順として、開発 PC に作業フォルダを作成し、その中に[`Makefile`](#32-プロジェクトの構成フォルダファイルの役割)を作成するまでを記載する。<br>

<br>

**開発 PC に作業フォルダを作成**<br>
- 開発 PC のエクスプローラーで、任意の場所に作業フォルダ(例：C:\Users\<username>\Desktop\pi_zero_w)を作成する。

**VS Code で作業フォルダを開く**<br>

1. 開発 PC で VS Code を起動する。<br>

2. メニューバーの[ファイル]を選択する。<br>
![メニューバーファイル](../pi_zero_w/images/z2_vscode_file.png)<br>

3. [フォルダーを開く]を選択する。<br>
![フォルダーを開く](../pi_zero_w/images/z2_vscode_folder.png)<br>

4. 開発 PC 作成した作業フォルダを選択する。
　
   >確認： VS Code のエクスプローラーに選択したフォルダが表示されれば成功。<br><br>
   ![](../pi_zero_w/images/z2_vscode_pi_zero_w.png)

<br>

**Makefile を作成**

1. VS Code のエクスプローラーで、作業フォルダ名の横にある[新しいファイル]をクリックする。<br>
![](../pi_zero_w/images//z2_vscode_file_create.png)<br>

2. ファイル名を `Makefile` で作成する。<br>※ファイル名は大文字の `M` で始め、拡張子は不要とする。<br>
![](../pi_zero_w/images/z2_vscode_create_makefile.png)<br>

   >確認： VS Code のエクスプローラーが次のようになっていれば成功。<br>
   ![](../pi_zero_w/images/z2_vscode_check_project.png)<br>

<br>


### 3.2 プロジェクトの構成（フォルダ・ファイルの役割）
この節では、プロジェクトの構成についてを記載する。<br>
このプロジェクトでは、開発 PC で作成・編集した `Makefile` と`ソースファイル(.c)`を 1 つの作業フォルダにまとめる。<br>
作業フォルダごと、または必要なファイルだけを Raspberry Pi Zero W に転送し、転送先の作業フォルダでビルドする。<br>
ビルドにより生成された実行ファイルを起動し、Raspberry Pi Zero W に取り付けた IoT 学習 HAT を使って動作を確認する。

| フォルダ | 備考 |
| --- | --- |
| `作業フォルダ` | プロジェクトで使うファイルを管理する。 |
<br>

| ファイル | 備考 |
| --- | --- |
| `Makefile` | どのファイルを使い、どのコマンドでビルドするかを記述するファイル。 |
| `ソースファイル(.c)` | C 言語でプログラムを記述するファイル。 |
| `オブジェクトファイル(.o)` | Raspberry Pi Zero W でソースファイル( .c )をコンパイルすると生成される中間ファイル。 |
| `実行ファイル` | オブジェクトファイルと、必要なライブラリを組み合わせて作るファイル。 |
<br>

## 4. コーディング・ビルド・書込み(RTOSなし)

この章では、IoT 学習 HAT を取り付けた Raspberry Pi Zero W で、次の 4 つの題材を実施する。

- [題材 1 : LED 点滅](#41-題材-1-led-点滅)
- [題材 2 : ボタン入力](#42-題材-2-ボタン入力)
- [題材 3 : UART 出力](#43-題材-3-uart-出力)
- [題材 4 : タイマ割込み](#44-題材-4-タイマ割込み)
<br><br>

**【各題材に共通する作業の流れ】**<br>
　各題材には、共通する作業の流れがある。<br>　それぞれの作業の流れを次の図に示す。

```mermaid
flowchart TD
    subgraph prep["題材を実施する前の準備"]
        guide["① 開発環境の準備"]

        folder["② 作業フォルダを用意する"]
        makefile["③ Makefile を編集する"]
        winscp["④ WinSCP で転送する"]


        guide --> folder --> makefile --> winscp 
    end

    subgraph work["各題材の作業"]
        goal["① 作るもの"]
        wiring["② 配線"]
        program["③ プログラム"]
        build["④ ビルドと書込み"]
        check["⑤ 動作確認"]

        goal --> wiring --> program --> build --> check
    end

    winscp  --> goal

    classDef prepStep fill:#F2F7FC,stroke:#7498B8,color:#173650
    classDef workStep fill:#F1F8F5,stroke:#75A28E,color:#1B4337
    class guide,connect,folder,makefile,winscp,ssh,version prepStep
    class goal,wiring,program,build,check workStep
```
<br><br>

**【題材を実施する前の準備】**<br>
　各題材を実施する前に、次の準備を行っていることを前提とする。<br>

**① 開発環境の準備**
- [1. 開発環境構築](#1-開発環境構築)の手順に従い開発環境の準備を行う。<br><br>

**② 作業フォルダを用意する**

- [3.1 新規プロジェクトの作成 - 開発 PC に作業フォルダを作成](#開発-pc-に作業フォルダを作成)の手順に従って、作業フォルダを用意する。<br>
※題材では、例としてフォルダ名を `pi_zero_w`とする。 <br><br>


**③ Makefileを編集する**
1. [3.1 新規プロジェクトの作成 - Makefile を作成](#makefile-を作成)の手順に従って、 `Makefile` を作成する。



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

   この `Makefile` は、複数の `ソースファイル (.c) ` で共用する。<br>
   Raspberry Pi Zero W の作業フォルダでを実行すると、フォルダ直下の `ソースファイル (.c) ` がビルドの対象となる。ビルドでは、ソースファイルをコンパイルして `オブジェクトファイル (.o) ` を生成し、そのオブジェクトファイルを `libgpiod` とリンクして実行ファイルを作成する。

<br>

**④ WinSCP で転送する**

1. 開発 PC で WinSCP を起動する。<br>

2. ログイン画面で[新しいサイト]を選択する。<br>
![](../pi_zero_w/images/z2_winscp_login.png)<br>

3. [転送プロトコル]で `SCP` を選択する。<br>
![](../pi_zero_w/images/z2_winscp_session.png)<br>


4. [ホスト名]に、[1. 開発環境構築 - Raspberry Pi OS の書き込み・初期設定](#raspberry-pi-os-の書き込み初期設定)で設定した `hostname` を入力する。<br>
![](../pi_zero_w/images/z2_winscp_hostname.png)<br>

5. [ポート番号]に、標準のSSHポートである `22` を設定する。<br>
![](../pi_zero_w/images/z2_winscp_port.png)<br>

6. [ユーザー名]に、[1. 開発環境構築 - Raspberry Pi OS の書き込み・初期設定](#raspberry-pi-os-の書き込み初期設定) で設定した `username` を入力する。<br>※例として、 `pi` で設定する。<br>
![WinSCPのユーザー名](../pi_zero_w/images/z2_winscp_username.png)<br>

8. [パスワード]に、[1. 開発環境構築 - Raspberry Pi OS の書き込み・初期設定](#raspberry-pi-os-の書き込み初期設定) で設定したログインユーザーのパスワードを入力する。<br>
![WinSCPのログイン時パスワード](../pi_zero_w/images/z2_winscp_login_passward.png)

7. [ログイン]をクリックする。<br>
![WinSCPのログイン](../pi_zero_w/images/z2_winscp_login_click.png)
    >確認：  WinSCP のリモート側(右側)に Raspberry Pi Zero W のファイル一覧が表示されれば接続成功。<br>
    ![](../pi_zero_w/images/z2_check_winscp.png)<br>

10. 開発 PC 側の作業フォルダを、Raspberry Pi Zero W 側のフォルダ・ファイル一覧の空いている場所にドラッグ ＆ ドロップする。<br>
※題材のRaspberry Pi Zero W 側のパスは、`/home/pi` とする。( `pi` はユーザーフォルダを示す。)
![](../pi_zero_w/images/z2_winscp_forward_folder.png)<br>


      >確認： 両方のフォルダ・ファイル一覧に、作業フォルダがあることを確認できたら成功。<br>
      ![](../pi_zero_w/images/z2_winscp_folder_forward_check.png)<br>


<br><br>

### 4.1 題材 1 : LED 点滅

**① 作るもの**

IoT 学習 HAT の赤 LED を 0.5 秒ごとに点滅するもの。

**② 配線**

IoT 学習 HAT に搭載されている赤 LED を使用する。赤 LED は GPIO17 に接続されている。 IoT 学習 HAT  が取り付け済みの場合、この題材での追加配線は不要である。<br>

![alt text](images/z2_led_blink.png)

**③ プログラム**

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

**④ ビルドと書込み**


1. 題材を実施する前の準備で転送した、 Raspberry Pi Zero W 側の `pi_zero_w` を WinSCP で開く。<br>
![alt text](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no1.c` を保存した `pi_zero_w` を開く。<br>
![alt text](images/z2_winscp_pc_pi_zero_w.png)

3. `no1.c` を開発 PC 側から WinSCP の Raspberry Pi Zero W 側のファイル一覧にドラッグ ＆ ドロップする。<br>
  ![alt text](images/z2_winscp_no1_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no1_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no1.c` であることを確認して［はい］をクリックする。<br>
    ![alt text](images/z2_winscp_no1_overwrite.png)
   

   <!-- 画像を追加。WinSCP の Raspberry Pi Zero W 側で、作業フォルダと転送後の no1.c が見える画面。 -->

4. Tera Term を起動する。

5. Raspberry Pi Zero W に SSH 接続した Tera Term の画面で、作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

6. 同じ SSH 画面で、`no1.c` をビルドする。

   ```bash
   make
   ```

7. 実行ファイル `no1` があることを確認する。

   ```bash
   ls 
   ```

   > 確認: ビルド時にエラーが表示されず、`ls ` の結果に実行ファイル `no1` が表示されれば成功。<br>
    ![alt text](images/z2_teratrem_no1.png)

8. 実行ファイル `no1` を起動する。

   ```bash
   ./no1
   ```

**⑤ 動作確認**

   > 確認:IoT 学習 HAT の赤 LED が約 0.5 秒ずつ点灯と消灯を繰り返すことを確認したら成功。

   動作を停止する場合は、Tera Term の SSH 画面で `Ctrl+C` を入力する。

   > 確認: 赤 LED が消灯し、Tera Term の SSH 画面がコマンド入力待ちに戻れば成功。

<br><br>

### 4.2 題材 2 : ボタン入力

**① 作るもの**

IoT 学習 HAT の白スイッチを押している間だけ赤 LED を点灯するもの。

**② 配線**

白スイッチは GPIO24 の入力、赤 LED は GPIO17 の出力を使う。IoT 学習 HAT が取り付け済みの場合、この題材での追加配線は不要である。

![白スイッチから GPIO24 へ入力し、GPIO17 から赤 LED へ出力する接続図](images/z2_button_photo.png)

**③ プログラム**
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



**④ ビルドと書込み**

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no2.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no2.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ ＆ ドロップする。<br>
![alt text](images/z2_winscp_no2_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no2_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no2.c` であることを確認して［はい］をクリックする。<br>
   ![alt text](images/z2_winscp_no2_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no2.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、次のコマンドを実行して作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を次のコマンドを実行して表示する。

   ```bash
   ls 
   ```

   > 確認: ビルド時にエラーが表示されず、`ls ` の結果に実行ファイル `no2` が表示されれば成功。<br>
    ![alt text](images/z2_teratrem_no2.png)

   <!-- 画像を追加。Tera Term の SSH 画面で、make の結果と ls で表示した no2 が見える画面。 -->

7. SSH 画面で、次のコマンドを実行して実行ファイル `no2` を起動する。

   ```bash
   ./no2
   ```

**⑤ 動作確認**

1. IoT 学習 HAT の白スイッチを押したままにする。

   > 確認: 押している間は赤 LED が点灯し、SSH 画面に `LED点灯` と 1 回表示されれば成功。

2. 白スイッチを離す。

   > 確認: 赤 LED が消灯すれば成功。

3. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。

<br><br>

### 4.3 題材 3 : UART 出力

**① 作るもの**

IoT 学習 HAT の白スイッチを押した回数を開発 PC に表示。

**② 配線**

- 白スイッチは GPIO24 の入力を使う。IoT 学習 HAT が取り付け済みの場合、この題材での追加配線は不要である。<br>
    ![IoT 学習 HAT 題材 3](images/z2_uart_photo.png)

- メス－メスのジャンパワイヤ 2 本を使い、Raspberry Pi Zero W と USB シリアル変換モジュールを [2.1.2 Raspberry Pi と CH340E の接続](#212-raspberry-pi-と-ch340e-の接続) に従って接続する。<br>

    ![物理ピン 8 の TXD から CH340E の RXD へ、物理ピン 6 の GND から CH340E の GND へ接続する配線図](images/z2_no3_uart_photo.png)

    > 注意:
    > ジャンパワイヤを取り付けたり外したりする前に、必ず Raspberry Pi Zero W をシャットダウンする。<br>シャットダウンが完了したら、Raspberry Pi Zero W の電源ケーブルと、CH340E を開発 PC につなぐ USB ケーブルを外してから作業する。


**③ プログラム**

1. 開発 PC の VS Code で、作業フォルダ `pi_zero_w` を開く。
2. VS Code の［新しいファイル］で、`pi_zero_w` の直下に `no3.c` を作成する。
![alt text](images/z2_vscode_create_no3_c.png)

3. `no3.c` に次のコードを記述し保存する。


   ```c
   #define _POSIX_C_SOURCE 200809L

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


**④ ビルドと書込み**

配線を確認した後、Raspberry Pi Zero W の電源ケーブルをつないで起動する。WinSCP で Raspberry Pi Zero W に接続し、Tera Term で SSH 接続する。以下、Tera Term のこのウィンドウを **SSH 画面**と呼ぶ。

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no3.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no3.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ ＆ ドロップする。<br>
  ![alt text](images/z2_winscp_no3_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no3_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no3.c` であることを確認して［はい］をクリックする。<br>
    ![alt text](images/z2_winscp_no3_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no3.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、次のコマンドを実行して作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を次のコマンドを実行して表示する。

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

8. SSH 画面で、次のコマンドを実行して実行ファイル `no3` を起動する。

   ```bash
   ./no3
   ```

**⑤ 動作確認**

　CH340E を USB ケーブルで開発 PC に接続していることを前提とする。

1. Tera Term の SSH 画面と別のウィンドウを1つ開き、[2. シリアルターミナルの使い方](#2-シリアルターミナルの使い方)に従って CH340E の COM ポートを選び、シリアル通信を設定する。<br>以下、このウィンドウを **シリアル受信画面**と呼ぶ。

2. IoT 学習 HAT の白スイッチを数回押す。

   > 確認: SSH 画面、シリアル受信画面に次のような表示がされていれば成功。<br>
   
   | SSH 画面 | シリアル受信画面 |
   |:-:|:-:|
   | ![SSH画面](images/z2_no3_teraterm.png) | ![シリアル受信](images/z2_no3_teraterm_serial.png) |

3. **SSH 画面**で `Ctrl+C` を押してプログラムを終了する。

   > 確認: SSH 画面に `終了` と表示され、コマンド入力待ちに戻れば成功。

<br><br>

### 4.4 題材 4 : タイマ割込み

**① 作るもの**

IoT 学習 HAT の赤 LED が一定の周期で点滅するもの。

**② 配線**

IoT 学習 HAT に搭載されている赤 LED を使用する。赤 LED は GPIO17 に接続されている。IoT 学習 HAT が取り付け済みの場合、この題材での追加配線は不要である。<br>
   ![IoT 学習 HAT の赤 LED と GPIO17（物理ピン 11）](images/z2_led_blink.png)

**③ プログラム**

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


**④ ビルドと書込み**

1. WinSCP の Raspberry Pi Zero W 側で、ホームフォルダにある `pi_zero_w` を開く。

   ![Raspberry Pi Zero W 側の作業フォルダの表示例](images/z2_winscp_pi_pi_zero_w.png)

2. WinSCP の開発 PC 側で、`no4.c` を保存した `pi_zero_w` を開く。

   ![開発 PC 側の作業フォルダの表示例](images/z2_winscp_pc_pi_zero_w.png)

3. 開発 PC 側の `no4.c` を、Raspberry Pi Zero W 側のファイル一覧にドラッグ ＆ ドロップする。<br>
![alt text](images/z2_winscp_no4_drag_and_drop.png)

   > 確認: 次のように転送が完了していれば成功。
  ![alt text](images/z2_winscp_no4_forward_check.png)

   > 注意: 上書きの確認が表示された場合は、対象が `no4.c` であることを確認して［はい］をクリックする。<br>
   ![alt text](images/z2_winscp_no4_overwrite.png)

   <!-- 画像を追加。WinSCP の左右で pi_zero_w を開き、転送した no4.c が見える画面。 -->

4. Tera Term の **SSH 画面**で、次のコマンドを実行して作業フォルダに移動する。

   ```bash
   cd ~/pi_zero_w
   ```

5. 同じ SSH 画面で、次のコマンドを実行してビルドする。

   ```bash
   make
   ```

6. 作業フォルダのファイル一覧を次のコマンドを実行して表示する。

   ```bash
   ls
   ```

   > 確認: ビルドがエラーなく終了し、一覧に拡張子のない実行ファイル `no4` が表示されれば成功。<br>
   ![alt text](images/z2_teratrem_no4.png)

7. SSH 画面で、実行ファイル `no4` を起動する。

   ```bash
   ./no4
   ```

**⑤ 動作確認**

1. IoT 学習 HAT の赤 LED を数秒間観察する。

   > 確認: 約 0.5 秒の点灯と約 0.5 秒の消灯を繰り返し、点灯してから次に点灯するまでが約 1 秒であれば成功。

2. SSH 画面で `Ctrl+C` を押してプログラムを終了する。

   > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。

<br><br>

## 5. コーディング・ビルド・書込み（FreeRTOS）

この手順書で使用する Raspberry Pi Zero W は、Linux が動作するボードである。

そのため、リアルタイム OS である FreeRTOS の導入・設定は行わない。

また、FreeRTOS を使用した複数タスクの実行やタスク間通信についても、この手順書では実施しない。

なお、複数の処理を並行して実行する方法については、Linux の pthread を使用し、第9章「マルチスレッド（pthread）」で記載する。

### 5.1 FreeRTOSの導入・設定

Raspberry Pi Zero W では Linux を使用するため、FreeRTOS の導入・設定は実施しない。

### 5.2 題材 5 : 複数タスク

FreeRTOS を使用しないため、複数タスクの作成・実行は実施しない。

複数の処理を並行して実行する方法については、第9章「マルチスレッド（pthread）」で記載する。

### 5.3 題材 6 : タスク間通信

FreeRTOS を使用しないため、FreeRTOS によるタスク間通信は実施しない。

pthread を使用したスレッド間のデータ共有と排他制御については、第9章「マルチスレッド（pthread）」で記載する。

## 6. デバッグ

この章では、デバッガの起動方法、開始方法、使用方法について記載する。

デバッグとは、プログラムに含まれる不具合（バグ）の原因を調査し、修正する作業である。

プログラムの実行中に処理の流れや変数の値を確認することで、想定どおりに動作していない箇所を特定する。

この手順書では、デバッガとして GDB （GNU Debugger）を使用する。

GDB は、プログラムの実行状態を確認しながらデバッグを行うためのツールである。

ブレークポイントの設定、ステップ実行、変数やメモリの値の確認などを、コマンドで操作できる。

### 6.1 デバッガの接続（配線図・写真）

この節では、GDB の接続方法を記載する。

GDB を使用するために、Raspberry Pi Zero W への SSH 接続と、デバッグ対象プログラムのビルドを行う。

なお、GDB によるデバッグには専用の配線は必要ない。SSH 接続には Tera Term を使用する。

![デバッガの接続](images/z3_GDB接続図.png)

**SSH 接続**

開発 PC から SSH を使用して Raspberry Pi Zero W に接続する。

Tera Term で SSH 接続する方法については、[1 開発環境構築](#1-開発環境構築)の**SSH 接続**を参照する。

**デバッグ対象のディレクトリへ移動**

1. 次のコマンドを実行し、デバッグ対象のソースコードが保存されているディレクトリに移動する。

   ```bash
   cd ディレクトリ名
   ```

**デバッグ用ビルド**

1. 次のコマンドを実行し、ソースコードのビルドを行う。<br>
ソースコードをビルドする方法については、[題材 1](#41-題材 1--led-点滅)の**④ ビルドと書込み**を参照する。

   ```bash
   make
   ```

   > 確認 : ビルド時のオプションに`-g`があることを確認する。

2. 次のコマンドを実行し、ビルド結果を確認する。

   ```bash
   ls
   ```

   > 確認 : コンパイルエラーが発生せず、実行ファイルが作成されれば成功。

   ![デバッグビルド](images/z3_DebugBuld.png)

### 6.2 デバッグの開始

この節では、GDB を起動し、デバッグ対象のプログラムを実行する方法を記載する。

**GDB の起動**

1. 次のコマンドを実行し、GDB を起動する。

   ```bash
   gdb ./実行ファイル名
   ```

2. GDB のコマンド入力画面が表示されることを確認する。

   > 確認 : `(gdb)` と表示されれば成功。

   ![デバッグ開始](images/z3_GdbStart.png)

**プログラムの実行**

次のコマンドを実行し、プログラムを開始する。

   ```gdb
   run
   ```

![デバッグ開始](images/z3_DebugEnd.png)

**デバッグの終了**

次のコマンドを実行し、 GDB を終了する。

   ```gdb
   quit
   ```

![デバッグ終了](images/z3_DebugEnd.png)

### 6.3 ブレークポイント・ステップ実行

この節では、ブレークポイントを設定してプログラムの実行を一時停止し、ステップ実行によって処理の流れを確認する方法を記載する。

**GDB の起動**

[デバッグの開始](#62-デバッグの開始)と同様の手順でデバッガを起動する。


**ブレークポイントを設定**

ブレークポイントは、プログラムの実行を一時停止させる位置を指定する機能である。<br>
GDB でブレークポイントを設定する手順を記載する。

1. 次のコマンドを実行し、デバッグ対象のプログラムに含まれる関数を確認する。

   ```gdb
   info functions
   ```

   ![関数情報](images/z3_DebugInfoFunc.png)

2. 次のコマンドを実行し、指定した関数にブレークポイントを設定する。

   ```gdb
   break 関数名
   ```

3. 次のコマンドを実行し、ブレークポイントが設定されたことを確認する。

   ```gdb
   info breakpoints
   ```

   > 確認 : 指定した関数にブレークポイントが設定されていれば成功。

   ![ブレークポイント情報](images/z3_DebugInfoBreakpoints.png)

**プログラムの実行・停止**

デバッガを起動後にプログラムを実行し、ブレークポイントで停止することを確認する手順を記載する。

1. ブレークポイントを設定後、次のコマンドを実行し、プログラムを開始する。

   ```gdb
   run
   ```

2. プログラムがブレークポイントの位置で停止することを確認する。

   > 確認 : 設定した位置で実行が停止すれば成功。

   ![ブレークポイントでの停止](images/z3_DebugRunToBreakpoints.png)

**ソースコードの確認・ステップ実行**

プログラムがブレークポイントで停止した状態から、ソースコードを確認し、ステップ実行によって処理の流れを確認する手順を記載する。

1. 次のコマンドを実行し、デバッグ対象のソースコードを表示する。

   ```gdb
   list
   ```

2. 次のコマンドを使用して、プログラムを実行する。

| 操作名           | コマンド          | 内容                                                       |
| ---------------- | ----------------- | ---------------------------------------------------------- |
| ステップオーバー | `next`（`n`）     | 次の行へ進む。関数呼び出しがあっても関数の中には入らない。 |
| ステップイン     | `step`（`s`）     | 次の行へ進む。関数呼び出しがある場合は関数の中に入る。     |
| 続行             | `continue`（`c`） | 次のブレークポイントまで実行を再開する。                   |

**ブレークポイントの削除**

GDB でブレークポイントを削除する手順を記載する。

1. 次のコマンドを実行し、設定されたブレークポイントを確認する。

   ```gdb
   info breakpoints
   ```

2. 次のコマンドを実行し、ブレークポイントを削除する。

   ```gdb
   delete ブレークポイント番号
   ```

> 確認 : 指定したブレークポイントが削除されていれば成功。

![ブレークポイントの削除](images/z3_DelBreakpoints.png)

### 6.4 変数・メモリ・レジスタの確認

この節では、プログラムの実行を一時停止した状態で、変数やメモリ、CPU のレジスタに格納されている値を確認する方法を記載する。

#### 6.4.1 変数の確認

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

#### 6.4.2 メモリの確認

`x` コマンドを使用すると、指定したメモリアドレスに格納されているデータを確認できる。

```gdb
x/4xb アドレス
```

変数のアドレスから4バイト分のデータを確認する場合は、次のコマンドを実行する。

```gdb
x/4xb &変数名
```

![メモリ情報](images/z3_DebugInfoMem.png)

指定したメモリアドレスから4バイト分のデータを16進数で表示する。

変数のアドレスを指定する場合は、変数名の前に `&` を付ける。

| 指定      | 内容                 |
| --------- | -------------------- |
| `4`       | 表示するデータの個数。 |
| `x`       | 16進数で表示する。         |
| `b`       | 1バイト単位で表示 する。   |
| `&変数名` | 変数のメモリアドレス。 |

> 注意 : 変数名だけを指定すると、変数の値が表示される。変数自体が格納されているメモリを確認する場合は、`&` を付けてアドレスを指定する。

#### 6.4.3 レジスタの確認

レジスタとは、CPU 内部にある高速な記憶領域であり、演算やデータの受け渡しなどに使用される。

`info registers` コマンドを使用すると、CPU のレジスタに格納されている値を確認できる。

```gdb
info registers
```

![レジスタ情報](images/z3_DebugInfoReg.png)

> 確認 : レジスタ名と格納されている値が表示されれば成功。

> 注意 : 表示されるレジスタの種類はCPUのアーキテクチャによって異なる。

## 7. トラブルシューティング

| 症状 | 原因 | 対処 |
|---|---|---|
| SSH 接続できない | Wi-Fi の SSID やパスワードが正しく設定されていないため。 | Raspberry Pi Imager で Wi-Fi の SSID・パスワードを再設定する。PC とRaspberry Pi Zero Wの両方で、研修用の Wi-Fi の SSID とパスワードを講師から受け取り、そのネットワークを使用する。 |
| ping コマンドでは応答があるが、SSH 接続できない | Raspberry Pi Zero W がネットワークに接続されていても、接続の準備が完了していないため。 | Raspberry Pi Zero Wの起動完了(マイコンボードの緑 LED が完全に点灯するまで)を待ち、再度 SSH 接続する。 |
| SSH 接続先が想定と異なる Raspberry Pi Zero W になる | 複数の Raspberry Pi Zero W に同じホスト名を設定しているため。 | Raspberry Pi Zero W ごとに異なるホスト名を設定する。接続先の IP アドレスやホスト名を確認してから SSH 接続する。 |
| GPIO 制御プログラムをコンパイルすると `fatal error: gpiod.h: No such file or directory` が表示される | libgpiod の開発用ヘッダーファイルがインストールされていないため。 | Raspberry Pi Zero W のターミナルで次のコマンドを実行する。<br>`sudo apt install -y libgpiod-dev`<br>インストール後、再度コンパイルする。 |
| GDB の `info locals` や `info registers` で変数・レジスタを確認できない | プログラムが終了している、または確認対象の処理位置に停止していないため。 | ブレークポイントを設定し、プログラムの実行中に停止させてから確認する。 |
| GPIO 制御プログラムを実行しても LED が点灯しない | 直前に実行した GPIO 操作コマンドが GPIO を使用したままになっている可能性があるため。 | GPIO を操作しているコマンドやプログラムを終了する。改善しない場合は Raspberry Pi Zero W を再起動する。プログラムでは GPIO の使用終了処理を行う。 |
| シリアル接続の Tera Term 画面に何も表示されない | Raspberry Pi Zero W のシリアルポートやシリアルログインが無効になっているため | SSH 接続で Raspberry Pi Zero W に接続し、`sudo raspi-config` を実行する。`Interface Options` → `Serial Port` を選択し、シリアルログインとシリアルポートの設定を有効にする。設定後、Raspberry Pi Zero W を再起動する。 |
| シリアル接続で `login:` は表示されるが、ユーザー名を入力できない | CH340E の TXD を Raspberry Pi Zero W の GPIO15 RXD に接続していないため。 | シリアル接続では Raspberry Pi Zero W から PC への出力のみを使用する。<br>※開発 PC から Raspberry Pi Zero W へは送信しない。 |
| Tera Term で新しい接続を作成すると、シリアルを選択できない | 別のアプリケーションが使用しているため。 | Tera Term の接続をすべて閉じてから再度接続する。 |

## 8. 参考資料

- [Raspberry Pi Zero W 編 手順書づくりの進め方](https://docs.google.com/presentation/d/1WgNLjC4PU39TrkYufSRyvSeDoKYmoDLo2zzhFKbjXnQ/edit?slide=id.p1#slide=id.p1)
- [手順書テンプレートの使い方](https://docs.google.com/presentation/d/1Bl2NqJz9W8lAkm-M4A8aKznSpVRzpFoKyBHCuVhZBM0/edit?usp=drive_link)
- [Raspberry Pi 公式ドキュメント](https://www.raspberrypi.com/)
- [CH340E使用　USBシリアル変換モジュール](https://akizukidenshi.com/goodsaffix/AE-CH340E-TYPEC.pdf?utm_source=chatgpt.com)
- [GDB Documentation](https://www.sourceware.org/gdb/)


## 9. マルチスレッド(pthread)

この章では、pthread を使用したマルチスレッド処理について記載する。

pthreadの基本的な仕組みと関数の使い方を確認し、複数のスレッドで処理を実行するプログラムを作成する。

あわせて、スレッド間のデータ共有と排他制御について学習する。

pthread（POSIX Threads）とは、Linux などの OS でマルチスレッド処理を実現するためのライブラリである。

#### 9.1 プロセスとスレッドの違い

プロセスとは、実行中のプログラムと、その実行に必要なメモリなどの資源を管理する単位である。

スレッドとは、プロセス内で処理を実行する単位である。

1つのプロセス内に複数のスレッドを作成すると、複数の処理を並行して進められる。

同じプロセス内のスレッドはメモリなどの資源を共有するため、スレッド間でデータを共有できる。

ただし、複数のスレッドが同じデータに同時にアクセスすると、意図しない結果になる場合がある。共有データを扱う際は、排他制御が必要になる。

#### 9.2 pthread と FreeRTOS のタスクの違い

pthreadとFreeRTOSのタスクは、どちらも複数の処理を実行するために使用するが、動作環境や管理方法が異なる。

| 項目 | pthread | FreeRTOSのタスク |
| ---- | ---- | ---- |
| 動作環境 | Linux などの OS 上で動作する。 | FreeRTOS 上で動作する。 |
| 処理単位 | スレッド | タスク |
| 管理方法 | OS によってスレッドが管理される。 | FreeRTOS のスケジューラによってタスクが管理される。 |
| 使用例 | Linux 上で複数の処理を実行する。 | 組み込みシステムで複数の処理を実行する。 |

Raspberry Pi Zero W では Linux が動作しているため、この手順書では pthread を使用する。

この手順書では FreeRTOS のタスクは作成せず、pthread で複数の処理を実行して、両者の違いを確認する。

### 9.3 pthread を使用するプログラムの作成

pthread を使用すると、1つのプログラム内に複数のスレッドを作成し、それぞれで処理を実行できる。

この節では、pthread の基本的な関数とプログラムのコンパイル方法を記載する。

#### 9.3.1 pthreadの基本的な関数

pthreadでは、主に次の関数を使用する。

| 関数 | 役割 |
| ---- | ---- |
| `pthread_create()` | 新しいスレッドを作成し、処理を開始する。 |
| `pthread_join()` | 指定したスレッドの終了を待つ。 |
| `pthread_mutex_lock()` | mutex をロックし、共有データへの同時アクセスを防ぐ。 |
| `pthread_mutex_unlock()` | mutex のロックを解除する。 |

#### 9.3.2 pthread と FreeRTOS で使用する関数の違い

FreeRTOS にも pthread と似た目的で使用する関数がある。ただし、機能が完全に一致するわけではない。

| 処理 | pthread | FreeRTOS |
| ---- | ---- | ---- |
| スレッド・タスクの作成 | `pthread_create()` | `xTaskCreate()` |
| スレッドの終了待ち | `pthread_join()` | 直接対応する標準関数はない。 |
| 排他制御 | `pthread_mutex_lock()`、`pthread_mutex_unlock()` | `xSemaphoreTake()`、`xSemaphoreGive()` |

`pthread_join()`は、指定したスレッドが終了するまで待つ関数である。

一方、FreeRTOS の`vTaskDelete()`はタスクを削除する関数であり、`pthread_join()`と同じ機能ではない。

FreeRTOS では、mutex をセマフォの仕組みを利用して扱う。関数名や使用方法は異なるが、共有データへの同時アクセスを防ぐという目的は共通している。

#### 9.3.3 pthread を使用したプログラムの作成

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

    /* スレッドを作成する */
    pthread_create(&thread, NULL, thread_func, NULL);

    /* スレッドの終了を待つ */
    pthread_join(thread, NULL);

    printf("メインスレッドの処理を終了します。\n");

    return 0;
}
```

このプログラムでは、`pthread_create()`で新しいスレッドを作成し、`thread_func()`を実行する。

`pthread_create()`の第3引数には、スレッドで実行する関数を指定する。

その後、`pthread_join()`で作成したスレッドの終了を待つ。

スレッドの作成や終了待ちに失敗した場合は、各関数の戻り値を確認してエラー処理を行う。

#### 9.3.4 コンパイル方法

pthread を使用するプログラムは、コンパイル時に`-pthread`オプションを指定する。

```bash
gcc -g -pthread -o 実行ファイル名 ファイル名.c -lgpiod
```

| オプション | 役割 |
| ---- | ---- |
| `-g` | デバッグ情報を生成する。 |
| `-pthread` | pthread を使用するためのコンパイル・リンク設定を行う。 |
| `-o 実行ファイル名` | 出力する実行ファイル名を指定する。 |

コンパイル後、次のコマンドでプログラムを実行する。

```bash
./実行ファイル名
```

### 9.4 題材 5 : 複数タスク
#### 9.4.1 作るもの
Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。

IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知するとターミナルにテキストを出力する。

#### 9.4.2 配線
IoT 学習 HAT に搭載されている赤 LED、白スイッチを使用する。
| 部品       | GPIO(ピン番号)    |
| ---------- | ----------------- |
| 赤LED      | GPIO17 (11番ピン) |
| 白スイッチ | GPIO24 (18番ピン) |

![題材:5の接続図](images/z2_button_photo.png)

#### 9.4.3 プログラム

##### プログラムの説明

各スレッドの処理は次の通りである。

| スレッド | 処理内容 |
| ---- | ---- |
| スレッド1 | LED を一定間隔で点灯・消灯する。 |
| スレッド2 | スイッチの入力状態を監視する。 |

メインスレッドで2つのスレッドを作成し、各処理を並行して実行する。


##### 処理の流れ

プログラム全体の処理の流れを次に示す。

1. メインスレッドで LED 制御用のスレッドを作成する。
2. メインスレッドでスイッチ入力用のスレッドを作成する。
3. LED 制御用のスレッドで LED の点灯・消灯を繰り返す。
4. スイッチ入力用のスレッドでスイッチの状態を繰り返し確認する。
5. メインスレッドから終了を通知し、`pthread_join()`で各スレッドの終了を待つ。

##### コード

```C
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
        gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
    } else {
        gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
    }

    line_config = gpiod_line_config_new();
    gpiod_line_config_add_line_settings(line_config, &offset, 1, settings);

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

        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_ACTIVE);
        sleep_ms(1 * 1000);

        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);
        sleep_ms(1 * 1000);
    }

    gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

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
    sleep_ms(30 * 1000);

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
```
##### シーケンス図

<details>
<summary>詳細</summary>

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

#### 9.4.4 ビルドと書込み

[題材 1](#1021-題材 1--led-点滅)と同様の手順で題材 5 のソースコードのビルドと書込みを行う。

#### 9.4.5 動作確認

次の動作を確認する。

- LED が一定間隔で点灯・消灯すること。
- LED の点灯・消灯中もスイッチの入力を受け付けること。
- プログラムを終了した際に、各スレッドが終了すること。

### 9.5 題材 6 : タスク間通信

#### 9.5.1 作るもの

Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。

IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知すると LED の点滅間隔を変更する。

#### 9.5.2 配線

IoT 学習 HAT に搭載されている赤 LED、白スイッチを使用する。

| 部品       | GPIO(ピン番号)    |
| ---------- | ----------------- |
| 赤 LED      | GPIO17 (11番ピン) |
| 白スイッチ | GPIO24 (18番ピン) |

![題材:6の接続図](images/z2_button_photo.png)

#### 9.5.3 プログラム

##### プログラムの説明

各スレッドの処理は次の通りである。

| スレッド | 処理内容 |
| ---- | ---- |
| スレッド1 | LED を点灯・消灯する。 |
| スレッド2 | スイッチの入力を監視し、LED の点滅間隔を変更する。 |

スイッチ入力用スレッドが変更した点滅間隔を LED 制御用スレッドが参照し、スレッド間でデータを共有する。

##### 処理の流れ

プログラム全体の処理の流れを次に示す。

1. メインスレッドで共有変数と mutex を初期化する。
2. LED 制御用のスレッドを作成する。
3. スイッチ入力用のスレッドを作成する。
4. LED 制御用のスレッドで共有変数から点滅間隔を取得する。
5. スイッチ入力用のスレッドでスイッチの状態を確認する。
6. スイッチが操作された場合、mutex で排他制御を行い、共有変数の点滅間隔を変更する。
7. メインスレッドから終了を通知し、`pthread_join()`で各スレッドの終了を待つ。

##### コード

```C

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <gpiod.h>

/* GPIO設定 */
#define LED_GPIO       17U
#define SWITCH_GPIO    24U

/* LEDの点滅間隔 */
#define SLOW_INTERVAL  1.0
#define FAST_INTERVAL  0.2

/* スレッド間で共有する情報 */
typedef struct {
    pthread_mutex_t mutex;
    int stop_flag;
    double blink_interval;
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
        gpiod_line_settings_set_output_value(settings, GPIOD_LINE_VALUE_INACTIVE);
    } else {
        gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_DOWN);
    }

    line_config = gpiod_line_config_new();
    gpiod_line_config_add_line_settings(line_config, &offset, 1, settings);

    request = gpiod_chip_request_lines(chip, NULL, line_config);

    gpiod_line_config_free(line_config);
    gpiod_line_settings_free(settings);

    return request;
}

/*
 * 関数名：led_thread
 * 概要  ：指定された間隔でLEDを点滅させる。
 */
static void* led_thread(void* arg)
{
    thread_data_t* data = arg;
    struct gpiod_chip* chip;
    struct gpiod_line_request* request;
    double interval;
    int stop;

    chip = gpiod_chip_open("/dev/gpiochip0");
    request = request_gpio(chip, LED_GPIO, GPIOD_LINE_DIRECTION_OUTPUT);

    while (1) {
        pthread_mutex_lock(&data->mutex);
        stop = data->stop_flag;
        interval = data->blink_interval;
        pthread_mutex_unlock(&data->mutex);

        if (stop) {
            break;
        }

        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_ACTIVE);
        sleep_ms((unsigned int)(interval * 1000));

        gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);
        sleep_ms((unsigned int)(interval * 1000));
    }

    gpiod_line_request_set_value(request, LED_GPIO, GPIOD_LINE_VALUE_INACTIVE);

    gpiod_line_request_release(request);
    gpiod_chip_close(chip);

    return NULL;
}

/* スイッチ入力スレッド */
static void *switch_thread(void *arg)
{
    thread_data_t* data = arg;
    struct gpiod_chip* chip;
    struct gpiod_line_request* request;
    enum gpiod_line_value value;
    double interval;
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
                /* チャタリング対策 */
                sleep_ms(30);
                value = gpiod_line_request_get_value(request, SWITCH_GPIO);

                if (value == GPIOD_LINE_VALUE_ACTIVE) {
                    /* 点滅間隔を切り替える */
                    pthread_mutex_lock(&data->mutex);

                    if (data->blink_interval == SLOW_INTERVAL) {
                        data->blink_interval = FAST_INTERVAL;
                    } else {
                        data->blink_interval = SLOW_INTERVAL;
                    }

                    interval = data->blink_interval;
                    pthread_mutex_unlock(&data->mutex);

                    printf("LED点滅間隔：%.1f秒\n", interval);

                    previous_pressed = 1;
                }
            }
        } else {
            previous_pressed = 0;
        }

        sleep_ms(50);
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
        .stop_flag = 0,
        .blink_interval = SLOW_INTERVAL
    };

    pthread_create(&led_id, NULL, led_thread, &data);
    pthread_create(&switch_id, NULL, switch_thread, &data);

    printf("30秒間、並行処理を実行します。\n");
    sleep_ms(30 * 1000);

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
```
##### シーケンス図
<details>

<summary></summary>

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
<br>

##### スレッド間のデータ共有

同じプロセス内のスレッドはメモリを共有するため、複数のスレッドから同じ変数にアクセスできる。

このプログラムでは、LED の点滅間隔を共有変数として管理する。

| 共有変数 | 役割 |
| ---- | ---- |
| LED の点滅間隔 | LED 制御用スレッドが点滅間隔を参照し、スイッチ入力用スレッドが値を変更する。 |

複数のスレッドから同じ変数にアクセスすると、読み書きが競合する可能性がある。

そのため、共有変数にアクセスする際には排他制御を行う。

##### 排他制御

排他制御とは、複数のスレッドが共有データに同時にアクセスしないようにする仕組みである。

pthread では、mutex を使用して排他制御を行う。

| 関数 | 役割 |
| ---- | ---- |
| `pthread_mutex_lock()` | mutex をロックし、共有データへのアクセスを開始する。 |
| `pthread_mutex_unlock()` | mutex のロックを解除する。 |

共有変数を読み書きする際は、次の順番で処理する。

1. `pthread_mutex_lock()`で mutex をロックする。
2. 共有変数の値を読み取る、または変更する。
3. `pthread_mutex_unlock()`で mutex のロックを解除する。

これにより、共有変数への同時アクセスを防ぐことができる。

#### 9.5.4 ビルドと書込み

[題材 1](#1021-題材 1--led-点滅)と同様の手順で題材 6 のソースコードのビルドと書込みを行う。

#### 9.5.5 動作確認

次の動作を確認する。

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
| `info threads` | スレッドの一覧を表示する。 |
| `thread 2` | スレッドIDが2のスレッドに切り替える。 |
| `thread apply all bt` | すべてのスレッドのバックトレースを表示する。 |
| `break 関数名` | 指定した関数にブレークポイントを設定する。 |
| `continue` | 次のブレークポイントまで実行する。 |

#### 動作確認

次の操作を行い、マルチスレッドのデバッグ方法を確認する。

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

この章では、第4, 9章で C 言語により実装した各題材を Python で実装する。

### 10.1 準備

ここでは、課題を達成するのに必要な Python の環境確認と外部ライブラリの導入、プロジェクト作成、プログラムの実行とデバッグを行う。

#### 10.1.1 Python と外部ライブラリの確認・インストール

前提条件として研修で使用する Python のバージョンは次の通りとなる。
`Python 3.13.x`

TeraTerm 経由で SSH 接続した Raspberry Pi Zero W 上で次のコマンドを実行する。

```bash
python --version
```

![pythonバージョン確認](images/python_version.png)
> 確認: 上記実行結果のようにPython <バージョン> と表示されていれば、問題なし。

##### 外部ライブラリのインストール

**・gpiozero** : Raspberry Pi 上のGPIO(I/Oポート)を制御する為に必要なライブラリ<br>
**・serial** : Python でシリアル通信を行うのに必要なライブラリ<br>

ライブラリをインストールする為に、Raspberry Pi 上で次のコマンドを実行する。

```bash
sudo apt install -y python3-gpiozero python3-serial
```

![ライブラリインストール](images/library.png)
> 確認: 実行結果のようにエラーが表示されず、実行結果が表示されていれば、問題なし。

##### プロジェクトの作成

この節では、Python によるプログラム開発に必要なファイルを整理・管理し、Raspberry Pi Zero W へ転送して実行しやすい状態にすることを目的として、新規プロジェクトを作成する。

Python におけるプロジェクトの作成とは、開発 PC に作業フォルダを作成し、その中に Python のソースコード（`.py`）を配置するまでのことである。

- 1 [3.1新規プロジェクトの作成 - 開発 PCに作業フォルダを作成する](#31-新規プロジェクトの作成)と同じ手順を実施し、開発 PCに新規プロジェクトを作成する。
<br>
- 2 ここでは、Python というフォルダをプロジェクト名とした。
このフォルダに、Python のソースコードを置く。

![プロジェクト作成_python](images/python_project.png)

#### 10.1.2 サンプルプログラムの実行

[IOT教材HATのサンプルプログラム](https://akizukidenshi.com/goodsaffix/lhat5_20240520.zip)をダウンロードし、ZIPファイルを解凍する。
解凍したフォルダ```lhat5_20240520\lhat5```を
WinSCP を使い Raspberry Pi へ転送する。
![winscp転送](images/sample_tensou.png)

>確認:次のPythonファイルが存在することを確認する
> - buzzer5.py (ブザーのテスト)
> - lcdtest5.py ( LCD のテスト ※同一ディレクトリにdisplay.pyが入ってないと動かないので確認すること)
> - display.py (lcdを制御するために必要なPythonライブラリ集)
> - ledtest5.py ( LED のテスト)
> - sw1test5.py ( SW1 ※白スイッチのテスト)

![winscp転送_確認](images/sample_tensou_confirm.png)

転送が完了したら、Raspberry Pi 上で次のコマンドを実行する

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

#### 10.1.3 Python プログラムのデバッグ

Python のプログラムをデバッグするためには手段が大きく二つに分かれている。

- Python のデバッグ機能である pbd を使う
- print() のログ出力を使ったデバッグ。

ここでは、pbd 機能を使って Python のデバッグを実施することを示す。

1. 次のコマンドを実行して pdb を起動する。

```bash
python -m pdb sw1test5.py
```

2. pdb のコマンド入力画面が表示されることを確認する。
>確認 : ```(Pdb)```と表示されれば成功。

![pdb起動](images/pdb_launch.png)

##### プログラムの実行

1. 次のコマンドを実行してプログラムを開始する。

```bash
r
```

2. プログラムが最後まで実行されることを確認する。

![pdb実行](images/pdb_run.png)
>確認 : sys.exit()が表示され、プログラムが正常に停止したことを確認できれば成功。

3. デバッグの終了
次のコマンドを実施してpdbを終了する。

```bash
q
```

##### ブレークポイントの設定

pdb のデバッグでは、デバッグ対象の Python ソースコードに 関数 ```breakpoint()``` を追加し、ブレークポイントを設定する。

- 1 次のプログラムと同様に breakpoint() を設定する。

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

- 2 設定が完了した後、次のコマンドを実行する。

```bash
python -m pdb sw1test5.py
```

- 3 pdb のコマンド入力画面が表示されることを確認する

- 次のコマンドを実行してプログラムを開始する。

```bash
r
``` 

![デバッグ](images/pdb_breakpoint.png)

> 確認:
> ```->breakpoint()```
> と表示され、ブレークポイントで停止できていることを確認する。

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

### 10.2 Python での実装と実行

ここでは、第4,9章で C 言語を使用して書かれたプログラムを Python で実装し、実行する。
題材は次に示す。

- **題材 1 :** LED 点滅
- **題材 2 :** ボタン入力
- **題材 3 :** UART 出力
- **題材 4 :** タイマ割込み
- **題材 5 :** 複数タスク
- **題材 6 :** タスク間通信

C 言語で作成したプログラム同様、開発 PC 上でプログラムを作成し、SCP(WinSCP) を使用してRaspberry Pi 上へ転送。 Raspberry Pi OS 上でプログラムを実行する流れとなっている。

#### 10.2.1 題材 1 : LED 点滅

- **①作るもの :** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 0.5 秒ずつ点灯と消灯を繰り返す。
- **②配線 :** [4.1 題材 1 : LED 点滅](#41-題材-1-led-点滅)を参考にすること。
- **③プログラム :**

1. 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
2. 作業フォルダ ```python``` 内に、ソースファイル ```no1.py``` を作成する。

![デバッグ](images/no1_python.png)

3. ```no1.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

- ```from gpiozero import LED``` LED を扱う為の機能を```gpiozero```から読み込む。
- ```LED(17)``` 赤LED の BCM 番号を指定。
- ```<var>.on()``` LED のオン
- ```<var>.off()``` LED のオフ
- ```.close()``` 使い終わった GPIO リソースを解放する。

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

    - 1 WinSCP上でソースコードを Raspberry Pi 上の任意のディレクトリに転送する。

    ![No1_転送](images/no1_tensou.png)

    - 2 Raspberry Pi 上のディレクトリで実行。
    
    ```bash
    python no1.py
    ```

- **⑤動作確認:**

   > 確認:IoT 学習 HAT の赤 LED が約 0.5 秒ずつ点灯と消灯を繰り返すことを確認したら成功。

   動作を停止する場合は、Tera Term の SSH 画面で `Ctrl+C` を入力する。

   > 確認: 赤 LED が消灯し、Tera Term の SSH 画面がコマンド入力待ちに戻れば成功。

    ![題材 1_動作結果](images/no1_result.png)

#### 10.2.2 題材 2 : ボタン入力

- **①作るもの:** IoT 学習 HAT の白スイッチを押している間だけ赤 LED が点灯し、スイッチを離すと消灯する。
- **②配線 :** [4.2 題材 2 : ボタン入力](#42-題材-2-ボタン入力)を参考にすること。
- **③プログラム :**

    - 1 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
    - 2 作業フォルダ ```python``` 内に、ソースファイル ```no2.py``` を作成する。
    - 3 ```no2.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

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

- **④実行:** [題材 1](#1021-題材 1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて次のコマンドを実行する

```bash
python no2.py
```

- **⑤動作確認:**

    - 1 HAT の白スイッチ（SW1）を押したままにする。

        > 確認: 押している間は赤 LED が点灯し、SSH 画面に `LED点灯` と 1 回表示されれば成功。

    - 2 白スイッチを離す。

        > 確認: 赤 LED が消灯すれば成功。

        ![題材 2_動作結果](images/no2_result0.png)

    - 3 SSH 画面で `Ctrl+C` を押してプログラムを終了する。

        > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。
        
        ![題材 2_動作結果](images/no2_result2.png)

#### 10.2.3 題材 3 : UART 出力

- **①作るもの:** IoT 学習 HAT の白スイッチを 1 回押すごとに、Raspberry Pi Zero W が押した回数を UART で送信する。開発 PC のシリアル受信画面には `Count:1`、`Count:2` の順に表示される。
- **②配線:** [4.3 題材 3 : UART 出力](#43-題材-3-uart-出力)を参考にすること。
- **③プログラム:**

    - 1 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
    - 2 作業フォルダ ```python``` 内に、ソースファイル ```no3.py``` を作成する。
    - 3 ```no3.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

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

- **④実行:** [題材 1](#1021-題材 1--led-点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi 上にて次のコマンドを実行する

    ```bash
    python no3.py
    ```

- **⑤動作確認:**

    - 1 CH340E を USB ケーブルで開発 PC に接続する。Tera Term の別ウィンドウを開き、第 2 章に従って CH340E の COM ポートを選び、シリアル通信を設定する。以下、このウィンドウを **シリアル受信画面**と呼ぶ。

    - 2 HAT の白スイッチ（SW1）を押したままにする。

        > 確認: SSH 画面に `ボタン押下検知`、シリアル受信画面に `Count:1` と表示されれば成功。

        ![題材 3_動作結果](images/no3_result1.png)

    - 3 白スイッチを離す。
    - 4 もう一度、白スイッチを押す。

        > 確認: シリアル受信画面に次の行が順に表示されれば成功。
        >```
        >Count:1
        >Count:2
        >```

    - 5 **SSH 画面**で `Ctrl+C` を押してプログラムを終了する。

        > 確認: SSH 画面に `終了` と表示され、コマンド入力待ちに戻れば成功。

        ![題材 3_動作結果2](images/no3_result2.png)

#### 10.2.4 題材 4 : タイマ割込み

- **①作るもの:** Raspberry Pi Zero W が Linux の周期タイマ（`timerfd`）から 0.5 秒ごとに通知を受け取り、IoT 学習 HAT の赤 LED の点灯と消灯を切り替える。
- **②配線:** [4.4 題材 4 : タイマ割込み](#44-題材-4-タイマ割込み)を参考にすること。
- **③プログラム:**

    - 1 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
    - 2 作業フォルダ ```python``` 内に、ソースファイル ```no4.py``` を作成する。
    - 3 ```no4.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

        - **`from gpiozero import LED`**：LED を制御するための `LED` クラスを読み込む。<br>`led.value` に `True` / `False` を代入して点灯・消灯を切り替えることもできる。
        - **`os.timerfd_create()` / `os.timerfd_settime()`**：一定周期のタイマを作成する<br>開始までの待ち時間（`initial`）と繰り返し周期（`interval`）を設定する。
        - **`os.read()` / `struct.unpack()`**：タイマの通知を `os.read()` で受け取る<br>バイト列を `struct.unpack("Q", buf)[0]` で数値に変換して周期経過を判定する。
        - **終了処理（`close()`）**：`Ctrl+C`（`KeyboardInterrupt`）で停止したときに、GPIOリソース（`led.close()`）を解放して終了する（C 言語の終了・解放処理と対応）。<br>別スレッドで動かす場合は `pthread` ではなく `threading` の利用を検討する。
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

- **④実行:** [題材 1](#1021-題材 1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて次のコマンドを実行する

```bash
python no4.py
```

- **⑤動作確認:**

    - 1 HAT の赤 LED を数秒間観察する。

        > 確認: 約 0.5 秒の点灯と約 0.5 秒の消灯を繰り返し、点灯してから次に点灯するまでが約 1 秒であれば成功。

    - 2 SSH 画面で `Ctrl+C` を押してプログラムを終了する。

        > 確認: 赤 LED が消灯し、SSH 画面がコマンド入力待ちに戻れば成功。
        
        ![題材 4_動作結果](images/no4_result.png)

#### 10.2.5 題材 5 : 複数タスク

- **①作るもの:** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。<br>IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知するとターミナルにテキストを出力する。
- **②配線:** [9.3 題材 5 : 複数タスク](#93-題材 5複数タスク)を参考にすること。
- **③プログラム:**

    - 1 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
    - 2 作業フォルダ ```python``` 内に、ソースファイル ```no5.py``` を作成する。
    - 3 ```no5.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

        - **`from gpiozero import LED, Button`**：赤LED（BCM 17）と白スイッチ（BCM 24、`pull_up=False`）を操作するためのクラスを読み込む。
        - **`threading.Thread`**：スイッチ監視とLED点滅を別々のスレッドで動かす（C 言語の `pthread` に対応）。`.start()` で開始し、終了時は `.join()` でスレッドの終了を待つ。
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
<summary>題材 5のシーケンス図(Python版)</summary>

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

- **④実行:** [題材 1](#1021-題材 1--led-点滅)と同様にプログラムを Raspberry Pi 上に転送し、Raspberry Pi 上にて次のコマンドを実行する

    ```bash
    python no5.py
    ```

- **⑤動作確認:**

    > 確認 : <br> ・LED が一定間隔で点灯・消灯すること。<br> ・LED の点灯・消灯中もスイッチの入力を受け付けること。<br>・プログラムを終了した際に、各スレッドが終了すること。

    ![題材 5_動作結果](images/no5_result.png)

#### 10.2.6 題材 6 : タスク間通信

- **①作るもの:** Raspberry Pi Zero W でプログラムを実行すると、IoT 学習 HAT の赤 LED が 1 秒ずつ点灯と消灯を繰り返す。<br>IoT 学習 HAT の白スイッチの入力状態を監視し、スイッチ押下を検知すると LED の点滅間隔を変更する。
- **②配線:** [9.4 題材 6 : 複数タスク](#94-題材 6タスク間通信)を参考にすること。
- **③プログラム:**

    - 1 開発 PC の VS Code で、作業フォルダ ```python``` を開く。
    - 2 作業フォルダ ```python``` 内に、ソースファイル ```no6.py``` を作成する。
    - 3 ```no6.py``` にサンプルプログラムの内容と次のヒントを基に実装する。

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
    <summary>題材 6のシーケンス図(Python版)</summary>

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

- **④実行:** [題材 1](#1021-題材 1--led-点滅)と同様にプログラムをRaspberry Pi上に転送し、Raspberry Pi上にて次のコマンドを実行する

```bash
python no6.py
```

- **⑤動作確認:**

    > 確認:
    > - LEDが点滅すること。
    > - 白スイッチを操作するとLEDの点滅速度が切り替わること。
    > - スイッチの操作を繰り返しても正常に動作すること。

    ![題材 6_動作結果](images/no6_result.png)

### 10.3 C 言語との違い

この章で実装した題材を通して確認できる、C 言語 と Python の主な違いは次のとおりである。

| **C 言語** | **Python** |
| --- | --- |
| GCC や GDB などの開発ツールを導入し、ソースコードをコンパイルしてから実行する必要がある。 | Python は Raspberry Pi OS にインタプリタと標準デバッガ（`pdb`）が最初から含まれており、コンパイルを行わずにスクリプトをそのまま実行できる（ GPIO やシリアル通信を行う場合のみ、必要なライブラリを追加する）。|
| GDB では変数に加えてメモリアドレスや CPUレジスタ の値まで確認できる。 | `pdb`ではメモリやレジスタを直接参照することはできず、主に処理の流れや変数の値を確認するために使用する。 |
| 初期化やリソース解放・排他制御などの前処理・後処理を明示的に記述する必要があり、コード量が増えやすい。 | `gpiozero` や標準ライブラリ（`threading`、`queue` など）を利用することで、GPIO の初期化・解放やスレッド間の排他制御を簡潔に記述でき、C 言語に比べてコードの行数を抑えて実装できる。 |

---

Python の特徴として、**ビルド不要で実行・デバッグを開始できる** **デバッガで確認できる範囲が異なる** **少ないコード量で実装できる**ことが挙げられる。
