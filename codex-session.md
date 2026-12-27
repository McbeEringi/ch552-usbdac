# CH552PでUAC1 PWM DACを作成する

## 👤 User

<environment_context>
  <cwd>/home/mcbeeringi/Downloads/ch552-usbdac</cwd>
  <shell>zsh</shell>
  <current_date>2026-12-27</current_date>
  <timezone>Asia/Tokyo</timezone>
  <filesystem><workspace_roots><root>/home/mcbeeringi/Downloads/ch552-usbdac</root></workspace_roots><permission_profile type="managed"><file_system type="restricted"><entry access="read"><special>:root</special></entry><entry access="write"><path>/home/mcbeeringi/Downloads/ch552-usbdac</path></entry><entry access="write"><special>:slash_tmp</special></entry><entry access="write"><special>:tmpdir</special></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.git</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.agents</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.codex</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.aws</path></entry></file_system></permission_profile></filesystem>
</environment_context>

## 👤 User

ch552pを使って簡易的なusbdacを作りたいです
uac1のusbデバイスと振舞い、pwm出力をする構成で考えています

## 🤖 Agent

作業フォルダを確認し、CH552PでUAC1の音声受信とPWM出力を組み合わせる構成を詰めます。

## 👤 User

https://github.com/laddge/ch552_sdcc_example
これを使いたいです

## 🤖 Agent

指定の `ch552_sdcc_example` をベースにします。USB初期化とビルドの流儀を確認して、UAC1とPWMを組み込みます。

## 🤖 Agent

UAC1の受信とPWM出力を組み込みました。初版は16 kHz・モノラル固定とし、CH552Pのピン番号とタイマー設定をデータシートに照らして確認しています。

## 🤖 Agent

指定の `laddge/ch552_sdcc_example` をベースに、CH552P用のUAC1 USB DACファームウェアを実装しました。

初版は **16 kHz・16 bit PCM・モノラル固定**です。USBから受信したPCMの上位8 bitを使い、**P1.5（QFN-16の3番ピン）**から約93.75 kHzのPWMを出力します。RCローパスとAC結合を通してアンプ入力につなぐ構成です。配線と書き込み手順は [README.md](/home/mcbeeringi/Downloads/ch552-usbdac/README.md) にまとめました。

`make` でビルドし、生成されたUSBディスクリプタの構造とサンプルレートを確認しました。[書き込み用 main.ihx](/home/mcbeeringi/Downloads/ch552-usbdac/build/main.ihx) を生成済みです。実機でのUSB認識と音声出力は未確認です。

## 👤 User

書き込みには成功したようです
 ch552-usbdac % make flash
wchisp flash build/main.ihx
13:49:35 [INFO] Opening USB device #0
13:49:35 [INFO] Chip: CH552[0x5211] (Code Flash: 14KiB, Data EEPROM: 128 Bytes)
13:49:35 [INFO] Chip UID: 55-30-C5-BC-00-00-00-00
13:49:35 [INFO] BTVER(bootloader ver): 02.50
13:49:35 [INFO] Current config registers: ffffffffdfffffffffd2ffef000205005530c5bc00000000
REVERSED: 0xFFFFFFFF
WPROTECT: 0xFFFFFFDF
  [0:0]   NO_KEY_SERIAL_DOWNLOAD 0x1 (0b1)
    `- Enable
  [1:1]   DOWNLOAD_CFG 0x1 (0b1)
    `- P4.6 / P15 / P3.6(Default set)
GLOBAL_CFG: 0xEFFFD2FF
  [15:15] CODE_PROTECT 0x1 (0b1)
    `- Readable
  [14:14] NO_BOOT_LOAD 0x1 (0b1)
    `- Boot from 0xf400 Bootloader
  [13:13] EN_LONG_RESET 0x0 (0b0)
    `- Short reset
  [12:12] XT_OSC_STRONG 0x1 (0b1)
    `- Enhanced
  [11:11] EN_P5.7_RESET 0x0 (0b0)
    `- Forbid
  [10:10] EN_P0_PULLUP 0x0 (0b0)
    `- Forbid
  [9:8]   RESERVED 0x2 (0b10)
    `- Default
  [7:0]   RESERVED 0xFF (0b11111111)
    `- Default
13:49:35 [INFO] Read build/main.ihx as IntelHex format
13:49:35 [INFO] Firmware size: 2048
13:49:35 [INFO] Erasing...
13:49:35 [WARN] erase_code: set min number of erased sectors to 8
13:49:36 [INFO] Erased 8 code flash sectors
13:49:37 [INFO] Erase done
13:49:37 [INFO] Writing to code flash...
████████████████████████████████████ 2048/204813:49:37 [INFO] Code flash 2048 bytes written
13:49:37 [INFO] Verifying...
████████████████████████████████████ 2048/204813:49:38 [INFO] Verify OK
13:49:38 [INFO] Now reset device and skip any communication errors
 ch552-usbdac % make flash


[ 5194.891195 <   28.530158>] [     T12] usb 3-2: new full-speed USB device number 16 using xhci_hcd
[ 5195.065430 <    0.174235>] [     T12] usb 3-2: device descriptor read/64, error -32
[ 5195.545258 <    0.479828>] [     T12] usb 3-2: device descriptor read/64, error -32
[ 5196.024726 <    0.479468>] [     T12] usb 3-2: new full-speed USB device number 17 using xhci_hcd
[ 5196.400661 <    0.375935>] [     T12] usb 3-2: device descriptor read/64, error -32
[ 5196.880485 <    0.479824>] [     T12] usb 3-2: device descriptor read/64, error -32
[ 5196.981767 <    0.101282>] [     T12] usb usb3-port2: attempt power cycle
[ 5197.424347 <    0.442580>] [     T12] usb 3-2: new full-speed USB device number 18 using xhci_hcd
[ 5197.436569 <    0.012222>] [     T12] usb 3-2: device descriptor read/all, error -32
[ 5197.609127 <    0.172558>] [     T12] usb 3-2: new full-speed USB device number 19 using xhci_hcd
[ 5197.621651 <    0.012524>] [     T12] usb 3-2: device descriptor read/all, error -32
[ 5197.621876 <    0.000225>] [     T12] usb usb3-port2: unable to enumerate USB device

## 🤖 Agent

書き込みとベリファイは成功しています。ログでは最初のデバイスディスクリプタ取得で止まっているので、USBの制御エンドポイント（EP0）を確認します。デバッグには `diagnosing-bugs` スキルを使います。

## 🤖 Agent

こちらの環境からは対象のCH552を検出できず、再書き込みはできません。CH552向けのUSB実装と照合し、EP0の応答設定と割り込みフラグの処理を見直します。

## 🤖 Agent

書き込みとベリファイは成功しています。Linuxの `error -32` は、音声デバイスの設定に進む前の、最初のUSBデバイスディスクリプタ取得で発生しています。

修正版では、制御エンドポイント（EP0）を8バイト単位に変更し、USBの初期化順序と割り込みフラグの処理を見直しました。SDCCでビルドし、模擬環境でディスクリプタの分割送信とUSBアドレス設定を確認しました。実機での列挙は未確認です。

CH552をUSB ISPモードに戻して `make flash` を実行し、通常起動後に `lsusb -d 1209:0001` で確認してください。同じエラーが出る場合は、再接続直後の `dmesg` を共有してください。

## 👤 User

ありがとうございます
再生できることを確認しました

音量が大きいときに弾けるような音のノイズが入ります
pwmの値域や更新を見直してもらえますか

## 🤖 Agent

PWMの値域と、USBパケットの境目でサンプルが途切れる可能性を確認します。大きな信号での出力余裕と、PWMの更新タイミングを見直します。

## 🤖 Agent

PWMのデューティを **25〜75%（64〜192）** に抑え、無音は50%のままにしました。最大出力振幅は従来の約半分です。

USB受信とPWM更新の間にリングバッファーを入れました。パケットが届くたびにタイマーを再始動する方式から、一定間隔でサンプルを取り出し、次のPWM周期境界で反映する方式に変更しました。データが途切れたときも、デューティを徐々に無音値へ戻します。

ビルドと模擬テストは通過しました。`make flash` で書き込み、ノイズが出たときと同じ音源・音量で比較してください。実機でのノイズ改善は未確認です。

## 👤 User

音質を向上させることはできますか?
最大パケットサイズの制約で、8bitステレオ、16bitモノなら32kHzまでと聞きました

## 🤖 Agent

16 bitモノラルを32 kHzに上げる方向で進めます。1 msあたり64バイトになるので、EP1の受信バッファーに収まることと、タイマーが32 kHzを維持できることを確認します。

## 🤖 Agent

**32 kHz・16 bitモノラル**に更新しました。お聞きのとおり、この構成のEP1 OUTは1 msあたり64バイトまでです。16 bitモノラルも8 bitステレオも1サンプル時刻あたり2バイトなので、どちらも32 kHzで上限に達します。今回はモノラルを維持しました。[CH552データシート](https://electropeak.com/pub/media/wysiwyg/files/CH552DS1.PDF)

PWMの更新間隔は約62.5 µsから31.25 µsになりました。前回の25〜75%のデューティ範囲と周期境界での更新も維持しています。音声の帯域上限は上がりますが、実際の高域の聞こえ方は約4.8 kHzのRCフィルターにも左右されます。

ビルドと、64バイト受信・USBディスクリプタ・PWM更新の模擬テストは通過しました。実機での音質は未確認です。`make flash` で書き込めます。32 kHzでの再生確認手順は [README.md](/home/mcbeeringi/Downloads/ch552-usbdac/README.md) に更新しました。

## 👤 User

現在16bitを8bitpwmにどのようにして収めていますか?

## 🤖 Agent

現在は、**符号付き16 bit PCMの上位8 bitだけを取り出し、振幅を半分にしてPWMのデューティ値64〜192に収めています**。下位8 bitは使っていません。

```c
uint8_t high = audio_buffer[2 * i + 1] ^ 0x80;
uint8_t duty = 64 + ((high + 1u) >> 1);
```

`^ 0x80` で符号付きの上位バイトを `0〜255` に並べ替えます。次に `+1` してから右に1ビットシフトし、四捨五入しながら振幅を半分にします。

| 16 bit PCM | PWM値 | デューティ |
|---:|---:|---:|
| −32768 | 64 | 25% |
| 0（無音） | 128 | 50% |
| +32767 | 192 | 75% |

PWMレジスタは8 bitですが、今の設定で使うのは**129段階（約7 bit相当）**です。ディザやノイズシェーピングは入れていません。

## 👤 User

もういちど振幅を100%にしてみてほしいです

## 🤖 Agent

PWMの振幅を全域に戻し、同じ条件で比較できるようにします。

## 🤖 Agent

PWMをフルスケールに戻しました。16 bit PCMの最小値・無音・最大値を、それぞれPWM値 **0・128・255** に変換します。最大デューティは255/256で約99.6%です。32 kHz・16 bitモノラルで、PWM周期境界での更新も引き続き使っています。

ビルド済みです。`make flash` で書き込めます。

## 👤 User

やはりノイズが再現しますね
pwmの最大最小付近の挙動を再度確認してほしいです

## 🤖 Agent

データシートのデューティ計算と、周期境界での更新処理を確認します。端点に近い短いパルスの影響を切り分けられるよう、上下に少しだけ余裕を持たせた版を作ります。

## 🤖 Agent

CH552のPWMは `PWM_DATA1 / 256` です。最小値 `0` ではHighパルスがなく、最大値 `255` ではLowが約42 nsしかありません。データシート上はどちらも有効な値ですが、実機でノイズが出る原因はまだ特定できていません。[CH552データシート](https://electropeak.com/pub/media/wysiwyg/files/CH552DS1.PDF)

切り分け用に、振幅をフルスケールの **7/8（約−1.2 dB）** にして、PWM値を **16〜239** に収めました。無音は `128` です。これでHigh・Lowとも最短でも約0.67 µsになります。

全256入力値の変換とビルドを確認しました。`make flash` で書き込み、同じ音源・音量で比較できます。ノイズが消えた場合も、短いパルスを避けた影響と、振幅が下がってアンプ入力に余裕ができた影響の両方が考えられます。

## 👤 User

現在pwm1とgndに直接小型スピーカを挟んでいます
pwm1_ピンはどう使うと良いですか?

## 🤖 Agent

`PWM1_` のピン機能と、今のスピーカー接続がノイズに与える影響を確認します。

## 🤖 Agent

`PWM1_` は、**同じPWM1をP3.0に出すための代替ピン**です。`PIN_FUNC` のビット2で、`0`ならP1.5、`1`ならP3.0を選びます。末尾の `_` は反転出力を示すものではありません。今の基板でP1.5が使えるなら、そのままで大丈夫です。[CH552データシート §10.4](https://electropeak.com/pub/media/wysiwyg/files/CH552DS1.PDF#page=34)

**スピーカーはGPIOから外し、アンプの出力につないでください。** 一般的な低インピーダンスの小型スピーカーをPWM1とGNDの間に直結すると、GPIOに大きな負荷がかかります。無音でも50%デューティなのでスピーカーに直流成分がかかります。大音量時のノイズを切り分けるには、PWMの値域をさらに調整するより先に、この配線を変えるのがよいです。

```text
PWM1（P1.5）
  → RCローパス（直列 3.3 kΩ、GNDへ 10 nF）
  → AC結合（直列 1 µF）
  → アンプ入力
  → アンプ出力からスピーカーへ
```

アンプ付きスピーカーにAUX入力があれば、RCとAC結合の後をそこにつないで試せます。`PWM1_` と `PWM1` の間にスピーカーを挟む必要はありません。

## 👤 User

gpioをbss138に直結し、ドレイン側にスピーカを繋ぎました
音割れのようなノイズに埋もれています
改善するには?

## 🤖 Agent

BSS138でスピーカーを駆動した場合の電流と、PWMを音声として取り出す配線を確認します。

## 🤖 Agent

**BSS138のドレインからスピーカーを外し、PWM1をRCフィルターに通してから、アナログ入力のスピーカーアンプで鳴らす**のが改善の第一歩です。

スピーカーを `+5 V → スピーカー → BSS138 → GND` とつないでいるなら、無音時も50%デューティでコイルに一方向の電流が流れます。BSS138はオン抵抗が数Ωあり、低インピーダンスのスピーカーでは電圧降下と発熱も無視できません。PWMの振幅を変えて音割れを比較する前に、この駆動段を切り分けるのがよいです。[BSS138データシート](https://www.onsemi.com/pdf/datasheet/bss138-d.pdf)

```text
PWM1（P1.5） ── 3.3 kΩ ──┬── 1 µF（無極性）── アンプの音声入力
                          │
                         10 nF
                          │
                         GND
```

- **手早く確認するなら**、アンプ付きスピーカーのAUX入力につなぎ、PC側の音量を低くしてから上げます。CH552とAUX入力のGNDは共通にします。
- **今の小型スピーカーを使うなら**、PAM8302Aなどのアナログ入力アンプを挟みます。スピーカーはアンプの `OUT+` と `OUT−` の間につなぎます。入力にゲイン調整があれば低めから試してください。[PAM8302A製品資料](https://www.diodes.com/part/view/PAM8302A)

オシロスコープがあれば、まずRC後・1 µFの手前を見てください。5 V動作では無音時に約2.5 V、1 kHzの正弦波を再生するとその電圧を中心に波形が出ます。そこで波形がきれいで、アンプを通すと音割れするなら、次にアンプの入力レベルを下げて確認できます。

## 👤 User

47Rを直列に挟んで安定しました

8bitステレオにできますか?

## 🤖 Agent

32 kHzのまま8 bitステレオに変更します。左をPWM1、右をPWM2に割り当て、USBディスクリプタと左右のサンプル処理を合わせて更新します。

## 🤖 Agent

**32 kHz・8 bitステレオ（UAC1 PCM8）**に変更しました。USBでは左・右の順に1バイトずつ受け取り、1 msあたり64バイトに収まります。[USB Audio 1.0形式仕様](https://www.usb.org/sites/default/files/frmts10.pdf)

| チャンネル | PWM出力 | CH552Pのピン |
|---|---|---:|
| 左 | PWM1 / P1.5 | 3 |
| 右 | PWM2 / P3.4 | 11 |

左右それぞれに出力回路をつなぎます。ビルドと、左右に異なるデータを送って各PWMに振り分ける模擬テストは通過しました。`make flash` で書き込めます。実機での左右再生は未確認です。Linuxでの確認コマンドは [README.md](/home/mcbeeringi/Downloads/ch552-usbdac/README.md) にあります。

## 👤 User

<environment_context>
  <current_date>2026-12-28</current_date>
  <timezone>Asia/Tokyo</timezone>
  <filesystem><workspace_roots><root>/home/mcbeeringi/Downloads/ch552-usbdac</root></workspace_roots><permission_profile type="managed"><file_system type="restricted"><entry access="read"><special>:root</special></entry><entry access="write"><path>/home/mcbeeringi/Downloads/ch552-usbdac</path></entry><entry access="write"><special>:slash_tmp</special></entry><entry access="write"><special>:tmpdir</special></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.git</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.agents</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.codex</path></entry><entry access="read"><path>/home/mcbeeringi/Downloads/ch552-usbdac/.aws</path></entry></file_system></permission_profile></filesystem>
</environment_context>

## 👤 User

再び振幅を100%にしてもらえますか?

## 🤖 Agent

左右ともPWM値を0〜255の全域に戻します。

## 🤖 Agent

左右とも振幅をフルスケールに戻しました。32 kHz・8 bitステレオのPCM値をそのままPWM値 **0〜255** に使います。無音は `128`（50%）、最大デューティは約99.6%です。

ビルドと左右の出力値の模擬テストは通過しました。`make flash` で書き込めます。

## 👤 User

ノイズの原因はスピーカの特性だったようです

基板の都合で左右を逆にしてもらえますか?

## 🤖 Agent

基板の配線に合わせて、PWM1を右、PWM2を左に変更します。

## 🤖 Agent

左右のPWM出力を入れ替えました。

- **右** → PWM1 / P1.5（3番ピン）
- **左** → PWM2 / P3.4（11番ピン）

ビルドと左右の振り分けの模擬テストは通過しました。`make flash` で書き込めます。

## 👤 User

ipadに接続すると音量調整が無効になるようです

## 🤖 Agent

iPadに音量調整機能を通知するため、UAC1の音量・ミュート制御を確認し、ファームウェアに追加します。

## 🤖 Agent

これまでのファームウェアはUSB経由の音量調整機能を通知していませんでした。iPadから操作できるように、UAC1の **左右共通の音量調整（−42〜0 dB、1 dB刻み）とミュート**を追加しました。[USB Audio Class 1.0仕様](https://www.usb.org/sites/default/files/audio10.pdf#page=76)

ビルドと、USBの音量・ミュート要求が左右のPWMに反映される模擬テストは通過しました。iPadでの動作は未確認です。`make flash` で書き込んだ後、iPadから一度抜き差しして音量ボタンを試してください。

## 👤 User

音量の反映が遅れます
32kHzでは帯域が垂りないのでしょうか?

## 🤖 Agent

音量変更は音声パケットとは別のUSB制御転送です。現在は受信時に音量を適用しているため、バッファー内のサンプルには古い音量が残ります。PWMへ出す直前に音量を適用するよう変更します。

## 🤖 Agent

32 kHz・8 bitステレオの音声パケットはEP1の64バイト枠を使い切りますが、**音量指示は別の制御エンドポイント（EP0）で届きます**。音声パケットの枠を広げる必要はありません。

以前は音声を受信した時点で音量を適用していたため、バッファーに残っている約2 ms分は古い音量で再生されていました。修正版では、**音量指示を受け取った後、次にPWMへ送るサンプルから**新しい音量を適用します。

ビルドと模擬テストは通過しました。`make flash` で書き込めます。iPadでの体感遅延は未確認です。もし数百ms単位の遅れが残るなら、このバッファーだけでは説明できません。

## 👤 User

音が大きく乱れています

一度音量に関する実装を除いて元に戻してもらえますか?

## 🤖 Agent

音量とミュートの実装を取り除き、追加前のステレオ再生に戻します。右はPWM1、左はPWM2の配線に合わせます。

## 🤖 Agent

USB音量調整とミュートの実装を削除し、追加前の再生処理に戻しました。**32 kHz・8 bitステレオ、PWM値0〜255、右はPWM1・左はPWM2**です。

ビルドとステレオ出力の模擬テストは通過しました。`make flash` で書き込んだ後、iPadから一度抜き差しして再生を確認してください。

## 👤 User

音量調整の実装の有無に拘らず、ipadでは異常に大きな音が出ます
何故でしょう?

## 🤖 Agent

iPadのUSBオーディオ仕様を確認し、音量制御の違いと、PCM8の無音値や出力波形の違いを切り分けます。

## 🤖 Agent

**音がきれいなまま大きいなら、iPadから届くPCMのレベルがPCより高く、DACがそのまま再生している可能性が高いです。** 今のファームウェアは受信した8 bit値をそのままPWM値 `0〜255` に使います。音量制御を入れていた版も、初期値は **0 dB（減衰なし）** でした。iPadが実際に減衰を指示しなければ、どちらの版でも同じ大きさになります。Appleの資料では、iPadOSは機器が公開するFeature Unitの音量制御を操作します。[Apple TN3190](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations)

**音が割れる、または無音のはずの区間でも鳴るなら、別の切り分けが必要です。** AppleはPCM8を対応形式に挙げています。同じ小振幅の1 kHzテスト音をPCとiPadで再生し、スピーカーを外した状態でRCフィルター後の波形を比較すると判断できます。[Apple TN3190](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations)

- **iPad側だけ振幅が大きく、波形はきれい** → ホスト側の再生レベルの差が有力です。
- **RC後の波形は同程度で、スピーカーをつなぐと割れる** → BSS138・47 Ω・スピーカー側を確認します。
- **再生中の無音区間でもPWMが約50%で安定しない** → USBで届くPCM値や再生タイミングを確認します。

音量の上限をホストに依存させたくない場合は、以前のように**ファームウェア側で固定の減衰**を入れると、iPadからフルスケールが届いてもPWMの振幅を抑えられます。

## 👤 User

固定の減衰を音量10%相当に設定できますか?

## 🤖 Agent

左右とも無音値128を中心に、振幅を約10%（約−20 dB）に固定します。減衰はUSB受信時に適用します。

## 🤖 Agent

左右の振幅を**約10%（約−20 dB）**に固定しました。iPadから最大レベルの音声が届いても、PWM値は **115〜141** に収まり、無音時は **128（50%）** です。

全256入力値の変換と左右の出力を模擬テストで確認しました。ビルド済みなので、`make flash` で書き込めます。

## 👤 User

ipadで試しました
ようやく音が割れていることが分かる程度になりました
以前は鼓膜が破れるほどのノイズにしか聞こえませんでした
このpcではただ小さくきこえるのみです
考えられる可能性は?
切り分けるにはどうすればいいですか?

## 🤖 Agent

PCでは小さく正常に聞こえて、iPadでだけ歪む差に注目します。USBで届くデータ、PWM出力、スピーカー駆動のどこで歪みが出るかを切り分けます。

## 🤖 Agent

PCでは小さく正常に聞こえて、iPadでは**約−20 dBに下げても歪みが残る**なら、単にiPadの音量が高いという説明だけでは足りません。10%の固定減衰で抑えられるのは出力振幅です。受信した時点で波形が崩れていたり、再生中にサンプルが途切れたりしていれば、小さくしても歪みは残ります。

考えられるのは、主に次の3つです。

| 候補 | 切り分けの目安 |
|---|---|
| **PCM8のデータや解釈の違い** | 再生中の無音がPWMの50%から大きくずれる、または正弦波が中心を横切るたびに跳ぶ。PCM8は符号なしで、Appleも対応形式に挙げています。実際の受信データを確認するまでは、iPadが異なる形式で送っているとは判断できません。[USB Audio形式仕様](https://www.usb.org/sites/default/files/frmts10.pdf#page=11) · [Apple TN3190](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations) |
| **USBパケット欠落や再生バッファーの枯渇** | 正弦波がときどき途切れ、無音値へ戻る。現構成は1 msあたり64バイトでEP1の上限に達しています。原因を確かめるには、受信長とバッファー枯渇回数を記録してPCとiPadで比較します。 |
| **給電やスピーカー駆動段の違い** | RCフィルター後の波形は正常なのに、BSS138とスピーカーをつないだときだけ割れる。同じセルフパワーUSBハブを両方で使うと、給電条件の差も切り分けやすくなります。 |

**最初の確認は、スピーカーを外し、同じ「無音 → 1 kHz正弦波 → 無音」のWAVをPCとiPadで再生して、RCフィルター後をオシロで比較することです。** 停止中の無音ではなく、**ファイル再生中の無音区間**を見てください。5 V給電ならその区間は約2.5 Vで安定するはずです。iPadでだけ波形が崩れるなら、次はファームウェアで受信データとバッファーを計測します。両方できれいなら、スピーカー駆動段と給電を先に調べます。

ファームウェアで比較する場合は、まず**8 bitステレオのまま24 kHz（48バイト/ms）**に落とすと、PCM形式を維持してパケット上限の影響を調べられます。次に**16 kHz・16 bitステレオ（64バイト/ms）**を試せば、パケット長を現状と揃えながらPCM8固有の問題かを絞れます。

## 👤 User

無音区間は無音、音量だけが異常に大きいのでPCM8のデータと解釈の違いが該当すると考えています

## 🤖 Agent

無音が正常なら、符号の取り違えと入力レベルの差を区別するために、PCM8と比較できる16 bitステレオ版を追加します。USBの最大パケット長と固定減衰は揃えます。

## 🤖 Agent

無音が正常なら、PCM8の符号を単純に取り違えている可能性は下がります。ただ、**音が入ったときのPCM値や振幅がPCとiPadで違う**可能性は残ります。

切り分け用に **16 kHz・16 bitステレオ版**を追加しました。通常のPCM8版と同じく、USBパケットは最大64バイトで、PWMの固定減衰は約−20 dBです。両方のビルドとUSBディスクリプタを確認しました。

1. `make flash-pcm16` で書き込み、iPadに挿し直して同じ音源を再生します。
2. `make flash` で元の32 kHz・PCM8版に戻し、同じ条件で比較します。

**PCM16版だけ正常なら、PCM8形式か32 kHzでの処理に候補を絞れます。** 今回は形式とサンプルレートを同時に変えているため、その場合は次に16 kHzのままPCM8を試すと、どちらが効いたかを分けられます。

## 👤 User

pcm16版のみ正常なことを確認しました

## 🤖 Agent

次はサンプルレートを16 kHzに揃えたPCM8版を用意します。正常だったPCM16版と比較して、32 kHz動作とPCM8形式のどちらに症状が結びつくかを確認できます。

## 🤖 Agent

比較用に **16 kHz・8 bitステレオ版**を追加しました。正常だったPCM16版とサンプルレートを揃え、固定減衰も約−20 dBのままです。

`make flash-pcm8-16k` で書き込み、iPadで同じ音源を再生してください。

- **16 kHzでもPCM8だけ歪む** → PCM8のデータや形式の扱いが有力です。ただし、符号の取り違えまでは断定できません。
- **16 kHzのPCM8は正常** → 32 kHz版の再生タイミングやバッファー処理が有力です。

3種類ともビルドとUSBディスクリプタを確認済みです。正常だったPCM16版には `make flash-pcm16` で戻せます。

## 👤 User

flash-pcm8-16kで歪むことを確認しました

## 🤖 Agent

16 kHzでもPCM8で歪み、同じ16 kHzのPCM16では正常だったので、実機で確認できたPCM16版を通常の書き込み対象にします。PCM8版は比較用に残します。

## 🤖 Agent

16 kHzでもPCM8で歪み、同じ16 kHzのPCM16では正常だったので、**32 kHz動作は歪みの再現に必要な条件ではありません**。PCM8での再生経路に絞れましたが、どの段階で波形が崩れるかは未特定です。

iPadで正常だった **16 kHz・16 bitステレオ**を標準にしました。今後は `make flash` でこの版を書き込めます。PCM8版は `make flash-pcm8-32k` と `make flash-pcm8-16k` で引き続き比較できます。

## 👤 User

固定減衰を50%の振幅にしてほしいです

## 🤖 Agent

固定減衰を約10%から50%（約−6 dB）に変更します。

## 🤖 Agent

左右の固定振幅を**フルスケールの50%（約−6 dB）**に変更しました。PWM値は **64〜192**、無音時は **128** です。

ビルドと変換値の確認は完了しました。`make flash` で16 kHz・16 bitステレオの標準版を書き込めます。

## 👤 User

32kHzと16kHzでは音質が大きく異なりますね
8bit32kHzを優先し16bit16kHzにフォールバックさせたいです
ch552側で接続機器を判定することはできますか?

## 🤖 Agent

CH552がUSBデバイスとしてホストから得られる情報と、UAC1で複数の再生形式を公開した場合の選択方法を確認します。

## 🤖 Agent

**CH552側だけで、接続先がiPadかPCかを確実に判定することはできません。** USBの列挙ではホストがCH552の機器情報を読み取りますが、ホストの機種やOSをCH552に通知する標準の仕組みはありません。制御リクエストの順序から推測する方法はありますが、OSの更新や接続構成で変わります。[USBデバイスの構成と列挙](https://learn.microsoft.com/en-gb/windows-hardware/drivers/usbcon/usb-device-layout)

**両方の形式を1本のファームウェアで公開することはできます。** UAC1の代替設定に8 bit／32 kHzと16 bit／16 kHzを用意し、CH552はホストからの `SET_INTERFACE` に従って音声の解釈とタイマーを切り替えます。どちらを優先するかはホスト側が決めます。今回のiPadはPCM8を選んで再生できており、歪みを理由に自動でPCM16へ切り替わる保証はありません。[UAC1仕様 §5.3.2](https://www.usb.org/sites/default/files/audio10.pdf#page=129)

**PCでは32 kHz、iPadでは確実にPCM16**を使い分けたいなら、空きGPIOにスイッチを付け、起動時に公開する形式を選ぶ方法が確実です。これならファームウェアを書き換えずに切り替えられます。

## 👤 User

https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations を読む限りだと8bitに対応していなくてもおかしくないと感じています

msb8bitだけ読む構成にしたいですが64Bの制限が先にありますよね
ステレオ 8bit32khz, 16bit16kHz, 16bit32kHzだと64Bはそれぞれどう埋まるのですか?

## 🤖 Agent

1 msのUSBパケットに入るステレオサンプル数を整理し、Appleの資料でPCM8がどう扱われているかも確認します。

## 🤖 Agent

はい。**今の構成では、MSBだけを読む前に、USBで左右両方の16 bitサンプルを受信する必要があります。** 下位8 bitを捨てるとPWMへの変換は簡単になりますが、USBパケットのサイズは変わりません。

| ステレオ形式 | 左右1組のサイズ | USBの1 msあたり | 64 Bに収まるか |
|---|---:|---:|---|
| 8 bit・32 kHz | 2 B | 32組 × 2 B = **64 B** | 収まる |
| 16 bit・16 kHz | 4 B | 16組 × 4 B = **64 B** | 収まる |
| 16 bit・32 kHz | 4 B | 32組 × 4 B = **128 B** | 収まらない |

16 bitのUSB PCMは、`L下位, L上位, R下位, R上位` の順で届きます。現在の**16 bit・16 kHz版はすでに左右の上位8 bitだけを取り出し、符号付きPCMをPWM用の値に変換**しています。EP1のダブルバッファーも、64 Bの領域を2つ切り替える方式なので、1パケットを128 Bにはできません。[CH552データシート §16.3](https://electropeak.com/pub/media/wysiwyg/files/CH552DS1.PDF)

AppleのTN3190は対応形式の表に **Type I PCM8** を挙げています。一方、今回の実機ではPCM8が16 kHzでも32 kHzでも歪み、16 bit PCMは正常でした。したがって、このiPadとの組み合わせで確認できた構成は、**USBでは16 bit・16 kHzステレオ、PWMでは上位8 bitを利用**する現行版です。[Apple TN3190](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations)

## 👤 User

下位8bitを出力に含めるには?

## 🤖 Agent

今の回路で下位8 bitを活かすなら、**PWM値を隣り合う2値の間で切り替え、時間平均で小数部分を表す**方法があります。たとえば理想値が `128.25` なら、`128, 128, 128, 129` と出すと、平均は `128.25` になります。RCフィルター後の電圧にこの差が反映されます。

ファームウェアでは、左右それぞれで次のように処理します。

1. USBから届く16 bit PCMを上下両バイトとも読み、**振幅50%と無音オフセット**を小数精度を保ったまま適用する。
2. PWMに出せる整数値に丸め、**丸め誤差を次の更新へ繰り越す**。
3. 左右別々に誤差を保持し、無音ではPWM値 `128` に戻す。

これは**誤差帰還によるノイズシェーピング**です。USBは現行の **16 kHz・16 bitステレオ、64 B/ms** のままで実現できます。

注意点は、**16 kHzのサンプル更新ごとに切り替えるだけだと、小信号で周期的な音が出ることがある**点です。今回の構成なら、約94 kHzの**PWM搬送波の周期ごと**に切り替える方が、誤差を高域へ追いやりやすくなります。ただし、CH552が左右のPWM更新とUSB受信を同時に処理できるかは、実機での確認が必要です。下位ビットを平均値に反映できても、アナログ出力が16 bit相当の品質になるわけではありません。

## 👤 User

一度実装を試してみてほしいです

## 🤖 Agent

PCM16版に、下位ビットの端数をPWM周期ごとに繰り越す処理を試作します。左右別々に誤差を保持し、50%の固定振幅と無音時のPWM値128を維持します。

## 🤖 Agent

PCM16の下位8 bitを活かす試験版を実装しました。左右それぞれでPWMの丸め誤差を次の搬送波周期へ繰り越し、隣り合うデューティ値の平均で端数を表します。USBは **16 kHz・16 bitステレオ**、固定振幅は **50%** です。

`make flash-pcm16-noise-shaping` で書き込めます。比較後は `make flash` で標準版に戻せます。

ビルドと模擬テストでは、PCMの最下位1 bitの差がPWMの平均値に反映され、無音時は値128になることを確認しました。実機での音質と、PWM周期ごとの割り込みがUSB再生に与える影響は未確認です。

## 👤 User

音量に比例して弾けるようなノイズが入ります
pwmの更新周期を見直してほしいです

## 🤖 Agent

試験版はPWMの搬送波周期ごとに割り込んでいました。今回は16 kHzのサンプルごとに次のPWM周期境界で一度だけ更新する方式に変え、下位ビットの誤差はサンプル間で繰り越します。

## 🤖 Agent

試験版のPWM更新を、**約94 kHzの搬送波ごと**から、**16 kHzの音声サンプルごとに最大1回**へ変更しました。デューティが変わるときだけ次のPWM周期境界で左右の値を書き込みます。下位ビットの誤差計算はタイマー側で済ませ、PWM割り込みを短くしました。搬送波の周波数と固定振幅50%は従来どおりです。

`make flash-pcm16-noise-shaping` で書き込めます。ビルドと模擬テストでは、下位ビットが平均デューティに反映されることと、PWM割り込みが1回で解除されることを確認しました。実機でノイズが改善するかは未確認です。`make flash` で標準版と比較できます。

## 👤 User

noise-shapingが上手く効いています

想像以上に良いものができあがりました
ありがとうざいます

## 🤖 Agent

実機でノイズが改善し、下位ビットを活かした音の違いも確認できてよかったです。何度も書き込みと聴き比べをしていただき、ありがとうございました。

## 👤 User

現在の実装では実効何bit程度なのでしょうか?

## 🤖 Agent

今の実装は、**1回のPWM更新では約7 bit相当**です。ただし、ノイズシェーピング後の**音声帯域での実効ビット数は、実測しないと分かりません**。

- **瞬間のPWM値**は、振幅50%の設定で `64〜192` の129段階を使います。これが約7 bit相当です。
- **時間平均のPWM値**には、16 bit PCMの最下位1 bitまで反映されます。一定の入力が続く理想条件では、最下位1 bitの差は512サンプル（16 kHzで32 ms）あたり、PWM値が1段高くなる回数が1回増える差として現れます。

つまり、**7 bitより細かい振幅を時間平均で表現できますが、それがそのまま16 bitの音質になるわけではありません**。実効値を知るには、1 kHzの正弦波を再生し、RCフィルター後の信号を録音して、測定帯域を明記したうえで信号に対するノイズと歪み（SINAD）を測ります。同じ条件で標準版と試験版を比べると、今回の改善量も数値で確認できます。
