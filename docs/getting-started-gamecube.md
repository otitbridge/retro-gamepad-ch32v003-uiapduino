# ゲームキューブコントローラーの導入

## 対応機器と配布ファイル

純正の有線ゲームキューブコントローラーをUIAPduino Pro Micro CH32V003 V1.4に接続します。書き込みにはMac、Python 3、データ通信対応のUSBケーブルを使います。

[v2.4.0の配布ページ](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.4.0)から配布ZIPを取得します。 `gamecube-install.bin` と `gamecube-update.bin` を使います。

## 配線

USBを抜いて作業します。GC側の端子番号は、ゲームキューブ本体のソケットを正面から見た資料に従います。線色は個体やケーブルによって異なるため、通電前に導通で確認してください。

| コントローラー側の信号 | UIAPduino基板上の表示 | 備考 |
| --- | --- | --- |
| モーター用5 V（1番） | 未接続 | 振動は保留 |
| Joybus DATA（2番） | 7 | 3V3との間に1 kΩ |
| GND（3・4番） | GND | 共通GND |
| 未使用（5番） | 未接続 | — |
| ロジック電源（6番） | 3V3 | 3.3 V出力 |
| シールド／GND（7番） | GND | 共通GND |

SFC・ファミコン用ファームが入っている基板は端子「7」をCLOCK出力に使うため、コントローラーを外してGC版を先に書き込んでください。[GC端子図](https://osak.jp/hardware/gc-control_ja.html#コネクタのピン配置)・[UIAPduino V1.4のピン配置図](https://www.uiap.jp/img/UIAPduino-Pro-Micro-CH32V003-V1dot4-Pinout-Diagram-s.avif)

## 初回導入

配布ZIPを展開し、そのフォルダーをターミナルで開きます。チェックサムを照合し、書き込みツールを用意します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

コントローラーを外し、書き込む基板1枚だけをMacに接続します。基板のRESETを先に押したままUSBを挿し、挿した直後に離します。Macに `32V003` が現れたら、次のコマンドを実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller gamecube
```

書き込みと照合が終わったら、USBを抜いてコントローラーを配線します。

## 次回からの更新

コントローラーを配線したまま、A＋B＋STARTだけを先に押してMacへUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller gamecube
```

更新非対応の試験版から移行するときは、RESETを使って初回導入の手順を実行します。

書き込みと照合が終わってもゲームパッドが自動で現れない場合は、全ボタンを離してUSBを挿し直します。

## iPhone・Deltaで使う

全ボタンを離し、両スティックを中央に置いて、基板のRESETを押さずにiPhoneへUSB接続します。Deltaの **Settings → Controllers → Player 1** で `GameCube Wired` を選びます。

公開テスターを開き、物理Aを押して離します。12入力、メインスティックとCスティック、L・Rの押し込み量を確認できます。[入力テスター](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/gamecube/)

DeltaのN64版『スマブラ』では、L・Rがクリック前からガードに反応することを確認済みです。
