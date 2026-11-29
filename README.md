![KANABOT for KORG drumlogue](docs/kanabot-banner.png)

# Kanabot

日本語 | [English](README_EN.md)

KORG drumlogue用の日本語ロボット音声音源です（104音のかなをLPC方式合成）。
本体のシーケンサーや外部MIDI鍵盤でフレーズを作れます。

[最新版をダウンロード](https://github.com/ufotone/Kanabot/releases/latest)

## 導入

1. Releasesから kanabot.drmlgunit をダウンロードします。
2. drumlogueの電源を切り、TO HOST（USB B）とPCをUSBケーブルで接続します。
3. RECを押しながら電源を入れ、USBストレージモードで起動します。
4. 表示されたドライブの Units/Synths/ にファイルをコピーします。
5. PC側でドライブを取り出し、drumlogueのPLAYBACK/STOPを押します。
6. MULTI ENGINEのUSERパートで KANABOT を選びます。

## パラメーター

| 名前 | 設定 | 動作 |
|---|---|---|
| KANA | 104音 | 本体で鳴らすかなを選びます。NNは「ん」です。 |
| INPUT | KNOB / KEYS | KNOBはKANAで選んだ音、KEYSはMIDIで音を鳴らします。 |
| KEY BANK | 1 / 2 | KEYSで使う音のバンクを選びます(MIDIの場合のみ）。 |
| RISE | 0～12半音 | 音の後半で音程を上げます。0は通常、6は「か？」のような語尾の上昇です。 |

発音はワンショットです。短く鍵盤を押しても最後まで再生し、次の音を鳴らすと切り替わります。

## 本体のシーケンサーで使う

INPUTをKNOBにして、USERパートに発音するステップを置きます。MOTION編集でステップボタンを押しながら
液晶画面下の一番左側ノブを回し、そのステップのかなを指定します。

語尾を上げる場合は、最後のステップだけRISEを上げます。他のステップは0に設定し、プログラムを保存します。

## MIDI鍵盤で使う

1. INPUTをKEYSにします。
2. GLOBALのMIDI ROUTINGで、パート別チャンネルの設定を選びます。
3. 鍵盤の送信チャンネルをMULTIパートに合わせます。例えば範囲が1–12ならMULTIは11です。
4. 鍵盤を弾くと、音程ごとに異なるかなが鳴ります。ベロシティで音量が変わります。

| KEY BANK | MIDIノート番号 | 内容 |
|---|---|---|
| 1 | 21～108 | 最初の88音 |
| 2 | 21～36 | 残りの16音 |

88鍵の範囲内で全104音を使えます。対応するかなは [MIDI割り当て表](docs/midi-map.csv) にあります。鍵盤によってオクターブの表示名が異なるため、MIDIノート番号で確認してください。

CCを使う場合はGLOBALのMIDI RX CCをONにして、MULTIパートのチャンネルへ送ります。

| CC番号 | 値 | 動作 |
|---|---|---|
| 17 | 0 / 127 | INPUTをKNOB / KEYSに切り替えます。 |
| 18 | 0 / 127 | KEY BANKを1 / 2に切り替えます。 |
| 19 | 0 / 127 | RISEを0 / 12半音にします。中間値は本体で確認してください。 |


[ソースのビルド方法](BUILD.md)
