TARGET = main
INCLUDE = include
BUILD = build
.DEFAULT_GOAL := $(BUILD)/pcm16.ihx

$(BUILD)/$(TARGET).ihx $(BUILD)/pcm16.ihx $(BUILD)/pcm16-noise-shaping.ihx $(BUILD)/pcm8-16k.ihx: $(TARGET).c usb_audio.h $(INCLUDE)/ch552.h
	mkdir -p $(BUILD)
	sdcc -mmcs51 --iram-size 256 --xram-loc 0x0080 --xram-size 896 --code-size 0x3800 $(CPPFLAGS) -o $@ -I$(INCLUDE) $<

$(BUILD)/pcm16.ihx: CPPFLAGS += -DPCM16_COMPARISON
$(BUILD)/pcm16-noise-shaping.ihx: CPPFLAGS += -DPCM16_COMPARISON -DPCM16_NOISE_SHAPING
$(BUILD)/pcm8-16k.ihx: CPPFLAGS += -DPCM8_16K_COMPARISON

.PHONY: flash flash-pcm16 flash-pcm16-noise-shaping flash-pcm8-32k flash-pcm8-16k clean

flash: flash-pcm16-noise-shaping

flash-pcm16: $(BUILD)/pcm16.ihx
	wchisp flash $<

flash-pcm16-noise-shaping: $(BUILD)/pcm16-noise-shaping.ihx
	wchisp flash $<

flash-pcm8-16k: $(BUILD)/pcm8-16k.ihx
	wchisp flash $<

flash-pcm8-32k: $(BUILD)/$(TARGET).ihx
	wchisp flash $<

clean:
	rm -rf $(BUILD)
