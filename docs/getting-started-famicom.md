# ファミコンコントローラーの導入

UIAPduino Pro Micro CH32V003 V1.4をコントローラー1台につき1枚使います。1P用と2P用のBINを選んでください。2枚を同じiPhoneに接続し、DeltaのPlayer 1とPlayer 2で独立して操作できることを確認済みです。

## 配線

USBを抜いた状態で作業し、基板上の表示や導通で各信号を確認します。この配線はUIAPduinoの初期5V設定を前提とします。

| ファミコン側 | UIAPduino V1.4 |
| --- | --- |
| VCC | 5V電源端子 |
| GND | GND |
| CLOCK | D7（PC5） |
| LATCH | D8（PC6） |
| DATA | D9（PC7） |

2Pのマイクを使う場合は、実機で茶色だったマイク信号線とA1（D0 / PA1）の間に22 kΩ、A1とGNDの間に22 kΩを入れます。共通GNDを使い、2本の抵抗で構成する分圧を維持してください。

```text
MIC OUT ── 22 kΩ ──┬── A1（D0 / PA1）
                    └── 22 kΩ ── GND
```

## Macから書き込む

配布ZIPを展開し、そのフォルダーで以下を実行します。データ通信対応のUSBケーブルを使用してください。

```sh
shasum -a 256 -c SHA256SUMS
bash scripts/setup_uiapflash.sh .local/arduino-data/packages/UIAP_HID/tools/uiapflash/1.0.0
```

対象基板を1枚だけ使用します。RESETを先に押したままMacへUSB接続し、接続直後に離します。Macで書き込み用機器 `32V003` が現れたら、対象に対応するコマンドを1つ実行します。

- 1P用。 `python3 scripts/flash_n64_usb_update.py install --controller famicom`
- 2P用。 `python3 scripts/flash_n64_usb_update.py install --controller famicom-mic-l3`

書き込みの照合が終わったら、iPhoneへ通常接続してDeltaのコントローラー設定で `Famicom Wired` を選びます。

## 次回からの更新

コントローラーを配線したまま、1PはA＋B＋START、2PはA＋Bだけを先に押してMacにUSB接続します。約3秒保持して離します。Macに `UIAP Gamepad Update` が現れたら、対象のコマンドを実行します。

- 1P用。 `python3 scripts/flash_n64_usb_update.py update --controller famicom`
- 2P用。 `python3 scripts/flash_n64_usb_update.py update --controller famicom-mic-l3`

A＋B更新に対応する前の2P試験版から移行するときは、RESETを使って初回導入の手順を実行します。2PはA＋Bで試験用BINへの書き換えと通常版への復帰を実機で確認済みです。1P版は未配線の基板で初回書き込みと照合、Macでの通常起動を確認済みです。A＋B＋STARTによる書き換えは、コントローラーを再配線した後に確認します。

2Pのマイクは発声をL3として送り、RetroArchでボタン14として検出されました。周囲の音などで短い入力が起きる可能性があります。Nestopia UEでのゲーム内動作は未確認です。
