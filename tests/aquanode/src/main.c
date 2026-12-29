/*
 * Copyright (c) 2026 cdstudio
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Build-only test: it fails to compile or link when the shield does not
 * describe its four channels or does not enable the drivers behind them.
 */

#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define CHANNELS DT_NODELABEL(aquanode_channels)

BUILD_ASSERT(DT_CHILD_NUM_STATUS_OKAY(CHANNELS) == 4, "aquanode has four irrigation channels");

struct channel {
	struct gpio_dt_spec valve;
	struct adc_dt_spec valve_detect;
	struct adc_dt_spec soil_moisture;
};

#define CHANNEL_INIT(node)                                                                         \
	{                                                                                          \
		.valve = GPIO_DT_SPEC_GET(node, valve_gpios),                                      \
		.valve_detect = ADC_DT_SPEC_GET_BY_NAME(node, valve_detect),                       \
		.soil_moisture = ADC_DT_SPEC_GET_BY_NAME(node, soil_moisture),                     \
	},

static const struct channel channels[] = {DT_FOREACH_CHILD_STATUS_OKAY(CHANNELS, CHANNEL_INIT)};

int main(void)
{
	ARRAY_FOR_EACH_PTR(channels, ch) {
		printk("valve %d, detect %d, soil %d\n", gpio_is_ready_dt(&ch->valve),
		       adc_is_ready_dt(&ch->valve_detect), adc_is_ready_dt(&ch->soil_moisture));
	}

	return 0;
}
