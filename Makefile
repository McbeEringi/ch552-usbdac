TARGET = main
INCLUDE = include
BUILD = build

$(BUILD)/$(TARGET).ihx: $(TARGET).c
	mkdir -p $(BUILD)
	sdcc -mmcs51 -o $(BUILD)/$(TARGET).ihx -I$(INCLUDE) $(TARGET).c

flash: $(BUILD)/$(TARGET).ihx
	wchisp flash $<

clean:
	rm -rf $(BUILD)
