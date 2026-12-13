# Nintendo 64コントローラーの導入

## 対応機器と配布ファイル

純正の有線N64コントローラーをUIAPduino Pro Micro CH32V003 V1.4に接続します。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

[v2.1.0の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.1.0)から `uiap-gamepads-v2.1.0.zip` を取得します。 N64用の `n64-install.bin` と `n64-update.bin` を使います。

## 配線

USBを抜いて作業します。SFC・ファミコン用ファームが入っている基板は端子「7」をCLOCK出力に使うため、コントローラーを外してN64版を先に書き込んでください。

| コントローラー側の信号 | UIAPduino基板上の表示 | 備考 |
| --- | --- | --- |
| 電源 | 3V3 | 3.3 V出力 |
| GND | GND | 共通GND |
| Joybus DATA | 7 | N64コネクターの中央端子 |

DATAと3V3の間に **1 kΩ** を入れます。[N64版の開発記録](development/n64-joybus.md#配線)・[UIAPduino V1.4のピン配置図](https://www.uiap.jp/img/UIAPduino-Pro-Micro-CH32V003-V1dot4-Pinout-Diagram-s.avif)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。チェックサムを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外し、書き込む基板1枚だけをMacに接続します。基板のRESETを先に押したままUSBを挿し、挿した直後に離します。Macに `32V003` が現れたら、次のコマンドを実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller n64
```

書き込みと照合が終わったら、USBを抜いてコントローラーを配線します。

## 次回からの更新

コントローラーを配線したまま、A＋B＋STARTだけを先に押してMacへUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller n64
```

書き込みと照合が終わってもゲームパッドが自動で現れない場合は、全ボタンを離してUSBを挿し直します。

## iPhone・Deltaで使う

全ボタンを離し、3Dスティックを中央に置いて、基板のRESETを押さずにiPhoneへUSB接続します。Deltaの **Settings → Controllers → Player 1** で `N64 Switch Wired` を選びます。

公開テスターを開き、物理Aを押して離します。14ボタンと3Dスティックの傾きを確認できます。[入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/n64/)

DeltaのN64標準割り当てでは、3Dスティックは左スティック、黄色のCボタン4方向は右スティックの各方向として届きます。
