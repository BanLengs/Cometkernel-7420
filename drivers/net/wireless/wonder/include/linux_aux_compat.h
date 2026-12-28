#ifndef _WONDER_LINUX_AUX_COMPAT_H
#define _WONDER_LINUX_AUX_COMPAT_H

#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/mod_devicetable.h>

struct auxiliary_device_id {
	char name[64];
	kernel_ulong_t driver_data;
};

struct auxiliary_device {
	struct device dev;
	const char *name;
	u32 id;
};

struct auxiliary_driver {
	int (*probe)(struct auxiliary_device *auxdev,
		     const struct auxiliary_device_id *id);
	void (*remove)(struct auxiliary_device *auxdev);
	void (*shutdown)(struct auxiliary_device *auxdev);
	int (*suspend)(struct auxiliary_device *auxdev, pm_message_t state);
	int (*resume)(struct auxiliary_device *auxdev);
	const char *name;
	const struct auxiliary_device_id *id_table;
	struct device_driver driver;
};

static inline void *auxiliary_get_drvdata(struct auxiliary_device *auxdev)
{
	return dev_get_drvdata(&auxdev->dev);
}

static inline void auxiliary_set_drvdata(struct auxiliary_device *auxdev, void *data)
{
	dev_set_drvdata(&auxdev->dev, data);
}

#define module_auxiliary_driver(__aux_drv) \
	static int __init __aux_drv##_init(void) { return 0; } \
	static void __exit __aux_drv##_exit(void) { } \
	module_init(__aux_drv##_init); \
	module_exit(__aux_drv##_exit);

#endif
