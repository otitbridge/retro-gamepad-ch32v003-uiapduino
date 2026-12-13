# Wiiクラシックコントローラーの入力診断

2026-12-12までに、UIAPduino V1.4でWiiクラシックコントローラーの入力を読み取り、iPhoneのDeltaでN64版『大乱闘スマッシュブラザーズ』を操作できたとの実機報告を得た。

## 配線と診断ファーム

Wii側は3.3V、GND、SDA（基板のD3 / PC1）、SCL（D4 / PC2）の4線。信号のプルアップ先も3.3V。手元の芯線は赤・白・緑・黄で、色と信号の対応は実測記録に含まれない。診断版はI²Cアドレス `0x52` の拡張機器を初期化し、Classic形式1の6バイトを既存のPowerA互換USB出力に渡す。物理HOMEはOSショートカットを避けて診断用バイトに記録する。

以下は旧表示名の診断版を再現する手順。現行版のビルドと更新は後述する。Macではlibusb経由で入力レポートを読む。

```sh
python3 scripts/prepare_gamepad_core.py --powera
.local/bin/arduino-cli --config-file .local/gamepad-powera-arduino-cli.yaml compile \
  --fqbn 'UIAP_HID:ch32v:CH32V003:pnum=V14,clock=48MHz_HSI,usb=gamepad,xserial=none,opt=oslto,dbg=none,rtlib=none,pwm=default,upload_method=uiapflash' \
  --build-path .local/build/wii-classic-probe firmware/wii_classic_probe
cc -std=c11 -Wall -Wextra -Werror scripts/read_wii_classic_probe.c $(pkg-config --cflags --libs libusb-1.0) -o .local/bin/read_wii_classic_probe
.local/bin/read_wii_classic_probe
```

ZLとZRの間にある上部中央のボタンは、背面クリップ用の機械式ロック解除ボタン。USBの入力割り当てはない。[Wiiコントローラーの部位ガイド](https://accessiblegaming.wiki/Wii_controller_tactile_guide#Top_edge)

## 実機結果

- MacでA・B・X・Y・L・R・ZL・ZR・−・＋・HOMEと十字キー4方向の単独押下・解放を確認した。L・Rは奥まで押したときのデジタル入力。十字キーは上0・右2・下4・左6・中央8。
- Xの中央→右に浅く→右いっぱい→中央は左が32→39→57〜58→32、右が16→19→28→16。Yの中央→上→中央→下→中央は左が30→56→30→6→30、右が16→29→16→2→16。上下の初回記録はUSB読み取りが途中で途切れ、再記録ではエラー0件だった。
- 初期版は物理「−」をUSBボタンのビット8で送り、MacでApple Gamesが起動した。比較版で「−」をビット11（右スティック押し込み）に変更し、全セクタ照合に成功した。Macのログで「−」の押下・解放を1組確認し、操作者はApple Gamesが開かなかったと報告した。追試では「−」と「＋」それぞれの単独押下・解放をMacで記録し、どちらでもApple Gamesが開かなかったとの報告を受けた。
- 比較版でiPhoneのDelta上のN64版『大乱闘スマッシュブラザーズ』を問題なく操作できた。個別のボタン割り当てや軸値の確認結果は実ゲーム報告に含まれない。

## iPhoneのGameControllerProbeでの確認

比較版は `SNES Switch Wired` として1台検出された。「−」は `Right Thumbstick Button` として押下・解放が届き、試験中は診断アプリが前面に留まった。

| 軸 | 中央 → 浅い → 深い → 中央（代表値） |
| --- | --- |
| 左X | 0 → +0.113 → +0.758 → 0 |
| 左Y | 0 → +0.392 → +0.714 → 0 |
| 右X | 0 → +0.152 → +0.724 → 0 |
| 右Y | 0 → +0.426 → +0.785 → 0 |

片方のスティックの操作中、もう片方は中央を維持した。

## Wii専用名とUSB更新

現行版のUSB製品名は `Wii Classic Wired`。基板固有のUSBシリアルを有効にしてビルドする。MacとDeltaで製品名の表示を確認し、新しい表示名の版でDeltaの実ゲーム操作も確認した。iPhoneの4軸と「−」の診断値は、上記の旧表示名で取得した。

```sh
bash scripts/build_n64_usb_update.sh wii
```

出力先は `.local/build/wii-usb-update/`。初回は基板のRESETを使って工場ブートローダーに入り、`python3 scripts/flash_n64_usb_update.py install --controller wii` で `wii-install.bin` を導入する。変更後の版ではA＋B＋「＋」だけを先に押し、MacにUSB接続したまま約1秒以上保持する。Macに `UIAP Gamepad Update` が現れたら、`python3 scripts/flash_n64_usb_update.py update --controller wii` で `wii-update.bin` を書き込める。

旧版のA＋B＋「−」では、基板のRESETに触れずに、表示名だけを変えた `Wii Classic Trial` への書き換えと、元の `Wii Classic Wired` への書き戻しを確認した。両方向で実際に書き込みが行われ、2周目の読み戻しで全セクタが一致した。書き戻し後はMacで通常起動と全入力の中立値を確認した。

SFC版の物理SELECTはL2を採用済み。ビット8への変更試験は、iPhoneでSafariが開いたため終了した。[SFC版SELECTの決定と実機結果](gamepad-powera.md#selectの決定2026-12-12)

移行時は、旧版のA＋B＋「−」で更新待機に入り、新版のBINを書き込む。実機では旧操作で新版を書き込み、全セクタ一致を確認した。新版のA＋B＋「＋」で更新待機に入り、同一BINの照合後に通常起動へ戻ることも確認した。

### Wii版の「−」の割り当て

**通常版は「−」を右スティック押し込み（USBボタンのビット11）として送る。** この出力はiPhoneで押下・解放を確認済み。ZLはL2として独立している。

「−」だけをビット8に変えた比較版では、iOS 26.6.2でSafariが開いた。GameControllerProbeには `Wii Classic Wired` が1台と `Button Options` が表示された。約4.75秒でアプリが前面から外れ、約8.15秒で前面に戻った。ログにはZLと「−」の押下・解放は記録されていない。ビット8への変更は不採用とし、この方式でのDelta標準設定のSELECT試験は終了した。

### L・Rのアナログ押し込み量

Macの深さ診断版（`wii-trigger-probe`）では、Lはクリック前に22・25、クリック時に29〜31、Rはクリック前に7〜23、クリック時に28〜30を記録した。解放後はどちらも0に戻り、片側の操作中は反対側が0を維持した。

USB比較版（`wii-trigger-hid`）では、L・Rの深さを8バイトのUSBレポートの末尾に各4ビットで収め、HIDのBrakeとAcceleratorとして宣言した。iOS 26.6.2では `Wii Classic Wired` が1台認識された。GameControllerProbeの約32.26秒の記録に追加軸やクリック前の深さは現れなかった。L・Rのクリックは左・右Shoulder、ZL・ZRは左・右Trigger（0と1）、両スティックは既存の4軸として記録された。

**初回配布は現行の割り当てを採用する。** 物理L・Rは奥まで押したときにL1・R1、物理ZL・ZRは独立したL2・R2として送る。L・Rの押し込み量はMacで測定済みで、iPhoneでのアナログ出力は保留とする。

#### 後日の実装候補：L1・R1のアナログ化

GC版では、既存のL2・R2に対応するHID Button 7・8を段階値に変更すると、iPhoneで左右のトリガーの中間値を取得できた。Wiiクラシック版では同じ方法をL1・R1に適用し、物理L・Rに対応するHID Button 5・6を段階値に変更する比較版を検討する。ZL・ZRは現在のデジタルL2・R2を維持する。[GC版のアナログ出力試験](gamecube-joybus.md#lrのアナログ出力)

Appleの拡張ゲームパッド仕様では、Left ShoulderとRight Shoulderはアナログ値を扱える。現行のWii版USBプロファイルで実際に段階値が公開されるかは未確認。実装時はiPhoneのGameControllerProbeで、L・Rを片側ずつ浅く押す、クリック直前まで押す、奥まで押す、離すの順に試す。L1・R1に左右独立の中間値が出て解放時に0へ戻ることと、ZL・ZRが引き続きL2・R2のデジタル入力として独立して動作することを確認する。[AppleのL1仕様](https://developer.apple.com/documentation/gamecontroller/gcextendedgamepad/leftshoulder)・[R1仕様](https://developer.apple.com/documentation/gamecontroller/gcextendedgamepad/rightshoulder)

実装と実機試験は後日とする。

### 正面HOMEからDeltaのメニューを開く試験

- USBボタンのビット12では、iOS 26.6.2のGameControllerProbeで `Button Options` の押下・解放を記録した。Deltaでの実機操作では短押しでスクリーンショット、長押しで画面収録が作動し、Deltaのゲーム内メニューは開かなかった。
- Macに同梱されたPowerAの定義ではUSBボタンのビット8が `Button Home` に対応する。正面HOMEだけをビット8に変更した比較版をiPhoneのDeltaで試すと、短押しでSafariが開いた。
- **正面のHOMEは診断用とし、Deltaのゲーム内メニューへの割り当てはなしで確定。** ビット12とビット8の比較は終了した。通常版への書き戻し後、全セクタ一致とMacでの通常起動を確認した。

## 残りの確認

- **SFCタイトルでのSELECT確認。** 現行のL2経由で、DeltaのSFC標準設定のままSELECTが効くかを実機で確認する。
- **配布準備。** 仕様確定後に配線・導入・更新手順と配布用BINを整える。SFC・N64との混在接続は確認候補。Wii同型2台での確認は、実機が1台のため保留。
