ROOT := $(abspath ../../..)
VOCROOT ?= $(ROOT)/install
VOCLIBDIR ?= $(VOCROOT)/lib
VOC ?= $(VOCROOT)/bin/voc
MODEL ?= 2
BUILD ?= $(ROOT)/build/qrcode-tests/$(MODEL)
BUILD := $(abspath $(BUILD))
FLAGS ?= -sm
SYMBOLS ?= $(VOCROOT)/$(MODEL)/sym
ENV = VOCROOT="$(VOCROOT)" VOCLIBDIR="$(VOCLIBDIR)" OBERON="$(BUILD);$(SYMBOLS)" \
 LD_LIBRARY_PATH="$(VOCLIBDIR)$${LD_LIBRARY_PATH:+:$$LD_LIBRARY_PATH}" \
 DYLD_LIBRARY_PATH="$(VOCLIBDIR)$${DYLD_LIBRARY_PATH:+:$$DYLD_LIBRARY_PATH}"

.PHONY: test interoperability
test:
	mkdir -p "$(BUILD)"
	cd "$(BUILD)" && $(ENV) "$(VOC)" -O$(MODEL) $(FLAGS) "$(ROOT)/src/test/qrcode/TestQRCode.Mod"
	$(ENV) "$(BUILD)/TestQRCode"

interoperability:
	mkdir -p "$(BUILD)"
	cd "$(BUILD)" && $(ENV) "$(VOC)" -O$(MODEL) $(FLAGS) "$(ROOT)/src/test/qrcode/QRCodeFixture.Mod"
	$(ENV) sh "$(ROOT)/src/tools/make/python.sh" "$(ROOT)/src/test/qrcode/check-qrcode.py" "$(BUILD)/QRCodeFixture" $(SCAN_FLAGS)
