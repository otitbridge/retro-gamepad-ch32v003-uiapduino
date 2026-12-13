# Wiiクラシックコントローラーの導入

## 対応機器と配布ファイル

初代Wiiクラシックコントローラー（RVL-005）をUIAPduino Pro Micro CH32V003 V1.4に接続します。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

[v2.2.0の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.2.0)から配布ZIPを取得します。 `wii-install.bin` と `wii-update.bin` を使います。

## 配線

USBを抜いて作業します。切断したケーブルを使う場合は、プラグ接点との導通や基板上の表示で信号を特定してください。芯線の色はケーブルによって異なります。

| コントローラー側の信号 | UIAPduino基板上の表示 | 備考 |
| --- | --- | --- |
| 電源 | 3V3 | 3.3 V出力 |
| GND | GND | 共通GND |
| SDA | 3 | I²Cデータ |
| SCL | 4 | I²Cクロック |

Wii側の電源とI²Cのプルアップ先は3.3 Vです。USBを挿す前に電源・GNDの取り違えや短絡がないことを確認してください。[UIAPduino V1.4のピン配置図](https://www.uiap.jp/img/UIAPduino-Pro-Micro-CH32V003-V1dot4-Pinout-Diagram-s.avif)・[UIAPduino V1.4回路図](https://www.uiap.jp/doc/UIAPduino-Pro-Micro-CH32V003-V1dot4-sch.pdf)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。チェックサムを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外し、書き込む基板1枚だけをMacに接続します。基板のRESETを先に押したままUSBを挿し、挿した直後に離します。Macに `32V003` が現れたら、次のコマンドを実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller wii
```

書き込みと照合が終わったら、USBを抜いてコントローラーを配線します。

## 次回からの更新

コントローラーを配線したまま、A＋B＋「＋」だけを先に押してMacへUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller wii
```

A＋B＋「−」を使う旧開発版から移行する場合は、旧版の3ボタンで更新待機に入ります。

書き込みと照合が終わってもゲームパッドが自動で現れない場合は、全ボタンを離してUSBを挿し直します。

## iPhone・Deltaで使う

全ボタンを離し、基板のRESETを押さずにiPhoneへUSB接続します。Deltaの **Settings → Controllers → Player 1** で `Wii Classic Wired` を選びます。

公開テスターを開き、物理Aを押して離します。左右スティックとA・B・X・Y・L・R・ZL・ZR・「−」「＋」・十字キー4方向を確認できます。[入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/wii/)

L・Rは奥まで押したときに反応します。「−」は右スティック押し込みとして送ります。正面HOMEはMacの診断用です。
