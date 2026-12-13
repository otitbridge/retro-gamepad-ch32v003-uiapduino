# ファミコンコントローラーの導入

## 対応機器と配布ファイル

純正の有線ファミコン1P・2PコントローラーをUIAPduino Pro Micro CH32V003 V1.4に接続します。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

[v2.3.0プレビューの配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.3.0)から配布ZIPを取得します。 1Pは `famicom-install.bin` と `famicom-update.bin`、2Pは `famicom-mic-l3-install.bin` と `famicom-mic-l3-update.bin` を使います。

## 配線

USBを抜いて作業し、基板上の表示や導通で各信号を確認します。コントローラー1台につき基板を1枚使います。

| コントローラー側の信号 | UIAPduino基板上の表示 | 備考 |
| --- | --- | --- |
| VCC | 5V | 基板は初期5 V設定 |
| GND | GND | 共通GND |
| CLOCK | 7 | UIAPduinoから出力 |
| LATCH | 8 | UIAPduinoから出力 |
| DATA | 9 | コントローラーから入力 |
| マイク信号（2Pのみ） | A1 | 22 kΩを2本使って分圧 |

実機で茶色だったマイク信号線と「A1」の間に22 kΩ、「A1」とGNDの間に22 kΩを入れます。共通GNDを使います。

```text
MIC OUT ── 22 kΩ ──┬── A1
                    └── 22 kΩ ── GND
```

[2Pマイクの検証記録](development/famicom-mic-probe.md)・[UIAPduino V1.4のピン配置図](https://www.uiap.jp/img/UIAPduino-Pro-Micro-CH32V003-V1dot4-Pinout-Diagram-s.avif)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。チェックサムを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外し、書き込む基板1枚だけをMacに接続します。基板のRESETを先に押したままUSBを挿し、挿した直後に離します。Macに `32V003` が現れたら、次のコマンドを実行します。

**1P用**

```sh
python3 scripts/flash_n64_usb_update.py install --controller famicom
```

**2P用**

```sh
python3 scripts/flash_n64_usb_update.py install --controller famicom-mic-l3
```

書き込みと照合が終わったら、USBを抜いてコントローラーを配線します。

## 次回からの更新

コントローラーを配線したまま、1PはA＋B＋START、2PはA＋Bだけを先に押してMacへUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら、対象のコマンドを実行します。

**1P用**

```sh
python3 scripts/flash_n64_usb_update.py update --controller famicom
```

**2P用**

```sh
python3 scripts/flash_n64_usb_update.py update --controller famicom-mic-l3
```

A＋B更新に対応する前の2P試験版から移行するときは、RESETを使って初回導入の手順を実行します。2Pのボタン操作による更新・復帰は実機確認済みです。1Pは初回書き込みとMacでの通常起動を確認済みです。A＋B＋STARTによる更新は再配線後に確認します。

書き込みと照合が終わってもゲームパッドが自動で現れない場合は、全ボタンを離してUSBを挿し直します。

## iPhone・Deltaで使う

全ボタンを離し、基板のRESETを押さずにiPhoneへUSB接続します。Deltaの **Settings → Controllers → Player 1** で `Famicom Wired` を選びます。

2台を使う場合はPlayer 1とPlayer 2にそれぞれ割り当てます。同じiPhoneのDeltaで独立して操作できることを確認済みです。

公開テスターを開き、物理Aを押して離します。1P・2Pのボタン入力と2Pのマイクの反応を確認できます。[入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/famicom/)

2Pのマイクは発声をL3として送り、RetroArchではボタン14として検出されました。周囲の音で短い入力が出る場合があります。Nestopia UEでのゲーム内動作は未確認です。
