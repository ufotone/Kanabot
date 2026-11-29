![KANABOT for KORG drumlogue](docs/kanabot-banner.png)

# Kanabot

[日本語](README.md) | English

Kanabot is a Japanese robot voice synthesizer for the KORG drumlogue, with 104 kana sounds generated using LPC synthesis. Create spoken phrases with the built-in sequencer or an external MIDI keyboard.

[Download the latest release](https://github.com/ufotone/Kanabot/releases/latest)

## Installation

1. Download the .drmlgunit file from Releases.
2. Turn off the drumlogue and connect its TO HOST (USB B) port to your computer.
3. Hold REC while turning on the drumlogue to enter USB storage mode.
4. Copy the file to Units/Synths/ on the mounted drive.
5. Eject the drive on your computer, then press PLAYBACK/STOP on the drumlogue.
6. Select KANABOT for the MULTI ENGINE's USER part.

## Parameters

| Name | Settings | Function |
|---|---|---|
| KANA | 104 sounds | Selects the kana to play from the drumlogue. NN represents the Japanese nasal sound ん. |
| INPUT | KNOB / KEYS | KNOB plays the sound selected with KANA. KEYS plays the sound assigned to the incoming MIDI note. |
| KEY BANK | 1 / 2 | Selects the sound bank for KEYS mode. |
| RISE | 0–12 semitones | Raises the pitch during the latter part of a sound. 0 plays normally. Try 6 for the rising intonation of a question, such as “ka?” |

Sounds play as one-shots. Releasing a key early lets the sound finish. Triggering another sound switches playback to that sound.

## Kana order

KANA selection and MIDI keys follow this order.

- Basic kana in gojuon order, followed by NN — A, KA, SA, TA, NA, HA, MA, YA, RA, then WA, WO, NN. Each full row follows A, I, U, E, O. The YA row contains YA, YU, YO.
- Voiced and semi-voiced rows — GA, ZA, DA, BA, PA.
- Contracted sounds — KYA, GYA, SHA, JA, CHA, NYA, HYA, BYA, PYA, MYA, RYA. Each row follows the YA, YU, YO vowel order.

## Using the built-in sequencer

Set INPUT to KNOB and add trigger steps to the USER part. In MOTION edit mode, hold a step button and turn the leftmost knob below the display to select the kana for that step.

For a rising phrase ending, increase RISE on the final step and set it to 0 on the other steps. Save the program.

## Using a MIDI keyboard

1. Set INPUT to KEYS.
2. Under GLOBAL > MIDI ROUTING, select a setting that assigns separate channels to the parts.
3. Set your keyboard's transmit channel to the MULTI part's channel. For example, with the 1–12 range, MULTI uses channel 11.
4. Play the keyboard. Each MIDI note triggers a different kana. Velocity controls volume.

| KEY BANK | MIDI note numbers | Sounds |
|---|---|---|
| 1 | 21–108 | The first 88 sounds |
| 2 | 21–36 | The remaining 16 sounds |

All 104 sounds are accessible within an 88-key keyboard's range. See the [MIDI mapping table](docs/midi-map.csv) for the kana assignments. Octave labels vary between keyboards, so use MIDI note numbers to identify the keys.

To use MIDI CC messages, enable GLOBAL > MIDI RX CC and send the messages on the MULTI part's channel.

| CC number | Value | Function |
|---|---|---|
| 17 | 0 / 127 | Sets INPUT to KNOB / KEYS. |
| 18 | 0 / 127 | Selects KEY BANK 1 / 2. |
| 19 | 0 / 127 | Sets RISE to 0 / 12 semitones. Check the resulting setting on the drumlogue when using intermediate values. |

[Building from source](BUILD.md)
