# SFC／SNESコントローラーの導入

## 対応機器と配布ファイル

純正の有線SFC／SNESコントローラーをUIAPduino Pro Micro CH32V003 V1.4に接続します。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

[v2.1.0の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.1.0)から `uiap-gamepads-v2.1.0.zip` を取得します。 SFC用の `sfc-install.bin` と `sfc-update.bin` を使います。

## 配線

USBを抜いて作業します。コントローラー側の信号は基板上の表示や導通で確認してください。

| コントローラー側の信号 | UIAPduino基板上の表示 | 備考 |
| --- | --- | --- |
| VCC | 5V | 基板は初期5 V設定 |
| GND | GND | 共通GND |
| CLOCK | 7 | UIAPduinoから出力 |
| LATCH | 8 | UIAPduinoから出力 |
| DATA | 9 | コントローラーから入力 |

左右の「7」「8」「9」は、同じ番号同士が基板内部でつながっています。線色の実測例はSFC配線表を参照してください。[SFC配線表](wiring.md#接続表)・[UIAPduino V1.4のピン配置図](https://www.uiap.jp/img/UIAPduino-Pro-Micro-CH32V003-V1dot4-Pinout-Diagram-s.avif)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。チェックサムを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外し、書き込む基板1枚だけをMacに接続します。基板のRESETを先に押したままUSBを挿し、挿した直後に離します。Macに `32V003` が現れたら、次のコマンドを実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller sfc
```

書き込みと照合が終わったら、USBを抜いてコントローラーを配線します。

## 次回からの更新

コントローラーを配線したまま、A＋B＋STARTだけを先に押してMacへUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller sfc
```

書き込みと照合が終わってもゲームパッドが自動で現れない場合は、全ボタンを離してUSBを挿し直します。

## iPhone・Deltaで使う

全ボタンを離し、基板のRESETを押さずにiPhoneへUSB接続します。Deltaの **Settings → Controllers → Player 1** で `SNES Switch Wired` を選びます。

公開テスターを開き、物理Aを押して離します。十字キーを含む12入力を確認できます。[入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/sfc/)

旧版のUSBキーボードを使う場合は、[旧キーボード版の導入手順](getting-started-keyboard.md)を参照してください。
