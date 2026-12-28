// Copyright 2021 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef ANDROID_V4L2_CODEC2_COMMON_HEVCNALPARSER_H
#define ANDROID_V4L2_CODEC2_COMMON_HEVCNALPARSER_H

#include <stdint.h>

#include <v4l2_codec2/common/NalParser.h>

namespace android {

// Helper class to parse HEVC NAL units from data.
class HEVCNalParser : public NalParser {
public:
    // HEVC NAL unit types (ITU-T H.265 Table 7-1).
    static constexpr uint8_t kIDRType = 19;      // IDR_W_RADL
    static constexpr uint8_t kIDRNoLPType = 20;  // IDR_N_LP
    static constexpr uint8_t kVPSType = 32;
    static constexpr uint8_t kSPSType = 33;
    static constexpr uint8_t kPPSType = 34;
    static constexpr uint8_t kPrefixSEIType = 39;

    struct HdrStaticMetadata {
        bool hasMasteringDisplay = false;
        bool hasContentLightLevel = false;
        float redX = 0.0f;
        float redY = 0.0f;
        float greenX = 0.0f;
        float greenY = 0.0f;
        float blueX = 0.0f;
        float blueY = 0.0f;
        float whiteX = 0.0f;
        float whiteY = 0.0f;
        float maxLuminance = 0.0f;
        float minLuminance = 0.0f;
        float maxCll = 0.0f;
        float maxFall = 0.0f;
    };

    HEVCNalParser(const uint8_t* data, size_t length);
    ~HEVCNalParser() = default;

    // Locate the sequence parameter set (SPS).
    bool locateSPS() override;
    bool locateIDR() override;

    // Get the type of the current NAL unit.
    uint8_t type() const override;

    // Find the HEVC video's color aspects in the current SPS NAL.
    bool findCodedColorAspects(ColorAspects* colorAspects) override;

    // Scan PREFIX_SEI NAL units for HDR10 mastering display (137) and CLL (144).
    bool findHdrStaticInfo(HdrStaticMetadata* hdrStaticInfo);
};

}  // namespace android

#endif  // ANDROID_V4L2_CODEC2_COMMON_HEVCNALPARSER_H
