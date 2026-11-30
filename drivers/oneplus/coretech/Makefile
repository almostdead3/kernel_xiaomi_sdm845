obj-y += coretech_helper.o
obj-$(CONFIG_ADJ_CHAIN) += adj_chain/
obj-$(CONFIG_CRPL) += crpl/
obj-$(CONFIG_DEFRAG_HELPER) += defrag/
obj-$(CONFIG_HOUSTON) += houston/
obj-$(CONFIG_CONTROL_CENTER) += control_center/
obj-$(CONFIG_IM) += im/
obj-$(CONFIG_UXCHAIN) += uxchain/
obj-$(CONFIG_AIGOV) += aigov/
obj-$(CONFIG_MEMPLUS) += memplus/
obj-$(CONFIG_SMART_BOOST) += smartboost/ smartboost/core/
obj-$(CONFIG_TPD) += tpd/
obj-$(CONFIG_CPUFREQ_BOUNCING) += cpufreq_bouncing/
obj-$(CONFIG_OPCHAIN) += uxcore/
CORE_PATH = $(srctree)/drivers/oneplus/coretech/uxcore/core
ifeq ($(CORE_PATH),$(wildcard $(CORE_PATH)))
obj-$(CONFIG_OPCHAIN) += uxcore/core/
endif
obj-$(CONFIG_PCCORE) += pccore/
