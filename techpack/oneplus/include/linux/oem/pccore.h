#ifndef __INCLUDE_PCCORE__
#define __INCLUDE_PCCORE__

#ifndef pr_fmt
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#endif

#define PCC_TAG "pccore:"

#define PCC_PARAMS 4
#define NR_CLU 2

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

/* SDM845: 2 clusters (4 silver + 4 gold), OSM tables hold up to 40 entries */
#define PCC_MAX_FREQ 40

/* number of entries and power domain (voltage step) index of every freq idx;
 * filled at runtime from the OPP voltages when the cpufreq policy is created
 */
static unsigned int cluster_pd[NR_CLU];
static unsigned int cpufreq_pd_0[PCC_MAX_FREQ];
static unsigned int cpufreq_pd_1[PCC_MAX_FREQ];

#endif // __INCLUDE_PCCORE__
