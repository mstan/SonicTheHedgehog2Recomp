#include "sonic2_sound_profile.h"

const S3SoundProfile s2_sound_profile = {
    .bank_base = 0x2A0000,
    .donor_count = 9,
    .psg_bases = {103,112,125,138,64,151,202,13,151},
    .pal_track = 0x1F,
    .prototype_super_slot = 0x32,
    .preserve_ending_slot = 0,
    .legacy_psg_period_policy = 1,
    .prototype_competition_at_jump = 1,
    .prototype_cnz_repair = 0,
    .prototype_modulation_increment = 0,
    .retail_envelope_loop_repair = 1,
    .reserve_logo_sample = 1,
};
