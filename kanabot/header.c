#include "unit.h"

const __unit_header unit_header_t unit_header = {
    .header_size = sizeof(unit_header_t),
    .target = UNIT_TARGET_PLATFORM | k_unit_module_synth,
    .api = UNIT_API_VERSION,
    .dev_id = 0x5534544eU,
    .unit_id = 0x4b414e41U,
    .version = 0x00000101U,
    .name = "KANABOT",
    .num_presets = 0,
    .num_params = 4,
    .params = {
        {0,103,0,0,k_unit_param_type_strings,0,0,0,{"KANA"}},
        {0,1,0,0,k_unit_param_type_strings,0,0,0,{"INPUT"}},
        {0,1,0,0,k_unit_param_type_strings,0,0,0,{"KEY BANK"}},
        {0,12,0,0,k_unit_param_type_semi,0,0,0,{"RISE"}},
    },
};
