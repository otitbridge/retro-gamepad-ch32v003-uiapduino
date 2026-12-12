# Wiiクラシックコントローラーの導入

対象はUIAPduino Pro Micro CH32V003 V1.4と、初代Wiiクラシックコントローラー（RVL-005）です。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

## 配線

USBを抜いた状態で、コントローラーの4線を確認します。切断したケーブルを使う場合は、プラグ接点との導通や基板上の表示で信号を特定してください。芯線の色はケーブルによって異なります。

| Wii側 | UIAPduino V1.4 |
| --- | --- |
| 電源 | **3.3V** |
| GND | GND |
| SDA | D3（PC1） |
| SCL | D4（PC2） |

Wii側の電源とI²Cのプルアップ先は3.3Vです。USBを挿す前に電源・GNDの取り違えや短絡がないことを確認してください。[UIAPduino V1.4回路図](https://www.uiap.jp/doc/UIAPduino-Pro-Micro-CH32V003-V1dot4-sch.pdf)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。BINを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外したUIAPduinoのRESETを押しながらMacへUSBを挿し、直後にRESETを離します。Macに `32V003` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller wii
```

照合が終わったらUSBを抜いてWiiコントローラーを配線します。iPhoneへ通常接続し、Deltaのコントローラー設定から `Wii Classic Wired` を選びます。

## 次回からの更新

Wiiコントローラーを配線したまま、A＋B＋「＋」だけを先に押してMacへUSBを挿します。約3秒保持して離し、Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller wii
```

更新用の `wii-update.bin` はゲームパッド領域に書き込まれ、照合後に `Wii Classic Wired` が起動します。旧開発版からの移行時は、基板に入っている版の更新操作を使います。A＋B＋「−」を使う旧開発版では、その3ボタンで更新待機に入ってください。

## 入力

ブラウザのWii入力テストでは、左右スティックの4軸と、A・B・X・Y・L・R・ZL・ZR・「−」「＋」・十字キー4方向の押下と解放を確認できます。L・Rは奥まで押したときに反応します。正面HOMEはMacの診断用です。

「−」は右スティック押し込みとして送ります。Deltaでの用途はゲーム機種と設定に応じて決まります。
