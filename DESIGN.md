# CH552P USB PWM DAC

[laddge/ch552_sdcc_example](https://github.com/laddge/ch552_sdcc_example/tree/aca0c7c87b35ec8bf0c761a006ec684ca5da64c8) の SDCC 用ヘッダーと Makefile を土台にした、UAC1 再生専用の試作ファームウェアです。

USB Full-Speed のアイソクロナス OUT で、16 kHz・16 bit 符号付き PCM（little-endian）・ステレオを受信します。通常は USB の 1 ms フレームにつき 16 ステレオフレーム、64 バイト（左、右の順）です。受信した PCM の振幅を50%（約 −6 dB）に固定し、デューティ値 64～192 に変換します。無音時は 128（50%）です。PWM キャリアは約 93.75 kHz（24 MHz ÷ 256）です。音声はリングバッファーに蓄え、Timer 2 で約 62.5 µs ごとに取り出して、次の PWM 周期境界で反映します。再生開始時は約 2 ms 分を蓄え、再生中はバッファー残量に応じてタイマー周期を微調整します。データが途切れた際はデューティを無音値の 128 に徐々に戻します。

EP1 OUT の DMA バッファーは 64 バイトなので、1 ms あたり 2 バイト × 32 サンプルが上限です。この計算は 16 bit モノラルと 8 bit ステレオの両方に当てはまります。標準版は iPad で正常に再生できた 16 bit ステレオを使います。PWM の分解能とアナログ側の RC フィルターも、出力の音質を左右します。

## CH552P の配線

| 信号 | QFN-16 ピン | 接続 |
| --- | ---: | --- |
| VCC | 15 | USB VBUS 5 V、近くに 100 nF を GND へ |
| V33 | 16 | 100 nF を GND へ。5 V 動作時は内蔵レギュレータの出力 |
| GND | 14 | USB GND とアナログ回路の GND |
| UDP / P3.6 | 12 | USB D+ |
| UDM / P3.7 | 13 | USB D− |
| PWM1 / P1.5 | 3 | 右チャンネルの RC フィルターへ |
| PWM2 / P3.4 | 11 | 左チャンネルの RC フィルターへ |

24 MHz 動作は 5 V 給電を前提とします。USB-C レセプタクルを使う場合は CC1 と CC2 それぞれに 5.1 kΩ の GND へのプルダウンを設けます。CH552P のピン配置と電源条件は [CH552 データシート](https://electropeak.com/pub/media/wysiwyg/files/CH552DS1.PDF) を参照してください。

```text
PWM1 または PWM2 ── 3.3 kΩ ──┬── 1 µF（無極性）── アンプの高インピーダンス入力
                 │
                10 nF
                 │
                GND
```

左右それぞれに上の回路を 1 組ずつ使います。RC の遮断周波数は約 4.8 kHz です。無音時の PWM は 50% で、結合コンデンサがフィルター出力の直流成分を遮断します。スピーカーやヘッドホンはアンプの出力につなぎます。アンプの入力許容振幅に合わせて減衰させてください。

## ビルドと実機確認

SDCC と make が必要です。USB ISP 書き込みには [wchisp](https://github.com/ch32-rs/wchisp) を使います。

```sh
make
# CH552P を USB ISP モードで接続してから実行
make flash
```

書き込み後に通常起動し、Linux なら次のコマンドで認識と再生を確認できます。N は `aplay -l` に表示されるカード番号です。

```sh
lsusb -d 1209:0001
aplay -l
speaker-test -D hw:N,0 -c 2 -r 16000 -F S16_LE -t sine -f 1000
```

オシロスコープがあれば P1.5 と P3.4 で右・左の PWM、各 RC 後段で 1 kHz の波形を確認できます。USB ID `1209:0001` は個人の試験環境専用の共有 ID です。配布する機器には割り当てを受けた ID を使ってください。[pid.codes の Test PID](https://pid.codes/1209/0001/)

[MIT ライセンス](LICENSE)

## PCM8 の比較用ファームウェア

`make flash` と `make flash-pcm16` は、いずれも 16 kHz・16 bit ステレオの標準版を書き込みます。
`make flash-pcm8-32k` と `make flash-pcm8-16k` は、それぞれ 32 kHz と 16 kHz の PCM8 ステレオ版を書き込みます。
試験した iPad では両方の PCM8 版で歪みが再現し、PCM16 版では正常でした。

## PCM16 の下位ビットを使う試験版

`make flash-pcm16-noise-shaping` で、16 kHz のサンプルごとに左右別々の量子化誤差を繰り越し、デューティが変わるときだけ次の PWM 周期境界で更新する試験版を書き込めます。USB は標準版と同じ 16 kHz・16 bit ステレオで、振幅は 50% です。比較する場合は `make flash` で標準版に戻せます。
