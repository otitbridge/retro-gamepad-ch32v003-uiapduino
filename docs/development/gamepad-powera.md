# UIAPduino V1.4の有線SNESゲームパッド

M5StickS3でiPhoneのDeltaが認識したPowerA互換の識別値（VID/PID `20D6:A711`、機器版 `0510`）と8バイト入力形式を、UIAPduinoの低速USBに移植した。USB製品名は `SNES Switch Wired`。機器固有の識別値を借りる実機比較用ファームである。

UIAPduinoは既存のrv003usbの割り込み処理、ACK再送、GET_REPORTを利用する。入力専用のEP1 INは8バイト、ポーリング間隔は10 ms。ボタン16ビット、十字キー、4軸、予約バイトを送る。SNES版は全軸を中央に保ち、物理SELECTをUSBのL2、物理STARTをR2として送る。DeltaのGBA・SFC標準マッピングはL2をゲーム内のSELECT、R2をSTARTに変換する。[GBA標準マッピング](https://github.com/rileytestut/GBADeltaCore/blob/master/GBADeltaCore/Standard.deltamapping)・[SFC標準マッピング](https://github.com/rileytestut/SNESDeltaCore/blob/master/SNESDeltaCore/Standard.deltamapping)

## ビルドと確認

[開発環境](../build.md)を準備してから、用途に合う構成をビルドする。

| 用途 | コマンド | SFC端子の動作 |
| --- | --- | --- |
| USB認識の切り分け | `bash scripts/build_gamepad.sh neutral powera` | SFC端子を初期化せず、常に全解放・軸中央 |
| 有線SFCコントローラー入力 | `bash scripts/build_gamepad.sh sfc powera` | [V1.4のSFC配線](../hardware.md)の7・8でCLOCKとLATCHを駆動し、9でDATAを読む |

各構成のBINは `.local/build/gamepad-powera-neutral/snes_controller.ino.bin` と `.local/build/gamepad-powera-sfc/snes_controller.ino.bin` に生成される。[uiapflashで書き込む手順](../build.md#usb識別と書き込み方法)に従い、選んだBINを `uiapflash` に指定する。

## 2026-12-03 の検証結果

| 構成 | 確認先 | 結果 |
| --- | --- | --- |
| 中立版・コントローラー未接続 | Mac | 予備V1.4への書き込みを照合。`SNES Switch Wired` を列挙し、HIDの `GET_REPORT` で中立値 `00 00 08 80 80 80 80 00` を取得 |
| 同じ中立版 | iPhone | GameControllerProbeで同名の1台を検出。Deltaの「Settings → Controllers → Player 1」で選択できた |
| SNES接続版 | Mac | 同じV1.4にSNESを配線し、5,756バイトのBINを書き込み、全セクタを照合。起動時の中立値と、12入力それぞれの押下・解放を確認 |
| 同じSNES接続版 | iPhone | Deltaでプレイヤー1に選択でき、実ゲームで十字キーとA・Bが正常に動作した |

Macでは A → B → X → Y → L → R → SELECT → START → 上 → 下 → 左 → 右の順で操作し、12回の押下と12回の解放が一致した。十字キーのHID値は順に `0, 4, 6, 2`、解放時は `8`。全24状態で4軸は中央だった。ホスト上では `c++ -std=c++11 tests/sfc_gamepad_test.cpp -o /tmp/sfc-gamepad-test && /tmp/sfc-gamepad-test` で12入力の全4,096通りの変換を確認できる。

### SELECTの決定（2026-12-12）

**SFCの物理SELECTは、USBのL2（ボタンビット6）として送る現行仕様を採用する。** DeltaのGBA・SFCの標準設定ではL2がゲーム内のSELECTに変換される。

物理SELECTの出力だけをUSBボタンのビット8へ移した比較版では、iPhoneがSafariに切り替わった。GameControllerProbeには `Button Options` が列挙されたが、押下・解放は記録されなかった。ビット8への変更は不採用とし、SFC版のSELECT割り当ての見直しは終了した。基板にはL2版を書き戻し、全セクタ一致とMacでの通常起動を確認した。

GBA版『シナモロール ふわふわ大作戦』では、物理SELECTがゲーム内のSELECTとして機能したとの実機報告がある。DeltaのSFCタイトルで標準設定のX・Y・L・R・SELECT・STARTを確認する実機試験は未実施。
