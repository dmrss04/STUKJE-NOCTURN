#include "FactoryPresets.h"

// Factory sounds. Index cheat-sheet:
//  o1_wave 0 SAW 1 PULSE 2 TRI 3 NOISE | o2_wave 0 SAW 1 SQR 2 NARROW 3 TRI 4 RING
//  octave 0=32' 1=16' 2=8' 3=4' | voice_mode 0 MONO 1 LEGATO 2 POLY | unison index 0..3 = 1..4 voices
//  lfo wave 0 TRI 1 SAW 2 RAMP 3 SQR 4 S&H 5 DRIFT | div 4=1/4 5=1/8 6=1/16 11=1/4D 12=1/8D 13=1/16D
//  drive 0 WARM 1 HARD 2 FOLD 3 CRUSH | glide_mode 0 ALWAYS 1 LEGATO
//  arp_mode 0 UP 1 DOWN 2 UP/DN 3 RAND 4 ORDER | arp_oct index 0..3 = 1..4 octaves | arp_gate 1.0 = tie (slides)
//  sources 1 LFO1 2 LFO2 3 MODEG 4 AMPEG 5 VELO 6 WHEEL 7 PRESS 8 KEY 9 RAND 10 ESG
//  dests 1 PITCH 2 V1P 3 V2P 4 PW 5 V1L 6 V2L 7 NOISE 8 HPCUT 9 HPPEAK 10 LPCUT 11 LPPEAK 12 DRIVE 13 AMP 14 PAN

namespace ms
{
const std::vector<FactoryPreset>& getFactoryPresets()
{
    static const std::vector<FactoryPreset> presets {
        { "Init", "INIT", {} },

        // ------------------------------------------------------------------ BASS
        { "Obsidian Bass", "BASS", {
            { "o1_oct", 1 }, { "o2_wave", 1 }, { "o2_oct", 1 }, { "o2_level", 0.6f }, { "o2_fine", -6 },
            { "sub_level", 0.5f }, { "drift", 0.15f },
            { "lp_cut", 170 }, { "lp_peak", 0.35f }, { "flt_env", 0.55f }, { "flt_drive", 0.45f }, { "flt_key", 0.3f },
            { "eg1_d", 0.35f }, { "eg1_s", 0.1f }, { "eg1_r", 0.12f },
            { "eg2_s", 1.0f }, { "eg2_r", 0.08f },
            { "drv_amt", 0.25f }, { "drv_tone", 0.5f } } },

        { "Black Leather", "BASS", {
            { "o1_oct", 1 }, { "o2_oct", 1 }, { "o2_level", 0.8f }, { "o2_fine", 12 },
            { "unison", 1 }, { "uni_detune", 0.35f }, { "uni_spread", 0.3f },
            { "lp_cut", 420 }, { "lp_peak", 0.45f }, { "flt_drive", 0.7f }, { "flt_env", 0.3f },
            { "eg1_d", 0.6f }, { "eg1_s", 0.4f }, { "eg2_s", 1.0f }, { "eg2_r", 0.1f },
            { "lfo2_wave", 0 }, { "lfo2_rate", 0.15f }, { "m1_src", 2 }, { "m1_dst", 10 }, { "m1_amt", 0.12f },
            { "drv_mode", 1 }, { "drv_amt", 0.55f }, { "drv_tone", 0.45f }, { "drv_mix", 0.8f }, { "master_vol", -3 } } },

        { "Sub Pressure", "BASS", {
            { "o1_wave", 2 }, { "o1_oct", 1 }, { "o1_level", 0.9f }, { "sub_level", 0.6f }, { "drift", 0.05f },
            { "lp_cut", 300 }, { "lp_peak", 0.1f }, { "flt_env", 0.1f }, { "flt_drive", 0.3f },
            { "eg2_a", 0.002f }, { "eg2_d", 0.5f }, { "eg2_s", 0.9f }, { "eg2_r", 0.1f }, { "master_vol", -3 } } },

        { "Acid Cathedral", "BASS", {
            { "voice_mode", 1 }, { "glide", 0.06f }, { "o1_oct", 1 },
            { "lp_cut", 340 }, { "lp_peak", 0.78f }, { "flt_env", 0.65f }, { "flt_drive", 0.55f },
            { "eg1_d", 0.22f }, { "eg1_s", 0.0f }, { "eg2_s", 0.9f }, { "eg2_r", 0.06f },
            { "m1_src", 5 }, { "m1_dst", 10 }, { "m1_amt", 0.3f },
            { "drv_amt", 0.3f }, { "dly_mix", 0.15f }, { "dly_div", 12 }, { "dly_fb", 0.3f } } },

        { "Rubber Gate", "BASS", {
            { "o1_wave", 1 }, { "o1_pw", 0.3f }, { "o1_oct", 1 }, { "o2_wave", 1 }, { "o2_oct", 0 }, { "o2_level", 0.5f },
            { "lp_cut", 250 }, { "lp_peak", 0.5f }, { "flt_env", 0.6f }, { "flt_drive", 0.4f },
            { "eg1_d", 0.12f }, { "eg2_d", 0.25f }, { "eg2_s", 0.0f }, { "eg2_r", 0.06f }, { "drift", 0.1f }, { "master_vol", -1 } } },

        { "Iron Pulse", "BASS", {
            { "o1_oct", 1 }, { "o1_level", 0.4f }, { "o2_oct", 2 }, { "o2_level", 0.7f }, { "o2_sync", 1 },
            { "m1_src", 3 }, { "m1_dst", 3 }, { "m1_amt", 0.35f },
            { "lp_cut", 900 }, { "lp_peak", 0.3f }, { "flt_env", 0.3f },
            { "eg1_d", 0.2f }, { "eg2_d", 0.2f }, { "eg2_s", 0.0f }, { "eg2_r", 0.08f },
            { "drv_mode", 2 }, { "drv_amt", 0.25f }, { "drv_mix", 0.5f }, { "master_vol", -4 } } },

        { "Nocturn Reese", "BASS", {
            { "o1_oct", 1 }, { "o2_oct", 1 }, { "o2_level", 0.7f }, { "o2_fine", 9 },
            { "unison", 2 }, { "uni_detune", 0.45f }, { "uni_spread", 0.8f },
            { "lp_cut", 600 }, { "lp_peak", 0.25f }, { "flt_drive", 0.5f }, { "flt_env", 0.15f },
            { "eg2_s", 1.0f }, { "eg2_r", 0.15f },
            { "lfo2_rate", 0.3f }, { "m1_src", 2 }, { "m1_dst", 10 }, { "m1_amt", 0.15f },
            { "cho_mix", 0.2f }, { "master_vol", -2 } } },

        { "Thump Engine", "BASS", {
            { "o1_wave", 2 }, { "o1_oct", 1 }, { "sub_level", 0.3f }, { "drift", 0.0f },
            { "m1_src", 3 }, { "m1_dst", 1 }, { "m1_amt", 0.4f },
            { "eg1_a", 0.001f }, { "eg1_d", 0.08f }, { "eg1_s", 0.0f },
            { "lp_cut", 400 }, { "lp_peak", 0.2f }, { "flt_env", 0.2f },
            { "eg2_d", 0.35f }, { "eg2_s", 0.0f }, { "eg2_r", 0.1f },
            { "drv_mode", 1 }, { "drv_amt", 0.5f }, { "master_vol", -2 } } },

        // ------------------------------------------------------------------ ACID
        { "Acid Liturgy", "ACID", {
            { "voice_mode", 1 }, { "glide", 0.035f }, { "o1_oct", 1 },
            { "lp_cut", 300 }, { "lp_peak", 0.82f }, { "flt_env", 0.7f }, { "flt_drive", 0.6f },
            { "eg1_d", 0.2f }, { "eg1_s", 0.0f }, { "eg2_s", 0.9f }, { "eg2_r", 0.05f },
            { "m1_src", 5 }, { "m1_dst", 10 }, { "m1_amt", 0.25f },
            { "arp_on", 1 }, { "arp_mode", 2 }, { "arp_div", 6 }, { "arp_oct", 1 }, { "arp_gate", 0.6f },
            { "drv_amt", 0.3f }, { "dly_mix", 0.18f }, { "dly_div", 12 }, { "dly_fb", 0.35f }, { "master_vol", -5 } } },

        { "Funeral 303", "ACID", {
            { "voice_mode", 0 }, { "glide", 0.05f }, { "o1_oct", 1 },
            { "lp_cut", 220 }, { "lp_peak", 0.88f }, { "flt_env", 0.8f }, { "flt_drive", 0.8f },
            { "eg1_d", 0.3f }, { "eg1_s", 0.0f }, { "eg2_s", 1.0f }, { "eg2_r", 0.06f },
            { "arp_on", 1 }, { "arp_mode", 0 }, { "arp_div", 6 }, { "arp_oct", 1 }, { "arp_gate", 0.8f }, { "arp_swing", 0.2f },
            { "drv_mode", 0 }, { "drv_amt", 0.4f }, { "master_vol", -6 } } },

        { "Rave Inquisition", "ACID", {
            { "o1_wave", 1 }, { "o1_pw", 0.4f }, { "o1_oct", 1 }, { "sub_level", 0.3f },
            { "lp_cut", 450 }, { "lp_peak", 0.9f }, { "flt_env", 0.6f }, { "flt_drive", 0.5f }, { "eg1_d", 0.16f },
            { "eg2_d", 0.2f }, { "eg2_s", 0.3f }, { "eg2_r", 0.06f },
            { "arp_on", 1 }, { "arp_mode", 3 }, { "arp_div", 6 }, { "arp_oct", 1 }, { "arp_gate", 0.45f },
            { "drv_mode", 1 }, { "drv_amt", 0.5f }, { "dly_mix", 0.2f }, { "dly_div", 12 }, { "master_vol", -5 } } },

        { "Hydraulic Acid", "ACID", {
            { "voice_mode", 1 }, { "glide", 0.09f }, { "glide_mode", 1 }, { "o1_oct", 1 },
            { "o2_wave", 1 }, { "o2_oct", 1 }, { "o2_level", 0.5f },
            { "lp_cut", 250 }, { "lp_peak", 0.75f }, { "flt_env", 0.55f }, { "flt_drive", 0.65f }, { "eg1_d", 0.25f },
            { "lfo1_sync", 1 }, { "lfo1_div", 2 }, { "m1_src", 1 }, { "m1_dst", 10 }, { "m1_amt", 0.35f },
            { "eg2_s", 1.0f }, { "eg2_r", 0.08f }, { "drv_mode", 2 }, { "drv_amt", 0.3f }, { "drv_mix", 0.6f }, { "master_vol", -5 } } },

        // ------------------------------------------------------------------ ARP
        { "Leather Arp", "ARP", {
            { "unison", 1 }, { "uni_detune", 0.25f }, { "uni_spread", 0.5f },
            { "o1_oct", 1 }, { "o2_oct", 1 }, { "o2_level", 0.7f }, { "o2_fine", 10 },
            { "lp_cut", 700 }, { "lp_peak", 0.45f }, { "flt_env", 0.5f }, { "flt_drive", 0.7f }, { "eg1_d", 0.18f },
            { "eg2_d", 0.3f }, { "eg2_s", 0.4f }, { "eg2_r", 0.08f },
            { "arp_on", 1 }, { "arp_mode", 0 }, { "arp_div", 6 }, { "arp_gate", 0.5f }, { "arp_swing", 0.15f },
            { "drv_mode", 1 }, { "drv_amt", 0.45f }, { "master_vol", -4 } } },

        { "Chrome Sequencer", "ARP", {
            { "o1_wave", 1 }, { "o1_pw", 0.25f }, { "o2_wave", 4 }, { "o2_semi", 7 }, { "o2_level", 0.4f },
            { "hp_cut", 250 }, { "lp_cut", 2200 }, { "lp_peak", 0.5f }, { "flt_env", 0.3f },
            { "eg2_d", 0.2f }, { "eg2_s", 0.0f }, { "eg2_r", 0.1f },
            { "arp_on", 1 }, { "arp_mode", 4 }, { "arp_div", 6 }, { "arp_oct", 1 }, { "arp_gate", 0.35f },
            { "dly_mix", 0.3f }, { "dly_div", 12 }, { "dly_fb", 0.45f }, { "rev_mix", 0.25f }, { "master_vol", -4 } } },

        { "Black Mass Arp", "ARP", {
            { "voice_mode", 2 }, { "unison", 1 }, { "uni_detune", 0.25f },
            { "lp_cut", 900 }, { "lp_peak", 0.4f }, { "flt_env", 0.55f }, { "eg1_d", 0.3f },
            { "eg2_d", 0.4f }, { "eg2_s", 0.0f }, { "eg2_r", 0.3f },
            { "arp_on", 1 }, { "arp_mode", 2 }, { "arp_div", 5 }, { "arp_oct", 2 }, { "arp_gate", 0.6f },
            { "dly_mix", 0.3f }, { "dly_div", 11 }, { "dly_fb", 0.45f }, { "rev_mix", 0.45f }, { "rev_size", 0.8f }, { "master_vol", -6 } } },

        { "Steel Pulse Arp", "ARP", {
            { "o1_level", 0.4f }, { "o2_level", 0.7f }, { "o2_sync", 1 },
            { "m1_src", 3 }, { "m1_dst", 3 }, { "m1_amt", 0.4f },
            { "lp_cut", 1800 }, { "lp_peak", 0.35f }, { "flt_env", 0.2f }, { "eg1_d", 0.15f },
            { "eg2_d", 0.15f }, { "eg2_s", 0.0f }, { "eg2_r", 0.06f },
            { "arp_on", 1 }, { "arp_mode", 1 }, { "arp_div", 10 }, { "arp_oct", 1 }, { "arp_gate", 0.4f },
            { "drv_mode", 1 }, { "drv_amt", 0.3f }, { "master_vol", -4 } } },

        { "Gothic Stab Arp", "ARP", {
            { "voice_mode", 2 }, { "o2_semi", 7 }, { "o2_level", 0.6f },
            { "lp_cut", 1200 }, { "lp_peak", 0.3f }, { "flt_env", 0.5f }, { "eg1_d", 0.22f },
            { "eg2_d", 0.3f }, { "eg2_s", 0.0f }, { "eg2_r", 0.25f },
            { "arp_on", 1 }, { "arp_mode", 0 }, { "arp_div", 5 }, { "arp_gate", 0.5f },
            { "drv_mode", 1 }, { "drv_amt", 0.25f }, { "rev_mix", 0.5f }, { "rev_size", 0.7f }, { "master_vol", -6 } } },

        // ------------------------------------------------------------------ LEAD
        { "Chrome Saw", "LEAD", {
            { "glide", 0.03f }, { "unison", 2 }, { "uni_detune", 0.3f }, { "uni_spread", 0.6f },
            { "o2_level", 0.6f }, { "o2_fine", 5 },
            { "lp_cut", 2600 }, { "lp_peak", 0.4f }, { "flt_env", 0.25f }, { "flt_drive", 0.6f },
            { "drv_amt", 0.45f }, { "rev_mix", 0.2f }, { "rev_size", 0.55f },
            { "dly_mix", 0.2f }, { "dly_div", 12 }, { "master_vol", -5 } } },

        { "Sirens of Ash", "LEAD", {
            { "o1_wave", 1 }, { "o1_pw", 0.4f },
            { "lp_cut", 1200 }, { "lp_peak", 0.88f }, { "hp_cut", 200 }, { "hp_peak", 0.4f }, { "flt_env", 0.35f },
            { "eg1_a", 0.02f }, { "eg1_d", 0.6f }, { "eg1_s", 0.3f },
            { "lfo1_rate", 5.5f }, { "m1_src", 6 }, { "m1_dst", 10 }, { "m1_amt", 0.4f },
            { "m2_src", 1 }, { "m2_dst", 1 }, { "m2_amt", 0.012f },
            { "drv_mode", 1 }, { "drv_amt", 0.35f }, { "rev_mix", 0.3f }, { "dly_mix", 0.25f }, { "master_vol", -9 } } },

        { "Industrial Hook", "LEAD", {
            { "o2_wave", 4 }, { "o2_level", 0.7f }, { "o2_semi", 7 },
            { "lp_cut", 3000 }, { "lp_peak", 0.5f }, { "hp_cut", 150 }, { "flt_drive", 0.5f },
            { "eg2_d", 0.4f }, { "eg2_s", 0.5f },
            { "drv_mode", 2 }, { "drv_amt", 0.35f }, { "drv_mix", 0.6f },
            { "dly_mix", 0.2f }, { "dly_div", 6 }, { "dly_fb", 0.4f }, { "master_vol", -5 } } },

        { "Anymatic Lead", "LEAD", {
            { "unison", 3 }, { "uni_detune", 0.4f }, { "uni_spread", 1.0f },
            { "o2_oct", 3 }, { "o2_level", 0.45f },
            { "lp_cut", 4500 }, { "lp_peak", 0.2f }, { "flt_env", 0.2f },
            { "eg2_a", 0.01f }, { "eg2_s", 0.9f }, { "eg2_r", 0.4f },
            { "cho_mix", 0.3f }, { "dly_mix", 0.3f }, { "dly_div", 11 }, { "dly_fb", 0.45f },
            { "rev_mix", 0.4f }, { "rev_size", 0.75f }, { "master_vol", -9 } } },

        { "Mono Razor", "LEAD", {
            { "voice_mode", 1 }, { "glide", 0.08f }, { "o1_wave", 1 }, { "o1_pw", 0.15f },
            { "lfo2_rate", 0.4f }, { "m1_src", 2 }, { "m1_dst", 4 }, { "m1_amt", 0.3f },
            { "lp_cut", 1800 }, { "lp_peak", 0.55f }, { "flt_env", 0.45f }, { "eg1_d", 0.3f }, { "eg1_s", 0.2f },
            { "drv_mode", 1 }, { "drv_amt", 0.4f }, { "master_vol", -8 } } },

        { "Velvet Knife", "LEAD", {
            { "o1_wave", 2 }, { "o2_level", 0.35f }, { "o2_fine", 6 },
            { "lp_cut", 1500 }, { "lp_peak", 0.45f }, { "flt_env", 0.3f },
            { "lfo1_rate", 5.0f }, { "mg_pitch", 0.1f },
            { "eg2_a", 0.02f }, { "eg2_r", 0.35f },
            { "rev_mix", 0.35f }, { "dly_mix", 0.25f } } },

        // ------------------------------------------------------------------ PAD
        { "Midnight Choir", "PAD", {
            { "voice_mode", 2 }, { "unison", 1 }, { "uni_detune", 0.3f }, { "uni_spread", 0.9f },
            { "o2_level", 0.7f }, { "o2_fine", 7 },
            { "lp_cut", 1100 }, { "lp_peak", 0.25f }, { "flt_env", 0.2f }, { "flt_drive", 0.1f },
            { "eg1_a", 1.5f }, { "eg1_d", 2.0f }, { "eg1_s", 0.5f }, { "eg1_r", 2.0f },
            { "eg2_a", 1.2f }, { "eg2_d", 1.0f }, { "eg2_s", 0.85f }, { "eg2_r", 2.5f },
            { "lfo2_rate", 0.1f }, { "m1_src", 2 }, { "m1_dst", 10 }, { "m1_amt", 0.1f },
            { "cho_mix", 0.45f }, { "rev_mix", 0.55f }, { "rev_size", 0.85f }, { "master_vol", -10 } } },

        { "Cold Monolith", "PAD", {
            { "voice_mode", 2 }, { "o1_wave", 1 }, { "o1_pw", 0.3f }, { "o2_oct", 1 }, { "o2_level", 0.5f },
            { "lfo1_rate", 0.2f }, { "m1_src", 1 }, { "m1_dst", 4 }, { "m1_amt", 0.25f },
            { "lp_cut", 650 }, { "lp_peak", 0.4f }, { "hp_cut", 90 }, { "flt_env", 0.0f }, { "flt_drive", 0.1f },
            { "noise_level", 0.1f }, { "noise_color", 0.8f },
            { "eg2_a", 2.0f }, { "eg2_s", 1.0f }, { "eg2_r", 3.0f },
            { "rev_mix", 0.6f }, { "rev_size", 0.9f }, { "master_vol", -10 } } },

        { "Ether Cathedral", "PAD", {
            { "voice_mode", 2 }, { "unison", 2 }, { "uni_detune", 0.25f },
            { "o2_wave", 3 }, { "o2_oct", 3 }, { "o2_level", 0.4f },
            { "lp_cut", 2400 }, { "lp_peak", 0.15f }, { "flt_env", 0.0f }, { "flt_drive", 0.1f },
            { "eg2_a", 0.8f }, { "eg2_s", 0.9f }, { "eg2_r", 3.0f },
            { "cho_mix", 0.4f }, { "dly_mix", 0.25f }, { "dly_div", 11 }, { "dly_fb", 0.5f }, { "dly_tone", 0.4f },
            { "rev_mix", 0.7f }, { "rev_size", 0.95f }, { "rev_damp", 0.4f }, { "master_vol", -11 } } },

        { "Ashfall", "PAD", {
            { "voice_mode", 2 }, { "o1_wave", 2 }, { "o2_oct", 1 }, { "o2_level", 0.5f },
            { "noise_level", 0.25f }, { "noise_color", 0.6f },
            { "lp_cut", 900 }, { "lp_peak", 0.55f }, { "flt_env", 0.0f },
            { "lfo2_wave", 5 }, { "lfo2_rate", 0.15f }, { "m1_src", 2 }, { "m1_dst", 10 }, { "m1_amt", 0.25f },
            { "m2_src", 9 }, { "m2_dst", 14 }, { "m2_amt", 0.5f },
            { "eg2_a", 1.5f }, { "eg2_s", 0.8f }, { "eg2_r", 3.0f },
            { "rev_mix", 0.6f }, { "rev_size", 0.8f }, { "master_vol", -9 } } },

        { "Velour Dark", "PAD", {
            { "voice_mode", 2 }, { "o2_wave", 1 }, { "o2_oct", 1 }, { "o2_level", 0.4f },
            { "lp_cut", 800 }, { "lp_peak", 0.2f }, { "flt_env", 0.35f },
            { "eg1_a", 0.9f }, { "eg1_d", 3.0f }, { "eg1_s", 0.3f }, { "eg1_r", 1.5f },
            { "eg2_a", 0.4f }, { "eg2_r", 1.5f },
            { "cho_mix", 0.35f }, { "rev_mix", 0.45f }, { "master_vol", -10 } } },

        { "Abyss Strings", "PAD", {
            { "voice_mode", 2 }, { "unison", 3 }, { "uni_detune", 0.35f }, { "uni_spread", 1.0f },
            { "o2_oct", 3 }, { "o2_level", 0.3f },
            { "lp_cut", 3000 }, { "lp_peak", 0.1f }, { "hp_cut", 180 }, { "flt_env", 0.0f },
            { "eg2_a", 0.6f }, { "eg2_r", 1.8f },
            { "cho_mix", 0.5f }, { "rev_mix", 0.5f }, { "master_vol", -7 } } },

        // ------------------------------------------------------------------ SEQ / PLUCK
        { "Lunar Arp", "SEQ", {
            { "voice_mode", 2 }, { "unison", 1 }, { "uni_detune", 0.2f },
            { "o2_wave", 1 }, { "o2_oct", 3 }, { "o2_level", 0.35f },
            { "lp_cut", 500 }, { "lp_peak", 0.45f }, { "flt_env", 0.7f },
            { "eg1_d", 0.25f }, { "eg1_s", 0.0f }, { "eg1_r", 0.25f },
            { "eg2_a", 0.001f }, { "eg2_d", 0.5f }, { "eg2_s", 0.0f }, { "eg2_r", 0.4f },
            { "dly_mix", 0.35f }, { "dly_div", 12 }, { "dly_fb", 0.5f },
            { "rev_mix", 0.35f }, { "rev_size", 0.7f }, { "master_vol", -8 } } },

        { "Black Glass Pluck", "SEQ", {
            { "voice_mode", 2 }, { "o1_wave", 2 }, { "o2_wave", 4 }, { "o2_semi", 12 }, { "o2_level", 0.5f },
            { "lp_cut", 1500 }, { "lp_peak", 0.5f }, { "flt_env", 0.5f }, { "eg1_d", 0.15f },
            { "eg2_d", 0.3f }, { "eg2_s", 0.0f }, { "eg2_r", 0.3f },
            { "dly_mix", 0.3f }, { "dly_div", 6 }, { "dly_fb", 0.45f }, { "rev_mix", 0.3f } } },

        { "Pulse Engine", "SEQ", {
            { "o1_wave", 1 }, { "o1_pw", 0.45f },
            { "lp_cut", 700 }, { "lp_peak", 0.6f }, { "flt_env", 0.55f }, { "eg1_d", 0.14f },
            { "eg2_d", 0.18f }, { "eg2_s", 0.0f }, { "eg2_r", 0.08f },
            { "lfo1_wave", 4 }, { "lfo1_sync", 1 }, { "lfo1_div", 6 }, { "m1_src", 1 }, { "m1_dst", 10 }, { "m1_amt", 0.2f },
            { "drv_amt", 0.3f }, { "dly_mix", 0.2f }, { "dly_div", 12 } } },

        { "Gesture Stab", "SEQ", {
            { "voice_mode", 2 }, { "unison", 1 }, { "o2_semi", 7 }, { "o2_level", 0.6f },
            { "lp_cut", 1300 }, { "lp_peak", 0.35f }, { "flt_env", 0.45f }, { "eg1_d", 0.2f },
            { "eg2_d", 0.35f }, { "eg2_s", 0.0f }, { "eg2_r", 0.3f },
            { "drv_mode", 1 }, { "drv_amt", 0.3f }, { "rev_mix", 0.4f }, { "rev_size", 0.6f },
            { "dly_mix", 0.2f }, { "master_vol", -6 } } },

        { "Hollow Ticks", "SEQ", {
            { "o1_wave", 1 }, { "hp_cut", 900 }, { "hp_peak", 0.6f }, { "lp_cut", 6000 }, { "lp_peak", 0.2f },
            { "flt_env", 0.0f }, { "eg2_d", 0.08f }, { "eg2_s", 0.0f }, { "eg2_r", 0.05f },
            { "dly_mix", 0.3f }, { "dly_div", 13 }, { "dly_fb", 0.4f }, { "rev_mix", 0.25f }, { "master_vol", 0 } } },

        { "Neon Sequence", "SEQ", {
            { "voice_mode", 2 }, { "unison", 2 }, { "uni_detune", 0.3f }, { "uni_spread", 0.8f },
            { "lp_cut", 900 }, { "lp_peak", 0.35f }, { "flt_env", 0.6f }, { "eg1_d", 0.35f }, { "eg1_s", 0.05f },
            { "eg2_d", 0.6f }, { "eg2_s", 0.0f }, { "eg2_r", 0.5f },
            { "cho_mix", 0.25f }, { "dly_mix", 0.35f }, { "dly_div", 12 }, { "dly_fb", 0.55f },
            { "rev_mix", 0.45f }, { "rev_size", 0.8f }, { "master_vol", -9 } } },

        // ------------------------------------------------------------------ FX / DRONE
        { "Sample & Dread", "FX", {
            { "o2_wave", 1 }, { "o2_level", 0.4f },
            { "lfo1_wave", 4 }, { "lfo1_sync", 1 }, { "lfo1_div", 6 }, { "m1_src", 1 }, { "m1_dst", 1 }, { "m1_amt", 0.25f },
            { "lp_cut", 1500 }, { "lp_peak", 0.7f }, { "flt_env", 0.2f },
            { "rev_mix", 0.45f }, { "dly_mix", 0.3f } } },

        { "Turbine Rise", "FX", {
            { "o1_level", 0.2f }, { "noise_level", 0.7f }, { "noise_color", 0.2f },
            { "lp_cut", 400 }, { "lp_peak", 0.85f }, { "hp_cut", 80 }, { "flt_env", 0.9f },
            { "eg1_a", 4.0f }, { "eg1_d", 4.0f }, { "eg1_s", 1.0f },
            { "eg2_a", 3.0f }, { "eg2_s", 1.0f }, { "eg2_r", 2.0f },
            { "rev_mix", 0.6f }, { "master_vol", -4 } } },

        { "ESG Ghost Filter", "FX", {
            { "o2_wave", 4 }, { "o2_level", 0.5f },
            { "lp_cut", 800 }, { "lp_peak", 0.75f }, { "flt_env", 0.0f },
            { "esg_level", 0.5f }, { "m1_src", 10 }, { "m1_dst", 10 }, { "m1_amt", 0.7f },
            { "lfo2_rate", 0.25f }, { "m2_src", 2 }, { "m2_dst", 8 }, { "m2_amt", 0.3f },
            { "eg2_s", 1.0f }, { "eg2_r", 0.5f }, { "rev_mix", 0.3f } } },

        { "Static Wind", "FX", {
            { "voice_mode", 2 }, { "o1_level", 0.0f }, { "noise_level", 1.0f }, { "noise_color", 0.5f },
            { "lp_cut", 1200 }, { "lp_peak", 0.8f }, { "hp_cut", 300 }, { "hp_peak", 0.5f }, { "flt_env", 0.0f },
            { "lfo1_rate", 0.08f }, { "m1_src", 1 }, { "m1_dst", 10 }, { "m1_amt", 0.4f },
            { "lfo2_rate", 0.13f }, { "m2_src", 2 }, { "m2_dst", 8 }, { "m2_amt", 0.3f },
            { "eg2_a", 1.0f }, { "eg2_s", 1.0f }, { "eg2_r", 2.0f },
            { "rev_mix", 0.7f }, { "rev_size", 0.9f }, { "master_vol", -7 } } },

        { "Drone Ritual", "FX", {
            { "o1_oct", 0 }, { "o2_oct", 1 }, { "o2_level", 0.7f }, { "o2_fine", 4 }, { "sub_level", 0.4f },
            { "lp_cut", 300 }, { "lp_peak", 0.6f }, { "flt_env", 0.0f },
            { "lfo1_rate", 0.07f }, { "mg_cutoff", 0.35f },
            { "drv_amt", 0.4f }, { "eg2_a", 1.5f }, { "eg2_s", 1.0f }, { "eg2_r", 3.0f },
            { "rev_mix", 0.5f }, { "rev_size", 0.9f }, { "master_vol", -9 } } },
    };
    return presets;
}
} // namespace ms
