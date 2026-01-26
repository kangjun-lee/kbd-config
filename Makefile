# QMK Firmware Build with Symlinks
# Custom keyboards: kangjun (keyball39, corne_ulp), corne

KEYBOARDS = kangjun corne
BUILD_DIR = $(shell pwd)/build

# Keyboard build targets
KEYBALL39 = kangjun/keyball39:default
CORNE_ULP = kangjun/corne_ulp:default
CORNE_REV1 = corne/rev1:default
TOTEM = kangjun/totem:default

.PHONY: all keyball39 corne_ulp corne totem clean link unlink init flash-totem-left flash-totem-right

# Default: build keyball39
all: keyball39

# Initialize submodules
init:
	git submodule update --init --recursive

# Create symlinks
link:
	@echo "Creating symlinks..."
	@for kb in $(KEYBOARDS); do \
		if [ -L "qmk_firmware/keyboards/$$kb" ]; then \
			rm -f "qmk_firmware/keyboards/$$kb"; \
		fi; \
		ln -sf "$(shell pwd)/keyboards/$$kb" "qmk_firmware/keyboards/$$kb"; \
		echo "  Linked: keyboards/$$kb -> qmk_firmware/keyboards/$$kb"; \
	done

# Remove symlinks
unlink:
	@echo "Removing symlinks..."
	@for kb in $(KEYBOARDS); do \
		rm -f "qmk_firmware/keyboards/$$kb"; \
		echo "  Unlinked: qmk_firmware/keyboards/$$kb"; \
	done

# Build keyball39
keyball39: link
	@echo "Building keyball39..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(KEYBALL39)
	$(MAKE) unlink

# Build corne_ulp
corne_ulp: link
	@echo "Building corne_ulp..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(CORNE_ULP)
	$(MAKE) unlink

# Build corne rev1
corne: link
	@echo "Building corne/rev1..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(CORNE_REV1)
	$(MAKE) unlink

# Build all keyboards
build-all: link
	@echo "Building all keyboards..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(KEYBALL39)
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(CORNE_ULP)
	$(MAKE) unlink

# Flash keyball39
flash-keyball39: link
	@echo "Flashing keyball39..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(KEYBALL39):flash
	$(MAKE) unlink

# Flash corne_ulp
flash-corne_ulp: link
	@echo "Flashing corne_ulp..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(CORNE_ULP):flash
	$(MAKE) unlink

# Build totem
totem: link
	@echo "Building totem..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(TOTEM)
	$(MAKE) unlink

# Flash totem
flash-totem: link
	@echo "Flashing totem..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(TOTEM):flash
	$(MAKE) unlink

# Flash totem left half (sets EEPROM handedness)
flash-totem-left: link
	@echo "Flashing totem (left)..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(TOTEM):uf2-split-left
	$(MAKE) unlink

# Flash totem right half (sets EEPROM handedness)
flash-totem-right: link
	@echo "Flashing totem (right)..."
	make BUILD_DIR=$(BUILD_DIR) -j -C qmk_firmware $(TOTEM):uf2-split-right
	$(MAKE) unlink

# Clean build artifacts and symlinks
clean: unlink
	rm -rf $(BUILD_DIR)
	rm -rf qmk_firmware/.build
