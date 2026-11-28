# Included by QMK as keyboards/kangjun/rules.mk for every kangjun/<kb> build.
# Adds the shared qmk/lib and qmk/drivers (siblings of this folder) to the include and
# source search path. realpath resolves the kangjun symlink before "..", so this
# points into this repo rather than qmk_firmware/keyboards/.
KANGJUN_QMK_DIR := $(realpath $(dir $(lastword $(MAKEFILE_LIST)))..)
VPATH += $(KANGJUN_QMK_DIR)/lib $(KANGJUN_QMK_DIR)/drivers
