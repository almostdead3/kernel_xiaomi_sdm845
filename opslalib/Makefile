SLA_LIB_PATH = $(KBUILD_SRC)/opslalib/slalib
ifeq ($(SLA_LIB_PATH),$(wildcard $(SLA_LIB_PATH)))
obj-$(CONFIG_SLA) += slalib/op_sla_help_lib.o
endif

# 4.9 kbuild only emits built-in.o when obj-y/obj-m/obj- is non-empty
obj- := dummy.o
