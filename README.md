# CH552 USB DAC
implemented by codex GPT-6.2-Sol low

8bit 16kHz USB DAC with CH552P

8 - 1(fixed volume) + noise shaping


8bit 32kHz works fine on Linux
but iPad 11th with iPadOS 27.3.1 treats as 16bit 32kHz and output is distorted

- L: PWM2
- R: PWM1

## requirements
- compiler: [sdcc](https://sdcc.sourceforge.net/)
- flash tool: [wchisp](https://github.com/ch32-rs/wchisp)
- make

```bash
# Arch Linux
yay -S sdcc wchisp make
```

## LICENSE
[MIT-License](LICENSE)
