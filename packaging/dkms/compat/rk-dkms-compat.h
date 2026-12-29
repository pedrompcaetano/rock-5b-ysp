/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Stock-kernel compatibility for the out-of-tree RK3588 MPP/RGA DKMS build.
 *
 * The 6.18 forward-port carries changes to kernel core (iova.c, rockchip-iommu.c,
 * include/linux/iommu.h) that are not present in a stock Armbian/Debian kernel.
 * These shims provide the missing accessors locally so the vendor codec driver
 * can be built against stock 6.18 kernel headers.
 */
#ifndef RK_DKMS_COMPAT_H
#define RK_DKMS_COMPAT_H

#include <linux/errno.h>
#include <linux/iommu.h>
#include <linux/iova.h>
#include <linux/types.h>

/*
 * Stock 6.18 does not export iommu_dma_get_iova_domain().  struct iommu_dma_cookie
 * starts with struct iova_domain iovad, so the cast below returns the allocator
 * exactly when the domain carries a DMA-IOVA cookie.  Keep this in sync with the
 * target kernel's cookie layout (verified against 6.18.70).
 */
static inline struct iova_domain *
rk_dkms_iommu_dma_get_iova_domain(struct iommu_domain *domain)
{
	if (!domain || domain->cookie_type != IOMMU_COOKIE_DMA_IOVA ||
	    !domain->iova_cookie)
		return NULL;

	return (struct iova_domain *)domain->iova_cookie;
}
#define iommu_dma_get_iova_domain rk_dkms_iommu_dma_get_iova_domain

/*
 * Stock 6.18 exports reserve_iova() but not reserve_iova_exclusive().
 * reserve_iova() is sufficient for the fixed RCB/SRAM single-window probes here;
 * note it returns an existing overlapping node rather than failing.
 */
static inline struct iova *
rk_dkms_reserve_iova_exclusive(struct iova_domain *iovad,
			       unsigned long pfn_lo, unsigned long pfn_hi)
{
	return reserve_iova(iovad, pfn_lo, pfn_hi);
}
#define reserve_iova_exclusive rk_dkms_reserve_iova_exclusive

#endif /* RK_DKMS_COMPAT_H */
