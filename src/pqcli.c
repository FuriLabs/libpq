/*
 * Copyright (C) 2025 Bardia Moshiri
 * SPDX-License-Identifier: GPL-3.0+
 * Author: Bardia Moshiri <fakeshell@bardia.tech>
 */

#include "pq.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static int
run_hidl(const int func,
         const int mode)
{
    int retval = 0;
    PQContext *ctx = pq_init_hidl();
    if (!ctx)
        return 1;

    GSettingsSchemaSource *schema_source = g_settings_schema_source_get_default();
    GSettingsSchema *schema = schema_source ? g_settings_schema_source_lookup(schema_source, "io.furios.pq", TRUE) : NULL;
    GSettings *settings = schema ? g_settings_new_full(schema, NULL, NULL) : NULL;
    if (schema)
        g_settings_schema_unref(schema);

    if (func == 1)
        pq_set_pq_mode_hidl(ctx->client, mode, 5, settings);
    else if (func == 2)
        pq_enable_blue_light_hidl(ctx->client, mode, 5, settings);
    else if (func == 3)
        pq_set_blue_light_strength_hidl(ctx->client, mode, 5, settings);
    else if (func == 4)
        pq_enable_chameleon_hidl(ctx->client, mode, 5, settings);
    else if (func == 5)
        pq_set_chameleon_strength_hidl(ctx->client, mode, 5, settings);
    else if (func == 6)
        pq_set_gamma_index_hidl(ctx->client, mode, 5, settings);
    else if (func == 7)
        pq_set_feature_display_color_hidl(ctx->client, mode, settings);
    else if (func == 8)
        pq_set_feature_content_color_hidl(ctx->client, mode, settings);
    else if (func == 9)
        pq_set_feature_content_color_video_hidl(ctx->client, mode, settings);
    else if (func == 10)
        pq_set_feature_sharpness_hidl(ctx->client, mode, settings);
    else if (func == 11)
        pq_set_feature_dynamic_contrast_hidl(ctx->client, mode, settings);
    else if (func == 12)
        pq_set_feature_dynamic_sharpness_hidl(ctx->client, mode, settings);
    else if (func == 13)
        pq_set_feature_display_ccorr_hidl(ctx->client, mode, settings);
    else if (func == 14)
        pq_set_feature_display_gamma_hidl(ctx->client, mode, settings);
    else if (func == 15)
        pq_set_feature_display_over_drive_hidl(ctx->client, mode, settings);
    else if (func == 16)
        pq_set_feature_iso_adaptive_sharpness_hidl(ctx->client, mode, settings);
    else if (func == 17)
        pq_set_feature_ultra_resolution_hidl(ctx->client, mode, settings);
    else if (func == 18)
        pq_set_feature_video_hdr_hidl(ctx->client, mode, settings);
    else if (func == 19)
        pq_set_global_pq_switch_hidl(ctx->client, mode, settings);
    else if (func == 20)
        pq_set_global_pq_strength_hidl(ctx->client, mode, settings);
    else
        retval = 1;

    if (settings)
        g_object_unref(settings);
    pq_cleanup_hidl(ctx);
    return retval;
}

bool is_func_valid(int func) {
    return func >= 1 && func <= 20;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s function_id input\n"
               "id 1: setPQMode, inputs: <0: standard mode, 1: vivid mode>\n"
               "id 2: enableBlueLight, inputs: <0: disable, 1: enable>\n"
               "id 3: setBlueLightStrength, inputs: <0-1000>\n"
               "id 4: enableChameleon, inputs: <0: disable, 1: enable>\n"
               "id 5: setChameleonStrength, inputs: <0-1000>\n"
               "id 6: setGammaIndex, inputs: <0-1000>\n"
               "id 7: setFeatureDisplayColor, inputs: <0: disable, 1: enable>\n"
               "id 8: setFeatureContentColor, inputs: <0: disable, 1: enable>\n"
               "id 9: setFeatureContentColorVideo, inputs: <0: disable, 1: enable>\n"
               "id 10: setFeatureSharpness, inputs: <0: disable, 1: enable>\n"
               "id 11: setFeatureDynamicContrast, inputs: <0: disable, 1: enable>\n"
               "id 12: setFeatureDynamicSharpness, inputs: <0: disable, 1: enable>\n"
               "id 13: setFeatureDisplayCcorr, inputs: <0: disable, 1: enable>\n"
               "id 14: setFeatureDisplayGamma, inputs: <0: disable, 1: enable>\n"
               "id 15: setFeatureDisplayOverDrive, inputs: <0: disable, 1: enable>\n"
               "id 16: setFeatureIsoAdaptiveSharpness, inputs: <0: disable, 1: enable>\n"
               "id 17: setFeatureUltraResolution, inputs: <0: disable, 1: enable>\n"
               "id 18: setFeatureVideoHdr, inputs: <0: disable, 1: enable>\n"
               "id 19: setGlobalPQSwitch, inputs: <0: disable, 1: enable>\n"
               "id 20: setGlobalPQStrength, inputs: <0-1000>\n", argv[0]);
        return 1;
    }

    int func = atoi(argv[1]);
    int input = atoi(argv[2]);

    if (is_func_valid(func)) {
        int ret = run_hidl(func, input);

        if (ret != 0) {
           printf("None of the backends are available for PQ. Exiting.\n");
           return 1;
        } else {
           printf("Using HIDL backend\n");
        }
    } else {
        printf("Invalid function ID. Please check the usage and try again.\n");
        return 1;
    }

    return 0;
}
