/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Stock 6.18 compatibility shims for Rockchip IOMMU provider helpers.
 * The forward-port adds and exports these from drivers/iommu/rockchip-iommu.c;
 * a stock kernel does not have them.  Generic IOMMU attach/map/unmap still come
 * from the in-tree driver via the normal DMA/IOMMU APIs.  Fault-handler hooks
 * are accepted as no-ops so codec probe/task paths can run.
 */
#ifndef __SOC_ROCKCHIP_IOMMU_H
#define __SOC_ROCKCHIP_IOMMU_H

#include <linux/errno.h>
#include <linux/iommu.h>
#include <linux/types.h>

struct device;

#define ROCKCHIP_IOMMU_FAULT_BUS_ERROR	0x100

static inline int rockchip_iommu_enable(struct device *dev)
{
	return 0;
}

/* Return -ENODEV so mpp_iommu_refresh() takes the TLB-flush fallback path. */
static inline int rockchip_iommu_disable(struct device *dev)
{
	return -ENODEV;
}

static inline bool rockchip_iommu_is_enabled(struct device *dev)
{
	return false;
}

static inline bool rockchip_iommu_translation_lost(struct device *dev)
{
	return false;
}

static inline int rockchip_iommu_force_reset(struct device *dev)
{
	return 0;
}

static inline void rockchip_iommu_mask_irq(struct device *dev)
{
}

static inline void rockchip_iommu_unmask_irq(struct device *dev)
{
}

static inline int rockchip_iommu_prepare_irq(struct device *dev)
{
	return 0;
}

static inline int rockchip_iommu_enable_irq_delivery(struct device *dev)
{
	return 0;
}

static inline int rockchip_pagefault_done(struct device *dev)
{
	return 0;
}

static inline int rockchip_iommu_set_fault_handler(struct device *dev,
						   iommu_fault_handler_t handler,
						   void *token)
{
	return 0;
}

static inline int rockchip_iommu_sync_fault_handler(struct device *dev)
{
	return 0;
}

#endif /* __SOC_ROCKCHIP_IOMMU_H */
