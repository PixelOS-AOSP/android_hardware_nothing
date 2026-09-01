/*
 * SPDX-FileCopyrightText: The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/strings.h>

#include <cstdlib>
#include <string>

using android::base::ReadFileToString;
using android::base::SetProperty;
using android::base::Trim;

static constexpr const char* kColorPath = "/mnt/vendor/persist/color";
static constexpr const char* kColorProperty = "vendor.device.color";

int main() {
    std::string color;
    if (!ReadFileToString(kColorPath, &color)) {
        LOG(ERROR) << "Failed to read device color from " << kColorPath;
        return EXIT_FAILURE;
    }

    color = Trim(color);
    if (color.empty()) {
        LOG(ERROR) << "Device color in " << kColorPath << " is empty";
        return EXIT_FAILURE;
    }

    if (!SetProperty(kColorProperty, color)) {
        LOG(ERROR) << "Failed to set property " << kColorProperty << " to " << color;
        return EXIT_FAILURE;
    }

    LOG(INFO) << "Set " << kColorProperty << " to " << color;
    return EXIT_SUCCESS;
}
