# ゲームキューブコントローラーの導入

純正の有線ゲームキューブコントローラーとUIAPduino Pro Micro CH32V003 V1.4を使います。Macから書き込み、iPhoneのDeltaでは `GameCube Wired` を選びます。振動は保留です。

## 配線

USBを抜いて作業します。GC側の端子番号は、ゲームキューブ本体のソケットを正面から見た資料に従います。ケーブルの色は個体や延長ケーブルによって異なるため、通電前に導通で確認してください。

| GC側の端子 | 信号 | UIAPduino V1.4 |
| --- | --- | --- |
| 1 | モーター用5 V | 未接続 |
| 2 | Joybus DATA | D7（PC5） |
| 3・4 | GND | GND |
| 5 | 未使用 | 未接続 |
| 6 | ロジック電源 | 3.3 V出力端子 |
| 7 | シールド／GND | GND |

DATAと3.3 Vの間に **1 kΩ** を入れます。SFC・ファミコン用ファームはD7をCLOCK出力にするため、その基板を流用する場合はGCをつなぐ前に書き込みます。

[GC端子図](https://osak.jp/hardware/gc-control_ja.html#コネクタのピン配置)・[UIAPduino V1.4回路図](https://www.uiap.jp/doc/UIAPduino-Pro-Micro-CH32V003-V1dot4-sch.pdf)

## 初回導入

Macで配布ZIPを展開し、そのフォルダーで以下を実行します。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

書き込む基板1枚だけを、RESETを先に押したままMacへUSB接続します。挿した直後にRESETを離し、Macに `32V003` が現れたら次を実行します。

```sh
python3 scripts/flash_n64_usb_update.py install --controller gamecube
```

照合完了後にUSBを抜き、GCを配線してから通常接続します。

## 次回からの更新

A＋B＋STARTだけを押したままMacにUSB接続し、約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら実行します。

```sh
python3 scripts/flash_n64_usb_update.py update --controller gamecube
```

書き込み後に `GameCube Wired` が自動で現れない場合は、全ボタンを離した状態でUSBを挿し直します。更新非対応の試験版からは、初回導入と同じRESET手順を使います。

## 入力を確認する

MacまたはiPhoneでGCを接続し、公開テスターでAを押して離します。12ボタン、メインスティックとCスティック、L・Rの押し込み量を確認できます。DeltaのN64版『スマブラ』では、L・Rがクリック前からガードに反応することを確認済みです。

[ゲームキューブ入力テスター](https://otitbridge.github.io/snes-controller-uiapduino/gamecube/)
