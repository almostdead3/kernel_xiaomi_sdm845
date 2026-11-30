SLA_LIB_PATH = $(KBUILD_SRC)/opslalib/slalib
ifeq ($(SLA_LIB_PATH),$(wildcard $(SLA_LIB_PATH)))
obj-$(CONFIG_SLA) += slalib/op_sla_help_lib.o
endif

# 4.9 needs this to create opslalib/built-in.o when nothing else is built
obj- := dummy.o
