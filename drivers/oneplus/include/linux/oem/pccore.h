#ifndef __INCLUDE_PCCORE__
#define __INCLUDE_PCCORE__

#ifndef pr_fmt
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#endif

#define PCC_TAG "pccore:"

#define PCC_PARAMS 4
#define NR_CLU 3

#define pcc_logv(fmt...) \
	do { \
		if (pcclog_lv < 1) \
			pr_info(PCC_TAG fmt); \
	} while (0)

#define pcc_logi(fmt...) \
	do { \
		if (pcclog_lv < 2) \
			pr_info(PCC_TAG fmt); \
	} while (0)

#define pcc_logw(fmt...) \
	do { \
		if (pcclog_lv < 3) \
			pr_warn(PCC_TAG fmt); \
	} while (0)

#define pcc_loge(fmt...) pr_err(PCC_TAG fmt)
#define pcc_logd(fmt...) pr_debug(PCC_TAG fmt)

/*
 * SDM845: two clusters (cpu0-3, cpu4-7). The power domain of each frequency is
 * the OSM virtual corner, filled by clk-cpu-osm from the hardware table
 * (see pccore_set_pd()).
 */
#define PCC_MAX_OPP 40

static unsigned int cluster_pd[NR_CLU];
static unsigned int cpufreq_pd_0[PCC_MAX_OPP];
static unsigned int cpufreq_pd_1[PCC_MAX_OPP];

#endif // __INCLUDE_PCCORE__
